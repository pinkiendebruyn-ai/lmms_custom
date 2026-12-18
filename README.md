<div align="center">
	<h1>
	<img src="https://raw.githubusercontent.com/LMMS/artwork/master/Icon%20%26%20Mimetypes/lmms-64x64.svg" alt="LMMS Logo"><br>LMMS
	</h1>
	<p>Cross-platform music production software</p>
	<p>
		<a href="https://lmms.io/">Website</a>
		⦁︎
		<a href="https://github.com/LMMS/lmms/releases">Releases</a>
		⦁︎
		<a href="https://lmms.io/documentation">User manual</a>
		⦁︎
		<a href="https://lmms.io/showcase/">Showcase</a>
		⦁︎
		<a href="https://lmms.io/lsp/">Sharing platform</a>
		⦁︎
		<a href="https://github.com/LMMS/lmms/wiki">Developer wiki</a>
		⦁︎
		<a href="https://lmms.github.io/lmms">Internal documentation</a>
	</p>
	<p>
		<a href="https://github.com/LMMS/lmms/actions/workflows/build.yml"><img src="https://github.com/LMMS/lmms/actions/workflows/build.yml/badge.svg" alt="Build status"></a>
		<a href="https://lmms.io/download"><img src="https://img.shields.io/github/release/LMMS/lmms.svg?maxAge=3600" 	alt="Latest stable release"></a>
		<a href="https://github.com/LMMS/lmms/releases"><img src="https://img.shields.io/github/downloads/LMMS/lmms/total.svg?maxAge=3600" alt="Overall downloads on Github"></a>
		<a href="https://discord.gg/3sc5su7"><img src="https://img.shields.io/badge/chat-on%20discord-7289DA.svg" alt="Join the chat at Discord"></a>
		<a href="https://www.transifex.com/lmms/lmms/"><img src="https://img.shields.io/badge/localise-on_transifex-green.svg"></a>
	</p>
</div>

Complete documentation: [USER_MANUAL.md](USER_MANUAL.md) — the full producer handbook and parameter reference.

What is LMMS?
--------------

LMMS is an open-source cross-platform digital audio workstation designed for music production. It includes an advanced Piano Roll, Beat Sequencer, Song Editor, and Mixer for composing, arranging, and mixing music. It comes with 15+ synthesizer plugins by default, along with VST2 and SoundFont2 support.

Features
---------

See [USER_MANUAL.md](USER_MANUAL.md) for the full reference manual.

* Song-Editor for arranging melodies, samples, patterns, and automation
* Pattern-Editor for creating beats and patterns
* An easy-to-use Piano-Roll for editing patterns and melodies
* A Mixer with unlimited mixer channels and arbitrary number of effects
* Many powerful instrument and effect-plugins out of the box
* Full user-defined track-based automation and computer-controlled automation sources
* Compatible with many standards such as SoundFont2, VST2 (instruments and effects), LADSPA, LV2, GUS Patches, and full MIDI support
* MIDI file importing and exporting

Building
---------

See [Compiling LMMS](https://github.com/LMMS/lmms/wiki/Compiling)

Join LMMS-development
----------------------

If you are interested in LMMS, its programming, artwork, testing, writing demo songs, (and improving this README...) or something like that, you're welcome to participate in the development of LMMS!

Information about what you can do and how can be found in the [wiki](https://github.com/LMMS/lmms/wiki).

Before coding a new big feature, please _always_ [file an issue](https://github.com/LMMS/lmms/issues/new) for your idea and suggestions about your feature and about the intended implementation on GitHub, or ask in one of the tech channels on Discord and wait for replies! Maybe there are different ideas, improvements, or hints, or maybe your feature is not welcome/needed at the moment.

LMMS Studio Edition (v1.4.0-studio)
------------------------------------

This fork ships a Studio Edition build with producer-focused upgrades:

New native plugins:
PolyFM, WaveMorph, DrumSynthPro, PluckString, RavePump, SubTightener, MasterStrip, AcidShaper, TransientShaper, StereoImager, TapeDelay, MultiBandComp, ConvolutionReverb.

Studio keyboard shortcuts:
- Ctrl+K: Command Palette
- Ctrl+Alt+S: Live Session Clip Launcher
- Ctrl+Alt+1/2/3: Workspace Docking/Tiling layouts
- Ctrl+Shift+G: Piano Roll Riff Generator
- Ctrl+Shift+C: Piano Roll Chord Stamper
- Ctrl+Shift+R: Piano Roll Rhythm/Step Generator
- Ctrl+Shift+X: Piano Roll Chop/Strum Tool
- Ctrl+Shift+S: Piano Roll Swing & Humanize
- Ctrl+Shift+Q: Piano Roll Quick Quantize
- Ctrl+Shift+L: Automation LFO/Curve Generator
- Ctrl+H: Project Health Inspector
- Ctrl+Shift+V: Versioned Project Snapshot

Linux x86_64 Installation (Studio Edition)
-----------------------------------------

Extract the release tarball and run LMMS:

	mkdir -p ~/lmms-studio
	tar -xzf lmms-studio-linux-x86_64.tar.gz -C ~/lmms-studio
	~/lmms-studio/bin/lmms

Runtime dependencies (Ubuntu/Debian):

	sudo apt-get install -y libqt5widgets5 libqt5svg5 libqt5x11extras5 libsndfile1 libsamplerate0 libfftw3-double3 libfftw3-single3 libsdl2-2.0-0 libportaudio2 libfluidsynth3

LMMS Studio Edition (v1.6.0-studio)
------------------------------------

24 new native plugins:

Synthesizers (9):
PolyFM, WaveMorph, DrumSynthPro, PluckString, SuperSawPro, GrainCloud, AnalogPoly, AdditiveHarmonic, ChordPadEnsemble.

Mixing/Mastering/Creative Effects (15):
RavePump, SubTightener, MasterStrip, AcidShaper, TransientShaper, StereoImager, TapeDelay, MultiBandComp, ConvolutionReverb, ModRack, AmpCabSim, ResonanceTamer, VocalTune, HarmonicExciter, GlitchTape.

v1.5.0/v1.6.0 workflow highlights:
Bezier Automation Tension Handles, 8 Global Performance Macros, Collect All & Save Bundle, Smart Tempo-Synced Browser Preview + Auto BPM/Key Detection, Granular Warp Time-Stretch, Direct Audio Recording & Take Comping, True Audio Sidechain Keying, Visual Mixer Patchbay, Live Session Clip Launcher, Non-Destructive MIDI FX & Per-Track ModMatrix, Crisp Window Borders, Workspace Docking/Tiling, Arrangement Markers, Versioned Project Snapshots.

Installation: see Windows 64-bit installer and Linux x86_64 tarball instructions above.

LMMS Studio Edition (v1.7.0-studio)
------------------------------------

35 new native plugins:

Native Synthesizers (11):
PolyFM, WaveMorph, DrumSynthPro, PluckString, SuperSawPro, GrainCloud, AnalogPoly, AdditiveHarmonic, ChordPadEnsemble, MultiSampler, Bass808.

Mixing/Mastering/Creative Effects (19):
RavePump, SubTightener, MasterStrip, AcidShaper, TransientShaper, StereoImager, TapeDelay, MultiBandComp, ConvolutionReverb, ModRack, AmpCabSim, ResonanceTamer, VocalTune, HarmonicExciter, GlitchTape, GrossBeat, MidSideEQ, PatcherRack, AutoMaster.

Studio Utility & Metering (4):
StudioNotebook, WaveCandy, ReferenceCompare, ControlSurface.

Workflow highlights: Bezier Automation Tension Handles, 8 Global Performance Macros, Collect All & Save Bundle, Smart Tempo-Synced Browser Preview + Auto BPM/Key Detection, Granular Warp Time-Stretch, Direct Audio Recording & Take Comping, True Audio Sidechain Keying, Visual Mixer Patchbay, Live Session Clip Launcher, Non-Destructive MIDI FX & Per-Track ModMatrix, Crisp Window Borders, Workspace Docking/Tiling, Arrangement Markers, Versioned Project Snapshots.

Installation: Windows 64-bit installer and Linux x86_64 tarball (see above).

LMMS Studio Edition (v1.8.0-studio)
------------------------------------

38 new native plugins:

Synthesizers (12):
PolyFM, WaveMorph, DrumSynthPro, PluckString, SuperSawPro, GrainCloud, AnalogPoly, AdditiveHarmonic, ChordPadEnsemble, MultiSampler, Bass808, DrumPadRack.

Mixing/Mastering/Creative Effects (21):
RavePump, SubTightener, MasterStrip, AcidShaper, TransientShaper, StereoImager, TapeDelay, MultiBandComp, ConvolutionReverb, ModRack, AmpCabSim, ResonanceTamer, VocalTune, HarmonicExciter, GlitchTape, GrossBeat, MidSideEQ, PatcherRack, AutoMaster, StemSeparator, CosmicHall.

Studio Utilities (4):
StudioNotebook, WaveCandy, ReferenceCompare, ControlSurface.

New v1.8.0 workflows:
- Ctrl+Shift+N: AI-Style Melody & Chord Continuation
- Ctrl+Alt+C: Global Chord Track & Auto-Conform
- Audio-to-MIDI Pitch & Melody Extractor (right-click SampleClip)

LMMS Studio Edition (v1.9.0-studio)
------------------------------------

Modern UI Overhaul & Visual Workflow:
- Modern Vector Arc Knobs & Calibrated Faders (anti-aliased 270-degree arcs, bidirectional center-zero).
- 3 Live-Switchable Studio Themes (Obsidian Cyan, Studio Slate, Midnight Amber).
- Unified Top Transport & Telemetry HUD (BAR:BEAT:TICK, time, LUFS, quick pills).
- Piano Roll Note Fold & Drum-Kit Row Labels (F).
- Non-Destructive Audio Clip Reverse & Peak Normalize.
- Live Frequency Response & Detune/ADSR Visualizers.

LMMS Studio Edition (v2.0.0-studio)
------------------------------------

Milestone Highlights:
- Docked Track Inspector Sidebar (Ctrl+Alt+I): Collapsible right-hand inspector showing live track Volume/Pan vector knobs, pitch, Mixer routing, 80Hz HPF / MONO / Ø quick-strip, and one-click editor/freeze buttons for whichever track you select.
- Collapsible Bottom Detail View Deck (F12): Docks Piano Roll, Pattern Rack, Mixer, Session, and Automation into a unified lower studio deck beneath the Song Editor.
- Per-Note MPE Pitch Glide / Slide Curves (Shift + Drag in PianoRoll): Draw smooth per-note pitch-bend ramps (-24 to +24 st) directly inside individual notes with visual trajectory arrows and polyphonic glide playback.
- ScriptLab (stereo tape delay): Tempo-synced stereo tape delay with a Mix control.
- Offline 4-Stem HPSS Audio Splitter: Right-click any audio clip -> Split into 4 Stems (Vocals, Drums, Bass, Other) to separate and place 4 color-coded stem tracks directly onto the Song Editor timeline.
- Built-In 160+ Factory Preset Bank & Quick-Patch Selector (◀ [Preset ▼] ▶ 🎲): Universal preset browser and safe subtle randomizer built directly into the header of every EffectControlDialog and InstrumentTrackWindow.

38 Native C++ Plugins:

Synthesizers (12):
PolyFM, WaveMorph, DrumSynthPro, PluckString, SuperSawPro, GrainCloud, AnalogPoly, AdditiveHarmonic, ChordPadEnsemble, MultiSampler, Bass808, DrumPadRack.

Mixing/Mastering/Creative & Programmable Effects (22):
RavePump, SubTightener, MasterStrip, AcidShaper, TransientShaper, StereoImager, TapeDelay, MultiBandComp, ConvolutionReverb, ModRack, AmpCabSim, ResonanceTamer, VocalTune, HarmonicExciter, GlitchTape, GrossBeat, MidSideEQ, PatcherRack, AutoMaster, StemSeparator, CosmicHall, ScriptLab.

Studio Utilities (4):
StudioNotebook, WaveCandy, ReferenceCompare, ControlSurface.

Installation: Windows 64-bit installer and Linux x86_64 tarball (see above).

LMMS Studio Edition (v2.1.0-studio)
------------------------------------

Tested, 100%-serialized v2.1.0-studio release featuring 39 native C++ plugins (38 custom plugins + FlpImport) and the complete AutoArranger & ModalRaveComposer studio engine.

Release Highlights:
- Ctrl+Alt+A: Native AutoArranger & ModalRaveComposer Studio Engine: 8 genre blueprints (Rave, Acid Techno, Gabber, Jungle, Proto-Trance, Happy Hardcore, Minimal Techno, Electro), 14 era presets (1987–2004), Cross-Genre Recombination, Semi-Markov section & duration generator, 12 modal & symmetrical scales (Aeolian, Dorian, Phrygian, Phrygian Dominant, Harmonic/Hungarian Minor, Double Harmonic, Hirajoshi, Minor Pentatonic, Major/Ionian, Whole-Half Diminished, Chromatic), multi-bar Euclidean beat/pad/303-slide/ear-candy generators, pre-drop low-end unmasking, +12 st climax lift, riser/breakdown automation, and automatic DJ Cue Sheet generation in ProjectNotes.
- Role-to-Synth Auto-Instantiation, Genre/Scale Patch Sculpting & Adaptive FX Chains (Build Full Synth & FX Studio Rack): Automatically assigns native LMMS synths per role, sculpts cutoff/resonance/detune/drive to match genre, recombination, and modal scale, and configures safe Mixer headroom (-6 to -14 dB) with sidechain and mastering FX chains.
- Acoustic Sample Fingerprinter & Auto-Matcher (SampleAnalyzer): Analyzes Crest Factor (dB), Sub-to-Mid Ratio, Spectral Centroid (Hz), and Envelope Decay (ms) to match kick and percussion samples automatically.
- Pattern QA & Register Clash Checker (Ctrl+Shift+K in PianoRoll): Detects out-of-scale notes, duplicates, and bass/lead register clashes (MIDI 45–60) with one-click auto-fix.
- FlpImport — Native FL Studio .flp Loop & Pattern Importer (39th Native Plugin!): Opens .flp files (FLhd / FLdt chunks) directly into LMMS InstrumentTracks and MidiClips.
- 100% XML Serialization & Automated C++/QTest Regression Suite (StudioEngineTest): Every single custom synth, effect, and studio utility serializes 100% of its parameters to .mmp/.mmpz XML and passes automated ctest round-trip verification before every release.

LMMS Studio Edition (v2.2.0-studio)
------------------------------------

BlueprintImporter v2.0 (JSON-to-Project Studio Blueprint Compiler):

- File -> Import Rave Blueprint (.json)... imports a structured `song_blueprint.json` (meta: bpm, root_key, default_scale, total_bars; channels with id/plugin/midi_channel/init_patch/fx_chain; pattern_bank with length_steps/steps; timeline bar entries with section/key_shift/channels/automation) directly into a full playable LMMS project.
- init_patch synth/effect parameters are applied with 100% snake_case XML saveSettings/loadSettings parity (plugin saveState/restoreState), so external AI arrangers or Python scripts can generate complete, mix-ready LMMS projects.
- Timeline bar placements, pattern step placement (incl. sub_divisions ratchets, slide, key_shift, :half/:invert/:retrograde modifiers), section arrangement markers, Mixer routing per channel, and native AutomationTracks (ac->addObject + 16th-note linear/exp curve points) are all materialized.

macOS (Apple Silicon) Installation
----------------------------------

Download the `lmms-macos-arm64` release `.dmg` from the GitHub release page and open it. Because the `.dmg` is unsigned, after dragging `LMMS.app` to `/Applications` you may need to run:

	xattr -cr /Applications/LMMS.app

to clear the Gatekeeper warning.
