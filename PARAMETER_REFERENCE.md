# STOCH Parameter Reference

Generated from `Source/core/Params.cpp` (single source of truth) by `stoch_core_tests --params-md`.
All 1369 parameters are host-automatable. Values are native units; choice lists in brackets.

## Noise 1

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n1_on` | N1 On | bool | off / on | off |  |
| `n1_level` | N1 Level | float | 0 … 1  | 0.6 |  |
| `n1_pan` | N1 Pan | float | -1 … 1  | 0 |  |
| `n1_width` | N1 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n1_tune` | N1 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n1_density` | N1 Density | float | 0 … 1  | 1 | Event / sample density |
| `n1_color` | N1 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n1_modamt` | N1 Mod Amount | float | 0 … 1  | 0 |  |
| `n1_modrate` | N1 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n1_envamt` | N1 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n1_seed` | N1 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n1_mute` | N1 Mute | bool | off / on | off |  |
| `n1_solo` | N1 Solo | bool | off / on | off |  |
| `n1_route` | N1 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n1_send` | N1 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise 2

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n2_on` | N2 On | bool | off / on | off |  |
| `n2_level` | N2 Level | float | 0 … 1  | 0.6 |  |
| `n2_pan` | N2 Pan | float | -1 … 1  | 0 |  |
| `n2_width` | N2 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n2_tune` | N2 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n2_density` | N2 Density | float | 0 … 1  | 1 | Event / sample density |
| `n2_color` | N2 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n2_modamt` | N2 Mod Amount | float | 0 … 1  | 0 |  |
| `n2_modrate` | N2 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n2_envamt` | N2 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n2_seed` | N2 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n2_mute` | N2 Mute | bool | off / on | off |  |
| `n2_solo` | N2 Solo | bool | off / on | off |  |
| `n2_route` | N2 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n2_send` | N2 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise 3

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n3_on` | N3 On | bool | off / on | off |  |
| `n3_level` | N3 Level | float | 0 … 1  | 0.6 |  |
| `n3_pan` | N3 Pan | float | -1 … 1  | 0 |  |
| `n3_width` | N3 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n3_tune` | N3 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n3_density` | N3 Density | float | 0 … 1  | 1 | Event / sample density |
| `n3_color` | N3 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n3_modamt` | N3 Mod Amount | float | 0 … 1  | 0 |  |
| `n3_modrate` | N3 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n3_envamt` | N3 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n3_seed` | N3 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n3_mute` | N3 Mute | bool | off / on | off |  |
| `n3_solo` | N3 Solo | bool | off / on | off |  |
| `n3_route` | N3 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n3_send` | N3 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise 4

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n4_on` | N4 On | bool | off / on | off |  |
| `n4_level` | N4 Level | float | 0 … 1  | 0.6 |  |
| `n4_pan` | N4 Pan | float | -1 … 1  | 0 |  |
| `n4_width` | N4 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n4_tune` | N4 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n4_density` | N4 Density | float | 0 … 1  | 1 | Event / sample density |
| `n4_color` | N4 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n4_modamt` | N4 Mod Amount | float | 0 … 1  | 0 |  |
| `n4_modrate` | N4 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n4_envamt` | N4 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n4_seed` | N4 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n4_mute` | N4 Mute | bool | off / on | off |  |
| `n4_solo` | N4 Solo | bool | off / on | off |  |
| `n4_route` | N4 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n4_send` | N4 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise 5

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n5_on` | N5 On | bool | off / on | off |  |
| `n5_level` | N5 Level | float | 0 … 1  | 0.6 |  |
| `n5_pan` | N5 Pan | float | -1 … 1  | 0 |  |
| `n5_width` | N5 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n5_tune` | N5 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n5_density` | N5 Density | float | 0 … 1  | 1 | Event / sample density |
| `n5_color` | N5 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n5_modamt` | N5 Mod Amount | float | 0 … 1  | 0 |  |
| `n5_modrate` | N5 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n5_envamt` | N5 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n5_seed` | N5 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n5_mute` | N5 Mute | bool | off / on | off |  |
| `n5_solo` | N5 Solo | bool | off / on | off |  |
| `n5_route` | N5 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n5_send` | N5 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise 6

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n6_on` | N6 On | bool | off / on | off |  |
| `n6_level` | N6 Level | float | 0 … 1  | 0.6 |  |
| `n6_pan` | N6 Pan | float | -1 … 1  | 0 |  |
| `n6_width` | N6 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n6_tune` | N6 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n6_density` | N6 Density | float | 0 … 1  | 1 | Event / sample density |
| `n6_color` | N6 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n6_modamt` | N6 Mod Amount | float | 0 … 1  | 0 |  |
| `n6_modrate` | N6 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n6_envamt` | N6 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n6_seed` | N6 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n6_mute` | N6 Mute | bool | off / on | off |  |
| `n6_solo` | N6 Solo | bool | off / on | off |  |
| `n6_route` | N6 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n6_send` | N6 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise 7

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n7_on` | N7 On | bool | off / on | off |  |
| `n7_level` | N7 Level | float | 0 … 1  | 0.6 |  |
| `n7_pan` | N7 Pan | float | -1 … 1  | 0 |  |
| `n7_width` | N7 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n7_tune` | N7 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n7_density` | N7 Density | float | 0 … 1  | 1 | Event / sample density |
| `n7_color` | N7 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n7_modamt` | N7 Mod Amount | float | 0 … 1  | 0 |  |
| `n7_modrate` | N7 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n7_envamt` | N7 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n7_seed` | N7 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n7_mute` | N7 Mute | bool | off / on | off |  |
| `n7_solo` | N7 Solo | bool | off / on | off |  |
| `n7_route` | N7 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n7_send` | N7 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise 8

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `n8_on` | N8 On | bool | off / on | off |  |
| `n8_level` | N8 Level | float | 0 … 1  | 0.6 |  |
| `n8_pan` | N8 Pan | float | -1 … 1  | 0 |  |
| `n8_width` | N8 Width | float | 0 … 1  | 0.6 | Stereo width (decorrelated L/R generators) |
| `n8_tune` | N8 Tune | float | -48 … 48 st | 0 | Spectral pivot / base pitch (tonal engines track MIDI) |
| `n8_density` | N8 Density | float | 0 … 1  | 1 | Event / sample density |
| `n8_color` | N8 Color | float | -1 … 1  | 0 | Spectral coloration |
| `n8_modamt` | N8 Mod Amount | float | 0 … 1  | 0 |  |
| `n8_modrate` | N8 Mod Rate | float | 0.01 … 20 Hz | 0.3 |  |
| `n8_envamt` | N8 Env Amount | float | 0 … 1  | 1 | 0 = drone, 1 = gated by the noise envelope |
| `n8_seed` | N8 Seed | int | 0 … 999  | 0 | 0 = free running, >0 = deterministic, reseeded per note |
| `n8_mute` | N8 Mute | bool | off / on | off |  |
| `n8_solo` | N8 Solo | bool | off / on | off |  |
| `n8_route` | N8 Output | choice | [A+B, A, B, Direct, Core] | A+B | A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send |
| `n8_send` | N8 Spectral Send | float | 0 … 1  | 0 | Send into the Spectral / Resonator core |

## Noise Env

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `nenv_a` | Noise Env Attack | float | 0.001 … 20 s | 0.01 |  |
| `nenv_d` | Noise Env Decay | float | 0.001 … 20 s | 0.4 |  |
| `nenv_s` | Noise Env Sustain | float | 0 … 1  | 0.8 |  |
| `nenv_r` | Noise Env Release | float | 0.001 … 30 s | 0.8 |  |

## Engine 9

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `s_on` | Synth On | bool | off / on | on |  |
| `s_level` | Synth Level | float | 0 … 1  | 0.7 |  |
| `s_pan` | Synth Pan | float | -1 … 1  | 0 |  |
| `s_route` | Synth Output | choice | [A+B, A, B, Direct, Core] | Direct |  |
| `s_send` | Synth Spectral Send | float | 0 … 1  | 0 |  |
| `s_oscmode` | Osc Mode | choice | [Analog, Wavetable, Supersaw] | Analog |  |
| `s_wtbank` | Wavetable Bank | choice | [Basic, Harmonic, Vocal, Bell, Digital, Organic] | Basic |  |
| `s_wtpos` | WT Position | float | 0 … 1  | 0 |  |
| `s_sync` | Hard Sync | bool | off / on | off | Osc 2 and 3 hard-synced to Osc 1 |
| `s_fm` | FM Amount | float | 0 … 1  | 0 | Osc 1 phase-modulates Osc 2 |
| `s_sub` | Sub Level | float | 0 … 1  | 0 |  |
| `s_suboct` | Sub Octave | choice | [-1 Oct, -2 Oct] | -1 Oct |  |
| `s_noise` | Noise Osc | float | 0 … 1  | 0 |  |
| `s_ssdetune` | Supersaw Detune | float | 0 … 1  | 0.35 |  |
| `s_ssmix` | Supersaw Mix | float | 0 … 1  | 0.7 | Side saws vs. centre saw |
| `s_o1wave` | Osc 1 Wave | choice | [Sine, Triangle, Saw, Square, Pulse, Wavetable] | Saw |  |
| `s_o1coarse` | Osc 1 Coarse | int | -24 … 24  | 0 |  |
| `s_o1fine` | Osc 1 Fine | float | -100 … 100 ct | 0 |  |
| `s_o1level` | Osc 1 Level | float | 0 … 1  | 0.8 |  |
| `s_o1pw` | Osc 1 Pulse Width | float | 0.05 … 0.95  | 0.5 |  |
| `s_o2wave` | Osc 2 Wave | choice | [Sine, Triangle, Saw, Square, Pulse, Wavetable] | Saw |  |
| `s_o2coarse` | Osc 2 Coarse | int | -24 … 24  | 0 |  |
| `s_o2fine` | Osc 2 Fine | float | -100 … 100 ct | 7 |  |
| `s_o2level` | Osc 2 Level | float | 0 … 1  | 0.6 |  |
| `s_o2pw` | Osc 2 Pulse Width | float | 0.05 … 0.95  | 0.5 |  |
| `s_o3wave` | Osc 3 Wave | choice | [Sine, Triangle, Saw, Square, Pulse, Wavetable] | Saw |  |
| `s_o3coarse` | Osc 3 Coarse | int | -24 … 24  | -12 |  |
| `s_o3fine` | Osc 3 Fine | float | -100 … 100 ct | 0 |  |
| `s_o3level` | Osc 3 Level | float | 0 … 1  | 0 |  |
| `s_o3pw` | Osc 3 Pulse Width | float | 0.05 … 0.95  | 0.5 |  |
| `s_voicemode` | Voice Mode | choice | [Poly, Mono, Mono Legato, Unison, Unison Legato] | Poly |  |
| `s_univoices` | Unison Layers | int | 2 … 8  | 4 | Oscillator layers per note (not polyphony) |
| `s_unidetune` | Unison Detune | float | 0 … 1  | 0.25 |  |
| `s_unispread` | Unison Spread | float | 0 … 1  | 0.7 |  |
| `s_unicenter` | Centre Voice | float | 0 … 1  | 0.5 |  |
| `s_glideon` | Glide On | bool | off / on | off |  |
| `s_glidetime` | Glide Time | float | 0.001 … 5 s | 0.12 |  |
| `s_glidecurve` | Glide Curve | choice | [Linear, Exponential] | Exponential |  |
| `s_glidemode` | Glide Mode | choice | [Const Time, Const Rate] | Const Time |  |
| `s_glidelegato` | Fingered Glide | bool | off / on | off | Glide only when notes overlap |
| `s_gliderange` | Glide Range | float | 1 … 48 st | 48 |  |
| `s_flttype` | Filter Type | choice | [Ladder LP, LP 12, LP 24, HP, BP, Notch] | Ladder LP |  |
| `s_cutoff` | Cutoff | float | 20 … 20000 Hz | 8000 |  |
| `s_res` | Resonance | float | 0 … 1  | 0.15 |  |
| `s_drive` | Drive | float | 0 … 1  | 0.1 |  |
| `s_keytrk` | Key Track | float | 0 … 1  | 0.3 |  |
| `s_fltenv` | Filter Env Amt | float | -1 … 1  | 0.25 |  |
| `s_e1a` | Env 1 Amp Attack | float | 0.001 … 20 s | 0.005 |  |
| `s_e1d` | Env 1 Amp Decay | float | 0.001 … 20 s | 0.5 |  |
| `s_e1s` | Env 1 Amp Sustain | float | 0 … 1  | 0.85 |  |
| `s_e1r` | Env 1 Amp Release | float | 0.001 … 30 s | 0.35 |  |
| `s_e1x` | Env 1 Amp Velocity | float | 0 … 1  | 0.5 |  |
| `s_e2a` | Env 2 Filter Attack | float | 0.001 … 20 s | 0.01 |  |
| `s_e2d` | Env 2 Filter Decay | float | 0.001 … 20 s | 0.5 |  |
| `s_e2s` | Env 2 Filter Sustain | float | 0 … 1  | 0.3 |  |
| `s_e2r` | Env 2 Filter Release | float | 0.001 … 30 s | 0.5 |  |
| `s_e2x` | Env 2 Filter Velocity | float | 0 … 1  | 0.5 |  |
| `s_e3a` | Env 3 Pitch Attack | float | 0.001 … 20 s | 0.01 |  |
| `s_e3d` | Env 3 Pitch Decay | float | 0.001 … 20 s | 0.5 |  |
| `s_e3s` | Env 3 Pitch Sustain | float | 0 … 1  | 0.3 |  |
| `s_e3r` | Env 3 Pitch Release | float | 0.001 … 30 s | 0.5 |  |
| `s_e3x` | Env 3 Pitch Pitch Amount | float | -48 … 48 st | 0 |  |
| `s_e4a` | Env 4 Mod Attack | float | 0.001 … 20 s | 0.01 |  |
| `s_e4d` | Env 4 Mod Decay | float | 0.001 … 20 s | 0.5 |  |
| `s_e4s` | Env 4 Mod Sustain | float | 0 … 1  | 0.3 |  |
| `s_e4r` | Env 4 Mod Release | float | 0.001 … 30 s | 0.5 |  |
| `s_e4x` | Env 4 Mod Amount | float | 0 … 1  | 1 |  |
| `s_drift` | Organic Drift | float | 0 … 1  | 0.15 | Analog-style pitch / phase instability |
| `s_phaserand` | Phase Random | float | 0 … 1  | 0 |  |
| `s_evolve` | Evolve | float | 0 … 1  | 0 | Slow evolving harmonics (WT / PW drift) without MIDI |
| `s_evolverate` | Evolve Rate | float | 0.01 … 2 Hz | 0.08 |  |
| `s_bendrange` | Pitch Bend Range | int | 1 … 48  | 2 |  |

## Engine 9 LFO

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `s_l1_on` | LFO 1 On | bool | off / on | off |  |
| `s_l1_rate` | LFO 1 Rate | float | 0.01 … 40 Hz | 1 | Free-running frequency |
| `s_l1_sync` | LFO 1 Sync | bool | off / on | off | Lock to host tempo |
| `s_l1_div` | LFO 1 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `s_l1_depth` | LFO 1 Depth | float | 0 … 1  | 1 |  |
| `s_l1_phase` | LFO 1 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `s_l1_fade` | LFO 1 Fade In | float | 0 … 10 s | 0 |  |
| `s_l1_delay` | LFO 1 Delay | float | 0 … 10 s | 0 |  |
| `s_l1_offset` | LFO 1 Offset | float | -1 … 1  | 0 |  |
| `s_l1_wave` | LFO 1 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `s_l1_bipolar` | LFO 1 Bipolar | bool | off / on | on |  |
| `s_l1_trig` | LFO 1 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `s_l1_u1` | LFO 1 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `s_l1_u2` | LFO 1 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l1_u3` | LFO 1 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l1_u4` | LFO 1 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l1_u5` | LFO 1 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `s_l1_u6` | LFO 1 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l1_u7` | LFO 1 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l1_u8` | LFO 1 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l1_u9` | LFO 1 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `s_l1_u10` | LFO 1 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l1_u11` | LFO 1 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l1_u12` | LFO 1 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `s_l1_u13` | LFO 1 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `s_l1_u14` | LFO 1 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `s_l1_u15` | LFO 1 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l1_u16` | LFO 1 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l2_on` | LFO 2 On | bool | off / on | off |  |
| `s_l2_rate` | LFO 2 Rate | float | 0.01 … 40 Hz | 1.7 | Free-running frequency |
| `s_l2_sync` | LFO 2 Sync | bool | off / on | off | Lock to host tempo |
| `s_l2_div` | LFO 2 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `s_l2_depth` | LFO 2 Depth | float | 0 … 1  | 1 |  |
| `s_l2_phase` | LFO 2 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `s_l2_fade` | LFO 2 Fade In | float | 0 … 10 s | 0 |  |
| `s_l2_delay` | LFO 2 Delay | float | 0 … 10 s | 0 |  |
| `s_l2_offset` | LFO 2 Offset | float | -1 … 1  | 0 |  |
| `s_l2_wave` | LFO 2 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `s_l2_bipolar` | LFO 2 Bipolar | bool | off / on | on |  |
| `s_l2_trig` | LFO 2 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `s_l2_u1` | LFO 2 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `s_l2_u2` | LFO 2 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l2_u3` | LFO 2 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l2_u4` | LFO 2 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l2_u5` | LFO 2 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `s_l2_u6` | LFO 2 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l2_u7` | LFO 2 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l2_u8` | LFO 2 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l2_u9` | LFO 2 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `s_l2_u10` | LFO 2 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l2_u11` | LFO 2 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l2_u12` | LFO 2 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `s_l2_u13` | LFO 2 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `s_l2_u14` | LFO 2 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `s_l2_u15` | LFO 2 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l2_u16` | LFO 2 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l3_on` | LFO 3 On | bool | off / on | off |  |
| `s_l3_rate` | LFO 3 Rate | float | 0.01 … 40 Hz | 2.4 | Free-running frequency |
| `s_l3_sync` | LFO 3 Sync | bool | off / on | off | Lock to host tempo |
| `s_l3_div` | LFO 3 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `s_l3_depth` | LFO 3 Depth | float | 0 … 1  | 1 |  |
| `s_l3_phase` | LFO 3 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `s_l3_fade` | LFO 3 Fade In | float | 0 … 10 s | 0 |  |
| `s_l3_delay` | LFO 3 Delay | float | 0 … 10 s | 0 |  |
| `s_l3_offset` | LFO 3 Offset | float | -1 … 1  | 0 |  |
| `s_l3_wave` | LFO 3 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `s_l3_bipolar` | LFO 3 Bipolar | bool | off / on | on |  |
| `s_l3_trig` | LFO 3 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `s_l3_u1` | LFO 3 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `s_l3_u2` | LFO 3 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l3_u3` | LFO 3 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l3_u4` | LFO 3 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l3_u5` | LFO 3 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `s_l3_u6` | LFO 3 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l3_u7` | LFO 3 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l3_u8` | LFO 3 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l3_u9` | LFO 3 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `s_l3_u10` | LFO 3 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l3_u11` | LFO 3 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l3_u12` | LFO 3 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `s_l3_u13` | LFO 3 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `s_l3_u14` | LFO 3 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `s_l3_u15` | LFO 3 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l3_u16` | LFO 3 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l4_on` | LFO 4 On | bool | off / on | off |  |
| `s_l4_rate` | LFO 4 Rate | float | 0.01 … 40 Hz | 3.1 | Free-running frequency |
| `s_l4_sync` | LFO 4 Sync | bool | off / on | off | Lock to host tempo |
| `s_l4_div` | LFO 4 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `s_l4_depth` | LFO 4 Depth | float | 0 … 1  | 1 |  |
| `s_l4_phase` | LFO 4 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `s_l4_fade` | LFO 4 Fade In | float | 0 … 10 s | 0 |  |
| `s_l4_delay` | LFO 4 Delay | float | 0 … 10 s | 0 |  |
| `s_l4_offset` | LFO 4 Offset | float | -1 … 1  | 0 |  |
| `s_l4_wave` | LFO 4 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `s_l4_bipolar` | LFO 4 Bipolar | bool | off / on | on |  |
| `s_l4_trig` | LFO 4 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `s_l4_u1` | LFO 4 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `s_l4_u2` | LFO 4 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l4_u3` | LFO 4 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l4_u4` | LFO 4 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l4_u5` | LFO 4 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `s_l4_u6` | LFO 4 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l4_u7` | LFO 4 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l4_u8` | LFO 4 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l4_u9` | LFO 4 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `s_l4_u10` | LFO 4 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l4_u11` | LFO 4 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l4_u12` | LFO 4 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `s_l4_u13` | LFO 4 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `s_l4_u14` | LFO 4 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `s_l4_u15` | LFO 4 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l4_u16` | LFO 4 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l5_on` | LFO 5 On | bool | off / on | off |  |
| `s_l5_rate` | LFO 5 Rate | float | 0.01 … 40 Hz | 3.8 | Free-running frequency |
| `s_l5_sync` | LFO 5 Sync | bool | off / on | off | Lock to host tempo |
| `s_l5_div` | LFO 5 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `s_l5_depth` | LFO 5 Depth | float | 0 … 1  | 1 |  |
| `s_l5_phase` | LFO 5 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `s_l5_fade` | LFO 5 Fade In | float | 0 … 10 s | 0 |  |
| `s_l5_delay` | LFO 5 Delay | float | 0 … 10 s | 0 |  |
| `s_l5_offset` | LFO 5 Offset | float | -1 … 1  | 0 |  |
| `s_l5_wave` | LFO 5 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `s_l5_bipolar` | LFO 5 Bipolar | bool | off / on | on |  |
| `s_l5_trig` | LFO 5 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `s_l5_u1` | LFO 5 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `s_l5_u2` | LFO 5 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l5_u3` | LFO 5 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l5_u4` | LFO 5 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l5_u5` | LFO 5 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `s_l5_u6` | LFO 5 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l5_u7` | LFO 5 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l5_u8` | LFO 5 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l5_u9` | LFO 5 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `s_l5_u10` | LFO 5 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l5_u11` | LFO 5 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l5_u12` | LFO 5 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `s_l5_u13` | LFO 5 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `s_l5_u14` | LFO 5 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `s_l5_u15` | LFO 5 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l5_u16` | LFO 5 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l6_on` | LFO 6 On | bool | off / on | off |  |
| `s_l6_rate` | LFO 6 Rate | float | 0.01 … 40 Hz | 4.5 | Free-running frequency |
| `s_l6_sync` | LFO 6 Sync | bool | off / on | off | Lock to host tempo |
| `s_l6_div` | LFO 6 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `s_l6_depth` | LFO 6 Depth | float | 0 … 1  | 1 |  |
| `s_l6_phase` | LFO 6 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `s_l6_fade` | LFO 6 Fade In | float | 0 … 10 s | 0 |  |
| `s_l6_delay` | LFO 6 Delay | float | 0 … 10 s | 0 |  |
| `s_l6_offset` | LFO 6 Offset | float | -1 … 1  | 0 |  |
| `s_l6_wave` | LFO 6 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `s_l6_bipolar` | LFO 6 Bipolar | bool | off / on | on |  |
| `s_l6_trig` | LFO 6 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `s_l6_u1` | LFO 6 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `s_l6_u2` | LFO 6 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l6_u3` | LFO 6 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l6_u4` | LFO 6 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l6_u5` | LFO 6 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `s_l6_u6` | LFO 6 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `s_l6_u7` | LFO 6 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `s_l6_u8` | LFO 6 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `s_l6_u9` | LFO 6 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `s_l6_u10` | LFO 6 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `s_l6_u11` | LFO 6 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l6_u12` | LFO 6 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `s_l6_u13` | LFO 6 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `s_l6_u14` | LFO 6 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `s_l6_u15` | LFO 6 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `s_l6_u16` | LFO 6 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |

## Synth Mod

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `sm1_on` | Synth Mod 1 On | bool | off / on | on |  |
| `sm1_src` | Synth Mod 1 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm1_dst` | Synth Mod 1 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm1_amt` | Synth Mod 1 Amount | float | -1 … 1  | 0 |  |
| `sm1_pol` | Synth Mod 1 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm1_curve` | Synth Mod 1 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm2_on` | Synth Mod 2 On | bool | off / on | on |  |
| `sm2_src` | Synth Mod 2 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm2_dst` | Synth Mod 2 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm2_amt` | Synth Mod 2 Amount | float | -1 … 1  | 0 |  |
| `sm2_pol` | Synth Mod 2 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm2_curve` | Synth Mod 2 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm3_on` | Synth Mod 3 On | bool | off / on | on |  |
| `sm3_src` | Synth Mod 3 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm3_dst` | Synth Mod 3 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm3_amt` | Synth Mod 3 Amount | float | -1 … 1  | 0 |  |
| `sm3_pol` | Synth Mod 3 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm3_curve` | Synth Mod 3 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm4_on` | Synth Mod 4 On | bool | off / on | on |  |
| `sm4_src` | Synth Mod 4 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm4_dst` | Synth Mod 4 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm4_amt` | Synth Mod 4 Amount | float | -1 … 1  | 0 |  |
| `sm4_pol` | Synth Mod 4 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm4_curve` | Synth Mod 4 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm5_on` | Synth Mod 5 On | bool | off / on | on |  |
| `sm5_src` | Synth Mod 5 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm5_dst` | Synth Mod 5 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm5_amt` | Synth Mod 5 Amount | float | -1 … 1  | 0 |  |
| `sm5_pol` | Synth Mod 5 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm5_curve` | Synth Mod 5 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm6_on` | Synth Mod 6 On | bool | off / on | on |  |
| `sm6_src` | Synth Mod 6 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm6_dst` | Synth Mod 6 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm6_amt` | Synth Mod 6 Amount | float | -1 … 1  | 0 |  |
| `sm6_pol` | Synth Mod 6 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm6_curve` | Synth Mod 6 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm7_on` | Synth Mod 7 On | bool | off / on | on |  |
| `sm7_src` | Synth Mod 7 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm7_dst` | Synth Mod 7 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm7_amt` | Synth Mod 7 Amount | float | -1 … 1  | 0 |  |
| `sm7_pol` | Synth Mod 7 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm7_curve` | Synth Mod 7 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm8_on` | Synth Mod 8 On | bool | off / on | on |  |
| `sm8_src` | Synth Mod 8 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm8_dst` | Synth Mod 8 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm8_amt` | Synth Mod 8 Amount | float | -1 … 1  | 0 |  |
| `sm8_pol` | Synth Mod 8 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm8_curve` | Synth Mod 8 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm9_on` | Synth Mod 9 On | bool | off / on | on |  |
| `sm9_src` | Synth Mod 9 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm9_dst` | Synth Mod 9 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm9_amt` | Synth Mod 9 Amount | float | -1 … 1  | 0 |  |
| `sm9_pol` | Synth Mod 9 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm9_curve` | Synth Mod 9 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm10_on` | Synth Mod 10 On | bool | off / on | on |  |
| `sm10_src` | Synth Mod 10 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm10_dst` | Synth Mod 10 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm10_amt` | Synth Mod 10 Amount | float | -1 … 1  | 0 |  |
| `sm10_pol` | Synth Mod 10 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm10_curve` | Synth Mod 10 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm11_on` | Synth Mod 11 On | bool | off / on | on |  |
| `sm11_src` | Synth Mod 11 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm11_dst` | Synth Mod 11 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm11_amt` | Synth Mod 11 Amount | float | -1 … 1  | 0 |  |
| `sm11_pol` | Synth Mod 11 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm11_curve` | Synth Mod 11 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm12_on` | Synth Mod 12 On | bool | off / on | on |  |
| `sm12_src` | Synth Mod 12 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm12_dst` | Synth Mod 12 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm12_amt` | Synth Mod 12 Amount | float | -1 … 1  | 0 |  |
| `sm12_pol` | Synth Mod 12 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm12_curve` | Synth Mod 12 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm13_on` | Synth Mod 13 On | bool | off / on | on |  |
| `sm13_src` | Synth Mod 13 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm13_dst` | Synth Mod 13 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm13_amt` | Synth Mod 13 Amount | float | -1 … 1  | 0 |  |
| `sm13_pol` | Synth Mod 13 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm13_curve` | Synth Mod 13 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm14_on` | Synth Mod 14 On | bool | off / on | on |  |
| `sm14_src` | Synth Mod 14 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm14_dst` | Synth Mod 14 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm14_amt` | Synth Mod 14 Amount | float | -1 … 1  | 0 |  |
| `sm14_pol` | Synth Mod 14 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm14_curve` | Synth Mod 14 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm15_on` | Synth Mod 15 On | bool | off / on | on |  |
| `sm15_src` | Synth Mod 15 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm15_dst` | Synth Mod 15 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm15_amt` | Synth Mod 15 Amount | float | -1 … 1  | 0 |  |
| `sm15_pol` | Synth Mod 15 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm15_curve` | Synth Mod 15 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm16_on` | Synth Mod 16 On | bool | off / on | on |  |
| `sm16_src` | Synth Mod 16 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm16_dst` | Synth Mod 16 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm16_amt` | Synth Mod 16 Amount | float | -1 … 1  | 0 |  |
| `sm16_pol` | Synth Mod 16 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm16_curve` | Synth Mod 16 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm17_on` | Synth Mod 17 On | bool | off / on | on |  |
| `sm17_src` | Synth Mod 17 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm17_dst` | Synth Mod 17 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm17_amt` | Synth Mod 17 Amount | float | -1 … 1  | 0 |  |
| `sm17_pol` | Synth Mod 17 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm17_curve` | Synth Mod 17 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm18_on` | Synth Mod 18 On | bool | off / on | on |  |
| `sm18_src` | Synth Mod 18 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm18_dst` | Synth Mod 18 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm18_amt` | Synth Mod 18 Amount | float | -1 … 1  | 0 |  |
| `sm18_pol` | Synth Mod 18 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm18_curve` | Synth Mod 18 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm19_on` | Synth Mod 19 On | bool | off / on | on |  |
| `sm19_src` | Synth Mod 19 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm19_dst` | Synth Mod 19 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm19_amt` | Synth Mod 19 Amount | float | -1 … 1  | 0 |  |
| `sm19_pol` | Synth Mod 19 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm19_curve` | Synth Mod 19 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm20_on` | Synth Mod 20 On | bool | off / on | on |  |
| `sm20_src` | Synth Mod 20 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm20_dst` | Synth Mod 20 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm20_amt` | Synth Mod 20 Amount | float | -1 … 1  | 0 |  |
| `sm20_pol` | Synth Mod 20 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm20_curve` | Synth Mod 20 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm21_on` | Synth Mod 21 On | bool | off / on | on |  |
| `sm21_src` | Synth Mod 21 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm21_dst` | Synth Mod 21 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm21_amt` | Synth Mod 21 Amount | float | -1 … 1  | 0 |  |
| `sm21_pol` | Synth Mod 21 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm21_curve` | Synth Mod 21 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm22_on` | Synth Mod 22 On | bool | off / on | on |  |
| `sm22_src` | Synth Mod 22 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm22_dst` | Synth Mod 22 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm22_amt` | Synth Mod 22 Amount | float | -1 … 1  | 0 |  |
| `sm22_pol` | Synth Mod 22 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm22_curve` | Synth Mod 22 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm23_on` | Synth Mod 23 On | bool | off / on | on |  |
| `sm23_src` | Synth Mod 23 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm23_dst` | Synth Mod 23 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm23_amt` | Synth Mod 23 Amount | float | -1 … 1  | 0 |  |
| `sm23_pol` | Synth Mod 23 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm23_curve` | Synth Mod 23 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm24_on` | Synth Mod 24 On | bool | off / on | on |  |
| `sm24_src` | Synth Mod 24 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm24_dst` | Synth Mod 24 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm24_amt` | Synth Mod 24 Amount | float | -1 … 1  | 0 |  |
| `sm24_pol` | Synth Mod 24 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm24_curve` | Synth Mod 24 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm25_on` | Synth Mod 25 On | bool | off / on | on |  |
| `sm25_src` | Synth Mod 25 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm25_dst` | Synth Mod 25 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm25_amt` | Synth Mod 25 Amount | float | -1 … 1  | 0 |  |
| `sm25_pol` | Synth Mod 25 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm25_curve` | Synth Mod 25 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm26_on` | Synth Mod 26 On | bool | off / on | on |  |
| `sm26_src` | Synth Mod 26 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm26_dst` | Synth Mod 26 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm26_amt` | Synth Mod 26 Amount | float | -1 … 1  | 0 |  |
| `sm26_pol` | Synth Mod 26 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm26_curve` | Synth Mod 26 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm27_on` | Synth Mod 27 On | bool | off / on | on |  |
| `sm27_src` | Synth Mod 27 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm27_dst` | Synth Mod 27 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm27_amt` | Synth Mod 27 Amount | float | -1 … 1  | 0 |  |
| `sm27_pol` | Synth Mod 27 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm27_curve` | Synth Mod 27 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm28_on` | Synth Mod 28 On | bool | off / on | on |  |
| `sm28_src` | Synth Mod 28 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm28_dst` | Synth Mod 28 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm28_amt` | Synth Mod 28 Amount | float | -1 … 1  | 0 |  |
| `sm28_pol` | Synth Mod 28 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm28_curve` | Synth Mod 28 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm29_on` | Synth Mod 29 On | bool | off / on | on |  |
| `sm29_src` | Synth Mod 29 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm29_dst` | Synth Mod 29 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm29_amt` | Synth Mod 29 Amount | float | -1 … 1  | 0 |  |
| `sm29_pol` | Synth Mod 29 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm29_curve` | Synth Mod 29 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm30_on` | Synth Mod 30 On | bool | off / on | on |  |
| `sm30_src` | Synth Mod 30 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm30_dst` | Synth Mod 30 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm30_amt` | Synth Mod 30 Amount | float | -1 … 1  | 0 |  |
| `sm30_pol` | Synth Mod 30 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm30_curve` | Synth Mod 30 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm31_on` | Synth Mod 31 On | bool | off / on | on |  |
| `sm31_src` | Synth Mod 31 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm31_dst` | Synth Mod 31 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm31_amt` | Synth Mod 31 Amount | float | -1 … 1  | 0 |  |
| `sm31_pol` | Synth Mod 31 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm31_curve` | Synth Mod 31 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `sm32_on` | Synth Mod 32 On | bool | off / on | on |  |
| `sm32_src` | Synth Mod 32 Source | choice | [None, Env 1 Amp, Env 2 Filter, Env 3 Pitch, Env 4 Mod, LFO 1, LFO 2, LFO 3, LFO 4, LFO 5, LFO 6, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random/Voice, Random/Note, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `sm32_dst` | Synth Mod 32 Destination | choice | [None, Pitch (all), Osc 1 Pitch, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Pulse Width, WT Position, Osc 1 Level, Osc 2 Level, Osc 3 Level, Filter Cutoff, Filter Res, Amplifier, Pan, Stereo Width, FM Amount, Filter Drive, Sub Level, Noise Level, Spectral Send, LFO 1 Rate] | None |  |
| `sm32_amt` | Synth Mod 32 Amount | float | -1 … 1  | 0 |  |
| `sm32_pol` | Synth Mod 32 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `sm32_curve` | Synth Mod 32 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |

## Global LFO

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `g_l1_on` | G-LFO 1 On | bool | off / on | off |  |
| `g_l1_rate` | G-LFO 1 Rate | float | 0.01 … 40 Hz | 0.2 | Free-running frequency |
| `g_l1_sync` | G-LFO 1 Sync | bool | off / on | off | Lock to host tempo |
| `g_l1_div` | G-LFO 1 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `g_l1_depth` | G-LFO 1 Depth | float | 0 … 1  | 1 |  |
| `g_l1_phase` | G-LFO 1 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `g_l1_fade` | G-LFO 1 Fade In | float | 0 … 10 s | 0 |  |
| `g_l1_delay` | G-LFO 1 Delay | float | 0 … 10 s | 0 |  |
| `g_l1_offset` | G-LFO 1 Offset | float | -1 … 1  | 0 |  |
| `g_l1_wave` | G-LFO 1 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `g_l1_bipolar` | G-LFO 1 Bipolar | bool | off / on | on |  |
| `g_l1_trig` | G-LFO 1 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `g_l1_u1` | G-LFO 1 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `g_l1_u2` | G-LFO 1 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l1_u3` | G-LFO 1 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l1_u4` | G-LFO 1 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l1_u5` | G-LFO 1 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `g_l1_u6` | G-LFO 1 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l1_u7` | G-LFO 1 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l1_u8` | G-LFO 1 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l1_u9` | G-LFO 1 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `g_l1_u10` | G-LFO 1 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `g_l1_u11` | G-LFO 1 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l1_u12` | G-LFO 1 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `g_l1_u13` | G-LFO 1 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `g_l1_u14` | G-LFO 1 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `g_l1_u15` | G-LFO 1 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l1_u16` | G-LFO 1 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `g_l2_on` | G-LFO 2 On | bool | off / on | off |  |
| `g_l2_rate` | G-LFO 2 Rate | float | 0.01 … 40 Hz | 0.5 | Free-running frequency |
| `g_l2_sync` | G-LFO 2 Sync | bool | off / on | off | Lock to host tempo |
| `g_l2_div` | G-LFO 2 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `g_l2_depth` | G-LFO 2 Depth | float | 0 … 1  | 1 |  |
| `g_l2_phase` | G-LFO 2 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `g_l2_fade` | G-LFO 2 Fade In | float | 0 … 10 s | 0 |  |
| `g_l2_delay` | G-LFO 2 Delay | float | 0 … 10 s | 0 |  |
| `g_l2_offset` | G-LFO 2 Offset | float | -1 … 1  | 0 |  |
| `g_l2_wave` | G-LFO 2 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `g_l2_bipolar` | G-LFO 2 Bipolar | bool | off / on | on |  |
| `g_l2_trig` | G-LFO 2 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `g_l2_u1` | G-LFO 2 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `g_l2_u2` | G-LFO 2 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l2_u3` | G-LFO 2 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l2_u4` | G-LFO 2 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l2_u5` | G-LFO 2 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `g_l2_u6` | G-LFO 2 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l2_u7` | G-LFO 2 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l2_u8` | G-LFO 2 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l2_u9` | G-LFO 2 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `g_l2_u10` | G-LFO 2 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `g_l2_u11` | G-LFO 2 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l2_u12` | G-LFO 2 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `g_l2_u13` | G-LFO 2 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `g_l2_u14` | G-LFO 2 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `g_l2_u15` | G-LFO 2 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l2_u16` | G-LFO 2 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `g_l3_on` | G-LFO 3 On | bool | off / on | off |  |
| `g_l3_rate` | G-LFO 3 Rate | float | 0.01 … 40 Hz | 0.8 | Free-running frequency |
| `g_l3_sync` | G-LFO 3 Sync | bool | off / on | off | Lock to host tempo |
| `g_l3_div` | G-LFO 3 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `g_l3_depth` | G-LFO 3 Depth | float | 0 … 1  | 1 |  |
| `g_l3_phase` | G-LFO 3 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `g_l3_fade` | G-LFO 3 Fade In | float | 0 … 10 s | 0 |  |
| `g_l3_delay` | G-LFO 3 Delay | float | 0 … 10 s | 0 |  |
| `g_l3_offset` | G-LFO 3 Offset | float | -1 … 1  | 0 |  |
| `g_l3_wave` | G-LFO 3 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `g_l3_bipolar` | G-LFO 3 Bipolar | bool | off / on | on |  |
| `g_l3_trig` | G-LFO 3 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `g_l3_u1` | G-LFO 3 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `g_l3_u2` | G-LFO 3 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l3_u3` | G-LFO 3 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l3_u4` | G-LFO 3 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l3_u5` | G-LFO 3 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `g_l3_u6` | G-LFO 3 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l3_u7` | G-LFO 3 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l3_u8` | G-LFO 3 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l3_u9` | G-LFO 3 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `g_l3_u10` | G-LFO 3 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `g_l3_u11` | G-LFO 3 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l3_u12` | G-LFO 3 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `g_l3_u13` | G-LFO 3 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `g_l3_u14` | G-LFO 3 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `g_l3_u15` | G-LFO 3 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l3_u16` | G-LFO 3 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `g_l4_on` | G-LFO 4 On | bool | off / on | off |  |
| `g_l4_rate` | G-LFO 4 Rate | float | 0.01 … 40 Hz | 1.1 | Free-running frequency |
| `g_l4_sync` | G-LFO 4 Sync | bool | off / on | off | Lock to host tempo |
| `g_l4_div` | G-LFO 4 Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `g_l4_depth` | G-LFO 4 Depth | float | 0 … 1  | 1 |  |
| `g_l4_phase` | G-LFO 4 Phase | float | 0 … 1  | 0 | Start phase (0-360 degrees) |
| `g_l4_fade` | G-LFO 4 Fade In | float | 0 … 10 s | 0 |  |
| `g_l4_delay` | G-LFO 4 Delay | float | 0 … 10 s | 0 |  |
| `g_l4_offset` | G-LFO 4 Offset | float | -1 … 1  | 0 |  |
| `g_l4_wave` | G-LFO 4 Wave | choice | [Sine, Triangle, Saw Up, Saw Down, Square, Pulse, Random, S&H, Smooth Rnd, User] | Sine |  |
| `g_l4_bipolar` | G-LFO 4 Bipolar | bool | off / on | on |  |
| `g_l4_trig` | G-LFO 4 Trigger | choice | [Free, Retrigger, One Shot] | Free |  |
| `g_l4_u1` | G-LFO 4 User 1 | float | -1 … 1  | 0 | Point of the user-drawn waveform |
| `g_l4_u2` | G-LFO 4 User 2 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l4_u3` | G-LFO 4 User 3 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l4_u4` | G-LFO 4 User 4 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l4_u5` | G-LFO 4 User 5 | float | -1 … 1  | 1 | Point of the user-drawn waveform |
| `g_l4_u6` | G-LFO 4 User 6 | float | -1 … 1  | 0.92388 | Point of the user-drawn waveform |
| `g_l4_u7` | G-LFO 4 User 7 | float | -1 … 1  | 0.707107 | Point of the user-drawn waveform |
| `g_l4_u8` | G-LFO 4 User 8 | float | -1 … 1  | 0.382683 | Point of the user-drawn waveform |
| `g_l4_u9` | G-LFO 4 User 9 | float | -1 … 1  | -8.74228e-08 | Point of the user-drawn waveform |
| `g_l4_u10` | G-LFO 4 User 10 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |
| `g_l4_u11` | G-LFO 4 User 11 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l4_u12` | G-LFO 4 User 12 | float | -1 … 1  | -0.92388 | Point of the user-drawn waveform |
| `g_l4_u13` | G-LFO 4 User 13 | float | -1 … 1  | -1 | Point of the user-drawn waveform |
| `g_l4_u14` | G-LFO 4 User 14 | float | -1 … 1  | -0.923879 | Point of the user-drawn waveform |
| `g_l4_u15` | G-LFO 4 User 15 | float | -1 … 1  | -0.707107 | Point of the user-drawn waveform |
| `g_l4_u16` | G-LFO 4 User 16 | float | -1 … 1  | -0.382683 | Point of the user-drawn waveform |

## Global Env

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `g_e1a` | G-Env 1 Attack | float | 0.001 … 20 s | 0.5 |  |
| `g_e1d` | G-Env 1 Decay | float | 0.001 … 20 s | 1 |  |
| `g_e1s` | G-Env 1 Sustain | float | 0 … 1  | 0.5 |  |
| `g_e1r` | G-Env 1 Release | float | 0.001 … 30 s | 1.5 |  |
| `g_e2a` | G-Env 2 Attack | float | 0.001 … 20 s | 0.5 |  |
| `g_e2d` | G-Env 2 Decay | float | 0.001 … 20 s | 1 |  |
| `g_e2s` | G-Env 2 Sustain | float | 0 … 1  | 0.5 |  |
| `g_e2r` | G-Env 2 Release | float | 0.001 … 30 s | 1.5 |  |
| `g_e3a` | G-Env 3 Attack | float | 0.001 … 20 s | 0.5 |  |
| `g_e3d` | G-Env 3 Decay | float | 0.001 … 20 s | 1 |  |
| `g_e3s` | G-Env 3 Sustain | float | 0 … 1  | 0.5 |  |
| `g_e3r` | G-Env 3 Release | float | 0.001 … 30 s | 1.5 |  |
| `g_e4a` | G-Env 4 Attack | float | 0.001 … 20 s | 0.5 |  |
| `g_e4d` | G-Env 4 Decay | float | 0.001 … 20 s | 1 |  |
| `g_e4s` | G-Env 4 Sustain | float | 0 … 1  | 0.5 |  |
| `g_e4r` | G-Env 4 Release | float | 0.001 … 30 s | 1.5 |  |

## Global Mod

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `gm1_on` | Global Mod 1 On | bool | off / on | on |  |
| `gm1_src` | Global Mod 1 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm1_dst` | Global Mod 1 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm1_amt` | Global Mod 1 Amount | float | -1 … 1  | 0 |  |
| `gm1_pol` | Global Mod 1 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm1_curve` | Global Mod 1 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm2_on` | Global Mod 2 On | bool | off / on | on |  |
| `gm2_src` | Global Mod 2 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm2_dst` | Global Mod 2 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm2_amt` | Global Mod 2 Amount | float | -1 … 1  | 0 |  |
| `gm2_pol` | Global Mod 2 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm2_curve` | Global Mod 2 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm3_on` | Global Mod 3 On | bool | off / on | on |  |
| `gm3_src` | Global Mod 3 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm3_dst` | Global Mod 3 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm3_amt` | Global Mod 3 Amount | float | -1 … 1  | 0 |  |
| `gm3_pol` | Global Mod 3 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm3_curve` | Global Mod 3 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm4_on` | Global Mod 4 On | bool | off / on | on |  |
| `gm4_src` | Global Mod 4 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm4_dst` | Global Mod 4 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm4_amt` | Global Mod 4 Amount | float | -1 … 1  | 0 |  |
| `gm4_pol` | Global Mod 4 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm4_curve` | Global Mod 4 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm5_on` | Global Mod 5 On | bool | off / on | on |  |
| `gm5_src` | Global Mod 5 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm5_dst` | Global Mod 5 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm5_amt` | Global Mod 5 Amount | float | -1 … 1  | 0 |  |
| `gm5_pol` | Global Mod 5 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm5_curve` | Global Mod 5 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm6_on` | Global Mod 6 On | bool | off / on | on |  |
| `gm6_src` | Global Mod 6 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm6_dst` | Global Mod 6 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm6_amt` | Global Mod 6 Amount | float | -1 … 1  | 0 |  |
| `gm6_pol` | Global Mod 6 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm6_curve` | Global Mod 6 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm7_on` | Global Mod 7 On | bool | off / on | on |  |
| `gm7_src` | Global Mod 7 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm7_dst` | Global Mod 7 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm7_amt` | Global Mod 7 Amount | float | -1 … 1  | 0 |  |
| `gm7_pol` | Global Mod 7 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm7_curve` | Global Mod 7 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm8_on` | Global Mod 8 On | bool | off / on | on |  |
| `gm8_src` | Global Mod 8 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm8_dst` | Global Mod 8 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm8_amt` | Global Mod 8 Amount | float | -1 … 1  | 0 |  |
| `gm8_pol` | Global Mod 8 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm8_curve` | Global Mod 8 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm9_on` | Global Mod 9 On | bool | off / on | on |  |
| `gm9_src` | Global Mod 9 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm9_dst` | Global Mod 9 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm9_amt` | Global Mod 9 Amount | float | -1 … 1  | 0 |  |
| `gm9_pol` | Global Mod 9 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm9_curve` | Global Mod 9 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm10_on` | Global Mod 10 On | bool | off / on | on |  |
| `gm10_src` | Global Mod 10 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm10_dst` | Global Mod 10 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm10_amt` | Global Mod 10 Amount | float | -1 … 1  | 0 |  |
| `gm10_pol` | Global Mod 10 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm10_curve` | Global Mod 10 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm11_on` | Global Mod 11 On | bool | off / on | on |  |
| `gm11_src` | Global Mod 11 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm11_dst` | Global Mod 11 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm11_amt` | Global Mod 11 Amount | float | -1 … 1  | 0 |  |
| `gm11_pol` | Global Mod 11 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm11_curve` | Global Mod 11 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm12_on` | Global Mod 12 On | bool | off / on | on |  |
| `gm12_src` | Global Mod 12 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm12_dst` | Global Mod 12 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm12_amt` | Global Mod 12 Amount | float | -1 … 1  | 0 |  |
| `gm12_pol` | Global Mod 12 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm12_curve` | Global Mod 12 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm13_on` | Global Mod 13 On | bool | off / on | on |  |
| `gm13_src` | Global Mod 13 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm13_dst` | Global Mod 13 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm13_amt` | Global Mod 13 Amount | float | -1 … 1  | 0 |  |
| `gm13_pol` | Global Mod 13 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm13_curve` | Global Mod 13 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm14_on` | Global Mod 14 On | bool | off / on | on |  |
| `gm14_src` | Global Mod 14 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm14_dst` | Global Mod 14 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm14_amt` | Global Mod 14 Amount | float | -1 … 1  | 0 |  |
| `gm14_pol` | Global Mod 14 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm14_curve` | Global Mod 14 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm15_on` | Global Mod 15 On | bool | off / on | on |  |
| `gm15_src` | Global Mod 15 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm15_dst` | Global Mod 15 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm15_amt` | Global Mod 15 Amount | float | -1 … 1  | 0 |  |
| `gm15_pol` | Global Mod 15 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm15_curve` | Global Mod 15 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm16_on` | Global Mod 16 On | bool | off / on | on |  |
| `gm16_src` | Global Mod 16 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm16_dst` | Global Mod 16 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm16_amt` | Global Mod 16 Amount | float | -1 … 1  | 0 |  |
| `gm16_pol` | Global Mod 16 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm16_curve` | Global Mod 16 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm17_on` | Global Mod 17 On | bool | off / on | on |  |
| `gm17_src` | Global Mod 17 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm17_dst` | Global Mod 17 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm17_amt` | Global Mod 17 Amount | float | -1 … 1  | 0 |  |
| `gm17_pol` | Global Mod 17 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm17_curve` | Global Mod 17 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm18_on` | Global Mod 18 On | bool | off / on | on |  |
| `gm18_src` | Global Mod 18 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm18_dst` | Global Mod 18 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm18_amt` | Global Mod 18 Amount | float | -1 … 1  | 0 |  |
| `gm18_pol` | Global Mod 18 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm18_curve` | Global Mod 18 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm19_on` | Global Mod 19 On | bool | off / on | on |  |
| `gm19_src` | Global Mod 19 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm19_dst` | Global Mod 19 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm19_amt` | Global Mod 19 Amount | float | -1 … 1  | 0 |  |
| `gm19_pol` | Global Mod 19 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm19_curve` | Global Mod 19 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm20_on` | Global Mod 20 On | bool | off / on | on |  |
| `gm20_src` | Global Mod 20 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm20_dst` | Global Mod 20 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm20_amt` | Global Mod 20 Amount | float | -1 … 1  | 0 |  |
| `gm20_pol` | Global Mod 20 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm20_curve` | Global Mod 20 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm21_on` | Global Mod 21 On | bool | off / on | on |  |
| `gm21_src` | Global Mod 21 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm21_dst` | Global Mod 21 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm21_amt` | Global Mod 21 Amount | float | -1 … 1  | 0 |  |
| `gm21_pol` | Global Mod 21 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm21_curve` | Global Mod 21 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm22_on` | Global Mod 22 On | bool | off / on | on |  |
| `gm22_src` | Global Mod 22 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm22_dst` | Global Mod 22 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm22_amt` | Global Mod 22 Amount | float | -1 … 1  | 0 |  |
| `gm22_pol` | Global Mod 22 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm22_curve` | Global Mod 22 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm23_on` | Global Mod 23 On | bool | off / on | on |  |
| `gm23_src` | Global Mod 23 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm23_dst` | Global Mod 23 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm23_amt` | Global Mod 23 Amount | float | -1 … 1  | 0 |  |
| `gm23_pol` | Global Mod 23 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm23_curve` | Global Mod 23 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm24_on` | Global Mod 24 On | bool | off / on | on |  |
| `gm24_src` | Global Mod 24 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm24_dst` | Global Mod 24 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm24_amt` | Global Mod 24 Amount | float | -1 … 1  | 0 |  |
| `gm24_pol` | Global Mod 24 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm24_curve` | Global Mod 24 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm25_on` | Global Mod 25 On | bool | off / on | on |  |
| `gm25_src` | Global Mod 25 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm25_dst` | Global Mod 25 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm25_amt` | Global Mod 25 Amount | float | -1 … 1  | 0 |  |
| `gm25_pol` | Global Mod 25 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm25_curve` | Global Mod 25 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm26_on` | Global Mod 26 On | bool | off / on | on |  |
| `gm26_src` | Global Mod 26 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm26_dst` | Global Mod 26 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm26_amt` | Global Mod 26 Amount | float | -1 … 1  | 0 |  |
| `gm26_pol` | Global Mod 26 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm26_curve` | Global Mod 26 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm27_on` | Global Mod 27 On | bool | off / on | on |  |
| `gm27_src` | Global Mod 27 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm27_dst` | Global Mod 27 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm27_amt` | Global Mod 27 Amount | float | -1 … 1  | 0 |  |
| `gm27_pol` | Global Mod 27 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm27_curve` | Global Mod 27 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm28_on` | Global Mod 28 On | bool | off / on | on |  |
| `gm28_src` | Global Mod 28 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm28_dst` | Global Mod 28 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm28_amt` | Global Mod 28 Amount | float | -1 … 1  | 0 |  |
| `gm28_pol` | Global Mod 28 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm28_curve` | Global Mod 28 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm29_on` | Global Mod 29 On | bool | off / on | on |  |
| `gm29_src` | Global Mod 29 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm29_dst` | Global Mod 29 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm29_amt` | Global Mod 29 Amount | float | -1 … 1  | 0 |  |
| `gm29_pol` | Global Mod 29 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm29_curve` | Global Mod 29 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm30_on` | Global Mod 30 On | bool | off / on | on |  |
| `gm30_src` | Global Mod 30 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm30_dst` | Global Mod 30 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm30_amt` | Global Mod 30 Amount | float | -1 … 1  | 0 |  |
| `gm30_pol` | Global Mod 30 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm30_curve` | Global Mod 30 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm31_on` | Global Mod 31 On | bool | off / on | on |  |
| `gm31_src` | Global Mod 31 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm31_dst` | Global Mod 31 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm31_amt` | Global Mod 31 Amount | float | -1 … 1  | 0 |  |
| `gm31_pol` | Global Mod 31 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm31_curve` | Global Mod 31 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |
| `gm32_on` | Global Mod 32 On | bool | off / on | on |  |
| `gm32_src` | Global Mod 32 Source | choice | [None, G-Env 1, G-Env 2, G-Env 3, G-Env 4, G-LFO 1, G-LFO 2, G-LFO 3, G-LFO 4, Velocity, Aftertouch, MPE Pressure, MPE Timbre, Mod Wheel, Pitch Bend, Key Track, Random, Chaos, Env Follower, Pulse, Seq Step Mod, Macro 1, Macro 2, Macro 3, Macro 4] | None |  |
| `gm32_dst` | Global Mod 32 Destination | choice | [None, N1 Level, N2 Level, N3 Level, N4 Level, N5 Level, N6 Level, N7 Level, N8 Level, N1 Density, N2 Density, N3 Density, N4 Density, N5 Density, N6 Density, N7 Density, N8 Density, N1 Color, N2 Color, N3 Color, N4 Color, N5 Color, N6 Color, N7 Color, N8 Color, N1 Pan, N2 Pan, N3 Pan, N4 Pan, N5 Pan, N6 Pan, N7 Pan, N8 Pan, Synth Level, Synth Cutoff, Res Decay, Res Damping, Res Inharm, Spec Morph, Spec Tilt, Spec Spread, Spec Density, Core Blend, Core Level, Filter A Cutoff, Filter A Res, Filter B Cutoff, Filter B Res, Reverb Mix, Delay Mix, Delay Feedback, Chorus Mix, Grain Density, Grain Position, SpecFX Shift, Spatial Width, Spatial Rotation] | None |  |
| `gm32_amt` | Global Mod 32 Amount | float | -1 … 1  | 0 |  |
| `gm32_pol` | Global Mod 32 Polarity | choice | [Unipolar, Bipolar] | Bipolar |  |
| `gm32_curve` | Global Mod 32 Curve | choice | [Linear, Exponential, Logarithmic, S-Curve] | Linear |  |

## Macros

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `macro1` | Macro 1 | float | 0 … 1  | 0 |  |
| `macro2` | Macro 2 | float | 0 … 1  | 0 |  |
| `macro3` | Macro 3 | float | 0 … 1  | 0 |  |
| `macro4` | Macro 4 | float | 0 … 1  | 0 |  |

## Spectral Core

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `c_on` | Core On | bool | off / on | off |  |
| `c_mode` | Core Mode | choice | [Resonator, Spectral, Hybrid] | Resonator |  |
| `c_blend` | Hybrid Blend | float | 0 … 1  | 0.5 | Resonator <-> Spectral |
| `c_level` | Core Level | float | 0 … 1  | 0.7 |  |
| `c_route` | Core Output | choice | [A+B, A, B, Direct] | A+B |  |
| `r_model` | Resonator Model | choice | [Metal, Glass, Wood, Membrane, Strings, Tubes, Complex] | Strings |  |
| `r_decay` | Res Decay | float | 0.01 … 20 s | 1.5 |  |
| `r_damping` | Res Damping | float | 0 … 1  | 0.4 |  |
| `r_inharm` | Res Inharmonicity | float | -1 … 1  | 0 |  |
| `r_gain` | Res Resonance | float | 0 … 1  | 0.6 |  |
| `r_density` | Res Modes | int | 2 … 24  | 12 |  |
| `r_spread` | Res Freq Spread | float | 0 … 1  | 0.1 |  |
| `r_excite` | Res Excitation | float | 0 … 1  | 0.3 | Impulse excitation on every note |
| `r_stereo` | Res Stereo | float | 0 … 1  | 0.6 |  |
| `r_tune` | Res Fundamental | float | -48 … 48 st | 0 |  |
| `sp_morph` | Spectral Morph | float | 0 … 1  | 1 | Raw input spectrum -> harmonic structure |
| `sp_freeze` | Spectral Freeze | bool | off / on | off |  |
| `sp_harm` | Harmonic Count | int | 1 … 64  | 24 |  |
| `sp_hspread` | Harmonic Spread | float | 0 … 1  | 0.2 |  |
| `sp_oddeven` | Odd/Even | float | -1 … 1  | 0 |  |
| `sp_tilt` | Spectral Tilt | float | -1 … 1  | -0.3 |  |
| `sp_density` | Spectral Density | float | 0 … 1  | 1 |  |
| `sp_tune` | Spectral Fundamental | float | -48 … 48 st | 0 |  |
| `sp_inharm` | Spectral Inharm | float | 0 … 1  | 0 |  |
| `sp_random` | Spectral Random | float | 0 … 1  | 0 |  |
| `sp_blur` | Spectral Blur | float | 0 … 0.99  | 0.2 |  |
| `sp_shift` | Spectral Shift | float | -24 … 24 st | 0 |  |

## Global Glide

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `gl_on` | Global Glide On | bool | off / on | off |  |
| `gl_time` | Global Glide Time | float | 0.001 … 5 s | 0.2 |  |
| `gl_curve` | Global Glide Curve | choice | [Linear, Exponential] | Exponential |  |
| `gl_mode` | Global Glide Mode | choice | [Const Time, Const Rate] | Const Time |  |
| `gl_legato` | Global Glide Legato | bool | off / on | off |  |
| `gl_range` | Global Glide Range | float | 1 … 48 st | 48 |  |

## Spectral Core

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `c_poly` | Core Voicing | choice | [Mono + Glide, Poly 8] | Poly 8 | Poly: every held note gets its own resonator bank and harmonic comb. Mono: one pitch with global glide |

## Filter A

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `fa_on` | Filter A On | bool | off / on | on |  |
| `fa_type` | Filter A Type | choice | [SVF LP, SVF HP, SVF BP, SVF Notch, SVF LP24, Ladder, Comb, Formant] | SVF LP |  |
| `fa_cutoff` | Filter A Cutoff | float | 20 … 20000 Hz | 12000 |  |
| `fa_res` | Filter A Resonance | float | 0 … 1  | 0.1 |  |
| `fa_drive` | Filter A Drive | float | 0 … 1  | 0 |  |
| `fa_keytrk` | Filter A Key Track | float | 0 … 1  | 0 |  |
| `fa_envamt` | Filter A Env Amount | float | -1 … 1  | 0 |  |
| `fa_modamt` | Filter A Mod Amount | float | 0 … 1  | 0 |  |
| `fa_modrate` | Filter A Mod Rate | float | 0.01 … 20 Hz | 0.5 |  |
| `fa_stereo` | Filter A Stereo Offset | float | -1 … 1  | 0 |  |

## Filter B

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `fb_on` | Filter B On | bool | off / on | off |  |
| `fb_type` | Filter B Type | choice | [SVF LP, SVF HP, SVF BP, SVF Notch, SVF LP24, Ladder, Comb, Formant] | SVF HP |  |
| `fb_cutoff` | Filter B Cutoff | float | 20 … 20000 Hz | 40 |  |
| `fb_res` | Filter B Resonance | float | 0 … 1  | 0.1 |  |
| `fb_drive` | Filter B Drive | float | 0 … 1  | 0 |  |
| `fb_keytrk` | Filter B Key Track | float | 0 … 1  | 0 |  |
| `fb_envamt` | Filter B Env Amount | float | -1 … 1  | 0 |  |
| `fb_modamt` | Filter B Mod Amount | float | 0 … 1  | 0 |  |
| `fb_modrate` | Filter B Mod Rate | float | 0.01 … 20 Hz | 0.5 |  |
| `fb_stereo` | Filter B Stereo Offset | float | -1 … 1  | 0 |  |

## Filters

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `f_routing` | Filter Routing | choice | [Serial, Parallel, Split, Dual Mono] | Serial |  |
| `fenv_a` | Filter Env Attack | float | 0.001 … 20 s | 0.01 |  |
| `fenv_d` | Filter Env Decay | float | 0.001 … 20 s | 0.6 |  |
| `fenv_s` | Filter Env Sustain | float | 0 … 1  | 0.4 |  |
| `fenv_r` | Filter Env Release | float | 0.001 … 30 s | 0.8 |  |

## Pulse

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `pu_on` | Pulse On | bool | off / on | off |  |
| `pu_mode` | Pulse Mode | choice | [Amplitude, Spectral, Filter, Hybrid] | Amplitude |  |
| `pu_wave` | Pulse Wave | choice | [Sine, Triangle, Square, Saw Up, Saw Down, Trapezoid, Random, Custom] | Trapezoid |  |
| `pu_sync` | Pulse DAW Sync | bool | off / on | on |  |
| `pu_div` | Pulse Division | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/16 |  |
| `pu_rate` | Pulse Free Rate | float | 0.05 … 30 Hz | 4 |  |
| `pu_depth` | Pulse Depth | float | 0 … 1  | 0.8 |  |
| `pu_gate` | Pulse Gate | float | 0.05 … 1  | 0.5 |  |
| `pu_swing` | Pulse Swing | float | 0 … 0.75  | 0 |  |
| `pu_phase` | Pulse Phase | float | 0 … 1  | 0 |  |
| `pu_stereo` | Pulse Stereo | float | 0 … 1  | 0 | Right-channel phase offset |
| `pu_dest2` | Pulse Extra Dest | choice | [None, Resonator Decay, Harmonic Spread, Noise Density, Granular Density, Stereo Width, Delay Send, Reverb Send] | None |  |
| `pu_c1` | Pulse Custom 1 | float | 0 … 1  | 1 | Step level of the Custom pulse shape |
| `pu_c2` | Pulse Custom 2 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |
| `pu_c3` | Pulse Custom 3 | float | 0 … 1  | 0.55 | Step level of the Custom pulse shape |
| `pu_c4` | Pulse Custom 4 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |
| `pu_c5` | Pulse Custom 5 | float | 0 … 1  | 1 | Step level of the Custom pulse shape |
| `pu_c6` | Pulse Custom 6 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |
| `pu_c7` | Pulse Custom 7 | float | 0 … 1  | 0.55 | Step level of the Custom pulse shape |
| `pu_c8` | Pulse Custom 8 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |
| `pu_c9` | Pulse Custom 9 | float | 0 … 1  | 1 | Step level of the Custom pulse shape |
| `pu_c10` | Pulse Custom 10 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |
| `pu_c11` | Pulse Custom 11 | float | 0 … 1  | 0.55 | Step level of the Custom pulse shape |
| `pu_c12` | Pulse Custom 12 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |
| `pu_c13` | Pulse Custom 13 | float | 0 … 1  | 1 | Step level of the Custom pulse shape |
| `pu_c14` | Pulse Custom 14 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |
| `pu_c15` | Pulse Custom 15 | float | 0 … 1  | 0.55 | Step level of the Custom pulse shape |
| `pu_c16` | Pulse Custom 16 | float | 0 … 1  | 0 | Step level of the Custom pulse shape |

## Arpeggiator

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `ar_on` | Arp On | bool | off / on | off |  |
| `ar_mode` | Arp Mode | choice | [Up, Down, Up/Down, Random, Chord, As Played] | Up |  |
| `ar_div` | Arp Rate | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/16 |  |
| `ar_oct` | Arp Octaves | int | 1 … 4  | 1 |  |
| `ar_gate` | Arp Gate | float | 0.05 … 1  | 0.6 |  |
| `ar_swing` | Arp Swing | float | 0 … 0.75  | 0 |  |
| `ar_vel` | Arp Velocity | int | 0 … 127  | 0 | 0 = as played |
| `ar_latch` | Arp Latch | bool | off / on | off |  |
| `ar_midiout` | Arp MIDI Out | bool | off / on | off |  |

## Sequencer

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `sq_on` | Seq On | bool | off / on | off |  |
| `sq_len` | Seq Length | int | 1 … 32  | 16 |  |
| `sq_div` | Seq Rate | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/16 |  |
| `sq_swing` | Seq Swing | float | 0 … 0.75  | 0 |  |
| `sq_gate` | Seq Gate | float | 0.05 … 1  | 0.5 |  |
| `sq_root` | Seq Root | int | 24 … 96  | 48 |  |

## Sequencer Steps

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `sq1_on` | Step 1 On | bool | off / on | on |  |
| `sq1_note` | Step 1 Note | int | -24 … 24  | 0 |  |
| `sq1_vel` | Step 1 Velocity | float | 0 … 1  | 0.8 |  |
| `sq1_prob` | Step 1 Probability | float | 0 … 1  | 1 |  |
| `sq1_ratchet` | Step 1 Ratchet | int | 1 … 4  | 1 |  |
| `sq1_slide` | Step 1 Slide | bool | off / on | off |  |
| `sq1_mod` | Step 1 Mod | float | 0 … 1  | 0 |  |
| `sq2_on` | Step 2 On | bool | off / on | on |  |
| `sq2_note` | Step 2 Note | int | -24 … 24  | 0 |  |
| `sq2_vel` | Step 2 Velocity | float | 0 … 1  | 0.8 |  |
| `sq2_prob` | Step 2 Probability | float | 0 … 1  | 1 |  |
| `sq2_ratchet` | Step 2 Ratchet | int | 1 … 4  | 1 |  |
| `sq2_slide` | Step 2 Slide | bool | off / on | off |  |
| `sq2_mod` | Step 2 Mod | float | 0 … 1  | 0 |  |
| `sq3_on` | Step 3 On | bool | off / on | on |  |
| `sq3_note` | Step 3 Note | int | -24 … 24  | 0 |  |
| `sq3_vel` | Step 3 Velocity | float | 0 … 1  | 0.8 |  |
| `sq3_prob` | Step 3 Probability | float | 0 … 1  | 1 |  |
| `sq3_ratchet` | Step 3 Ratchet | int | 1 … 4  | 1 |  |
| `sq3_slide` | Step 3 Slide | bool | off / on | off |  |
| `sq3_mod` | Step 3 Mod | float | 0 … 1  | 0 |  |
| `sq4_on` | Step 4 On | bool | off / on | off |  |
| `sq4_note` | Step 4 Note | int | -24 … 24  | 0 |  |
| `sq4_vel` | Step 4 Velocity | float | 0 … 1  | 0.8 |  |
| `sq4_prob` | Step 4 Probability | float | 0 … 1  | 1 |  |
| `sq4_ratchet` | Step 4 Ratchet | int | 1 … 4  | 1 |  |
| `sq4_slide` | Step 4 Slide | bool | off / on | off |  |
| `sq4_mod` | Step 4 Mod | float | 0 … 1  | 0 |  |
| `sq5_on` | Step 5 On | bool | off / on | on |  |
| `sq5_note` | Step 5 Note | int | -24 … 24  | 0 |  |
| `sq5_vel` | Step 5 Velocity | float | 0 … 1  | 0.8 |  |
| `sq5_prob` | Step 5 Probability | float | 0 … 1  | 1 |  |
| `sq5_ratchet` | Step 5 Ratchet | int | 1 … 4  | 1 |  |
| `sq5_slide` | Step 5 Slide | bool | off / on | off |  |
| `sq5_mod` | Step 5 Mod | float | 0 … 1  | 0 |  |
| `sq6_on` | Step 6 On | bool | off / on | on |  |
| `sq6_note` | Step 6 Note | int | -24 … 24  | 0 |  |
| `sq6_vel` | Step 6 Velocity | float | 0 … 1  | 0.8 |  |
| `sq6_prob` | Step 6 Probability | float | 0 … 1  | 1 |  |
| `sq6_ratchet` | Step 6 Ratchet | int | 1 … 4  | 1 |  |
| `sq6_slide` | Step 6 Slide | bool | off / on | off |  |
| `sq6_mod` | Step 6 Mod | float | 0 … 1  | 0 |  |
| `sq7_on` | Step 7 On | bool | off / on | on |  |
| `sq7_note` | Step 7 Note | int | -24 … 24  | 0 |  |
| `sq7_vel` | Step 7 Velocity | float | 0 … 1  | 0.8 |  |
| `sq7_prob` | Step 7 Probability | float | 0 … 1  | 1 |  |
| `sq7_ratchet` | Step 7 Ratchet | int | 1 … 4  | 1 |  |
| `sq7_slide` | Step 7 Slide | bool | off / on | off |  |
| `sq7_mod` | Step 7 Mod | float | 0 … 1  | 0 |  |
| `sq8_on` | Step 8 On | bool | off / on | off |  |
| `sq8_note` | Step 8 Note | int | -24 … 24  | 0 |  |
| `sq8_vel` | Step 8 Velocity | float | 0 … 1  | 0.8 |  |
| `sq8_prob` | Step 8 Probability | float | 0 … 1  | 1 |  |
| `sq8_ratchet` | Step 8 Ratchet | int | 1 … 4  | 1 |  |
| `sq8_slide` | Step 8 Slide | bool | off / on | off |  |
| `sq8_mod` | Step 8 Mod | float | 0 … 1  | 0 |  |
| `sq9_on` | Step 9 On | bool | off / on | on |  |
| `sq9_note` | Step 9 Note | int | -24 … 24  | 0 |  |
| `sq9_vel` | Step 9 Velocity | float | 0 … 1  | 0.8 |  |
| `sq9_prob` | Step 9 Probability | float | 0 … 1  | 1 |  |
| `sq9_ratchet` | Step 9 Ratchet | int | 1 … 4  | 1 |  |
| `sq9_slide` | Step 9 Slide | bool | off / on | off |  |
| `sq9_mod` | Step 9 Mod | float | 0 … 1  | 0 |  |
| `sq10_on` | Step 10 On | bool | off / on | on |  |
| `sq10_note` | Step 10 Note | int | -24 … 24  | 0 |  |
| `sq10_vel` | Step 10 Velocity | float | 0 … 1  | 0.8 |  |
| `sq10_prob` | Step 10 Probability | float | 0 … 1  | 1 |  |
| `sq10_ratchet` | Step 10 Ratchet | int | 1 … 4  | 1 |  |
| `sq10_slide` | Step 10 Slide | bool | off / on | off |  |
| `sq10_mod` | Step 10 Mod | float | 0 … 1  | 0 |  |
| `sq11_on` | Step 11 On | bool | off / on | on |  |
| `sq11_note` | Step 11 Note | int | -24 … 24  | 0 |  |
| `sq11_vel` | Step 11 Velocity | float | 0 … 1  | 0.8 |  |
| `sq11_prob` | Step 11 Probability | float | 0 … 1  | 1 |  |
| `sq11_ratchet` | Step 11 Ratchet | int | 1 … 4  | 1 |  |
| `sq11_slide` | Step 11 Slide | bool | off / on | off |  |
| `sq11_mod` | Step 11 Mod | float | 0 … 1  | 0 |  |
| `sq12_on` | Step 12 On | bool | off / on | off |  |
| `sq12_note` | Step 12 Note | int | -24 … 24  | 0 |  |
| `sq12_vel` | Step 12 Velocity | float | 0 … 1  | 0.8 |  |
| `sq12_prob` | Step 12 Probability | float | 0 … 1  | 1 |  |
| `sq12_ratchet` | Step 12 Ratchet | int | 1 … 4  | 1 |  |
| `sq12_slide` | Step 12 Slide | bool | off / on | off |  |
| `sq12_mod` | Step 12 Mod | float | 0 … 1  | 0 |  |
| `sq13_on` | Step 13 On | bool | off / on | on |  |
| `sq13_note` | Step 13 Note | int | -24 … 24  | 0 |  |
| `sq13_vel` | Step 13 Velocity | float | 0 … 1  | 0.8 |  |
| `sq13_prob` | Step 13 Probability | float | 0 … 1  | 1 |  |
| `sq13_ratchet` | Step 13 Ratchet | int | 1 … 4  | 1 |  |
| `sq13_slide` | Step 13 Slide | bool | off / on | off |  |
| `sq13_mod` | Step 13 Mod | float | 0 … 1  | 0 |  |
| `sq14_on` | Step 14 On | bool | off / on | on |  |
| `sq14_note` | Step 14 Note | int | -24 … 24  | 0 |  |
| `sq14_vel` | Step 14 Velocity | float | 0 … 1  | 0.8 |  |
| `sq14_prob` | Step 14 Probability | float | 0 … 1  | 1 |  |
| `sq14_ratchet` | Step 14 Ratchet | int | 1 … 4  | 1 |  |
| `sq14_slide` | Step 14 Slide | bool | off / on | off |  |
| `sq14_mod` | Step 14 Mod | float | 0 … 1  | 0 |  |
| `sq15_on` | Step 15 On | bool | off / on | on |  |
| `sq15_note` | Step 15 Note | int | -24 … 24  | 0 |  |
| `sq15_vel` | Step 15 Velocity | float | 0 … 1  | 0.8 |  |
| `sq15_prob` | Step 15 Probability | float | 0 … 1  | 1 |  |
| `sq15_ratchet` | Step 15 Ratchet | int | 1 … 4  | 1 |  |
| `sq15_slide` | Step 15 Slide | bool | off / on | off |  |
| `sq15_mod` | Step 15 Mod | float | 0 … 1  | 0 |  |
| `sq16_on` | Step 16 On | bool | off / on | off |  |
| `sq16_note` | Step 16 Note | int | -24 … 24  | 0 |  |
| `sq16_vel` | Step 16 Velocity | float | 0 … 1  | 0.8 |  |
| `sq16_prob` | Step 16 Probability | float | 0 … 1  | 1 |  |
| `sq16_ratchet` | Step 16 Ratchet | int | 1 … 4  | 1 |  |
| `sq16_slide` | Step 16 Slide | bool | off / on | off |  |
| `sq16_mod` | Step 16 Mod | float | 0 … 1  | 0 |  |
| `sq17_on` | Step 17 On | bool | off / on | on |  |
| `sq17_note` | Step 17 Note | int | -24 … 24  | 0 |  |
| `sq17_vel` | Step 17 Velocity | float | 0 … 1  | 0.8 |  |
| `sq17_prob` | Step 17 Probability | float | 0 … 1  | 1 |  |
| `sq17_ratchet` | Step 17 Ratchet | int | 1 … 4  | 1 |  |
| `sq17_slide` | Step 17 Slide | bool | off / on | off |  |
| `sq17_mod` | Step 17 Mod | float | 0 … 1  | 0 |  |
| `sq18_on` | Step 18 On | bool | off / on | on |  |
| `sq18_note` | Step 18 Note | int | -24 … 24  | 0 |  |
| `sq18_vel` | Step 18 Velocity | float | 0 … 1  | 0.8 |  |
| `sq18_prob` | Step 18 Probability | float | 0 … 1  | 1 |  |
| `sq18_ratchet` | Step 18 Ratchet | int | 1 … 4  | 1 |  |
| `sq18_slide` | Step 18 Slide | bool | off / on | off |  |
| `sq18_mod` | Step 18 Mod | float | 0 … 1  | 0 |  |
| `sq19_on` | Step 19 On | bool | off / on | on |  |
| `sq19_note` | Step 19 Note | int | -24 … 24  | 0 |  |
| `sq19_vel` | Step 19 Velocity | float | 0 … 1  | 0.8 |  |
| `sq19_prob` | Step 19 Probability | float | 0 … 1  | 1 |  |
| `sq19_ratchet` | Step 19 Ratchet | int | 1 … 4  | 1 |  |
| `sq19_slide` | Step 19 Slide | bool | off / on | off |  |
| `sq19_mod` | Step 19 Mod | float | 0 … 1  | 0 |  |
| `sq20_on` | Step 20 On | bool | off / on | off |  |
| `sq20_note` | Step 20 Note | int | -24 … 24  | 0 |  |
| `sq20_vel` | Step 20 Velocity | float | 0 … 1  | 0.8 |  |
| `sq20_prob` | Step 20 Probability | float | 0 … 1  | 1 |  |
| `sq20_ratchet` | Step 20 Ratchet | int | 1 … 4  | 1 |  |
| `sq20_slide` | Step 20 Slide | bool | off / on | off |  |
| `sq20_mod` | Step 20 Mod | float | 0 … 1  | 0 |  |
| `sq21_on` | Step 21 On | bool | off / on | on |  |
| `sq21_note` | Step 21 Note | int | -24 … 24  | 0 |  |
| `sq21_vel` | Step 21 Velocity | float | 0 … 1  | 0.8 |  |
| `sq21_prob` | Step 21 Probability | float | 0 … 1  | 1 |  |
| `sq21_ratchet` | Step 21 Ratchet | int | 1 … 4  | 1 |  |
| `sq21_slide` | Step 21 Slide | bool | off / on | off |  |
| `sq21_mod` | Step 21 Mod | float | 0 … 1  | 0 |  |
| `sq22_on` | Step 22 On | bool | off / on | on |  |
| `sq22_note` | Step 22 Note | int | -24 … 24  | 0 |  |
| `sq22_vel` | Step 22 Velocity | float | 0 … 1  | 0.8 |  |
| `sq22_prob` | Step 22 Probability | float | 0 … 1  | 1 |  |
| `sq22_ratchet` | Step 22 Ratchet | int | 1 … 4  | 1 |  |
| `sq22_slide` | Step 22 Slide | bool | off / on | off |  |
| `sq22_mod` | Step 22 Mod | float | 0 … 1  | 0 |  |
| `sq23_on` | Step 23 On | bool | off / on | on |  |
| `sq23_note` | Step 23 Note | int | -24 … 24  | 0 |  |
| `sq23_vel` | Step 23 Velocity | float | 0 … 1  | 0.8 |  |
| `sq23_prob` | Step 23 Probability | float | 0 … 1  | 1 |  |
| `sq23_ratchet` | Step 23 Ratchet | int | 1 … 4  | 1 |  |
| `sq23_slide` | Step 23 Slide | bool | off / on | off |  |
| `sq23_mod` | Step 23 Mod | float | 0 … 1  | 0 |  |
| `sq24_on` | Step 24 On | bool | off / on | off |  |
| `sq24_note` | Step 24 Note | int | -24 … 24  | 0 |  |
| `sq24_vel` | Step 24 Velocity | float | 0 … 1  | 0.8 |  |
| `sq24_prob` | Step 24 Probability | float | 0 … 1  | 1 |  |
| `sq24_ratchet` | Step 24 Ratchet | int | 1 … 4  | 1 |  |
| `sq24_slide` | Step 24 Slide | bool | off / on | off |  |
| `sq24_mod` | Step 24 Mod | float | 0 … 1  | 0 |  |
| `sq25_on` | Step 25 On | bool | off / on | on |  |
| `sq25_note` | Step 25 Note | int | -24 … 24  | 0 |  |
| `sq25_vel` | Step 25 Velocity | float | 0 … 1  | 0.8 |  |
| `sq25_prob` | Step 25 Probability | float | 0 … 1  | 1 |  |
| `sq25_ratchet` | Step 25 Ratchet | int | 1 … 4  | 1 |  |
| `sq25_slide` | Step 25 Slide | bool | off / on | off |  |
| `sq25_mod` | Step 25 Mod | float | 0 … 1  | 0 |  |
| `sq26_on` | Step 26 On | bool | off / on | on |  |
| `sq26_note` | Step 26 Note | int | -24 … 24  | 0 |  |
| `sq26_vel` | Step 26 Velocity | float | 0 … 1  | 0.8 |  |
| `sq26_prob` | Step 26 Probability | float | 0 … 1  | 1 |  |
| `sq26_ratchet` | Step 26 Ratchet | int | 1 … 4  | 1 |  |
| `sq26_slide` | Step 26 Slide | bool | off / on | off |  |
| `sq26_mod` | Step 26 Mod | float | 0 … 1  | 0 |  |
| `sq27_on` | Step 27 On | bool | off / on | on |  |
| `sq27_note` | Step 27 Note | int | -24 … 24  | 0 |  |
| `sq27_vel` | Step 27 Velocity | float | 0 … 1  | 0.8 |  |
| `sq27_prob` | Step 27 Probability | float | 0 … 1  | 1 |  |
| `sq27_ratchet` | Step 27 Ratchet | int | 1 … 4  | 1 |  |
| `sq27_slide` | Step 27 Slide | bool | off / on | off |  |
| `sq27_mod` | Step 27 Mod | float | 0 … 1  | 0 |  |
| `sq28_on` | Step 28 On | bool | off / on | off |  |
| `sq28_note` | Step 28 Note | int | -24 … 24  | 0 |  |
| `sq28_vel` | Step 28 Velocity | float | 0 … 1  | 0.8 |  |
| `sq28_prob` | Step 28 Probability | float | 0 … 1  | 1 |  |
| `sq28_ratchet` | Step 28 Ratchet | int | 1 … 4  | 1 |  |
| `sq28_slide` | Step 28 Slide | bool | off / on | off |  |
| `sq28_mod` | Step 28 Mod | float | 0 … 1  | 0 |  |
| `sq29_on` | Step 29 On | bool | off / on | on |  |
| `sq29_note` | Step 29 Note | int | -24 … 24  | 0 |  |
| `sq29_vel` | Step 29 Velocity | float | 0 … 1  | 0.8 |  |
| `sq29_prob` | Step 29 Probability | float | 0 … 1  | 1 |  |
| `sq29_ratchet` | Step 29 Ratchet | int | 1 … 4  | 1 |  |
| `sq29_slide` | Step 29 Slide | bool | off / on | off |  |
| `sq29_mod` | Step 29 Mod | float | 0 … 1  | 0 |  |
| `sq30_on` | Step 30 On | bool | off / on | on |  |
| `sq30_note` | Step 30 Note | int | -24 … 24  | 0 |  |
| `sq30_vel` | Step 30 Velocity | float | 0 … 1  | 0.8 |  |
| `sq30_prob` | Step 30 Probability | float | 0 … 1  | 1 |  |
| `sq30_ratchet` | Step 30 Ratchet | int | 1 … 4  | 1 |  |
| `sq30_slide` | Step 30 Slide | bool | off / on | off |  |
| `sq30_mod` | Step 30 Mod | float | 0 … 1  | 0 |  |
| `sq31_on` | Step 31 On | bool | off / on | on |  |
| `sq31_note` | Step 31 Note | int | -24 … 24  | 0 |  |
| `sq31_vel` | Step 31 Velocity | float | 0 … 1  | 0.8 |  |
| `sq31_prob` | Step 31 Probability | float | 0 … 1  | 1 |  |
| `sq31_ratchet` | Step 31 Ratchet | int | 1 … 4  | 1 |  |
| `sq31_slide` | Step 31 Slide | bool | off / on | off |  |
| `sq31_mod` | Step 31 Mod | float | 0 … 1  | 0 |  |
| `sq32_on` | Step 32 On | bool | off / on | off |  |
| `sq32_note` | Step 32 Note | int | -24 … 24  | 0 |  |
| `sq32_vel` | Step 32 Velocity | float | 0 … 1  | 0.8 |  |
| `sq32_prob` | Step 32 Probability | float | 0 … 1  | 1 |  |
| `sq32_ratchet` | Step 32 Ratchet | int | 1 … 4  | 1 |  |
| `sq32_slide` | Step 32 Slide | bool | off / on | off |  |
| `sq32_mod` | Step 32 Mod | float | 0 … 1  | 0 |  |

## Reverb

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `rv_on` | Reverb On | bool | off / on | on |  |
| `rv_algo` | Reverb Algorithm | choice | [Studio Room, Concert Hall, Cathedral, Plate, Shimmer, Infinite] | Concert Hall |  |
| `rv_decay` | Reverb Decay | float | 0.1 … 120 s | 3.5 |  |
| `rv_predelay` | Pre-Delay | float | 0 … 500 ms | 20 |  |
| `rv_size` | Reverb Size | float | 0 … 1  | 0.6 |  |
| `rv_diffusion` | Reverb Diffusion | float | 0 … 1  | 0.75 |  |
| `rv_moddepth` | Reverb Mod Depth | float | 0 … 1  | 0.3 |  |
| `rv_modrate` | Reverb Mod Rate | float | 0.01 … 5 Hz | 0.4 |  |
| `rv_modshape` | Reverb Mod Shape | choice | [Sine, Random, Drift, Complex] | Drift |  |
| `rv_earlylate` | Early/Late | float | 0 … 1  | 0.7 |  |
| `rv_width` | Reverb Width | float | 0 … 1.5  | 1 |  |
| `rv_freeze` | Reverb Freeze | bool | off / on | off |  |
| `rv_duck` | Reverb Ducking | float | 0 … 1  | 0 |  |
| `rv_lowcut` | Reverb Low Cut | float | 20 … 2000 Hz | 80 |  |
| `rv_highcut` | Reverb High Cut | float | 1000 … 20000 Hz | 9000 |  |
| `rv_mix` | Reverb Mix | float | 0 … 1  | 0.25 |  |

## Delay

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `dl_on` | Delay On | bool | off / on | off |  |
| `dl_algo` | Delay Algorithm | choice | [Analog, Tape, Digital, Ping Pong, Multi-Tap, Diffusion] | Digital |  |
| `dl_timel` | Delay Time L | float | 1 … 10000 ms | 375 |  |
| `dl_timer` | Delay Time R | float | 1 … 10000 ms | 500 |  |
| `dl_sync` | Delay Sync | bool | off / on | on |  |
| `dl_divl` | Delay Div L | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/8D |  |
| `dl_divr` | Delay Div R | choice | [1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D] | 1/4 |  |
| `dl_fb` | Delay Feedback | float | 0 … 1  | 0.4 |  |
| `dl_cross` | Delay Crossfeed | float | 0 … 1  | 0 |  |
| `dl_width` | Delay Width | float | 0 … 1  | 1 |  |
| `dl_diffusion` | Delay Diffusion | float | 0 … 1  | 0 |  |
| `dl_sat` | Delay Saturation | float | 0 … 1  | 0 |  |
| `dl_moddepth` | Delay Mod Depth | float | 0 … 1  | 0 |  |
| `dl_modrate` | Delay Mod Rate | float | 0.01 … 10 Hz | 0.5 |  |
| `dl_modshape` | Delay Mod Shape | choice | [Sine, Triangle, Random, Smooth Random, S&H, Drift] | Sine |  |
| `dl_wow` | Wow | float | 0 … 1  | 0 |  |
| `dl_flutter` | Flutter | float | 0 … 1  | 0 |  |
| `dl_duck` | Delay Ducking | float | 0 … 1  | 0 |  |
| `dl_freeze` | Delay Freeze | bool | off / on | off |  |
| `dl_reverse` | Delay Reverse | bool | off / on | off |  |
| `dl_lowcut` | Delay Fb Low Cut | float | 20 … 2000 Hz | 60 |  |
| `dl_highcut` | Delay Fb High Cut | float | 500 … 20000 Hz | 12000 |  |
| `dl_mix` | Delay Mix | float | 0 … 1  | 0.25 |  |

## Chorus

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `ch_on` | Chorus On | bool | off / on | off |  |
| `ch_mode` | Chorus Mode | choice | [Chorus, Ensemble, Dimension, Wide] | Chorus |  |
| `ch_rate` | Chorus Rate | float | 0.01 … 10 Hz | 0.6 |  |
| `ch_depth` | Chorus Depth | float | 0 … 1  | 0.4 |  |
| `ch_delay` | Chorus Delay | float | 1 … 40 ms | 12 |  |
| `ch_fb` | Chorus Feedback | float | -0.9 … 0.9  | 0 |  |
| `ch_width` | Chorus Width | float | 0 … 1  | 1 |  |
| `ch_voices` | Chorus Voices | int | 1 … 6  | 3 |  |
| `ch_mix` | Chorus Mix | float | 0 … 1  | 0.4 |  |

## Phaser

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `ph_on` | Phaser On | bool | off / on | off |  |
| `ph_mode` | Phaser Mode | choice | [Phaser, Flanger, Jet Flanger] | Phaser |  |
| `ph_rate` | Phaser Rate | float | 0.01 … 10 Hz | 0.25 |  |
| `ph_depth` | Phaser Depth | float | 0 … 1  | 0.6 |  |
| `ph_fb` | Phaser Feedback | float | 0 … 0.95  | 0.5 |  |
| `ph_stages` | Phaser Stages | int | 2 … 12  | 6 |  |
| `ph_center` | Phaser Centre | float | 100 … 8000 Hz | 900 |  |
| `ph_stereo` | Phaser Stereo | float | 0 … 1  | 0.5 |  |
| `ph_mix` | Phaser Mix | float | 0 … 1  | 0.5 |  |

## Saturation

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `sa_on` | Saturation On | bool | off / on | off |  |
| `sa_mode` | Saturation Mode | choice | [Tape, Tube, Analog, Soft Clip, Hard Clip, Digital] | Tape |  |
| `sa_drive` | Sat Drive | float | 0 … 1  | 0.3 |  |
| `sa_tone` | Sat Tone | float | -1 … 1  | 0 |  |
| `sa_bias` | Sat Bias | float | -1 … 1  | 0 |  |
| `sa_mix` | Sat Mix | float | 0 … 1  | 1 |  |
| `sa_out` | Sat Output | float | -24 … 12 dB | 0 |  |
| `sa_quality` | Oversampling | choice | [1x, 2x, 4x] | 2x |  |

## Granular

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `gr_on` | Granular On | bool | off / on | off |  |
| `gr_size` | Grain Size | float | 10 … 500 ms | 90 |  |
| `gr_density` | Grain Density | float | 1 … 100 /s | 20 |  |
| `gr_pos` | Grain Position | float | 0 … 2000 ms | 200 |  |
| `gr_pitch` | Grain Pitch | float | -24 … 24 st | 0 |  |
| `gr_random` | Grain Random | float | 0 … 1  | 0.3 |  |
| `gr_spread` | Grain Spread | float | 0 … 1  | 0.7 |  |
| `gr_fb` | Grain Feedback | float | 0 … 0.9  | 0 |  |
| `gr_freeze` | Grain Freeze | bool | off / on | off |  |
| `gr_mix` | Grain Mix | float | 0 … 1  | 0.4 |  |

## Spectral FX

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `sx_on` | Spectral FX On | bool | off / on | off |  |
| `sx_freeze` | SpecFX Freeze | bool | off / on | off |  |
| `sx_shift` | SpecFX Pitch Shift | float | -24 … 24 st | 0 |  |
| `sx_blur` | SpecFX Blur | float | 0 … 0.99  | 0.3 |  |
| `sx_fb` | SpecFX Feedback | float | 0 … 0.95  | 0 |  |
| `sx_morph` | SpecFX Morph | float | 0 … 1  | 0 | Live spectrum <-> frozen spectrum |
| `sx_fshift` | SpecFX Freq Shift | float | -1000 … 1000 Hz | 0 |  |
| `sx_mix` | SpecFX Mix | float | 0 … 1  | 0.5 |  |
| `sx_align` | SpecFX Align Dry | bool | off / on | on | Delays the dry signal by the FFT latency (43 ms @ 48 kHz) so dry and wet line up |

## Spatial

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `spa_on` | Spatial On | bool | off / on | on |  |
| `spa_width` | Spatial Width | float | 0 … 2  | 1 |  |
| `spa_ms` | Mid/Side Balance | float | -1 … 1  | 0 |  |
| `spa_rot` | Stereo Rotation | float | -1 … 1  | 0 |  |
| `spa_move` | Spatial Movement | float | 0 … 1  | 0 |  |
| `spa_monobass` | Mono Bass Below | float | 20 … 500 Hz | 20 |  |
| `spa_balance` | Output Balance | float | -1 … 1  | 0 |  |

## Effects

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `fx_routing` | FX Routing | choice | [Reverb > Delay, Delay > Reverb, Parallel, Rev Fb > Delay, Dly Fb > Reverb] | Delay > Reverb |  |
| `itx_on` | Infinite Texture | bool | off / on | off |  |
| `itx_amount` | Texture Amount | float | 0 … 1  | 0.7 |  |
| `itx_evolve` | Texture Evolve | float | 0 … 1  | 0.4 |  |

## Reverb Pre EQ

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `rpe_on` | Reverb Pre EQ On | bool | off / on | off |  |
| `rpe_lc` | Reverb Pre EQ Low Cut | float | 20 … 2000 Hz | 20 | 12 dB/oct high-pass (20 Hz = off) |
| `rpe_lsf` | Reverb Pre EQ Low Shelf Freq | float | 30 … 1000 Hz | 120 |  |
| `rpe_lsg` | Reverb Pre EQ Low Shelf Gain | float | -18 … 18 dB | 0 |  |
| `rpe_lmf` | Reverb Pre EQ Low-Mid Freq | float | 80 … 2000 Hz | 350 |  |
| `rpe_lmg` | Reverb Pre EQ Low-Mid Gain | float | -18 … 18 dB | 0 |  |
| `rpe_lmq` | Reverb Pre EQ Low-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `rpe_mf` | Reverb Pre EQ Mid Freq | float | 200 … 6000 Hz | 1200 |  |
| `rpe_mg` | Reverb Pre EQ Mid Gain | float | -18 … 18 dB | 0 |  |
| `rpe_mq` | Reverb Pre EQ Mid Q | float | 0.3 … 8  | 0.9 |  |
| `rpe_hmf` | Reverb Pre EQ High-Mid Freq | float | 1000 … 12000 Hz | 3500 |  |
| `rpe_hmg` | Reverb Pre EQ High-Mid Gain | float | -18 … 18 dB | 0 |  |
| `rpe_hmq` | Reverb Pre EQ High-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `rpe_hsf` | Reverb Pre EQ High Shelf Freq | float | 1500 … 16000 Hz | 8000 |  |
| `rpe_hsg` | Reverb Pre EQ High Shelf Gain | float | -18 … 18 dB | 0 |  |
| `rpe_hc` | Reverb Pre EQ High Cut | float | 1000 … 20000 Hz | 20000 | 12 dB/oct low-pass (20 kHz = off) |

## Reverb Post EQ

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `rqe_on` | Reverb Post EQ On | bool | off / on | off |  |
| `rqe_lc` | Reverb Post EQ Low Cut | float | 20 … 2000 Hz | 20 | 12 dB/oct high-pass (20 Hz = off) |
| `rqe_lsf` | Reverb Post EQ Low Shelf Freq | float | 30 … 1000 Hz | 120 |  |
| `rqe_lsg` | Reverb Post EQ Low Shelf Gain | float | -18 … 18 dB | 0 |  |
| `rqe_lmf` | Reverb Post EQ Low-Mid Freq | float | 80 … 2000 Hz | 350 |  |
| `rqe_lmg` | Reverb Post EQ Low-Mid Gain | float | -18 … 18 dB | 0 |  |
| `rqe_lmq` | Reverb Post EQ Low-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `rqe_mf` | Reverb Post EQ Mid Freq | float | 200 … 6000 Hz | 1200 |  |
| `rqe_mg` | Reverb Post EQ Mid Gain | float | -18 … 18 dB | 0 |  |
| `rqe_mq` | Reverb Post EQ Mid Q | float | 0.3 … 8  | 0.9 |  |
| `rqe_hmf` | Reverb Post EQ High-Mid Freq | float | 1000 … 12000 Hz | 3500 |  |
| `rqe_hmg` | Reverb Post EQ High-Mid Gain | float | -18 … 18 dB | 0 |  |
| `rqe_hmq` | Reverb Post EQ High-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `rqe_hsf` | Reverb Post EQ High Shelf Freq | float | 1500 … 16000 Hz | 8000 |  |
| `rqe_hsg` | Reverb Post EQ High Shelf Gain | float | -18 … 18 dB | 0 |  |
| `rqe_hc` | Reverb Post EQ High Cut | float | 1000 … 20000 Hz | 20000 | 12 dB/oct low-pass (20 kHz = off) |

## Delay Pre EQ

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `dpe_on` | Delay Pre EQ On | bool | off / on | off |  |
| `dpe_lc` | Delay Pre EQ Low Cut | float | 20 … 2000 Hz | 20 | 12 dB/oct high-pass (20 Hz = off) |
| `dpe_lsf` | Delay Pre EQ Low Shelf Freq | float | 30 … 1000 Hz | 120 |  |
| `dpe_lsg` | Delay Pre EQ Low Shelf Gain | float | -18 … 18 dB | 0 |  |
| `dpe_lmf` | Delay Pre EQ Low-Mid Freq | float | 80 … 2000 Hz | 350 |  |
| `dpe_lmg` | Delay Pre EQ Low-Mid Gain | float | -18 … 18 dB | 0 |  |
| `dpe_lmq` | Delay Pre EQ Low-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `dpe_mf` | Delay Pre EQ Mid Freq | float | 200 … 6000 Hz | 1200 |  |
| `dpe_mg` | Delay Pre EQ Mid Gain | float | -18 … 18 dB | 0 |  |
| `dpe_mq` | Delay Pre EQ Mid Q | float | 0.3 … 8  | 0.9 |  |
| `dpe_hmf` | Delay Pre EQ High-Mid Freq | float | 1000 … 12000 Hz | 3500 |  |
| `dpe_hmg` | Delay Pre EQ High-Mid Gain | float | -18 … 18 dB | 0 |  |
| `dpe_hmq` | Delay Pre EQ High-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `dpe_hsf` | Delay Pre EQ High Shelf Freq | float | 1500 … 16000 Hz | 8000 |  |
| `dpe_hsg` | Delay Pre EQ High Shelf Gain | float | -18 … 18 dB | 0 |  |
| `dpe_hc` | Delay Pre EQ High Cut | float | 1000 … 20000 Hz | 20000 | 12 dB/oct low-pass (20 kHz = off) |

## Delay Feedback EQ

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `dfe_on` | Delay Feedback EQ On | bool | off / on | off |  |
| `dfe_lc` | Delay Feedback EQ Low Cut | float | 20 … 2000 Hz | 20 | 12 dB/oct high-pass (20 Hz = off) |
| `dfe_lsf` | Delay Feedback EQ Low Shelf Freq | float | 30 … 1000 Hz | 120 |  |
| `dfe_lsg` | Delay Feedback EQ Low Shelf Gain | float | -18 … 18 dB | 0 |  |
| `dfe_lmf` | Delay Feedback EQ Low-Mid Freq | float | 80 … 2000 Hz | 350 |  |
| `dfe_lmg` | Delay Feedback EQ Low-Mid Gain | float | -18 … 18 dB | 0 |  |
| `dfe_lmq` | Delay Feedback EQ Low-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `dfe_mf` | Delay Feedback EQ Mid Freq | float | 200 … 6000 Hz | 1200 |  |
| `dfe_mg` | Delay Feedback EQ Mid Gain | float | -18 … 18 dB | 0 |  |
| `dfe_mq` | Delay Feedback EQ Mid Q | float | 0.3 … 8  | 0.9 |  |
| `dfe_hmf` | Delay Feedback EQ High-Mid Freq | float | 1000 … 12000 Hz | 3500 |  |
| `dfe_hmg` | Delay Feedback EQ High-Mid Gain | float | -18 … 18 dB | 0 |  |
| `dfe_hmq` | Delay Feedback EQ High-Mid Q | float | 0.3 … 8  | 0.9 |  |
| `dfe_hsf` | Delay Feedback EQ High Shelf Freq | float | 1500 … 16000 Hz | 8000 |  |
| `dfe_hsg` | Delay Feedback EQ High Shelf Gain | float | -18 … 18 dB | 0 |  |
| `dfe_hc` | Delay Feedback EQ High Cut | float | 1000 … 20000 Hz | 20000 | 12 dB/oct low-pass (20 kHz = off) |

## Master

| ID | Name | Type | Range | Default | Notes |
|---|---|---|---|---|---|
| `m_volume` | Master Volume | float | -60 … 6 dB | -6 |  |
| `m_output` | Output Level | float | -24 … 6 dB | 0 |  |
| `m_clipguard` | Clip Guard | bool | off / on | on | Soft limiter at 0 dBFS |
| `m_mpe` | MPE Mode | bool | off / on | off |  |
