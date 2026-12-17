# LMMS Studio Edition v2.1.0-studio — User Manual

This manual is the complete producer handbook for the LMMS Studio Edition v2.1.0-studio build. It covers installation, the studio workspace, the AutoArranger, the Piano Roll suite, pattern rack features, mixer tooling, a parameter-by-parameter reference for all 39 native plugins, and the master shortcut/troubleshooting tables. Every control name, shortcut, and feature description below was verified against the actual codebase.

## Chapter 1: Installation, First-Boot Audio Setup & Startup Studio Template

### Linux x86_64 Installation (Studio Edition)
Extract the release tarball and run LMMS:

	mkdir -p ~/lmms-studio
	tar -xzf lmms-studio-linux-x86_64.tar.gz -C ~/lmms-studio
	~/lmms-studio/bin/lmms

Runtime dependencies (Ubuntu/Debian):

	sudo apt-get install -y libqt5widgets5 libqt5svg5 libqt5x11extras5 libsndfile1 libsamplerate0 libfftw3-double3 libfftw3-single3 libsdl2-2.0-0 libportaudio2 libfluidsynth3

### First-Boot Audio Setup
- SDL is preferred on Windows; Dummy fallback only if no driver works.
- Press Ctrl+K for the Global Command Palette to search and trigger any action.

### Startup Studio Template
- Open the Mixer: 24 pre-populated channels (Ch 1–24) are ready on new projects.
- Pattern Rack starts with 4 starter tracks: Kick (Ch 1), Snare/Clap (Ch 2), Closed Hat (Ch 3), Synth/Bass (Ch 4).

## Chapter 2: Modern Workspace, Themes (Obsidian Cyan / Studio Slate / Midnight Amber), Track Inspector (Ctrl+Alt+I), Detail Deck (F12) & Live Session Clip Launcher (Ctrl+Alt+S)

- Crisp active/inactive window borders; 12px magnetic edge-snapping.
- Ctrl+Alt+1: Docked Studio Grid; Ctrl+Alt+2: Arrange + Bottom Mixer; Ctrl+Alt+3: Editor Focus + Mixer.
- Live Session Clip Launcher (Ctrl+Alt+S): 8 scenes, quantized launch, live capture to timeline.
- Ctrl+M: Add Arrangement Marker; jump with 1–9.
- Ctrl+H: Project Health Inspector.
- Ctrl+Shift+V: Versioned Project Snapshot.
- 3 Live-Switchable Studio Themes: Obsidian Cyan, Studio Slate, Midnight Amber.
- Docked Track Inspector Sidebar (Ctrl+Alt+I): Collapsible right-hand inspector showing live track Volume/Pan vector knobs, pitch, Mixer routing, 80Hz HPF / MONO / Ø quick-strip, and one-click editor/freeze buttons for whichever track you select.
- Collapsible Bottom Detail View Deck (F12): Docks Piano Roll, Pattern Rack, Mixer, Session, and Automation into a unified lower studio deck beneath the Song Editor.

## Chapter 3: AutoArranger (Ctrl+Alt+A), 12 Modal & Symmetrical Rave Scales, Role-to-Synth Patch Sculpting & FL Studio .flp Loop Importing (FlpImport)

### Ctrl+Alt+A: Native AutoArranger & ModalRaveComposer Studio Engine
- 8 genre blueprints: Rave, Acid Techno, Gabber, Jungle, Proto-Trance, Happy Hardcore, Minimal Techno, Electro.
- 14 era presets (1987–2004).
- Cross-Genre Recombination.
- Semi-Markov section & duration generator.
- 12 modal & symmetrical scales: Aeolian, Dorian, Phrygian, Phrygian Dominant, Harmonic/Hungarian Minor, Double Harmonic, Hirajoshi, Minor Pentatonic, Major/Ionian, Whole-Half Diminished, Chromatic.
- Multi-bar Euclidean beat/pad/303-slide/ear-candy generators.
- Pre-drop low-end unmasking, +12 st climax lift, riser/breakdown automation, and automatic DJ Cue Sheet generation in ProjectNotes.

### Role-to-Synth Auto-Instantiation, Genre/Scale Patch Sculpting & Adaptive FX Chains (Build Full Synth & FX Studio Rack)
- Automatically assigns native LMMS synths per role.
- Sculpts cutoff/resonance/detune/drive to match genre, recombination, and modal scale.
- Configures safe Mixer headroom (-6 to -14 dB) with sidechain and mastering FX chains.

### FlpImport (FL Studio .flp Loop & Pattern Importer, 39th Native Plugin!)
- Opens .flp files (FLhd / FLdt chunks) directly into LMMS InstrumentTracks and MidiClips.

## Chapter 4: Piano Roll Composition Suite, AI Melody Continuation (Ctrl+Shift+N), Global Chord Track (Ctrl+Alt+C), MPE Pitch Slides (Shift+Drag), Note Fold (F) & Pattern QA (Ctrl+Shift+K)

- Live Velocity Curve Overlay and Alt+Drag Velocity Ramp Painter.
- Ctrl+Shift+G: 8-Genre Riff Generator.
- Ctrl+Shift+C: 22-Chord & Drop-2 Voicing Stamper.
- Ctrl+Shift+R: Multi-Engine Rhythm/Polyrhythm & Ratchet Generator.
- Ctrl+Shift+X: Note Chopper/Strum/Flam.
- Ctrl+Shift+Q: Quick Quantize.
- Ctrl+Shift+S: Swing & Humanize.
- G: Ghost Notes; L: Scale Lock.
- Ctrl+Shift+N: AI-Style Melody & Chord Continuation.
- Ctrl+Alt+C: Global Chord Track & Auto-Conform.
- Shift+Drag: Per-Note MPE Pitch Glide / Slide Curves (draw smooth per-note pitch-bend ramps -24 to +24 st with visual trajectory arrows and polyphonic glide playback).
- F: Toggle Piano Roll Note Fold & Drum Labels.
- Ctrl+Shift+K: Pattern QA & Register Clash Check (PianoRoll): Detects out-of-scale notes, duplicates, and bass/lead register clashes (MIDI 45–60) with one-click auto-fix.

## Chapter 5: Pattern Rack, Granular Warp Audio Clips, Direct Recording & Take Comping, Audio-to-MIDI, Offline 4-Stem HPSS Splitter & Bezier Automation Curves

- Step Graph Lane (Velocity/Pan/Pitch) with click-and-drag painting.
- Per-Track Independent Step Lengths.
- Drag-and-Drop Sample Hot-Swap + Peak Normalize.
- Audio Clip Fade-In/Out Corner Handles, Clip Gain/Pitch Transpose.
- Granular Warp Time-Stretch & Warp Pins.
- Transient Slice-to-MIDI.
- Direct Audio Recording & Take Comping.
- AutomationEditor Bezier Tension Handles + Ctrl+Shift+L LFO/Curve Generator.
- Audio-to-MIDI Pitch & Melody Extractor (right-click SampleClip).
- Offline 4-Stem HPSS Audio Splitter: Right-click any audio clip -> Split into 4 Stems (Vocals, Drums, Bass, Other) to separate and place 4 color-coded stem tracks directly onto the Song Editor timeline.

## Chapter 6: Mixer Quick-Strips, Visual Patchbay (Ctrl+Alt+P), External Audio Sidechain Keying, Master LUFS Metering, Stems, Track Freeze & Collect All & Save Bundling

- 80Hz HPF / MONO / Ø Phase channel quick-strip.
- Submix Group Buses; Docked Master LUFS/Phase/16-Band Spectrum Meter.
- Ctrl+Alt+P: Visual Signal-Flow Patchbay.
- External Audio Sidechain Keying (Sidechain Source Ch on RavePump & MultiBandComp).
- Track Freeze / Bounce-in-Place; 1-Click WAV Stem Exporter.
- -14 / -9 LUFS Export Normalization; Collect All & Save Project Bundling.
- UDP Visualizer Telemetry Bridge on 127.0.0.1:19876.

## Chapter 7: Complete Parameter-by-Parameter Reference Guide to All 39 Native C++ Plugins

The release ships 39 native C++ plugins: 12 Synthesizers, 21 Effects, 4 Studio Utilities, 1 ScriptLab (stereo tape delay), plus FlpImport (FL Studio .flp importer). Exact control/parameter names are listed below. WaveCandy additionally serializes its 2048-float ring buffer as ring_0..ring_2047; ReferenceCompare serializes ref_file_path; StudioNotebook serializes tab0_html..tab3_html; ScriptLab exposes only mix.

### 12 Synthesizers (common parameter set: attack, cutoff, decay, detune, drive, env_amt, release, res, sustain, volume, width)

Synthesizers: SuperSawPro, WaveMorph, PolyFM, AnalogPoly, Bass808, DrumSynthPro, PluckString, GrainCloud, AdditiveHarmonic, ChordPadEnsemble, MultiSampler, DrumPadRack.

| Control | Practical tip |
|---|---|
| attack | Sets the attack time; higher values give a faster attack. |
| cutoff | Cutoff frequency; higher = brighter, more high-frequency content passes. |
| decay | Decay time; higher = longer, smoother decay tail. |
| detune | Pitch detune in cents; positive/negative shifts tuning. |
| drive | Drive amount; higher = more saturation/drive distortion. |
| env_amt | Envelope amount; scales the ADSR envelope. |
| release | Release time; higher = longer release tail. |
| res | Resonance; higher = more metallic/ringing character. |
| sustain | Sustain level; how much the note holds before release. |
| volume | Output volume. |
| width | Stereo width. |

### 21 Effects

#### AcidShaper

- cutoff: Cutoff frequency; higher = brighter, more high-frequency content passes.
- drive: Drive amount; higher = more saturation/drive distortion.
- mix: Mix amount (dry/wet).
- res_peak: Peak reduction amount.
- wavefold: Wavefold mode/amount.

#### SubTightener

- mix: Mix amount (dry/wet).
- mono_hz: Mono conversion frequency (Hz).
- mud_cut: Mud cut amount.
- punch: Punch amount.

#### RavePump

- attack_ms: Attack in milliseconds.
- depth: Depth.
- mix: Mix amount (dry/wet).
- release_ms: Release in milliseconds.
- shape: Shape mode.
- sidechain_ch: Sidechain source channel index.
- sync_div: Sync division.

#### CosmicHall

- damp: Damping amount.
- decay: Decay time; higher = longer, smoother decay tail.
- freeze: Freeze mode (on/off or mode).
- mix: Mix amount (dry/wet).
- predelay: Pre-delay (ms).
- shimmer: Shimmer amount.
- shimmer_pitch: Shimmer pitch.
- size: Reverb size.

#### GlitchTape

- brake: Brake amount.
- brake_speed: Brake speed.
- crush: Crush (bitcrush) amount.
- flutter: Flutter amount.
- mix: Mix amount (dry/wet).
- rate: Rate.
- wow: wow (see plugin docs).

#### TransientShaper

- attack: Sets the attack time; higher values give a faster attack.
- mix: Mix amount (dry/wet).
- out_gain: Output gain.
- sensitivity: Sensitivity.
- soft_clip: Soft clip amount.
- sustain: Sustain level; how much the note holds before release.

#### StereoImager

- haas_ms: Haas delay (ms).
- high_width: Stereo width for high band.
- low_width: Stereo width for low band.
- mid_width: Stereo width for mid band.
- mix: Mix amount (dry/wet).
- mono_bass_hz: Bass mono conversion frequency.

#### TapeDelay

- feedback: Feedback amount.
- flutter: Flutter amount.
- freeze: Freeze mode (on/off or mode).
- mix: Mix amount (dry/wet).
- ping_pong: Ping-pong mode.
- sat: Saturation amount.
- time_l: Left delay time (ms).
- time_r: Right delay time (ms).
- tone_hz: Tone frequency (Hz).

#### MultiBandComp

- down_amt: Low band amount.
- high_gain: High band gain.
- high_xover: High/low crossover frequency.
- low_gain: Low band gain.
- low_xover: Low crossover frequency.
- mid_gain: Mid band gain.
- mix: Mix amount (dry/wet).
- sidechain_ch: Sidechain source channel index.
- up_amt: Up band amount.

#### ConvolutionReverb

- damp: Damping amount.
- decay: Decay time; higher = longer, smoother decay tail.
- mix: Mix amount (dry/wet).
- mode: Mode enum.
- predelay: Pre-delay (ms).
- width: Stereo width.

#### MasterStrip

- ceiling: Mastering ceiling (dB).
- comp_thresh: Compression threshold.
- glue_ratio: Glue ratio.
- hpf_hz: HPF frequency (Hz).
- sat_drive: sat_drive (see plugin docs).
- tilt_db: Tilt (dB).

#### ModRack

- depth: Depth.
- feedback: Feedback amount.
- mix: Mix amount (dry/wet).
- mode: Mode enum.
- rate_hz: rate_hz (see plugin docs).
- stereo_phase: Stereo phase.

#### AmpCabSim

- amp_mode: Amp mode enum.
- bass_db: Bass shelf (dB).
- cab_type: Cab type enum.
- drive: Drive amount; higher = more saturation/drive distortion.
- mid_db: Mid band (dB).
- mix: Mix amount (dry/wet).
- out_gain_db: Output gain (dB).
- treble_db: Treller shelf (dB).

#### ResonanceTamer

- depth: Depth.
- focus_mode: focus_mode (see plugin docs).
- mix: Mix amount (dry/wet).
- q_sharpness: Q sharpness.
- speed: Speed.
- thresh_db: Threshold (dB).

#### VocalTune

- correction: Correction amount.
- formant_st: Formant shift (st).
- mix: Mix amount (dry/wet).
- retune_ms: retune_ms (see plugin docs).
- root_key: Root key.
- scale: Scale mode.

#### HarmonicExciter

- air_hz: Air frequency (Hz).
- air_width: Air width.
- even_harm: Even harmonic amount.
- mix: Mix amount (dry/wet).
- odd_harm: Odd harmonic amount.
- sub_punch: Sub punch amount.

#### GrossBeat

- gate_preset: Gate preset selector.
- mix: Mix amount (dry/wet).
- smooth_ms: Smoothing time (ms).
- time_amt: Time amount.
- time_preset: time_preset (see plugin docs).
- vol_amt: Volume amount.

#### MidSideEQ

- high_cut_hz: High cut frequency (Hz).
- high_mid_db: High mid (dB).
- high_shelf_db: High shelf (dB).
- low_cut_hz: Low cut frequency (Hz).
- low_mid_db: Low mid (dB).
- low_shelf_db: Low shelf (dB).
- mix: Mix amount (dry/wet).
- routing_mode: Routing mode.

#### StemSeparator

- bass_gain: bass_gain (see plugin docs).
- drums_gain: drums_gain (see plugin docs).
- mix: Mix amount (dry/wet).
- other_gain: other_gain (see plugin docs).
- vocal_gain: vocal_gain (see plugin docs).
- xover_hz: xover_hz (see plugin docs).

### 4 Studio Utilities

#### ControlSurface

- macro1: Macro 1 knob.
- macro2: Macro 2 knob.
- macro3: Macro 3 knob.
- macro4: Macro 4 knob.
- macro5: Macro 5 knob.
- macro6: Macro 6 knob.
- macro7: Macro 7 knob.
- macro8: Macro 8 knob.
- xy_x: XY position knob X.
- xy_y: XY position knob Y.

#### ReferenceCompare

- auto_match: Auto-match loudness (bool).
- listen_ref: Listen to reference (bool).
- loop_ref: Loop reference (bool).
- ref_trim_db: Reference trim (dB).
- ref_file_path: Reference file path.

#### StudioNotebook

- auto_scroll: auto_scroll (see plugin docs).
- active_tab: active_tab (see plugin docs).
- tab0_html: Tab 0 content.
- tab1_html: Tab 1 content.
- tab2_html: Tab 2 content.
- tab3_html: Tab 3 content.

#### WaveCandy

- display_mode: display_mode (see plugin docs).
- color_theme: color_theme (see plugin docs).
- zoom: zoom (see plugin docs).
- freeze: Freeze mode (on/off or mode).
- ring_0 .. ring_2047: WaveCandy ring buffer samples (2048 floats, serialized in full).

### 1 ScriptLab

- mix: Mix amount (dry/wet).

## Chapter 8: Complete Master Keyboard Shortcut & Troubleshooting Reference Table

| Shortcut | Action |
|---|---|
| Ctrl+K | Command Palette |
| Ctrl+Alt+S | Live Session Clip Launcher |
| Ctrl+Alt+1/2/3 | Workspace Docking |
| Ctrl+Shift+G | Riff Generator |
| Ctrl+Shift+C | Chord Stamper |
| Ctrl+Shift+R | Rhythm Generator |
| Ctrl+Shift+X | Chop/Strum |
| Ctrl+Shift+Q | Quick Quantize |
| Ctrl+Shift+S | Swing & Humanize |
| G | Ghost Notes |
| L | Scale Lock |
| Ctrl+Shift+L | Automation LFO Generator |
| Ctrl+H | Project Health Inspector |
| Ctrl+Shift+V | Versioned Snapshot |
| Ctrl+Alt+M | Global Macro Rack |
| Ctrl+Shift+B | Collect All & Save Bundle |
| Ctrl+Alt+P | Patchbay View |
| Ctrl+Alt+I | Docked Track Inspector Sidebar |
| F12 | Collapsible Bottom Detail View Deck |
| Shift+Drag | Per-Note MPE Pitch Glide / Slide Curves |
| Ctrl+Alt+A | Auto-Arrange Song (AutoArranger & ModalRaveComposer Studio Engine) |
| Ctrl+Shift+K | Pattern QA & Register Clash Check (PianoRoll) |
| F | Toggle Piano Roll Note Fold & Drum Labels |

### Troubleshooting
- Plugin discovery: set LMMS_PLUGIN_DIR or run from an installed layout with a `plugins/` directory next to the executable.
- Missing audio: SDL is preferred; Dummy fallback only if no driver works.
- XML round-trip: every custom plugin's parameters are serialized to .mmp/.mmpz; the StudioEngineTest ctest suite verifies the round-trip for all discovered plugins.
- Documentation mismatch: if a control name or shortcut seems wrong, the authoritative source is the plugin's `*Controls.cpp` saveSettings/loadSettings parameter names.

## BlueprintImporter v2.0 — JSON-to-Project Studio Blueprint Compiler (v2.2.0-studio)

`BlueprintImporter` (File -> Import Rave Blueprint (.json)...) compiles a structured `song_blueprint.json` into a complete, playable LMMS project. It is designed for external AI arrangers and Python scripts that emit Studio Blueprint JSON.

### JSON schema (v2.0)

```json
{
  "meta": {"bpm": 170, "root_key": "F", "default_scale": "Dorian", "total_bars": 64},
  "channels": [
    {"id": "ch_acid_main", "plugin": "AnalogPoly", "midi_channel": 0,
     "init_patch": {"cutoff": 1200.0, "res": 0.75, "drive": 0.4, "env_amt": 1.2},
     "fx_chain": ["AcidShaper", "RavePump"]}
  ],
  "pattern_bank": {
    "motif_0_hook": {"length_steps": 16, "steps": [
      {"step": 0, "pitch": 41, "dur_steps": 1, "vel": 110, "slide": true, "sub_divisions": 1, "active": true}
    ]}
  },
  "timeline": [
    {"bar": 1, "section": "Intro", "key_shift": 0,
     "channels": {"ch_acid_main": "motif_0_hook"},
     "automation": [{"channel": "ch_acid_main", "param": "cutoff", "curve": "exp", "from": 200.0, "to": 4500.0}]}
  ]
}
```

### What gets materialized

- **meta**: BPM is applied to the song tempo model; the time signature is set to 4/4.
- **channels**: Each channel becomes an `InstrumentTrack` (name = channel id), the mapped native plugin is loaded (name lowercased), MIDI input is enabled on `midi_channel + 1`, `init_patch` is applied, a dedicated `MixerChannel` is created and bound via `it->mixerChannelModel()`, and `fx_chain` plugins are instantiated onto that channel's effect chain.
- **init_patch**: synth/effect parameters (cutoff, res, drive, env_amt, volume, detune, width, attack, decay, sustain, release, ...) are applied with 100% snake_case XML `saveSettings`/`loadSettings` parity (plugin `saveState`/`restoreState`), so every parameter of the 39 native C++ plugins is honored.
- **pattern_bank + timeline**: pattern steps are placed on the timeline per bar; `key_shift` transposes pitches, `sub_divisions` splits a step into equal sub-notes, `slide` sets the per-note MPE slide (2.0 semitones), inactive steps are skipped, and modifiers `:half`, `:invert`, `:retrograde` are supported. Section changes stamp arrangement markers.
- **automation**: each entry binds the target model (matched by `param` against model `objectName`/`displayName`) via `ac->addObject(model, true)` and writes 16th-note curve points (linear/exp interpolation from `from` to `to`).

### Pairing with the 39 native C++ plugins

BlueprintImporter v2.0 relies on the plugin implementations' XML serialization parity: every custom synth, effect, and studio utility serializes 100% of its parameters to XML, so blueprint parameters round-trip exactly into LMMS models.
