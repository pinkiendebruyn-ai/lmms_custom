#include "BlueprintImporter.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QFile>
#include <QDomDocument>
#include <QDomElement>
#include <algorithm>
#include <cmath>

#include "Engine.h"
#include "Song.h"
#include "Track.h"
#include "InstrumentTrack.h"
#include "Instrument.h"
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
#include "AutomatableModel.h"

namespace lmms
{

namespace
{

int stepTicks()
{
	return TimePos::ticksPerBar() / TimePos::stepsPerBar();
}

int ticksPerBar()
{
	return TimePos::ticksPerBar();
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

struct PatternStep
{
	int step;
	int pitch;
	int dur_steps;
	int vel;
	bool slide;
	int sub_divisions;
	bool active;
};

struct Pattern
{
	int length_steps;
	QList<PatternStep> steps;
};

Pattern parsePattern(const QJsonObject& obj)
{
	Pattern p;
	p.length_steps = obj.value("length_steps").toInt(16);
	const QJsonArray steps = obj.value("steps").toArray();
	for (const QJsonValue& s : steps) {
		if (!s.isObject()) continue;
		const QJsonObject stepObj = s.toObject();
		PatternStep ps;
		ps.step = stepObj.value("step").toInt(0);
		ps.pitch = stepObj.value("pitch").toInt(60);
		ps.dur_steps = stepObj.value("dur_steps").toInt(1);
		if (ps.dur_steps < 1) ps.dur_steps = 1;
		ps.vel = stepObj.value("vel").toInt(100);
		ps.slide = stepObj.value("slide").toBool();
		ps.sub_divisions = stepObj.value("sub_divisions").toInt(1);
		if (ps.sub_divisions < 1) ps.sub_divisions = 1;
		ps.active = stepObj.contains("active") ? stepObj.value("active").toBool() : true;
		p.steps.append(ps);
	}
	return p;
}

QMap<QString, Pattern> parsePatternBank(const QJsonObject& bankObj)
{
	QMap<QString, Pattern> bank;
	for (auto it = bankObj.begin(); it != bankObj.end(); ++it) {
		const QJsonObject patObj = it.value().toObject();
		Pattern p = parsePattern(patObj);
		bank.insert(it.key(), p);
	}
	return bank;
}

void applyInitPatch(Plugin* plugin, const QJsonObject& patch)
{
	if (!plugin || patch.isEmpty()) return;
	QDomDocument doc;
	QDomElement root = doc.createElement("patch");
	QDomElement elem = plugin->saveState(doc, root);
	for (auto it = patch.begin(); it != patch.end(); ++it) {
		elem.setAttribute(it.key(), QString::number(it.value().toDouble()));
	}
	plugin->restoreState(elem);
}

AutomatableModel* findModelByParam(QObject* root, const QString& param)
{
	if (!root || param.isEmpty()) return nullptr;
	const QString lower = param.toLower();
	for (const AutomatableModel* m : root->findChildren<AutomatableModel*>()) {
		if (m->objectName().compare(param, Qt::CaseInsensitive) == 0) {
			return const_cast<AutomatableModel*>(m);
		}
		if (m->displayName().toLower().contains(lower)) {
			return const_cast<AutomatableModel*>(m);
		}
	}
	return nullptr;
}

float curveValue(const QString& curve, double from, double to, double t)
{
	if (curve.compare("exp", Qt::CaseInsensitive) == 0) {
		if (from <= 0.0 || to <= 0.0) return static_cast<float>(from);
		double ratio = to / from;
		double v = from * std::pow(ratio, t);
		return static_cast<float>(v);
	}
	double v = from + (to - from) * t;
	return static_cast<float>(v);
}

struct NoteSpec
{
	int pos;
	int len;
	int pitch;
	int vel;
	bool slide;
};

QList<NoteSpec> resolvePatternSteps(const QString& expr, const QMap<QString, Pattern>& bank, int keyShift)
{
	QList<NoteSpec> specs;
	QStringList parts = expr.split(':');
	if (parts.isEmpty() || parts[0].isEmpty()) return specs;
	QString baseId = parts[0];
	QList<QString> mods;
	for (int i = 1; i < parts.size(); ++i) mods.append(parts[i]);
	auto bankIt = bank.find(baseId);
	if (bankIt == bank.end()) return specs;
	const Pattern& pat = bankIt.value();
	if (pat.steps.isEmpty()) return specs;
	int p0 = pat.steps.first().pitch + keyShift;
	for (const PatternStep& ps : pat.steps) {
		if (!ps.active) continue;
		int pos = ps.step;
		int pitch = ps.pitch + keyShift;
		if (mods.contains(QStringLiteral("invert"))) {
			pitch = 2 * p0 - pitch;
		}
		if (mods.contains(QStringLiteral("retrograde"))) {
			pos = (pat.length_steps - 1) - pos;
		}
		QList<int> positions;
		if (mods.contains(QStringLiteral("half"))) {
			if (pos >= pat.length_steps / 2) continue;
			positions.append(pos);
			positions.append(pos + pat.length_steps / 2);
		} else {
			positions.append(pos);
		}
		for (int p : positions) {
			int stepLen = ps.dur_steps * stepTicks();
			int subDiv = std::max(1, ps.sub_divisions);
			int subLen = std::max(1, stepLen / subDiv);
			for (int i = 0; i < subDiv; ++i) {
				NoteSpec spec;
				spec.pos = p * stepTicks() + i * subLen;
				spec.len = subLen;
				spec.pitch = pitch;
				spec.vel = ps.vel;
				spec.slide = ps.slide;
				specs.append(spec);
			}
		}
	}
	return specs;
}

void importChannel(const QJsonObject& channel, Song* song, QList<InstrumentTrack*>& trackList)
{
	const QString id = channel.value("id").toString();
	Track* track = Track::create(Track::Type::Instrument, song);
	if (!track) return;
	song->addTrack(track);
	InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(track);
	if (!it) return;
	const QString plugin = channel.value("plugin").toString();
	it->loadInstrument(plugin.toLower());
	it->setName(id);
	it->midiPort()->setMode(MidiPort::Mode::Input);
	const int midiChannel = channel.value("midi_channel").toInt(-1);
	if (midiChannel >= 0) {
		it->midiPort()->setInputChannel(midiChannel + 1);
	}
	const QJsonObject patch = channel.value("init_patch").toObject();
	Plugin* pluginInst = it->instrument();
	applyInitPatch(pluginInst, patch);
	int fxCh = Engine::mixer()->createChannel();
	it->mixerChannelModel()->setValue(fxCh);
	MixerChannel* mc = Engine::mixer()->mixerChannel(fxCh);
	const QJsonArray fxList = channel.value("fx_chain").toArray();
	for (const QJsonValue& fxVal : fxList) {
		if (!fxVal.isString()) continue;
		const QString fxName = fxVal.toString().toLower();
		Plugin* p = Plugin::instantiate(fxName, &mc->m_fxChain, nullptr);
		Effect* e = dynamic_cast<Effect*>(p);
		if (e) mc->m_fxChain.appendEffect(e);
	}
	trackList.append(it);
}

void importBarPatterns(const QJsonObject& bar, int barNum, const QMap<QString, Pattern>& patternBank,
	QList<InstrumentTrack*>& trackList)
{
	const QJsonObject chMap = bar.value("channels").toObject();
	if (chMap.isEmpty()) return;
	const int keyShift = bar.value("key_shift").toInt(0);
	for (auto it = chMap.begin(); it != chMap.end(); ++it) {
		const QString chId = it.key();
		const QString patExpr = it.value().toString();
		if (patExpr.isEmpty() || patExpr == "MUTED") continue;
		InstrumentTrack* target = nullptr;
		for (auto t : trackList) {
			if (t->name() == chId) {
				target = t;
				break;
			}
		}
		if (!target) continue;
		QList<NoteSpec> specs = resolvePatternSteps(patExpr, patternBank, keyShift);
		if (specs.isEmpty()) continue;
		MidiClip* mc = dynamic_cast<MidiClip*>(target->createClip(TimePos((barNum - 1) * ticksPerBar())));
		if (!mc) continue;
		for (const NoteSpec& spec : specs) {
			Note n(TimePos(spec.len), TimePos(spec.pos), spec.pitch, static_cast<volume_t>(spec.vel));
			if (spec.slide) {
				n.setSlideSemitones(2.0f);
			}
			mc->addNote(n);
		}
		mc->updateLength();
	}
}

void importBarAutomation(const QJsonObject& bar, int barNum, Song* song)
{
	const QJsonArray autoList = bar.value("automation").toArray();
	for (const QJsonValue& a : autoList) {
		if (!a.isObject()) continue;
		const QJsonObject aObj = a.toObject();
		const QString channel = aObj.value("channel").toString();
		const QString param = aObj.value("param").toString();
		const QString curve = aObj.value("curve").toString();
		double from = aObj.value("from").toDouble();
		double to = aObj.value("to").toDouble();
		Track* targetTrack = nullptr;
		for (auto t : song->tracks()) {
			if (t->name() == channel) {
				targetTrack = t;
				break;
			}
		}
		if (!targetTrack) continue;
		AutomatableModel* model = findModelByParam(targetTrack, param);
		if (!model) continue;
		Track* autoTrack = Track::create(Track::Type::Automation, song);
		if (!autoTrack) continue;
		song->addTrack(autoTrack);
		AutomationTrack* atr = dynamic_cast<AutomationTrack*>(autoTrack);
		if (!atr) continue;
		AutomationClip* ac = dynamic_cast<AutomationClip*>(atr->createClip(TimePos((barNum - 1) * ticksPerBar())));
		if (!ac) continue;
		ac->addObject(model, true);
		for (int i = 0; i <= 15; ++i) {
			double t = static_cast<double>(i) / 15.0;
			float v = curveValue(curve, from, to, t);
			ac->putValue(TimePos((barNum - 1) * ticksPerBar() + i * stepTicks()), v);
		}
		ac->updateLength();
	}
}

void importTimeline(const QJsonArray& timeline, const QMap<QString, Pattern>& patternBank, QList<InstrumentTrack*>& trackList, Song* song)
{
	QString lastSection;
	for (const QJsonValue& barVal : timeline) {
		if (!barVal.isObject()) continue;
		const QJsonObject barObj = barVal.toObject();
		const int bar = barObj.value("bar").toInt(1);
		const QString secName = barObj.value("section").toString();
		if (!secName.isEmpty() && secName != lastSection) {
			gui::TimeLineWidget* tl = getTimeLine();
			if (tl) {
				tl->addArrangementMarker(TimePos((bar - 1) * ticksPerBar()), secName);
			}
			lastSection = secName;
		}
		importBarPatterns(barObj, bar, patternBank, trackList);
		importBarAutomation(barObj, bar, song);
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

	const QJsonObject patternBankObj = root.value("pattern_bank").toObject();
	const QMap<QString, Pattern> patternBank = parsePatternBank(patternBankObj);

	const QJsonArray timeline = root.value("timeline").toArray();
	importTimeline(timeline, patternBank, trackList, song);
}

} // namespace lmms
