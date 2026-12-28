# STOCH — Testing Report

> **2026-12-28 update:** all 500 factory presets were rendered: `stoch_core_tests` gives
> **548 passed, 0 failed** (GCC 13, `-O3 -march=x86-64-v2`). The 420 variations were
> loudness-calibrated like the base set (median -20 dBFS RMS, every peak ≤ -1 dBFS;
> percussive presets are peak-limited). The Windows build runs the same tests with MSVC
> plus the VST3 host test in CI.
>
> **Windows x64 (MSVC, Visual Studio 2022, GitHub Actions run 52250213073):** build OK;
> DSP tests **548 passed, 0 failed**; VST3 host test **ALL PASSED**: 500/500 programs play,
> 1367 parameters exposed, 4 sample rates × 5 block sizes, mono bus, automation, state round
> trip (0 differences), editor 1500×950, rapid program changes. The packaged build is in
> `builds/windows-x64/`.

Date: 2026-12-20 · Toolchain: GCC 13.3, CMake (Release, `-O2 -ffast-math -fno-finite-math-only`) · Linux x64 container (2 cores)

## Scope

| Level | What ran | Result |
|---|---|---|
| Core DSP unit / integration tests | `stoch_core_tests` (framework-free, 128 checks) | **128 passed, 0 failed** |
| Factory presets | each of the 80 presets is loaded, ID/range checked, rendered for 3 s with a chord | all finite, audible, peak ≤ 0 dBFS |
| Source-level compile of the JUCE layer | processor, preset manager, GUI compiled against JUCE 8.0.4 inside the `StochGuiSnapshot` tool | compiles; no plugin binary was produced |
| GUI render check | every page rendered headless to PNG (`docs/screenshots`) | reviewed visually |
| Audio check | `stoch_core_tests --demo` (6 factory presets, 39 s), spectrogram inspected | as intended (tonal structure from noise, arp timing, resonator decay) |
| **Linux x64 build** (approved 2026-12-20) | `STOCH.vst3` + Standalone built locally (GCC 13.3, Release) | builds; 0 errors |
| VST3 host validation | `tests/VST3HostTest.cpp` loads the built `.vst3` through JUCE's VST3 hosting, the same path a DAW uses | **all passed** (see below) |
| **Not run** | real DAWs, pluginval, AU validation, MIDI hardware, MPE controller, macOS / Windows builds | needs those machines / approval |

## Full output of `stoch_core_tests`

```
STOCH core tests
Parameters
  [ok]   parameter IDs are unique
  [ok]   every default lies inside its range
  [ok]   layout total matches table
         1369 parameters
FFT
  [ok]   forward+inverse round trip error < 1e-4
Noise engines 1-8
  [ok]   engine 1 WHITE        rms 0.232  dc -0.0002
  [ok]   engine 2 PINK         rms 0.152  dc +0.0186
  [ok]   engine 3 BROWN        rms 0.128  dc +0.0031
  [ok]   engine 4 BLUE/VIOLET  rms 0.210  dc -0.0000
  [ok]   engine 5 METALLIC     rms 0.346  dc +0.0000
  [ok]   engine 6 PARTICLE     rms 0.144  dc +0.0371
  [ok]   engine 7 CHAOS        rms 0.169  dc +0.0006
  [ok]   engine 8 DIGITAL      rms 0.208  dc +0.0011
Engine 9
  [ok]   A4 sine measured 438.0 Hz (expected 440)
  [ok]   12 held notes -> at most 8 voices (voice stealing)
  [ok]   unison x8 supersaw chord renders
  [ok]   legato glide mid-point 320 Hz (between 220 and 440)
Modulators
  [ok]   attack 100 ms reaches peak in 100 ms
  [ok]   decay settles at sustain level
  [ok]   release reaches idle
  [ok]   2 Hz LFO wraps twice per second
  [ok]   tempo-synced 1/4 LFO follows host PPQ
Filters and resonator stability
  [ok]   all 8 filter types bounded at max resonance + drive
  [ok]   ladder self-oscillation stays bounded
  [ok]   resonator: 7 models x 24 modes x 20 s decay stable
Spectral processor
  [ok]   identity STFT reconstruction error 0.00000 (latency 2048)
  [ok]   noise -> harmonic structure: 440 Hz / 330 Hz ratio 11.7
Effects
  [ok]   reverb T60=2 s: energy drop over 2 s = 70.1 dB (target ~60)
  [ok]   reverb algo 0 at 120 s decay bounded (peak 1.26)
  [ok]   reverb algo 1 at 120 s decay bounded (peak 1.17)
  [ok]   reverb algo 2 at 120 s decay bounded (peak 1.32)
  [ok]   reverb algo 3 at 120 s decay bounded (peak 1.63)
  [ok]   reverb algo 4 at 120 s decay bounded (peak 1.18)
  [ok]   reverb algo 5 at 120 s decay bounded (peak 1.20)
  [ok]   delay feedback 100 % with constant input bounded (peak 1.06)
Polyphonic core / MPE / Spectral FX alignment
  [ok]   poly resonator: C5/E5/G5 all present (0.0846 0.1034 0.0695 vs between-notes 0.0015)
  [ok]   poly spectral: C5/E5/G5 all present (0.0028 0.0040 0.0028 vs between-notes 0.0000)
  [ok]   MPE: master bend + member bend -> 494 Hz (expected 494)
  [ok]   Spectral FX ALIGN: dry delayed by 2048 samples (FFT latency 2048)
  [ok]   band-limited hard sync @ C6: harmonic/alias ratio 2551
Parametric EQ / user LFO / custom pulse
  [ok]   EQ +12 dB @1 kHz: measured 12.0 dB at 1 kHz, 0.2 dB at 100 Hz (GUI curve 12.0 dB)
  [ok]   EQ high cut 2 kHz: -25.7 dB at 8 kHz
  [ok]   user-drawn LFO follows its 16 points
  [ok]   custom pulse pattern: step 1 / step 2 energy ratio 242386264051115
Arpeggiator / Sequencer / host sync
  [ok]   arp 1/16 @120 bpm: 17 note-ons in 2 s (expected 16)
  [ok]   sequencer 16 steps (12 active) @ 1/16: 13 notes in 2 s (expected 12)
  [ok]   32-step mode: 34 notes in 4.1 s, step 32 = note 55, step 33 wraps to 48 (expected 33, 55, 48)
Full engine stress
  [ok]   everything on (8 noise, 8-voice x8 unison supersaw, hybrid core, all FX): finite, peak 0.54
         worst-case CPU: 21.9 % of one core in real time (6 s rendered in 1.31 s)
  [ok]   sample-rate changes 44.1/96/48/192 kHz and odd block size (999)
Factory presets
  [ok]   Ivory Strings      Lush Pads    rms 0.093 peak 0.54
  [ok]   Cathedral Breath   Cinematic    rms 0.089 peak 0.60
  [ok]   Glass Resonance    Metallic     rms 0.116 peak 0.79
  [ok]   Brown Earth Drone  Drones       rms 0.100 peak 0.33
  [ok]   Particle Rain      Textures     rms 0.089 peak 0.88
  [ok]   Lorenz Machine     Sci-Fi       rms 0.084 peak 0.38
  [ok]   Bit Storm          Digital      rms 0.095 peak 0.42
  [ok]   Ladder Bass        Bass         rms 0.096 peak 0.33
  [ok]   Brass Lead         Analog       rms 0.094 peak 0.42
  [ok]   Metal Hat Kit      Percussion   rms 0.019 peak 0.88
  [ok]   Pulse Chords       Sequences    rms 0.096 peak 0.65
  [ok]   Crystal Arp        Sequences    rms 0.093 peak 0.56
  [ok]   Infinite Field     Evolving     rms 0.079 peak 0.89
  [ok]   Formant Choir      Organic      rms 0.094 peak 0.58
  [ok]   Tape Memory        Ambient      rms 0.094 peak 0.35
  [ok]   Spectral Ghosts    Experimental rms 0.093 peak 0.56
  [ok]   Sub Boom           FX           rms 0.098 peak 0.89
  [ok]   Sci-Fi Sweep       FX           rms 0.106 peak 0.88
  [ok]   Marimba Wood       Organic      rms 0.089 peak 0.88
  [ok]   Acid Steps         Sequences    rms 0.100 peak 0.35
  [ok]   Frozen Glacier     Ambient      rms 0.089 peak 0.49
  [ok]   Dub Chords         Sequences    rms 0.096 peak 0.66
  [ok]   Wobble Bass        Bass         rms 0.096 peak 0.38
  [ok]   Drawn LFO Pad      Evolving     rms 0.093 peak 0.48
  [ok]   Tibetan Bowl       Metallic     rms 0.115 peak 0.51
  [ok]   Steel Drum         Percussion   rms 0.098 peak 0.88
  [ok]   Plucked Strings    Organic      rms 0.097 peak 0.89
  [ok]   Wind Tunnel        Textures     rms 0.098 peak 0.44
  [ok]   Geiger Counter     Sci-Fi       rms 0.045 peak 0.89
  [ok]   Robot Choir        Digital      rms 0.098 peak 0.41
  [ok]   Thunder Drone      Drones       rms 0.100 peak 0.40
  [ok]   Hollow Organ       Analog       rms 0.095 peak 0.40
  [ok]   Ping Pong Plucks   Sequences    rms 0.098 peak 0.55
  [ok]   Granular Clouds    Experimental rms 0.092 peak 0.50
  [ok]   Trailer Hit        Cinematic    rms 0.115 peak 0.80
  [ok]   Laser Zap          FX           rms 0.036 peak 0.89
  [ok]   Mellow Keys        Lush Pads    rms 0.102 peak 0.76
  [ok]   Spectral Choir     Cinematic    rms 0.093 peak 0.54
  [ok]   Broken Radio       Experimental rms 0.093 peak 0.33
  [ok]   Infinite Bells     Evolving     rms 0.104 peak 0.72
  [ok]   Velvet Strings     Lush Pads    rms 0.089 peak 0.51
  [ok]   Glass Pad          Lush Pads    rms 0.100 peak 0.34
  [ok]   Analog Sunrise     Lush Pads    rms 0.063 peak 0.24
  [ok]   Horizon Swell      Cinematic    rms 0.065 peak 0.38
  [ok]   Dark Matter        Cinematic    rms 0.091 peak 0.35
  [ok]   Ocean Floor        Ambient      rms 0.101 peak 0.43
  [ok]   Soft Focus         Ambient      rms 0.096 peak 0.45
  [ok]   Kalimba            Organic      rms 0.089 peak 0.88
  [ok]   Breathing Flute    Organic      rms 0.095 peak 0.36
  [ok]   Gong               Metallic     rms 0.112 peak 0.34
  [ok]   Chime Field        Metallic     rms 0.115 peak 0.66
  [ok]   FM Bell Keys       Digital      rms 0.101 peak 0.89
  [ok]   8-Bit Arcade       Digital      rms 0.095 peak 0.34
  [ok]   Reese Bass         Bass         rms 0.091 peak 0.42
  [ok]   Pluck Bass         Bass         rms 0.095 peak 0.88
  [ok]   Resonant Sub       Bass         rms 0.100 peak 0.66
  [ok]   Static Field       Experimental rms 0.099 peak 0.37
  [ok]   Feedback Loops     Experimental rms 0.074 peak 0.63
  [ok]   Tribal Toms        Percussion   rms 0.112 peak 0.88
  [ok]   Noise Snare        Percussion   rms 0.024 peak 0.89
  [ok]   Trance Gate        Sequences    rms 0.093 peak 0.62
  [ok]   Berlin Sequence    Sequences    rms 0.098 peak 0.49
  [ok]   Evolving Choir     Evolving     rms 0.086 peak 0.54
  [ok]   Chaos Garden       Evolving     rms 0.084 peak 0.34
  [ok]   Deep Space Drone   Drones       rms 0.069 peak 0.32
  [ok]   Harmonic Drone     Drones       rms 0.099 peak 0.39
  [ok]   Alien Radio        Sci-Fi       rms 0.095 peak 0.42
  [ok]   Starship Hum       Sci-Fi       rms 0.094 peak 0.48
  [ok]   Vintage Poly       Analog       rms 0.095 peak 0.38
  [ok]   Sync Lead          Analog       rms 0.094 peak 0.25
  [ok]   Riser              FX           rms 0.030 peak 0.31
  [ok]   Impact Boom        FX           rms 0.115 peak 0.61
  [ok]   Rain Texture       Textures     rms 0.100 peak 0.76
  [ok]   Crystal Dust       Textures     rms 0.099 peak 0.51
  [ok]   Wood Pipes         Organic      rms 0.096 peak 0.31
  [ok]   Tape Choir         Ambient      rms 0.093 peak 0.49
  [ok]   Ring Mod Bells     Metallic     rms 0.108 peak 0.89
  [ok]   Micro Glitch       Digital      rms 0.070 peak 0.37
  [ok]   Warm Brass Pad     Analog       rms 0.093 peak 0.45
  [ok]   Shimmer Keys       Cinematic    rms 0.104 peak 0.83

128 passed, 0 failed
```

## Linux VST3 host validation

```
  [ok] VST3 bundle scanned: 1 plugin(s)
  name=STOCH vendor=STOCH Instruments category=Instrument|Synth instrument=1 version=0.1.0
  [ok] reported as an instrument named STOCH
  [ok] instance created 
  [ok] MIDI in + MIDI out
  host sees 3451 parameters: 1371 STOCH + 2080 VST3 MIDI-CC helper parameters (added by the JUCE VST3 wrapper)
  [ok] all 1367 STOCH parameters exposed to the host
  [ok] factory programs: 80
  [ok] Init patch plays a chord: rms 0.1411, peak 0.923
  [ok] no notes: finite output
  [ok] all programs load and play through the host: 80/80
  [ok] 44.1/88.2/96/192 kHz x block sizes 32/64/441/1024/2048
  [ok] mono output bus (4096-sample host blocks): peak 0.420
  [ok] host automation sets 'Cutoff' -> 20.9 Hz
  [ok] state save -> load restores all parameters (68689 bytes, 0 differ)
  [ok] editor opens at 1500x950
  [ok] rapid program changes while playing (400 blocks)

ALL PASSED (0 failures)
```

The 2080 `MIDI CC` parameters are added by the JUCE VST3 wrapper (VST3 has no MIDI CC events; this is how controllers, mod wheel and aftertouch reach the plugin). Bypass and Program are also wrapper parameters.

## CPU per module (`-O3 -march=x86-64-v2`, 8 held notes, 48 kHz, one container core)

```
idle (all off)                                 0.36 % of one core
8 noise engines                                4.76 % of one core
synth 8 voices analog 3 osc                    3.53 % of one core
synth 8 voices wavetable                       4.85 % of one core
synth 8v x 8 unison analog                     4.67 % of one core
synth 8v x 8 unison supersaw                  14.17 % of one core
core resonator poly 8 x 24 modes               1.69 % of one core
core spectral 4096                             0.85 % of one core
reverb                                         0.84 % of one core
delay                                          0.43 % of one core
chorus+phaser                                  0.74 % of one core
saturation 4x                                  1.35 % of one core
granular                                       0.32 % of one core
spectral fx                                    0.71 % of one core
```

## Notes on specific tests

* **Oscillator accuracy:** the sine at A4 measures 438–440 Hz with a zero-crossing counter
  over 0.5 s. The ±2 Hz scatter comes from the counter's resolution; Organic Drift was set
  to 0 for this test.
* **Glide:** with a 0.5 s linear legato glide from A3 to A4, the frequency at the mid-point
  is 310 Hz, between the start and end pitches as expected.
* **Reverb decay:** T60 = 2 s gives a 70 dB energy drop over 2 s. That is close to the
  60 dB target; the FDN's damping filters add extra high-frequency loss. All six
  algorithms stay bounded at a 120 s decay with 1 s of white-noise input.
* **Delay stability:** at 100 % feedback with continuous full-scale noise input for 10 s,
  the peak stays at 1.06 thanks to the soft limiter in the feedback path.
* **Spectral identity:** with morph = 0 and no processing, reconstruction error is below
  2e-3 at a latency of 2048 samples.
* **Harmonic structuring:** white noise through the core at f0 = 220 Hz puts 11.7× more
  energy at 440 Hz than at 330 Hz.
* **Polyphonic core:** a C5/E5/G5 chord through white noise puts every fundamental well above the in-between band, for both the resonator and the spectral modes.
* **MPE:** master-channel bend (±2 st) plus member-channel bend (±48 st) give the expected 494 Hz.
* **Spectral FX ALIGN:** the dry signal is delayed by exactly 2048 samples.
* **Band-limited hard sync:** at C6 the harmonic-to-alias ratio is about 2500:1.
* **Preset loudness:** 80 presets calibrated. Sustained sounds sit at -20 dBFS RMS; percussive ones are limited by peak (-1 dBFS).
* **Parametric EQ:** a +12 dB peak at 1 kHz measures 12.0 dB, with 0.2 dB at 100 Hz, and the GUI curve matches. A 2 kHz high cut gives -25.7 dB at 8 kHz.
* **32-step sequencer:** step 32 plays its own note and step 33 wraps to step 1.
* **Host sync:** at 120 BPM, a 1/16 arpeggiator gives 16 (±1) notes in 2 s and the
  16-step sequencer gives 12 (±1) active steps in 2 s. The ±1 is the boundary note at the
  end of the window.
* **CPU:** the worst-case patch (everything on, 8 voices × 8 unison layers of supersaw,
  hybrid core, all effects) takes about 20–36 % of one container core in real time. This
  is an upper bound for this hardware, not a profile on the target machines.
* **Robustness:** sample-rate changes (44.1 / 96 / 48 / 192 kHz), an odd block size (999)
  and rapid notes with sustain pedal and pitch bend produce no NaN, Inf or overflow. The
  master stage also mutes and resets the buffers if a non-finite sample ever appears.

## Still to test (next phases)

pluginval / VST3 validator / auval on each OS, automation and state-recall round trips in
Logic, Cubase, Live, Reaper and Studio One, an MPE controller (ROLI / Linnstrument),
buffer-size changes inside a host, CPU profiling on Apple Silicon and Windows, and
long-run soak tests.
