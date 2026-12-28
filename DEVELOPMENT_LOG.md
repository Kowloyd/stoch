# STOCH — Development Log

## 2026-12-20 — Phase 1 foundation and first vertical slice (phases 1–9, partial)

**Starting point:** no existing repository; the project started from the master
development prompt. Build system: CMake + JUCE 8.0.4, C++20.

### Decisions taken (and why)

1. **Framework-free core.** All DSP lives in `Source/core` with no JUCE dependency, so it
   is testable and portable and keeps platform code out of synthesis.
2. **One parameter table** (`Params.cpp`) feeds the APVTS, the DSP, the GUI tooltips and
   the generated docs. This rules out "decorative" controls by construction.
3. **Control rate = 32 samples.** It is a good balance between modulation resolution and
   CPU cost. MIDI events are applied with at most 0.67 ms jitter at 48 kHz.
4. **Global modulation writes a working copy of the parameters**, so every parameter in
   the destination list is modulatable the same way and host values are never touched.
5. **Spectral core as a parallel send** with 2048-sample latency. The dry path keeps zero
   latency, so no PDC is reported to the host.
6. **GUI colours from the reference photo** (as asked in the chat): matte black anodised
   panel, light silkscreen, black / white / brushed-silver / pale-blue knobs, chrome
   bat-lever switches, cool-white LEDs, light-oak cheeks. The master prompt describes an
   ivory/cream panel instead. All colours sit in `stochui::col`, so an ivory theme is a
   palette swap.
7. **Logo** converted to a silver-on-black version with a transparency fade
   (`Resources/logo.png`).
8. **CI is manual only** (`workflow_dispatch`), so nothing builds without approval.

### Implemented and tested

See README table and TESTING_REPORT.md (58/58 checks).

### Known limitations / unfinished modules

| Area | Status / plan |
|---|---|
| Reverb "modulation feedback" control | not yet |
| Delay modulation | the LFO modulates delay time only; feedback and mix can be modulated through the global matrix. LFO shapes "Multi-LFO" and "Envelope" are missing |
| Arpeggiator | Hold and Latch are one switch; MIDI out sends arp/seq notes on channel 1 |
| MPE | lower zone only; no MCM zone negotiation |
| Typography | system sans-serif. Embedding a font (e.g. Inter, SIL OFL) needs approval |
| Platform builds, DAW validation | not done, on purpose: awaiting approval |

## 2026-12-20 — Phase 6–9 additions

* **Parametric EQ:** 6 bands (low shelf, low-mid, mid, high-mid, high shelf) plus 12 dB/oct
  low and high cut, RBJ biquads, coefficients recomputed only when a value changes. It is
  used four times: pre-reverb (on the reverb input), post-reverb (on the wet signal),
  pre-delay, and in the delay feedback path (so each repeat is shaped again). That adds
  64 parameters. GUI: an **EQ** button in the Reverb and Delay sections opens a pop-up
  with a live response curve.
* **User-drawn LFO:** wave 10 ("User") in all 10 LFOs (6 synth + 4 global), 16 points per
  LFO stored as automatable parameters, linear interpolation. You draw it directly on the
  LFO display.
* **Pulse "Custom" wave:** a 16-step level pattern, one step per pulse, gated. Edited in
  the **SHAPE** pop-up.
* **Sequencer:** 32 steps, shown in two pages (1-16 / 17-32), length 1–32. A 64-slot
  pattern bank with STORE and select is saved in the host state and in preset files
  (`<PATTERNS>`).
* **Factory presets:** 20 → 40; several new ones use the EQs, the custom pulse and the
  user LFO.
* Parameter count: 1015 → 1367. Tests: 58 → 83, all passing.
* Still no platform build: awaiting approval.

## 2026-12-20 — First platform build: Linux x64 (approved)

* Built `STOCH.vst3` and `STOCH` (Standalone) locally, without GitHub. 0 errors; only style warnings (`-Wshadow`, sign conversion).
* Validated by loading the built VST3 in a JUCE-based VST3 host (`tests/VST3HostTest.cpp`):
  scan, instantiate, MIDI in/out, all 40 programs play, 4 sample rates × 5 block sizes,
  automation, state round trip, editor 1500×950, rapid program changes while playing.
* **Bug found and fixed:** the host's Program parameter was not restored after reloading
  a project. The factory index is now stored in the state, and the host is notified.
* **Limits of this particular build (build machine had no ALSA/JACK or X-extension dev
  headers, and no network to install them):**
  the Standalone has no audio-device backend, so on Linux use the VST3 in a DAW (Reaper,
  Bitwig, Ardour). Xrandr / Xinerama / Xcursor / XShm support is disabled. A release
  Linux build should be made on a machine with the packages listed in
  BUILD_INSTRUCTIONS.md.

## 2026-12-20 (evening) — personal-use polish

The project is for personal use: code signing, distribution and licensing are dropped.

1. **Preset loudness:** a calibration tool renders every preset (3-note chord, 4 s) and sets
   `m_output` / `m_volume`. The spread went from 38.7 dB to 0 dB for sustained sounds
   (-20 dBFS RMS); percussive presets are limited by peak (-1 dBFS).
2. **Presets:** 40 → 80 (2–3 more in every category). Several use Poly core, EQs, the custom
   pulse, the chaos matrix source and 32 steps.
3. **Technical fixes:**
   * Spectral FX **ALIGN** (on by default): the dry signal is delayed by the FFT latency, so
     dry and wet line up.
   * **Band-limited hard sync:** a sub-sample-accurate reset plus a polyBLEP residual scaled
     to the actual step.
   * **Mono output** layout (folded at -3 dB; host blocks of any size are split, no allocation).
   * **MPE:** master-channel bend (Bend Range) is added to member-channel bend (±48 st).
4. **SIMD / CPU:** structure-of-arrays resonator, branch-free 8-lane supersaw, silent
   oscillators skipped, `-O3 -march=x86-64-v2` for the core (option
   `STOCH_NATIVE_ARCH=ON` for AVX2 / native). Roughly 2× faster than before.
5. **Polyphonic core:** *Poly 8* voicing (new `c_poly`, default), with 8 resonator banks and
   multi-note harmonic masks. The core FFT is now 4096 points.

Tests: 88 → 128, all passing. Linux VST3 rebuilt and re-validated in the host (80 programs,
mono layout, state, automation).

## 2026-12-21 — macOS readiness check

* Compiled the whole plugin (core + JUCE layer + GUI) with **clang 18**, the compiler
  family Xcode uses: 0 errors. The clang-built VST3 passes the host test, and the core
  tests pass with clang (128/128).
* Removed `alignas(32)`: over-aligned `new` needs macOS 10.14+ and would have broken the
  10.13 deployment target. Vectorisation does not depend on it.
* CMake: universal architectures and deployment target now set *before* `project()`,
  plug-ins auto-copied into the user plug-in folders, and a `build_macos.sh` one-step
  script (tests → build → install → auval).
* Not verifiable here: Apple-only code paths (the JUCE AU wrapper, Cocoa), Xcode itself,
  and auval. They are first exercised by the first build on a Mac.

## 2026-12-23 — Final: 500 factory presets

* The factory presets go from 80 to **500**. The 420 new ones are curated variations of the
  80 hand-designed, loudness-calibrated presets, generated by `tools/gen_presets.py`.
  Every base gets up to 6 variations that make sense for its category:
  **Noir** (darker filters, colour, tilt, damping), **Lumen** (brighter), **Vast** (cathedral
  space, width, chorus), **Drift** (slow smooth-random LFO through a free matrix slot),
  **Tape** (tape saturation + wow/flutter delay), **Bloom** (slow attack, evolve, spectral
  blur), **Short** (plucked envelopes + ping-pong), **Shimmer** (shimmer reverb + pre-EQ),
  **Pulse** (rhythmic pulse gating) and **Grain** (granular layer).
  Each variation keeps the calibrated output level of its base; the transforms are chosen
  to leave level largely unchanged.
* Every entry is statically validated against `PARAMETER_REFERENCE.md`: IDs, types,
  ranges, choice indices, enum expressions, unique names and C++ literal syntax.
* **Not compiled or rendered in this step, as requested.** On the first build,
  `stoch_core_tests` renders all 500 presets and `tests/VST3HostTest.cpp` loads all 500
  as host programs. That run is the acoustic check (finite output, no clipping, audible).
* Code-wise the project is complete. What remains needs hardware or ears: Windows / macOS
  builds, testing in real DAWs, and listening through the 420 variations.

## 2026-12-28 — All 500 presets rendered + Windows build

* All 500 presets rendered by `stoch_core_tests`: **548/548 passed**.
* The 420 variations measured and loudness-calibrated (their spread had drifted to
  -44…-12 dB; now median -20 dBFS RMS, peaks ≤ -1 dBFS).
* Windows x64 build runs on GitHub Actions (`windows-2022`, Visual Studio 2022 / MSVC),
  started manually. The same job runs the DSP tests compiled with MSVC and the VST3
  host test against the freshly built `STOCH.vst3`.
* New CMake option `STOCH_BUILD_HOST_TEST` (target `StochVST3HostTest`).
* The first Windows run found a test-only problem: `main()` of the DSP tests held 15 engines
  of 68 KB each on the stack. MSVC does not reuse stack slots between scopes, so this
  overflowed the 1 MB Windows stack (0xC00000FD). The engines are now heap-allocated; the
  tests pass under ASan + UBSan with a 1 MB stack. The plug-in itself was never affected:
  the engine lives inside the heap-allocated processor.
* **Windows x64 result:** MSVC build OK, 548/548 DSP tests, VST3 host test all passed. The
  packaged build (VST3 + Standalone) is committed to `builds/windows-x64/` by the workflow.

### Decisions that need approval

1. **Platform build:** Linux x64 done. macOS: run `./build_macos.sh` on a Mac. Windows: done (`builds/windows-x64/`).
2. **JUCE licence:** not relevant: personal use only, no distribution.
3. **Identity:** `STOCH Instruments`, `Stch` / `Stc1` are kept (personal build).
4. **Panel colour:** stay with the photo's black metal, or offer the ivory/cream theme
   from the brief as a second skin?
5. **Font:** bundle an OFL font for identical typography on every OS?
6. **Next phase priority:** effect EQs, 32-step / 64-pattern sequencer, preset sound design,
   or SIMD / CPU work?
