# STOCH — Hybrid Stochastic Spectral Synthesizer

*Sound from chaos.*

STOCH is a polyphonic hybrid instrument: eight stochastic noise engines, a classic
8-voice subtractive engine, a MIDI-tracked resonator bank and an FFT spectral core that
turns noise into tonal structures, followed by two global multimode filters, a rhythmic
pulse engine, arpeggiator, step sequencer and an eight-module effects chain.

The code is universal C++20. The DSP core (`Source/core`) does not depend on JUCE or on
any OS API. The JUCE layer (`Source/plugin`, `Source/gui`) builds VST3, AU and Standalone
from one CMake project for Windows x64, macOS (universal arm64 + x86_64) and Linux x64.

> **Personal-use project:** no code signing, no distribution.
>
> **Build status (older note):** source code plus framework-free DSP tests only. As the project rules
> require, no VST3 / AU / Standalone binary has been compiled. See
> [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md) and the approval list in
> [DEVELOPMENT_LOG.md](DEVELOPMENT_LOG.md).

## What is implemented in this phase

| Area | Status |
|---|---|
| Engines 1–8 (white, pink, brown, blue/violet, metallic, particle, Lorenz chaos, digital/LFSR) | ✅ own DSP each, 15 controls each, mute / solo / seed / routing / core send |
| Engine 9: 3 osc + sub + noise, Analog / Wavetable / Supersaw, sync, FM, PWM | ✅ |
| 8-voice polyphony, Poly / Mono / Mono Legato / Unison / Unison Legato, up to 8 layers | ✅ click-free voice stealing |
| 4 ADSR, 6 LFO (10 shapes incl. user-drawn, sync, fade, delay, one-shot), 32-slot matrix, glide | ✅ |
| Resonator (7 models, 24 modes), spectral core (4096-pt FFT, harmonic mask, freeze, morph, blur, shift), hybrid, **Poly 8** (own resonator bank / harmonic comb per held note) or Mono + glide | ✅ |
| 2 global filters (8 types, 4 routings), filter envelope | ✅ |
| Global modulation: 4 envelopes, 4 LFOs, 32-slot matrix, MIDI / MPE sources, chaos, envelope follower | ✅ |
| Pulse engine (incl. 16-step custom shape), arpeggiator, 16/32-step sequencer with a 64-pattern bank, all locked to host PPQ | ✅ |
| Reverb (6 algos, up to 120 s) with pre/post 6-band EQ, delay (6 algos, 10 s) with pre + feedback 6-band EQ, chorus, phaser/flanger, saturation (oversampled), granular, spectral FX, spatial | ✅ |
| FX routing (5 modes) + Infinite Texture mode | ✅ |
| Presets: browser, search, categories, favourites, save / save-as / rename / delete / import / export, A/B, undo / redo, randomiser | ✅ **500 factory presets** in 16 categories (80 hand-designed and loudness-calibrated + 420 curated variations) |
| GUI: 5 pages + persistent lower section, 1500 × 950, zoom 75–150 %, tooltips, value readouts, MIDI learn | ✅ |

The full list of what is still missing is in [DEVELOPMENT_LOG.md](DEVELOPMENT_LOG.md#known-limitations--unfinished-modules).

## Layout

```
STOCH/
├── CMakeLists.txt              universal build (core lib, tests, plugin, GUI snapshot tool)
├── Source/core/                framework-free DSP (no JUCE)
├── Source/plugin/              AudioProcessor, presets, factory preset table
├── Source/gui/                 look-and-feel, widgets, pages, preset browser, editor
├── Resources/logo.png          logo, converted for the dark panel
├── tests/CoreTests.cpp         128 DSP / timing / stability / preset tests
├── tests/GuiSnapshot.cpp       renders every GUI page to PNG (review tool)
├── tests/VST3HostTest.cpp      loads the built .vst3 like a DAW and checks it
├── tools/gen_presets.py        generator for the 420 preset variations
├── docs/screenshots/           current GUI renders
└── *.md                        documentation set
```

## Quick start (no JUCE needed)

```bash
cmake -B build -DSTOCH_BUILD_PLUGIN=OFF
cmake --build build --target stoch_core_tests
./build/stoch_core_tests            # run the test suite
./build/stoch_core_tests --demo     # also render stoch_demo.wav from factory presets
```

See [ARCHITECTURE.md](ARCHITECTURE.md), [DSP_ARCHITECTURE.md](DSP_ARCHITECTURE.md),
[PARAMETER_REFERENCE.md](PARAMETER_REFERENCE.md) and [TESTING_REPORT.md](TESTING_REPORT.md).
