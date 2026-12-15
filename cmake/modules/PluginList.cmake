# Provides a fast mechanism for filtering the plugins used at build-time
SET(PLUGIN_LIST "" CACHE STRING "List of plug-ins to build")
STRING(REPLACE " " ";" PLUGIN_LIST "${PLUGIN_LIST}")
OPTION(LMMS_MINIMAL "Build a minimal list of plug-ins" OFF)
OPTION(LIST_PLUGINS "Lists the available plugins for building" OFF)

SET(MINIMAL_LIST
	AudioFileProcessor
	Kicker
	TripleOscillator
)

IF(LMMS_MINIMAL)
	IF("${PLUGIN_LIST}" STREQUAL "")
		STRING(REPLACE ";" " " MINIMAL_LIST_STRING "${MINIMAL_LIST}")
		MESSAGE(
"-- Using minimal plug-ins: ${MINIMAL_LIST_STRING}\n"
"   Note: You can specify specific plug-ins using -DPLUGIN_LIST=\"foo bar\""
		)
	ENDIF()
	SET(PLUGIN_LIST ${MINIMAL_LIST} ${PLUGIN_LIST})
ENDIF()

SET(LMMS_PLUGIN_LIST
	${MINIMAL_LIST}
	Amplifier
	BassBooster
	BitInvader
	Bitcrush
	CarlaBase
	CarlaPatchbay
	CarlaRack
	Compressor
	CrossoverEQ
	Delay
	Dispersion
	DualFilter
	DynamicsProcessor
	Eq
	Flanger
	FrequencyShifter
	GranularPitchShifter
	# HydrogenImport  # disabled for faster builds
	LadspaBrowser
	LadspaEffect
	LOMM
	Lv2Effect
	Lv2Instrument
	Lb302
	MidiImport
	FlpImport
	MidiExport
	MultitapEcho
	Monstro
	# Nes  # disabled for faster builds
	OpulenZ
	Organic
	DrumPadRack
	MultiSampler
	Bass808
	AdditiveHarmonic
	ChordPadEnsemble
	SuperSawPro
	GrainCloud
	AnalogPoly
	DrumSynthPro
	PluckString
	WaveMorph
	PolyFM
	Oscilloscope
	# FreeBoy  # disabled for faster builds
	# Patman  # disabled for faster builds
	PeakControllerEffect
	# GigPlayer  # disabled for faster builds
	ReverbSC
	Sf2Player
	# Sfxr  # disabled for faster builds
	# Sid  # disabled for faster builds
	SlewDistortion
	ScriptLab
	CosmicHall
	StemSeparator
	PatcherRack
	AutoMaster
	VocoderPro
	ControlSurface
	StudioNotebook
	GrossBeat
	WaveCandy
	ReferenceCompare
	MidSideEQ
	ResonanceTamer
	VocalTune
	HarmonicExciter
	GlitchTape
	ModRack
	AmpCabSim
	MultiBandComp
	ConvolutionReverb
	FormantSpace
	TapeDelay
	RavePump
	SubTightener
	MasterStrip
	AcidShaper
	TransientShaper
	StereoImager
	SlicerT
	SpectrumAnalyzer
	StereoEnhancer
	StereoMatrix
	# Stk  # disabled for faster builds
	TapTempo
	VstBase
	Vestige
	VstEffect
	Watsyn
	WaveShaper
	Vectorscope
	Vibed
	Xpressive
	# ZynAddSubFx  # disabled for faster builds
)

IF("${PLUGIN_LIST}" STREQUAL "")
	SET(PLUGIN_LIST ${LMMS_PLUGIN_LIST})
ENDIF()

MACRO(LIST_ALL_PLUGINS)
	MESSAGE("\n\nAll possible -DPLUGIN_LIST values")
	MESSAGE("\n   KEYWORD:")
	MESSAGE("      -DLMMS_MINIMAL=True")
	FOREACH(item IN LISTS MINIMAL_LIST)
		MESSAGE("         ${item}")
	ENDFOREACH()
	MESSAGE("\n   NAME:")
	FOREACH(item IN LISTS LMMS_PLUGIN_LIST)
		MESSAGE("      ${item}")
	ENDFOREACH()
	MESSAGE("\nNote:  This value also impacts the fetching of git submodules.\n")
	MESSAGE(FATAL_ERROR "Information was requested, aborting build!")
ENDMACRO()

IF(LIST_PLUGINS)
	UNSET(LIST_PLUGINS CACHE)
	LIST_ALL_PLUGINS()
ENDIF()
