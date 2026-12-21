# STOCH — DSP Architecture

## 1. Signal flow

```
MIDI ─┬─► [Arp | Seq] ─► note router ─┬─► Engine 9 (8 voices × ≤8 layers) ─┐
      │                               ├─► noise env, filter env, G-Env 1-4 │
      │                               ├─► global pitch + global glide ─────┼──► tonal engines 5-8, resonator, spectral
      │                               └─► resonator excitation             │
      │                                                                    │
      │     Engines 1-8 ──(level/pan/width, noise env)──┐                  │
      │                                                  ▼                  ▼
      │                        per-engine OUT:  A+B │ A │ B │ Direct │ Core       + SPEC SEND
      │                                                  │                           │
      │                                                  │      ┌────────────────────▼─────────────┐
      │                                                  │      │ CORE: Resonator │ Spectral │ Hybrid│
      │                                                  │      └────────────────────┬─────────────┘
      │                                                  ▼                           │ (core OUT)
      │                         Filter A / Filter B  (Serial · Parallel · Split · Dual Mono)
      │                                                  │
      │                         + Direct bus ─► Pulse (amplitude) ─► Expression
      │                                                  ▼
      │   Saturation ► Chorus ► Phaser ► Granular ► Spectral FX ► [Reverb / Delay routing] ► Spatial
      │                                                  ▼
      └──────────────────────────────────── Master (volume, output, clip guard, meters, analyser)
```

Processing runs in sub-blocks of 32 samples (`kSubBlock`). Modulation, glide, filter
coefficients and the matrices update once per sub-block. Audio-rate paths (oscillators,
amplitude envelopes, pulse gain, filters, effects) run per sample.

## 2. Engines 1–8

All engines generate decorrelated L/R streams. Width mixes them in M/S, compensated so
loudness stays constant. Level and pan are ramped across each sub-block. A seed above 0
reseeds the generator on every note, so the noise pattern repeats exactly.

| # | Algorithm | Density | Color | Tune |
|---|---|---|---|---|
| 1 White | xorshift white, sparse (velvet-like) excitation | sample probability | tilt EQ (±15 dB) | tilt pivot |
| 2 Pink | Kellet 7-stage pink; slope blends brown ↔ pink ↔ white | sparsity | spectral slope | — |
| 3 Brown | leaky random walk, instability modulates the leak | sparsity | tilt | pivot |
| 4 Blue/Violet | differentiated pink (blue) ↔ differentiated white (violet) | sparsity | blue ↔ violet | — |
| 5 Metallic | 2–12 polyBLEP square partials at cymbal ratios, ring-modulated with noise, resonant BP + HP | partial count | BP centre | base pitch (tracks MIDI) |
| 6 Particle | Poisson-timed grains (sine/noise mix), 32-particle pool, random pan × width | rate (1–2500 /s) | grain size 1–128 ms | grain pitch (tracks MIDI) |
| 7 Chaos | Lorenz attractor, Heun integration with sub-steps, NaN/overflow reset | smooth ↔ gritty | ρ (instability) | speed (tracks MIDI) |
| 8 Digital | 15-bit LFSR (long / short "metallic" mode), S&H rate reduction, quantisation, stutter glitches | S&H rate | bit depth | rate (tracks MIDI) |

Mod Amount and Mod Rate drive a per-engine LFO (sine, or smooth random for pink, brown,
particle and chaos). It modulates color and density. Env Amount blends between a drone
(0) and gating by the shared noise ADSR (1).

## 3. Engine 9

* **Oscillators:** polyBLEP saw/square/pulse, triangle, sine. Wavetable mode reads
  `WavetableBank`: 6 banks × 8 morph frames × 11 mip levels × 2048 samples, built once
  with an inverse FFT and shared by every voice (≈4.3 MB). Supersaw mode replaces each
  oscillator with 7 saws using JP-8000-style detune offsets.
* **Voices:** 8 voices maximum. Unison modes stack 2–8 oscillator layers *per voice*,
  spread in detune and pan with a centre-layer level. Voice count and layer count are
  separate, and the GUI says so. Stealing order: quietest released voice first, then the
  oldest voice. A stolen voice fades out over one sub-block before restarting, so no click.
* **Glide:** linear or exponential curve, constant time or constant rate (time per octave),
  range limit, fingered (legato-only) option. Works in poly (glides from the last note)
  and mono.
* **Envelopes:** amplitude ADSR per sample; filter, pitch and mod ADSRs at control rate.
  Velocity sensitivity on Amp and Filter.
* **LFOs:** 6 per voice; free-running LFOs inherit the master phase at note-on. Shapes:
  sine, triangle, saw up/down, square, pulse, random, S&H, smooth random. Options: sync,
  fade-in, delay, offset, uni/bipolar, retrigger, one-shot.
* **Matrix:** 32 slots × (on, source, destination, amount, polarity, curve), evaluated per
  voice and sub-block. 23 sources, 21 destinations.
* **Filter:** ZDF 4-pole ladder with tanh feedback drive; TPT SVF LP12/LP24/HP/BP/Notch.
* **Pad tools:** organic drift (per-oscillator random walk), phase randomisation, evolve
  (slow WT position / PW movement without MIDI).

## 4. Spectral and resonator core

* **Resonator:** up to 24 two-pole modes. Ratio tables: free bar (metal), bowl (glass),
  tuned bar (wood), Bessel zeros (membrane), harmonic (strings), odd (tubes) and complex.
  Damping shortens the higher modes, inharmonicity bends the ratios, spread adds fixed
  per-mode detune, modes alternate across the stereo field. Each note can excite the
  resonator with a 4 ms noise burst. Output is soft-saturated.
* **Voicing:** *Poly 8* (default): every held note owns a resonator bank (8 banks, oldest stolen), gated by its own copy of the noise envelope, and adds its own harmonic comb to the spectral mask, all within one FFT. *Mono + Glide*: one pitch that follows the global glide.
* **Spectral:** STFT with 75 % overlap: 4096 points for the core (11.7 Hz bins, so close low chords separate) and 2048 for Spectral FX. Hann/Hann normalised by 1.5, 75 % overlap, Hann/Hann (normalised by 1.5). Stereo runs
  as one complex FFT (L + iR). The harmonic mask is a sum of Gaussians at f0·h·√(1+Bh²)
  with tilt, odd/even, density (stable per-harmonic random), random flutter and width.
  Morph goes from the raw spectrum to the masked one. Then come blur (temporal magnitude
  smoothing), pitch shift and frequency shift (magnitude remap), feedback (soft ceiling),
  and freeze (captured magnitudes, phase advanced per bin plus jitter).
* The resonator and the FFT run only when the selected mode uses them. Latency is
  2048 samples on the spectral path. This is a parallel send, so no plugin delay
  compensation is reported.

## 5. Global modulation

4 ADSRs (retriggered per note), 4 LFOs, 32 slots. Sources include velocity, aftertouch,
MPE pressure and timbre, mod wheel, bend, key track, per-note random, a slow Lorenz
"Chaos", an envelope follower, the pulse engine and the sequencer step mod. The matrix
writes into a *working copy* of the parameter array once per sub-block: Hz parameters are
modulated in octaves (±5), all others linearly over their range, clamped. The stored host
values are never altered.

## 6. Rhythm

All clocks use host PPQ while the transport runs. Otherwise a free clock runs at host
tempo, so the arpeggiator and sequencer work with the transport stopped. Step boundaries
are found per sample with swing (`swungStep`). The pulse engine computes a per-sample gain
(slew-limited to about 1.5 ms) plus control values for its filter and spectral modes and
its extra destination.

## 7. Effects

| Module | Algorithm |
|---|---|
| Reverb | 8-line FDN, Hadamard feedback, 4 input all-passes, early-reflection taps from the pre-delay line, delay-line modulation **inside the loop** (sine / random / drift / complex), per-line LP/HP damping, freeze, shimmer (+12 st pitch shifter in the loop), infinite mode, ducking, M/S width, tanh safety in long-decay modes |
| Delay | stereo lines up to 10 s, smoothed time (tape-style), LFO plus wow and flutter, reverse (two crossfaded readers), multi-tap, ping-pong, crossfeed, diffusion all-passes, saturation, low/high cut and a soft limiter in the feedback path, freeze, ducking |
| Chorus | up to 6 modulated voices; chorus, ensemble (slow + fast LFO), dimension (cross-mix), wide (Haas) |
| Phaser/Flanger | 2–12 first-order all-pass stages with feedback; positive or negative (jet) flanger |
| Saturation | 6 shapers, 1×/2×/4× polyphase half-band oversampling, bias, DC blocker, tilt tone |
| Granular | 4 s stereo buffer, 24 grains, Hann windows, pitch/position/size randomisation, feedback, freeze |
| Spectral FX | same STFT engine: freeze, pitch shift, frequency shift, blur, feedback, morph (live ↔ frozen) |
| Spatial | width, mid/side balance, rotation, auto movement, mono-bass crossover, balance |

Routing modes: Reverb > Delay, Delay > Reverb, Parallel, reverb wet → delay input, and
delay wet → reverb input. Cross-feeds use the previous sub-block and are attenuated.
**Infinite Texture** raises the reverb decay and mix and the delay feedback and
modulation, then freezes the spectral FX after a chord has been held for 1.2 s, with
slow evolving shift and blur.

## 8. CPU and memory strategy

* Disabled engines, the core, and each effect are skipped entirely; FFTs run only in
  modes that need them.
* Wavetables are immutable and shared. All buffers are preallocated, and `process()`
  makes no heap allocation and takes no lock.
* Control-rate modulation runs at sr/32. Matrix slots with no source, no destination or
  zero amount are skipped.
* Measured worst case: everything enabled, 8 voices × 8 supersaw layers (= 1344 saws),
  hybrid core, all 8 effects. That costs about 21–36 % of one core in real time at 48 kHz
  on the CI container. See TESTING_REPORT.md.
* SIMD: the resonator modes (structure-of-arrays) and the supersaw stacks (8 branch-free lanes) auto-vectorise with SSE4.2 (x86-64-v2 baseline), AVX2 with `STOCH_NATIVE_ARCH=ON`, and NEON on ARM. Silent oscillators, sub and noise are skipped. Measured gain: about 2× overall versus `-O2` scalar; the per-module table is in TESTING_REPORT.md.
