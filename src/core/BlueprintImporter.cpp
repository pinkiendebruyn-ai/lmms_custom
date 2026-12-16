#include "BlueprintImporter.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QFile>

#include "Engine.h"
#include "Song.h"
#include "Track.h"
#include "InstrumentTrack.h"
#include "MidiClip.h"
#include "Note.h"
#include "AutomationClip.h"
#include "AutomationTrack.h"
#include "TimePos.h"
#include "MidiPort.h"
#include "TimeLineWidget.h"
#include "SongEditor.h"
#include "GuiApplication.h"
#include "Plugin.h"
#include "Effect.h"
#include "Mixer.h"

namespace lmms
{

namespace
{

int stepTicks()
{
	return TimePos::ticksPerBar() / TimePos::stepsPerBar();
}

gui::TimeLineWidget* getTimeLine()
{
	if (auto gui = gui::getGUI()) {
		if (gui->songEditor()) {
			auto tl = gui->songEditor()->m_editor->timeLine();
			if (tl) return tl;
		}
	}
	return nullptr;
}

void applyInitPatch(InstrumentTrack* track, const QJsonObject& patch)
{
	for (auto it = patch.begin(); it != patch.end(); ++it) {
		if (it.key() == "volume") {
			track->volumeModel()->setValue(it.value().toDouble());
		}
	}
}

void importChannel(const QJsonObject& channel, Song* song, QList<InstrumentTrack*>& trackList)
{
	const QString id = channel.value("id").toString();
	Track* track = Track::create(Track::Type::Instrument, song);
	if (!track) return;
	song->addTrack(track);
	InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(track);
	if (!it) return;
	it->setName(id);
	const QString plugin = channel.value("plugin").toString();
	it->loadInstrument(plugin.toLower());
	it->midiPort()->setMode(MidiPort::Mode::Input);
	const int midiChannel = channel.value("midi_channel").toInt(-1);
	if (midiChannel >= 0) {
		it->midiPort()->setInputChannel(midiChannel + 1);
	}
	const QJsonObject patch = channel.value("init_patch").toObject();
	applyInitPatch(it, patch);
	int fxCh = Engine::mixer()->createChannel();
	it->mixerChannelModel()->setValue(fxCh);
	MixerChannel* mc = Engine::mixer()->mixerChannel(fxCh);
	const QJsonArray fxList = channel.value("fx").toArray();
	for (const QJsonValue& fxVal : fxList) {
		if (!fxVal.isString()) continue;
		const QString fxName = fxVal.toString().toLower();
		Plugin* p = Plugin::instantiate(fxName, &mc->m_fxChain, nullptr);
		Effect* e = dynamic_cast<Effect*>(p);
		if (e) mc->m_fxChain.appendEffect(e);
	}
	trackList.append(it);
}

void importPatterns(const QJsonArray& patterns, const QList<InstrumentTrack*>& trackList)
{
	for (const QJsonValue& patternVal : patterns) {
		if (!patternVal.isObject()) continue;
		const QString channelId = patternVal["channel"].toString();
		InstrumentTrack* target = nullptr;
		for (auto it : trackList) {
			if (it->name() == channelId) {
				target = it;
				break;
			}
		}
		if (!target) continue;
		for (const QJsonValue& noteVal : patternVal["notes"].toArray()) {
			if (!noteVal.isObject()) continue;
			const int bar = noteVal["bar"].toInt(1);
			const int step = noteVal["step"].toInt(0);
			const int pitch = noteVal["pitch"].toInt(0);
			const int velocity = noteVal["velocity"].toInt(100);
			int noteLen = noteVal["length"].toInt(1);
			if (noteLen < 1) noteLen = 1;
			const bool slide = noteVal["slide"].toBool() || noteVal["step_fx"].toString() == "GLIDE_UP_12";
			MidiClip* mc = dynamic_cast<MidiClip*>(target->createClip(TimePos((bar - 1) * stepTicks() * TimePos::ticksPerBar() / TimePos::stepsPerBar())));
			if (!mc) continue;
			Note n(TimePos(stepTicks() * noteLen), TimePos(step * stepTicks()), pitch, static_cast<volume_t>(velocity));
			if (slide) {
				n.setSlideSemitones(12.0f);
			}
			mc->addNote(n);
			mc->updateLength();
		}
	}
}

void importMarkers(const QJsonArray& markers)
{
	gui::TimeLineWidget* tl = getTimeLine();
	if (!tl) return;
	const int tpb = TimePos::ticksPerBar();
	for (const QJsonValue& markerVal : markers) {
		if (!markerVal.isObject()) continue;
		const QString name = markerVal["name"].toString();
		const int bar = markerVal["bar"].toInt(1);
		tl->addArrangementMarker(TimePos((bar - 1) * tpb), name);
	}
}

void importAutomation(const QJsonObject& automation, Song* song)
{
	for (auto it = automation.begin(); it != automation.end(); ++it) {
		const QString trackId = it.value().toObject().value("track").toString();
		Track* track = nullptr;
		for (auto t : song->tracks()) {
			if (t->name() == trackId) {
				track = t;
				break;
			}
		}
		if (!track) continue;
		Track* autoTrack = Track::create(Track::Type::Automation, song);
		if (!autoTrack) continue;
		song->addTrack(autoTrack);
		AutomationTrack* atr = dynamic_cast<AutomationTrack*>(autoTrack);
		if (!atr) continue;
		AutomationClip* ac = dynamic_cast<AutomationClip*>(atr->createClip(TimePos(0)));
		if (!ac) continue;
		for (const QJsonValue& pointVal : it.value().toObject().value("points").toArray()) {
			const int tick = pointVal["tick"].toInt(0);
			const double value = pointVal["value"].toDouble();
			ac->putValue(TimePos(tick), static_cast<float>(value), false);
		}
	}
}

} // namespace

void BlueprintImporter::importFile(const QString& filePath)
{
	QFile file(filePath);
	if (!file.open(QIODevice::ReadOnly)) return;
	const QString jsonData = file.readAll();
	QJsonDocument doc = QJsonDocument::fromJson(QByteArray(jsonData.toUtf8()));
	const QJsonObject root = doc.object();

	Song* song = Engine::getSong();
	if (!song) return;

	const QJsonObject meta = root.value("meta").toObject();
	if (meta.contains("bpm")) {
		song->tempoModel().setValue(meta.value("bpm").toInt(140));
	}
	song->getTimeSigModel().setNumerator(4);
	song->getTimeSigModel().setDenominator(4);

	QList<InstrumentTrack*> trackList;
	const QJsonArray channels = root.value("channels").toArray();
	for (const QJsonValue& channelVal : channels) {
		if (channelVal.isObject()) {
			importChannel(channelVal.toObject(), song, trackList);
		}
	}

	const QJsonObject timeline = root.value("timeline").toObject();
	if (timeline.contains("total_bars")) {
		const QJsonArray markers = timeline.value("markers").toArray();
		importMarkers(markers);
	}
	const QJsonArray patterns = timeline.value("patterns").toArray();
	importPatterns(patterns, trackList);

	const QJsonObject automation = root.value("automation").toObject();
	importAutomation(automation, song);
}

} // namespace lmms
