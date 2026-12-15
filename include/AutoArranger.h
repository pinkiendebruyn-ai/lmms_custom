#ifndef LMMS_AUTO_ARRANGER_H
#define LMMS_AUTO_ARRANGER_H

#include <QString>
#include <vector>

#include "lmms_export.h"

namespace lmms
{

class Song;

class LMMS_EXPORT AutoArranger
{
public:
	enum class Genre
	{
		Rave,
		AcidTechno,
		Gabber,
		Jungle,
		ProtoTrance,
		HappyHardcore,
		MinimalDub,
		Electro
	};

	enum class EraPreset
	{
		ChicagoAcidHouse1988,
		BelgianNewBeat1989,
		DetroitFirstWave1989,
		UkBreakbeatHardcore1992,
		BelgianHooverRave1992,
		EarlyJungle1993,
		DutchGabber1997,
		LondonAcidTechno1997,
		EuroHooverHardHouse1998,
		GoaPsytrance1999,
		DutchAnthemTrance2001,
		HardTrance2002,
		NuSkoolBreaks2003,
		UkGarage2Step2001
	};

	enum class ScaleType
	{
		NaturalMinor,
		Dorian,
		Phrygian,
		PhrygianDominant,
		HarmonicMinor,
		HungarianMinor,
		DoubleHarmonic,
		Hirajoshi,
		MinorPentatonic,
		Major,
		WholeHalfDiminished,
		Chromatic
	};

	enum class PadMood
	{
		Dark,
		Euphoric,
		Serious,
		Playful
	};

	enum class StructureMode
	{
		Blueprint,
		SemiMarkov
	};

	enum class TrackRole
	{
		Kick,
		SubBass,
		Acid303,
		PercTop,
		LeadSynth,
		PadAtmos,
		FxRiser,
		Unknown
	};

	struct Options
	{
		Genre genre = Genre::Rave;
		bool hasRecombine = false;
		Genre recombineWith = Genre::Rave;
		EraPreset era = EraPreset::ChicagoAcidHouse1988;
		int rootKey = 0;
		ScaleType scale = ScaleType::NaturalMinor;
		PadMood padMood = PadMood::Dark;
		StructureMode structure = StructureMode::Blueprint;
		int totalBars = 128;
		unsigned seed = 12345;
		bool composeEmpty = true;
		bool composeFresh = false;
		bool callAndResponse = true;
		bool breakdownStrip = true;
		bool preDropUnmask = true;
		bool climaxOctaveLift = true;
		bool injectAutomation = true;
		bool applyBpm = true;
		bool buildStudioRack = false;
	};

	static void arrangeCurrentSong();
	static void arrangeCurrentSong(const Options& opts);

	static void buildStudioRack(const Options& opts);
	static void sculptSynthPatchForContext(const Options& opts);
	static void setupMixerAndFx(const Options& opts);

	static std::vector<int> scaleIntervals(ScaleType s);
	static int bpmForGenre(Genre g);
	static int bpmForEra(EraPreset e);
};

} // namespace lmms

#endif // LMMS_AUTO_ARRANGER_H
