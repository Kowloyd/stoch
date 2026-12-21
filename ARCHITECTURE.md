# STOCH — Software Architecture

## 1. Layers

```
┌──────────────────────────── JUCE layer (platform specific through JUCE only) ─────────────────────────┐
│  Source/gui      StochEditor ─ Pages (Engines, Spectral, Filter, Modulation, Effects) ─ BottomBar     │
│                  PresetBrowser ─ Widgets (StochKnob / StochSwitch / StochChoice / displays)           │
│                  StochLookAndFeel (all drawing, no bitmaps except logo)                               │
│  Source/plugin   StochProcessor (APVTS, MIDI in/out, transport, state, MIDI learn, CPU meter)        │
│                  PresetManager (+ FactoryPresets table)                                                │
└───────────────────────────────────────────────┬──────────────────────────────────────────────────────┘
                                                │ float params[] (native units) + MidiMsg[] + Transport
┌───────────────────────────────────────────────▼──────────────────────────────────────────────────────┐
│  Source/core     StochEngine (framework-free C++20, no allocation in process())                     │
│                  Params (single parameter table) · NoiseEngines · ClassicSynth · Wavetables          │
│                  Resonator · Spectral (+Fft) · Filters · Modulators · Rhythm · Effects                │
└──────────────────────────────────────────────────────────────────────────────────────────────────────┘
```

* **Single source of truth for parameters** — `Source/core/Params.cpp` defines all 1015
  parameters (ID, name, group, type, range, default, skew centre, unit, tooltip). The
  plugin builds the `AudioProcessorValueTreeState` from it, the core indexes a flat
  `float[]` through `Layout` offsets, the GUI reads tooltips and choice lists from it, and
  `PARAMETER_REFERENCE.md` is generated from it. A parameter therefore cannot exist in the
  GUI without existing in the DSP.
* **Interfaces between subsystems**
  * GUI → DSP: only through APVTS parameters (atomic floats). The audio thread copies the
    raw values into `StochEngine::params()` at the start of each block.
  * DSP → GUI: relaxed atomics (`peakL/R`, `voiceCount`, `midiActivity`, `seqStep`,
    `globalPitch`, analyser bins). Readers never block the audio thread.
  * MIDI learn: the audio thread captures the CC and pushes mapped values into a lock-free
    `AbstractFifo`; a 30 Hz message-thread timer calls `setValueNotifyingHost`.
  * Panic: an atomic request flag is handled at the start of the next audio block.

## 2. Directory and file structure

| File | Responsibility |
|---|---|
| `core/DspCommon.h` | constants, RNG, smoothers, polyBLEP, delay line, transport struct, tempo divisions |
| `core/Params.*` | parameter table, layout, mod source/destination enums |
| `core/NoiseEngines.*` | engines 1–8 |
| `core/Wavetables.*` | shared immutable band-limited wavetable banks (6 × 8 frames × 11 mip levels) |
| `core/ClassicSynth.*` | engine 9: voices, unison layers, glide, envelopes, LFOs, synth matrix, filter |
| `core/Resonator.h` | modal bank |
| `core/Spectral.*`, `core/Fft.h` | STFT processor (core + spectral FX) |
| `core/Filters.h` | SVF, ZDF ladder, comb, formant, multimode wrapper |
| `core/Modulators.h` | ADSR, LFO |
| `core/Rhythm.h` | pulse engine, arpeggiator, step sequencer |
| `core/Effects.*` | reverb, delay, chorus, phaser/flanger, saturation + oversampler, granular, spatial |
| `core/StochEngine.*` | signal flow, MIDI handling, global modulation, routing, master, analyser |
| `plugin/PluginProcessor.*` | JUCE wrapper, state save/restore (versioned), MIDI learn |
| `plugin/PresetManager.*` | preset files (`.stochpreset` XML, versioned), favourites, A/B, randomiser |
| `plugin/FactoryPresets.*` | framework-free factory table (validated and rendered by tests) |
| `gui/*` | look-and-feel, widgets, pages, browser, editor |

## 3. Threading model

| Thread | Work |
|---|---|
| Audio | `processBlock` → copy params → MIDI decode → `StochEngine::process` → MIDI out |
| Message | GUI, preset I/O (files), MIDI-learn FIFO drain, undo transactions |
| None other | no worker threads; FFTs run inside the audio callback at hop boundaries |

`prepareToPlay` (never the audio thread) performs all allocations: delay lines sized for
10.5 s at the current rate, reverb lines, granular buffer, FFT buffers, wavetables (built
once, process-wide).

## 4. State and preset format

* Host state: APVTS tree + `stateVersion`, `uiScale`, `presetName` and a `MIDIMAP` child,
  serialised as XML binary. Unknown or missing parameters fall back to defaults, so older
  states keep loading.
* Preset file: `<STOCHPRESET version="1" name category plugin><PARAMS><P id value/>…`.
  Values are stored in native units, which keeps presets valid if a range's skew changes.
* User presets live in `<userAppData>/STOCH/Presets/<Category>/*.stochpreset`, with
  favourites in `favorites.xml`. There are 500 user slots; import/export is not limited.

## 5. Cross-platform strategy

* The core uses only the C++ standard library: no intrinsics and no OS calls. Denormals
  are handled in code (`undenorm`) as well as by `ScopedNoDenormals`.
* CMake is the only build system: `juce_add_plugin` with VST3 + Standalone everywhere and
  AU on Apple. `CMAKE_OSX_ARCHITECTURES=arm64;x86_64` is the default on macOS.
* Platform-specific code exists only inside JUCE. CI is manual-only (`workflow_dispatch`).
* AAX can later be added as one more format in `juce_add_plugin`; the architecture needs
  no change.
