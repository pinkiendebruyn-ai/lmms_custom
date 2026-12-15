# LMMS Studio Edition v2.1.0-studio — User Manual

## 1. Quick Start & First-Launch Studio Template
- Open the Mixer: 24 pre-populated channels (Ch 1–24) are ready on new projects.
- Pattern Rack starts with 4 starter tracks: Kick (Ch 1), Snare/Clap (Ch 2), Closed Hat (Ch 3), Synth/Bass (Ch 4).
- Audio setup: SDL is preferred on Windows; Dummy fallback only if no driver works.
- Press Ctrl+K for the Global Command Palette to search and trigger any action.

## 2. Workspace Docking, Window Borders & Navigation
- Crisp active/inactive window borders; 12px magnetic edge-snapping.
- Ctrl+Alt+1: Docked Studio Grid; Ctrl+Alt+2: Arrange + Bottom Mixer; Ctrl+Alt+3: Editor Focus + Mixer.
- Ctrl+Alt+S: Live Session Clip Launcher (8 scenes, quantized launch, live capture to timeline).
- Ctrl+M: Add Arrangement Marker; jump with 1–9.
- Ctrl+H: Project Health Inspector.
- Ctrl+Shift+V: Versioned Project Snapshot.

## 3. Piano Roll Composition & MIDI Suite
- Live Velocity Curve Overlay and Alt+Drag Velocity Ramp Painter.
- Ctrl+Shift+G: 8-Genre Riff Generator.
- Ctrl+Shift+C: 22-Chord & Drop-2 Voicing Stamper.
- Ctrl+Shift+R: Multi-Engine Rhythm/Polyrhythm & Ratchet Generator.
- Ctrl+Shift+X: Note Chopper/Strum/Flam.
- Ctrl+Shift+Q: Quick Quantize.
- Ctrl+Shift+S: Swing & Humanize.
- G: Ghost Notes; L: Scale Lock.

## 4. Pattern Rack, Audio Clips & Automation
- Step Graph Lane (Velocity/Pan/Pitch) with click-and-drag painting.
- Per-Track Independent Step Lengths.
- Drag-and-Drop Sample Hot-Swap + Peak Normalize.
- Audio Clip Fade-In/Out Corner Handles, Clip Gain/Pitch Transpose.
- Granular Warp Time-Stretch & Warp Pins.
- Transient Slice-to-MIDI.
- Direct Audio Recording & Take Comping.
- AutomationEditor Bezier Tension Handles + Ctrl+Shift+L LFO/Curve Generator.

## 5. Mixer, Sidechain Routing, Mastering & Export
- 80Hz HPF / MONO / Ø Phase channel quick-strip.
- Submix Group Buses; Docked Master LUFS/Phase/16-Band Spectrum Meter.
- Ctrl+Alt+P: Visual Signal-Flow Patchbay.
- External Audio Sidechain Keying (Sidechain Source Ch on RavePump & MultiBandComp).
- Track Freeze / Bounce-in-Place; 1-Click WAV Stem Exporter.
- -14 / -9 LUFS Export Normalization; Collect All & Save Project Bundling.
- UDP Visualizer Telemetry Bridge on 127.0.0.1:19876.

## 6. Native Plugin Reference (40)

Synthesizers (12): PolyFM, WaveMorph, DrumSynthPro, PluckString, SuperSawPro, GrainCloud, AnalogPoly, AdditiveHarmonic, ChordPadEnsemble, MultiSampler, Bass808, DrumPadRack.

Mixing/Mastering/Creative & Programmable Effects (22): RavePump, SubTightener, MasterStrip, AcidShaper, TransientShaper, StereoImager, TapeDelay, MultiBandComp, ConvolutionReverb, ModRack, AmpCabSim, ResonanceTamer, VocalTune, HarmonicExciter, GlitchTape, GrossBeat, MidSideEQ, PatcherRack, AutoMaster, StemSeparator, CosmicHall, ScriptLab.

Studio Utilities (5): StudioNotebook, WaveCandy, ReferenceCompare, ControlSurface, VisualizerBridge.

FlpImport (FL Studio .flp Loop & Pattern Importer, 40th Native Plugin!): Opens .flp files (FLhd / FLdt chunks) directly into LMMS InstrumentTracks and MidiClips.

## Keyboard Shortcut Cheat Sheet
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

## v1.8.0 Workflows
- Ctrl+Shift+N: AI-Style Melody & Chord Continuation
- Ctrl+Alt+C: Global Chord Track & Auto-Conform
- Audio-to-MIDI Pitch & Melody Extractor (right-click SampleClip)

## v1.9.0 UI Overhaul
- Modern Vector Arc Knobs & Calibrated Faders
- 3 Live-Switchable Studio Themes (Obsidian Cyan, Studio Slate, Midnight Amber)
- Unified Top Transport & Telemetry HUD
- Piano Roll Note Fold & Drum-Kit Row Labels (F)
- Non-Destructive Audio Clip Reverse & Peak Normalize
- Live Frequency Response & Detune/ADSR Visualizers

## Keyboard Shortcut Cheat Sheet (addition)
| F | Toggle Piano Roll Note Fold & Drum Labels |

## v2.0.0-studio Milestone Highlights
- Docked Track Inspector Sidebar (Ctrl+Alt+I): Collapsible right-hand inspector showing live track Volume/Pan vector knobs, pitch, Mixer routing, 80Hz HPF / MONO / Ø quick-strip, and one-click editor/freeze buttons for whichever track you select.
- Collapsible Bottom Detail View Deck (F12): Docks Piano Roll, Pattern Rack, Mixer, Session, and Automation into a unified lower studio deck beneath the Song Editor.
- Per-Note MPE Pitch Glide / Slide Curves (Shift + Drag in PianoRoll): Draw smooth per-note pitch-bend ramps (-24 to +24 st) directly inside individual notes with visual trajectory arrows and polyphonic glide playback.
- ScriptLab Live Programmable Audio/DSP Scripting Engine (39th Native Plugin!): Embedded bytecode expression VM (sin, cos, tanh, lp, hp, delay, s1..s8, p1..p6) with Ctrl+Enter hot-reload and 15 built-in DSP presets.
- Offline 4-Stem HPSS Audio Splitter: Right-click any audio clip -> Split into 4 Stems (Vocals, Drums, Bass, Other) to separate and place 4 color-coded stem tracks directly onto the Song Editor timeline.
- Built-In 160+ Factory Preset Bank & Quick-Patch Selector (◀ [Preset ▼] ▶ 🎲): Universal preset browser and safe subtle randomizer built directly into the header of every EffectControlDialog and InstrumentTrackWindow.

## v2.1.0-studio Release Highlights

Tested, 100%-serialized v2.1.0-studio release featuring 40 native C++ plugins (39 synthesizers/effects/utilities + FlpImport) and the complete AutoArranger & ModalRaveComposer studio engine.

- Ctrl+Alt+A: Native AutoArranger & ModalRaveComposer Studio Engine: 8 genre blueprints (Rave, Acid Techno, Gabber, Jungle, Proto-Trance, Happy Hardcore, Minimal Techno, Electro), 14 era presets (1987–2004), Cross-Genre Recombination, Semi-Markov section & duration generator, 12 modal & symmetrical scales (Aeolian, Dorian, Phrygian, Phrygian Dominant, Harmonic/Hungarian Minor, Double Harmonic, Hirajoshi, Minor Pentatonic, Major/Ionian, Whole-Half Diminished, Chromatic), multi-bar Euclidean beat/pad/303-slide/ear-candy generators, pre-drop low-end unmasking, +12 st climax lift, riser/breakdown automation, and automatic DJ Cue Sheet generation in ProjectNotes.
- Role-to-Synth Auto-Instantiation, Genre/Scale Patch Sculpting & Adaptive FX Chains (Build Full Synth & FX Studio Rack): Automatically assigns native LMMS synths per role, sculpts cutoff/resonance/detune/drive to match genre, recombination, and modal scale, and configures safe Mixer headroom (-6 to -14 dB) with sidechain and mastering FX chains.
- Acoustic Sample Fingerprinter & Auto-Matcher (SampleAnalyzer): Analyzes Crest Factor (dB), Sub-to-Mid Ratio, Spectral Centroid (Hz), and Envelope Decay (ms) to match kick and percussion samples automatically.
- Pattern QA & Register Clash Checker (Ctrl+Shift+K in PianoRoll): Detects out-of-scale notes, duplicates, and bass/lead register clashes (MIDI 45–60) with one-click auto-fix.
- FlpImport — Native FL Studio .flp Loop & Pattern Importer (40th Native Plugin!): Opens .flp files (FLhd / FLdt chunks) directly into LMMS InstrumentTracks and MidiClips.
- 100% XML Serialization & Automated C++/QTest Regression Suite (StudioEngineTest): Every single custom synth, effect, and studio utility serializes 100% of its parameters to .mmp/.mmpz XML and passes automated ctest round-trip verification before every release.
