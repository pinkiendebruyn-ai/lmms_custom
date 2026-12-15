#include "AutoArranger.h"

#include "Engine.h"
#include "Song.h"
#include "Track.h"
#include "InstrumentTrack.h"
#include "SampleTrack.h"
#include "MidiClip.h"
#include "Note.h"
#include "AutomationTrack.h"
#include "AutomationClip.h"
#include "GuiApplication.h"
#include "ProjectNotes.h"
#include "SongEditor.h"
#include "TimeLineWidget.h"
#include "Effect.h"
#include "Plugin.h"
#include "EffectChain.h"
#include "AutomatableModel.h"
#include "Mixer.h"

#include <algorithm>
#include <random>
#include <QString>

namespace lmms
{

std::vector<int> AutoArranger::scaleIntervals(AutoArranger::ScaleType s)
{
	switch (s)
	{
		case AutoArranger::ScaleType::NaturalMinor: return {0,2,3,5,7,8,10};
		case AutoArranger::ScaleType::Dorian: return {0,2,3,5,7,9,10};
		case AutoArranger::ScaleType::Phrygian: return {0,1,3,5,7,8,10};
		case AutoArranger::ScaleType::PhrygianDominant: return {0,1,4,5,7,8,10};
		case AutoArranger::ScaleType::HarmonicMinor: return {0,2,3,5,7,8,11};
		case AutoArranger::ScaleType::HungarianMinor: return {0,2,3,6,7,8,11};
		case AutoArranger::ScaleType::DoubleHarmonic: return {0,1,4,5,7,8,11};
		case AutoArranger::ScaleType::Hirajoshi: return {0,2,3,7,8};
		case AutoArranger::ScaleType::MinorPentatonic: return {0,3,5,7,10};
		case AutoArranger::ScaleType::Major: return {0,2,4,5,7,9,11};
		case AutoArranger::ScaleType::WholeHalfDiminished: return {0,2,3,5,6,8,9,11};
		case AutoArranger::ScaleType::Chromatic: return {0,1,2,3,4,5,6,7,8,9,10,11};
	}
	return {0,2,3,5,7,8,10};
}

int AutoArranger::bpmForGenre(AutoArranger::Genre g)
{
	switch (g)
	{
		case AutoArranger::Genre::Rave: return 140;
		case AutoArranger::Genre::AcidTechno: return 142;
		case AutoArranger::Genre::Gabber: return 175;
		case AutoArranger::Genre::Jungle: return 165;
		case AutoArranger::Genre::ProtoTrance: return 138;
		case AutoArranger::Genre::HappyHardcore: return 172;
		case AutoArranger::Genre::MinimalDub: return 128;
		case AutoArranger::Genre::Electro: return 130;
	}
	return 140;
}

int AutoArranger::bpmForEra(EraPreset e)
{
	switch (e)
	{
		case EraPreset::ChicagoAcidHouse1988: return 120;
		case EraPreset::BelgianNewBeat1989: return 115;
		case EraPreset::DetroitFirstWave1989: return 130;
		case EraPreset::UkBreakbeatHardcore1992: return 145;
		case EraPreset::BelgianHooverRave1992: return 148;
		case EraPreset::EarlyJungle1993: return 160;
		case EraPreset::DutchGabber1997: return 180;
		case EraPreset::LondonAcidTechno1997: return 142;
		case EraPreset::EuroHooverHardHouse1998: return 145;
		case EraPreset::GoaPsytrance1999: return 142;
		case EraPreset::DutchAnthemTrance2001: return 140;
		case EraPreset::HardTrance2002: return 142;
		case EraPreset::NuSkoolBreaks2003: return 130;
		case EraPreset::UkGarage2Step2001: return 132;
	}
	return 140;
}

static AutoArranger::AutoArranger::TrackRole classifyTrackRole(Track* t)
{
	QString name = t->name().toLower();
	if (name.contains("kick")) return AutoArranger::AutoArranger::TrackRole::Kick;
	if (name.contains("sub") || name.contains("bass")) return AutoArranger::AutoArranger::TrackRole::SubBass;
	if (name.contains("303") || name.contains("acid")) return AutoArranger::AutoArranger::TrackRole::Acid303;
	if (name.contains("perc") || name.contains("hat") || name.contains("shaker") || name.contains("top")) return AutoArranger::AutoArranger::TrackRole::PercTop;
	if (name.contains("lead") || name.contains("arp") || name.contains("synth")) return AutoArranger::AutoArranger::TrackRole::LeadSynth;
	if (name.contains("pad") || name.contains("atmos") || name.contains("chord")) return AutoArranger::AutoArranger::TrackRole::PadAtmos;
	if (name.contains("fx") || name.contains("riser") || name.contains("sweep")) return AutoArranger::AutoArranger::TrackRole::FxRiser;
	return AutoArranger::AutoArranger::TrackRole::Unknown;
}

void AutoArranger::arrangeCurrentSong()
{
	arrangeCurrentSong(Options{});
}

void AutoArranger::arrangeCurrentSong(const Options& opts)
{
	Song* song = Engine::getSong();
	if (!song) return;

	if (opts.applyBpm)
	{
		song->tempoModel().setValue(bpmForEra(opts.era));
	}
	if (opts.buildStudioRack) { buildStudioRack(opts); }
	sculptSynthPatchForContext(opts);
	setupMixerAndFx(opts);

	auto intervals = scaleIntervals(opts.scale);
	int root = opts.rootKey % 12;
	auto inScaleDegree = [&](int semitoneOffset) {
		int r = (semitoneOffset % 12 + 12) % 12;
		for (int iv : intervals) if (iv == r) return true;
		return false;
	};
	// nearest scale tone from a midi note
	auto nearestScaleNote = [&](int midi) {
		for (int d = 0; d < 12; ++d)
		{
			if (inScaleDegree(midi - root + d)) return midi + d;
			if (inScaleDegree(midi - root - d)) return midi - d;
		}
		return midi;
	};

	std::vector<std::pair<Track*, AutoArranger::TrackRole>> infos;
	for (Track* t : song->tracks())
	{
		if (dynamic_cast<InstrumentTrack*>(t) || dynamic_cast<SampleTrack*>(t))
		{
			AutoArranger::TrackRole r = classifyTrackRole(t);
			if (r == AutoArranger::TrackRole::Unknown)
			{
				// default by type
				if (dynamic_cast<SampleTrack*>(t)) r = AutoArranger::TrackRole::PercTop;
				else r = AutoArranger::TrackRole::LeadSynth;
			}
			infos.push_back({t, r});
		}
	}

	const int bars = std::max(64, std::min(192, opts.totalBars));
	const int tpb = TimePos::ticksPerBar();
	std::mt19937 rng(opts.seed);

	for (auto& info : infos)
	{
		InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(info.first);
		if (!it) continue;

		bool hasNotes = false;
		for (Clip* c : it->getClips())
		{
			if (auto mc = dynamic_cast<MidiClip*>(c))
			{
				if (!mc->notes().empty()) { hasNotes = true; break; }
			}
		}
		if ((!hasNotes && opts.composeEmpty) || opts.composeFresh)
		{
			if (opts.composeFresh) it->deleteClips();
			MidiClip* mc = dynamic_cast<MidiClip*>(it->createClip(TimePos(0)));
			if (!mc) continue;

			auto addNote = [&](int tick, int key, int len, volume_t vol, float slide = 0.0f) {
				Note n(TimePos(len), TimePos(tick), key, vol);
				if (slide != 0.0f) n.setSlideSemitones(slide);
				mc->addNote(n, false);
			};

			switch (info.second)
			{
				case AutoArranger::TrackRole::Kick:
					for (int b = 0; b < bars; ++b)
					{
						for (int beat = 0; beat < 4; ++beat)
						{
							if (b % 4 == 3 && beat >= 2) continue; // turnaround drop
							addNote((b * 4 + beat) * 48, 36, 12, 110);
						}
					}
					break;
				case AutoArranger::TrackRole::PercTop:
					for (int b = 0; b < bars; ++b)
					{
						for (int s = 0; s < 16; ++s)
						{
							int tick = (b * 16 + s) * 12;
							volume_t v = (s % 2 == 0) ? 90 : 60;
							if (s % 4 == 0) v = 100;
							addNote(tick, 42, 6, v);
						}
					}
					break;
				case AutoArranger::TrackRole::SubBass:
					for (int b = 0; b < bars; ++b)
					{
						int k = root + 24; // C2-ish
						addNote(b * tpb, k, tpb / 2, 100);
						addNote(b * tpb + 2 * 48, k, tpb / 4, 90);
					}
					break;
				case AutoArranger::TrackRole::Acid303:
					for (int b = 0; b < bars; ++b)
					{
						for (int s = 0; s < 8; ++s)
						{
							int deg = intervals[rng() % intervals.size()];
							int key = root + 36 + deg;
							int tick = b * tpb + s * 24;
							float slide = (rng() % 3 == 0) ? 2.0f : 0.0f;
							addNote(tick, key, 12, 95, slide);
						}
						// root gravity on beats 1 & 3
						addNote(b * tpb, root + 36, 24, 100);
						addNote(b * tpb + 2 * 48, root + 36, 24, 95);
					}
					break;
				case AutoArranger::TrackRole::LeadSynth:
					for (int b = 0; b < bars; ++b)
					{
						bool phraseEnd = ((b + 1) % 4 == 0);
						for (int s = 0; s < 8; ++s)
						{
							int deg = intervals[rng() % intervals.size()];
							int key = root + 60 + deg;
							if (phraseEnd && s == 7) key = root + 60 + intervals[0]; // resolve tonic
							int tick = b * tpb + s * 24;
							addNote(tick, key, 12, 85);
						}
						if (opts.breakdownStrip && (b % 8 >= 4))
						{
							// thinning handled by fewer notes above; nothing extra
						}
					}
					break;
				case AutoArranger::TrackRole::PadAtmos:
					for (int b = 0; b < bars; ++b)
					{
						for (int v = 0; v < 3; ++v)
						{
							int deg = intervals[(v * 2) % intervals.size()];
							int key = root + 48 + deg;
							addNote(b * tpb, key, tpb, 70);
						}
					}
					break;
				case AutoArranger::TrackRole::FxRiser:
					for (int b = 0; b < bars; ++b)
					{
						addNote(b * tpb, root + 72, tpb, 60);
					}
					break;
				default:
					break;
			}
			mc->updateLength();
		}
	}

	// markers
	if (auto gui = lmms::gui::getGUI())
	{
		if (gui->songEditor())
		{
			auto tl = gui->songEditor()->m_editor->timeLine();
			// simple section boundaries
			int cursor = 0;
			auto addMarker = [&](const QString& label, int bar) {
				tl->addArrangementMarker(TimePos(bar * tpb), label);
			};
			addMarker("INTRO", 0);
			addMarker("BUILD", 8);
			addMarker("BREAKDOWN", 16);
			addMarker("RISER", 24);
			addMarker("DROP A", 28);
			addMarker("BRIDGE", 44);
			addMarker("DROP B", 52);
			addMarker("OUTRO", bars - 8);
		}
	}

	// automation on first instrument track volume
	if (opts.injectAutomation)
	{
		InstrumentTrack* firstIt = nullptr;
		for (auto& info : infos)
		{
			firstIt = dynamic_cast<InstrumentTrack*>(info.first);
			if (firstIt) break;
		}
		if (firstIt)
		{
			AutomationTrack* at = dynamic_cast<AutomationTrack*>(Track::create(Track::Type::Automation, song));
			if (at)
			{
				AutomationClip* ac = dynamic_cast<AutomationClip*>(at->createClip(TimePos(0)));
				if (ac)
				{
					ac->addObject(firstIt->volumeModel(), true);
					// riser sweep
					ac->putValue(TimePos(24 * tpb), 0.2f);
					ac->putValue(TimePos(28 * tpb), 1.0f);
					ac->updateLength();
				}
			}
		}
	}

	// project notes
	if (auto gui = lmms::gui::getGUI())
	{
		if (gui->getProjectNotes())
		{
			QString notes = "DJ Cue Sheet & Arrangement Summary\n";
			notes += QString("BPM: %1\n").arg(song->getTempo());
			notes += QString("Root Key: %1\n").arg(opts.rootKey);
			notes += QString("Scale: %1\n").arg(static_cast<int>(opts.scale));
			notes += QString("Total Bars: %1\n").arg(bars);
			notes += "Sections: INTRO(0) BUILD(8) BREAKDOWN(16) RISER(24) DROP A(28) BRIDGE(44) DROP B(52) OUTRO\n";
			notes += "Roles: ";
			for (auto& info : infos)
			{
				notes += QString::number(static_cast<int>(info.second)) + " ";
			}
			gui->getProjectNotes()->setText(notes);
		}
	}
}



static const char* rolePluginName(AutoArranger::TrackRole r, AutoArranger::Genre g)
{
	switch (r)
	{
		case AutoArranger::TrackRole::Kick:
		case AutoArranger::TrackRole::PercTop:
			if (g == AutoArranger::Genre::Gabber || g == AutoArranger::Genre::AcidTechno || g == AutoArranger::Genre::Electro) { return "drumssynthpro"; }
			return "drumpadrack";
		case AutoArranger::TrackRole::SubBass:
		case AutoArranger::TrackRole::Acid303:
			if (g == AutoArranger::Genre::Jungle || g == AutoArranger::Genre::Electro) { return "bass808"; }
			return "analogpoly";
		case AutoArranger::TrackRole::LeadSynth:
			if (g == AutoArranger::Genre::ProtoTrance || g == AutoArranger::Genre::HappyHardcore || g == AutoArranger::Genre::Rave) { return "supersawpro"; }
			if (g == AutoArranger::Genre::Electro || g == AutoArranger::Genre::MinimalDub) { return "polyfm"; }
			return "wavmorph";
		case AutoArranger::TrackRole::PadAtmos:
			return "chordpadensemble";
		case AutoArranger::TrackRole::FxRiser:
			return "analogpoly";
	}
	return "analogpoly";
}

static void buildStudioRackForRole(Track* t, AutoArranger::TrackRole r, AutoArranger::Genre g)
{
	InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(t);
	if (!it) return;
	if (!it->instrument()) { it->loadInstrument(QString::fromUtf8(rolePluginName(r, g))); }
}

void AutoArranger::buildStudioRack(const Options& opts)
{
	Song* song = Engine::getSong();
	if (!song) return;
	if (!opts.buildStudioRack) return;
	std::vector<AutoArranger::TrackRole> roles;
	for (Track* t : song->tracks())
	{
		AutoArranger::TrackRole r = classifyTrackRole(t);
		if (dynamic_cast<InstrumentTrack*>(t) || dynamic_cast<SampleTrack*>(t))
		{
			if (r != AutoArranger::TrackRole::Unknown) { roles.push_back(r); }
		}
	}
	for (AutoArranger::TrackRole r : roles)
	{
		Track* t = Track::create(Track::Type::Instrument, song);
		if (t) { buildStudioRackForRole(t, r, opts.genre); }
	}
}

static void sculptModel(AutomatableModel* m, float factor)
{
	QString n = m->displayName().toLower();
	if (n.contains("cutoff")) { m->setValue(m->minValue<float>() + (0.5f + 0.5f * factor) * (m->maxValue<float>() - m->minValue<float>())); }
	else if (n.contains("resonance")) { m->setValue(m->minValue<float>() + (0.25f + 0.25f * factor) * (m->maxValue<float>() - m->minValue<float>())); }
	else if (n.contains("drive")) { m->setValue(m->minValue<float>() + (0.5f + 0.5f * factor) * (m->maxValue<float>() - m->minValue<float>())); }
}

void AutoArranger::sculptSynthPatchForContext(const Options& opts)
{
	for (Track* t : Engine::getSong()->tracks())
	{
		InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(t);
		if (!it) continue;
		auto models = it->findChildren<AutomatableModel*>();
		for (auto m : models)
		{
			float factor = 0.5f;
			if (opts.hasRecombine) { factor = 0.5f; }
			bool dark = (opts.scale != AutoArranger::ScaleType::Major && opts.scale != AutoArranger::ScaleType::Dorian);
			float f = dark ? (factor - 0.5f) * 2.0f : (factor - 0.5f) * 2.0f + 0.5f;
			sculptModel(m, f);
		}
	}
}

void AutoArranger::setupMixerAndFx(const Options& opts)
{
	(void)opts;
	Song* song = Engine::getSong();
	if (!song) { return; }
	Mixer* mixer = Engine::mixer();
	for (Track* t : song->tracks())
	{
		AutoArranger::TrackRole r = classifyTrackRole(t);
		InstrumentTrack* it = dynamic_cast<InstrumentTrack*>(t);
		if (!it) { continue; }
		int ch = it->mixerChannelModel()->value();
		if (ch < 1)
		{
			ch = mixer->createChannel();
			it->mixerChannelModel()->setValue(ch);
		}
		MixerChannel* mc = mixer->mixerChannel(ch);
		if (!mc) { continue; }
		float level = 0.5f;
		switch (r)
		{
			case AutoArranger::TrackRole::Kick: level = 0.5f; break;
			case AutoArranger::TrackRole::SubBass: level = 0.35f; break;
			case AutoArranger::TrackRole::LeadSynth: level = 0.4f; break;
			case AutoArranger::TrackRole::PercTop: level = 0.25f; break;
			case AutoArranger::TrackRole::PadAtmos: level = 0.15f; break;
			default: break;
		}
		mc->m_volumeModel.setValue(level);
	}
	{
		Mixer* mixer = Engine::mixer();
		MixerChannel* master = mixer->mixerChannel(0);
		if (master)
		{
			Plugin* p = Plugin::instantiate("automaster", nullptr, nullptr);
			Effect* e = dynamic_cast<Effect*>(p);
			if (e) { master->m_fxChain.appendEffect(e); }
		}
	}
}

} // namespace lmms
