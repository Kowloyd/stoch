#include "Params.h"
#include "DspCommon.h"
#include <unordered_map>

namespace stoch
{
namespace names
{
const std::vector<std::string> noiseEngines { "WHITE", "PINK", "BROWN", "BLUE/VIOLET", "METALLIC", "PARTICLE", "CHAOS", "DIGITAL" };

const std::vector<std::string> synthModSources { "None", "Env 1 Amp", "Env 2 Filter", "Env 3 Pitch", "Env 4 Mod",
    "LFO 1", "LFO 2", "LFO 3", "LFO 4", "LFO 5", "LFO 6", "Velocity", "Aftertouch", "MPE Pressure", "MPE Timbre",
    "Mod Wheel", "Pitch Bend", "Key Track", "Random/Voice", "Random/Note", "Macro 1", "Macro 2", "Macro 3", "Macro 4" };

const std::vector<std::string> synthModDests { "None", "Pitch (all)", "Osc 1 Pitch", "Osc 2 Pitch", "Osc 3 Pitch", "Unison Detune",
    "Pulse Width", "WT Position", "Osc 1 Level", "Osc 2 Level", "Osc 3 Level", "Filter Cutoff", "Filter Res", "Amplifier",
    "Pan", "Stereo Width", "FM Amount", "Filter Drive", "Sub Level", "Noise Level", "Spectral Send", "LFO 1 Rate" };

const std::vector<std::string> globalModSources { "None", "G-Env 1", "G-Env 2", "G-Env 3", "G-Env 4", "G-LFO 1", "G-LFO 2",
    "G-LFO 3", "G-LFO 4", "Velocity", "Aftertouch", "MPE Pressure", "MPE Timbre", "Mod Wheel", "Pitch Bend", "Key Track",
    "Random", "Chaos", "Env Follower", "Pulse", "Seq Step Mod", "Macro 1", "Macro 2", "Macro 3", "Macro 4" };

static std::vector<std::string> makeGlobalDests()
{
    std::vector<std::string> v { "None" };
    for (auto* what : { "Level", "Density", "Color", "Pan" })
        for (int e = 0; e < 8; ++e)
            v.push_back ("N" + std::to_string (e + 1) + " " + what);
    for (auto* s : { "Synth Level", "Synth Cutoff", "Res Decay", "Res Damping", "Res Inharm", "Spec Morph", "Spec Tilt",
                     "Spec Spread", "Spec Density", "Core Blend", "Core Level", "Filter A Cutoff", "Filter A Res",
                     "Filter B Cutoff", "Filter B Res", "Reverb Mix", "Delay Mix", "Delay Feedback", "Chorus Mix",
                     "Grain Density", "Grain Position", "SpecFX Shift", "Spatial Width", "Spatial Rotation" })
        v.push_back (s);
    return v;
}
const std::vector<std::string> globalModDests = makeGlobalDests();

const std::vector<std::string> divisions { "1/1", "1/2", "1/4", "1/8", "1/16", "1/32",
    "1/1T", "1/2T", "1/4T", "1/8T", "1/16T", "1/32T", "1/1D", "1/2D", "1/4D", "1/8D", "1/16D", "1/32D" };

const std::vector<std::string> lfoWaves { "Sine", "Triangle", "Saw Up", "Saw Down", "Square", "Pulse", "Random", "S&H", "Smooth Rnd", "User" };
} // namespace names

namespace
{
struct Builder
{
    std::vector<ParamDef> d;
    void f (std::string id, std::string name, std::string grp, float mn, float mx, float def, float centre = -1, std::string unit = {}, std::string tip = {})
    {
        ParamDef p; p.id = std::move (id); p.name = std::move (name); p.group = std::move (grp); p.unit = std::move (unit);
        p.type = PType::Float; p.min = mn; p.max = mx; p.def = def; p.centre = centre; p.tip = std::move (tip);
        d.push_back (std::move (p));
    }
    void b (std::string id, std::string name, std::string grp, bool def, std::string tip = {})
    {
        ParamDef p; p.id = std::move (id); p.name = std::move (name); p.group = std::move (grp);
        p.type = PType::Bool; p.min = 0; p.max = 1; p.def = def ? 1.0f : 0.0f; p.tip = std::move (tip);
        d.push_back (std::move (p));
    }
    void c (std::string id, std::string name, std::string grp, std::vector<std::string> ch, int def, std::string tip = {})
    {
        ParamDef p; p.id = std::move (id); p.name = std::move (name); p.group = std::move (grp);
        p.type = PType::Choice; p.min = 0; p.max = (float) ch.size() - 1; p.def = (float) def; p.choices = std::move (ch); p.tip = std::move (tip);
        d.push_back (std::move (p));
    }
    void i (std::string id, std::string name, std::string grp, int mn, int mx, int def, std::string tip = {})
    {
        ParamDef p; p.id = std::move (id); p.name = std::move (name); p.group = std::move (grp);
        p.type = PType::Int; p.min = (float) mn; p.max = (float) mx; p.def = (float) def; p.tip = std::move (tip);
        d.push_back (std::move (p));
    }
    int size() const { return (int) d.size(); }
};

const std::vector<std::string> kRoutes { "A+B", "A", "B", "Direct", "Core" };
const std::vector<std::string> kCoreRoutes { "A+B", "A", "B", "Direct" };

void addLfo (Builder& B, const std::string& pre, const std::string& disp, const std::string& grp, float defRate)
{
    B.b (pre + "on", disp + " On", grp, false);
    B.f (pre + "rate", disp + " Rate", grp, 0.01f, 40.0f, defRate, 2.0f, "Hz", "Free-running frequency");
    B.b (pre + "sync", disp + " Sync", grp, false, "Lock to host tempo");
    B.c (pre + "div", disp + " Division", grp, names::divisions, 2);
    B.f (pre + "depth", disp + " Depth", grp, 0, 1, 1);
    B.f (pre + "phase", disp + " Phase", grp, 0, 1, 0, -1, "", "Start phase (0-360 degrees)");
    B.f (pre + "fade", disp + " Fade In", grp, 0, 10, 0, 1.0f, "s");
    B.f (pre + "delay", disp + " Delay", grp, 0, 10, 0, 1.0f, "s");
    B.f (pre + "offset", disp + " Offset", grp, -1, 1, 0);
    B.c (pre + "wave", disp + " Wave", grp, names::lfoWaves, 0);
    B.b (pre + "bipolar", disp + " Bipolar", grp, true);
    B.c (pre + "trig", disp + " Trigger", grp, { "Free", "Retrigger", "One Shot" }, 0);
    for (int k = 0; k < kUserPoints; ++k)
        B.f (pre + "u" + std::to_string (k + 1), disp + " User " + std::to_string (k + 1), grp, -1, 1,
             std::sin (6.2831853f * (float) k / (float) kUserPoints), -1, "", "Point of the user-drawn waveform");
}

void addEq (Builder& B, const std::string& pre, const std::string& disp)
{
    B.b (pre + "on", disp + " On", disp, false);
    B.f (pre + "lc", disp + " Low Cut", disp, 20, 2000, 20, 200, "Hz", "12 dB/oct high-pass (20 Hz = off)");
    B.f (pre + "lsf", disp + " Low Shelf Freq", disp, 30, 1000, 120, 200, "Hz");
    B.f (pre + "lsg", disp + " Low Shelf Gain", disp, -18, 18, 0, -1, "dB");
    B.f (pre + "lmf", disp + " Low-Mid Freq", disp, 80, 2000, 350, 400, "Hz");
    B.f (pre + "lmg", disp + " Low-Mid Gain", disp, -18, 18, 0, -1, "dB");
    B.f (pre + "lmq", disp + " Low-Mid Q", disp, 0.3f, 8, 0.9f, 1.5f);
    B.f (pre + "mf", disp + " Mid Freq", disp, 200, 6000, 1200, 1200, "Hz");
    B.f (pre + "mg", disp + " Mid Gain", disp, -18, 18, 0, -1, "dB");
    B.f (pre + "mq", disp + " Mid Q", disp, 0.3f, 8, 0.9f, 1.5f);
    B.f (pre + "hmf", disp + " High-Mid Freq", disp, 1000, 12000, 3500, 3500, "Hz");
    B.f (pre + "hmg", disp + " High-Mid Gain", disp, -18, 18, 0, -1, "dB");
    B.f (pre + "hmq", disp + " High-Mid Q", disp, 0.3f, 8, 0.9f, 1.5f);
    B.f (pre + "hsf", disp + " High Shelf Freq", disp, 1500, 16000, 8000, 6000, "Hz");
    B.f (pre + "hsg", disp + " High Shelf Gain", disp, -18, 18, 0, -1, "dB");
    B.f (pre + "hc", disp + " High Cut", disp, 1000, 20000, 20000, 6000, "Hz", "12 dB/oct low-pass (20 kHz = off)");
}

void addMatrix (Builder& B, const std::string& pre, const std::string& disp, const std::vector<std::string>& src, const std::vector<std::string>& dst)
{
    for (int s = 0; s < kNumSlots; ++s)
    {
        const auto p = pre + std::to_string (s + 1) + "_";
        const auto n = disp + " " + std::to_string (s + 1) + " ";
        const auto g = disp;
        B.b (p + "on", n + "On", g, true);
        B.c (p + "src", n + "Source", g, src, 0);
        B.c (p + "dst", n + "Destination", g, dst, 0);
        B.f (p + "amt", n + "Amount", g, -1, 1, 0);
        B.c (p + "pol", n + "Polarity", g, { "Unipolar", "Bipolar" }, 1);
        B.c (p + "curve", n + "Curve", g, { "Linear", "Exponential", "Logarithmic", "S-Curve" }, 0);
    }
}

struct Built { std::vector<ParamDef> defs; Layout lay; std::unordered_map<std::string, int> index; };

Built build()
{
    Builder B; Layout L {};

    // ---------------- Noise engines 1–8
    L.noise = B.size();
    for (int e = 0; e < kNumNoise; ++e)
    {
        const auto p = "n" + std::to_string (e + 1) + "_";
        const auto n = "N" + std::to_string (e + 1) + " ";
        const auto g = "Noise " + std::to_string (e + 1);
        B.b (p + "on", n + "On", g, false);
        B.f (p + "level", n + "Level", g, 0, 1, 0.6f);
        B.f (p + "pan", n + "Pan", g, -1, 1, 0);
        B.f (p + "width", n + "Width", g, 0, 1, 0.6f, -1, "", "Stereo width (decorrelated L/R generators)");
        B.f (p + "tune", n + "Tune", g, -48, 48, 0, -1, "st", "Spectral pivot / base pitch (tonal engines track MIDI)");
        B.f (p + "density", n + "Density", g, 0, 1, 1, -1, "", "Event / sample density");
        B.f (p + "color", n + "Color", g, -1, 1, 0, -1, "", "Spectral coloration");
        B.f (p + "modamt", n + "Mod Amount", g, 0, 1, 0);
        B.f (p + "modrate", n + "Mod Rate", g, 0.01f, 20, 0.3f, 1.0f, "Hz");
        B.f (p + "envamt", n + "Env Amount", g, 0, 1, 1, -1, "", "0 = drone, 1 = gated by the noise envelope");
        B.i (p + "seed", n + "Seed", g, 0, 999, 0, "0 = free running, >0 = deterministic, reseeded per note");
        B.b (p + "mute", n + "Mute", g, false);
        B.b (p + "solo", n + "Solo", g, false);
        B.c (p + "route", n + "Output", g, kRoutes, 0, "A+B / A / B = through the global filters, Direct = bypass filters, Core = feeds only the spectral core send");
        B.f (p + "send", n + "Spectral Send", g, 0, 1, 0, -1, "", "Send into the Spectral / Resonator core");
    }
    L.noiseEnv = B.size();
    B.f ("nenv_a", "Noise Env Attack", "Noise Env", 0.001f, 20, 0.01f, 1.0f, "s");
    B.f ("nenv_d", "Noise Env Decay", "Noise Env", 0.001f, 20, 0.4f, 1.0f, "s");
    B.f ("nenv_s", "Noise Env Sustain", "Noise Env", 0, 1, 0.8f);
    B.f ("nenv_r", "Noise Env Release", "Noise Env", 0.001f, 30, 0.8f, 1.5f, "s");

    // ---------------- Engine 9
    L.synth = B.size();
    {
        const std::string g = "Engine 9";
        B.b ("s_on", "Synth On", g, true);
        B.f ("s_level", "Synth Level", g, 0, 1, 0.7f);
        B.f ("s_pan", "Synth Pan", g, -1, 1, 0);
        B.c ("s_route", "Synth Output", g, kRoutes, 3);
        B.f ("s_send", "Synth Spectral Send", g, 0, 1, 0);
        B.c ("s_oscmode", "Osc Mode", g, { "Analog", "Wavetable", "Supersaw" }, 0);
        B.c ("s_wtbank", "Wavetable Bank", g, { "Basic", "Harmonic", "Vocal", "Bell", "Digital", "Organic" }, 0);
        B.f ("s_wtpos", "WT Position", g, 0, 1, 0);
        B.b ("s_sync", "Hard Sync", g, false, "Osc 2 and 3 hard-synced to Osc 1");
        B.f ("s_fm", "FM Amount", g, 0, 1, 0, -1, "", "Osc 1 phase-modulates Osc 2");
        B.f ("s_sub", "Sub Level", g, 0, 1, 0);
        B.c ("s_suboct", "Sub Octave", g, { "-1 Oct", "-2 Oct" }, 0);
        B.f ("s_noise", "Noise Osc", g, 0, 1, 0);
        B.f ("s_ssdetune", "Supersaw Detune", g, 0, 1, 0.35f);
        B.f ("s_ssmix", "Supersaw Mix", g, 0, 1, 0.7f, -1, "", "Side saws vs. centre saw");
        const std::vector<std::string> waves { "Sine", "Triangle", "Saw", "Square", "Pulse", "Wavetable" };
        for (int o = 0; o < 3; ++o)
        {
            const auto p = "s_o" + std::to_string (o + 1);
            const auto n = "Osc " + std::to_string (o + 1) + " ";
            B.c (p + "wave", n + "Wave", g, waves, 2);
            B.i (p + "coarse", n + "Coarse", g, -24, 24, o == 2 ? -12 : 0);
            B.f (p + "fine", n + "Fine", g, -100, 100, o == 1 ? 7.0f : 0.0f, -1, "ct");
            B.f (p + "level", n + "Level", g, 0, 1, o == 0 ? 0.8f : (o == 1 ? 0.6f : 0.0f));
            B.f (p + "pw", n + "Pulse Width", g, 0.05f, 0.95f, 0.5f);
        }
        B.c ("s_voicemode", "Voice Mode", g, { "Poly", "Mono", "Mono Legato", "Unison", "Unison Legato" }, 0);
        B.i ("s_univoices", "Unison Layers", g, 2, 8, 4, "Oscillator layers per note (not polyphony)");
        B.f ("s_unidetune", "Unison Detune", g, 0, 1, 0.25f);
        B.f ("s_unispread", "Unison Spread", g, 0, 1, 0.7f);
        B.f ("s_unicenter", "Centre Voice", g, 0, 1, 0.5f);
        B.b ("s_glideon", "Glide On", g, false);
        B.f ("s_glidetime", "Glide Time", g, 0.001f, 5, 0.12f, 0.5f, "s");
        B.c ("s_glidecurve", "Glide Curve", g, { "Linear", "Exponential" }, 1);
        B.c ("s_glidemode", "Glide Mode", g, { "Const Time", "Const Rate" }, 0);
        B.b ("s_glidelegato", "Fingered Glide", g, false, "Glide only when notes overlap");
        B.f ("s_gliderange", "Glide Range", g, 1, 48, 48, -1, "st");
        B.c ("s_flttype", "Filter Type", g, { "Ladder LP", "LP 12", "LP 24", "HP", "BP", "Notch" }, 0);
        B.f ("s_cutoff", "Cutoff", g, 20, 20000, 8000, 1000, "Hz");
        B.f ("s_res", "Resonance", g, 0, 1, 0.15f);
        B.f ("s_drive", "Drive", g, 0, 1, 0.1f);
        B.f ("s_keytrk", "Key Track", g, 0, 1, 0.3f);
        B.f ("s_fltenv", "Filter Env Amt", g, -1, 1, 0.25f);
        const char* envN[] = { "Amp", "Filter", "Pitch", "Mod" };
        for (int e = 0; e < 4; ++e)
        {
            const auto p = "s_e" + std::to_string (e + 1);
            const auto n = std::string ("Env ") + std::to_string (e + 1) + " " + envN[e] + " ";
            B.f (p + "a", n + "Attack", g, 0.001f, 20, e == 0 ? 0.005f : 0.01f, 1.0f, "s");
            B.f (p + "d", n + "Decay", g, 0.001f, 20, 0.5f, 1.0f, "s");
            B.f (p + "s", n + "Sustain", g, 0, 1, e == 0 ? 0.85f : 0.3f);
            B.f (p + "r", n + "Release", g, 0.001f, 30, e == 0 ? 0.35f : 0.5f, 1.5f, "s");
            if (e < 2)      B.f (p + "x", n + "Velocity", g, 0, 1, 0.5f);
            else if (e == 2) B.f (p + "x", n + "Pitch Amount", g, -48, 48, 0, -1, "st");
            else             B.f (p + "x", n + "Amount", g, 0, 1, 1);
        }
        B.f ("s_drift", "Organic Drift", g, 0, 1, 0.15f, -1, "", "Analog-style pitch / phase instability");
        B.f ("s_phaserand", "Phase Random", g, 0, 1, 0.0f);
        B.f ("s_evolve", "Evolve", g, 0, 1, 0, -1, "", "Slow evolving harmonics (WT / PW drift) without MIDI");
        B.f ("s_evolverate", "Evolve Rate", g, 0.01f, 2, 0.08f, 0.2f, "Hz");
        B.i ("s_bendrange", "Pitch Bend Range", g, 1, 48, 2);
    }

    L.synLfo = B.size();
    for (int l = 0; l < kNumSynthLfo; ++l)
        addLfo (B, "s_l" + std::to_string (l + 1) + "_", "LFO " + std::to_string (l + 1), "Engine 9 LFO", 1.0f + (float) l * 0.7f);
    L.synMat = B.size();
    addMatrix (B, "sm", "Synth Mod", names::synthModSources, names::synthModDests);

    L.gLfo = B.size();
    for (int l = 0; l < kNumGlobLfo; ++l)
        addLfo (B, "g_l" + std::to_string (l + 1) + "_", "G-LFO " + std::to_string (l + 1), "Global LFO", 0.2f + 0.3f * (float) l);
    L.gEnv = B.size();
    for (int e = 0; e < kNumGlobEnv; ++e)
    {
        const auto p = "g_e" + std::to_string (e + 1);
        const auto n = "G-Env " + std::to_string (e + 1) + " ";
        B.f (p + "a", n + "Attack", "Global Env", 0.001f, 20, 0.5f, 1.0f, "s");
        B.f (p + "d", n + "Decay", "Global Env", 0.001f, 20, 1.0f, 1.0f, "s");
        B.f (p + "s", n + "Sustain", "Global Env", 0, 1, 0.5f);
        B.f (p + "r", n + "Release", "Global Env", 0.001f, 30, 1.5f, 1.5f, "s");
    }
    L.gMat = B.size();
    addMatrix (B, "gm", "Global Mod", names::globalModSources, names::globalModDests);
    L.macro = B.size();
    for (int m = 0; m < kNumMacros; ++m)
        B.f ("macro" + std::to_string (m + 1), "Macro " + std::to_string (m + 1), "Macros", 0, 1, 0);

    // ---------------- Spectral / Resonator core
    L.core = B.size();
    {
        const std::string g = "Spectral Core";
        B.b ("c_on", "Core On", g, false);
        B.c ("c_mode", "Core Mode", g, { "Resonator", "Spectral", "Hybrid" }, 0);
        B.f ("c_blend", "Hybrid Blend", g, 0, 1, 0.5f, -1, "", "Resonator <-> Spectral");
        B.f ("c_level", "Core Level", g, 0, 1, 0.7f);
        B.c ("c_route", "Core Output", g, kCoreRoutes, 0);
        B.c ("r_model", "Resonator Model", g, { "Metal", "Glass", "Wood", "Membrane", "Strings", "Tubes", "Complex" }, 4);
        B.f ("r_decay", "Res Decay", g, 0.01f, 20, 1.5f, 1.0f, "s");
        B.f ("r_damping", "Res Damping", g, 0, 1, 0.4f);
        B.f ("r_inharm", "Res Inharmonicity", g, -1, 1, 0);
        B.f ("r_gain", "Res Resonance", g, 0, 1, 0.6f);
        B.i ("r_density", "Res Modes", g, 2, 24, 12);
        B.f ("r_spread", "Res Freq Spread", g, 0, 1, 0.1f);
        B.f ("r_excite", "Res Excitation", g, 0, 1, 0.3f, -1, "", "Impulse excitation on every note");
        B.f ("r_stereo", "Res Stereo", g, 0, 1, 0.6f);
        B.f ("r_tune", "Res Fundamental", g, -48, 48, 0, -1, "st");
        B.f ("sp_morph", "Spectral Morph", g, 0, 1, 1, -1, "", "Raw input spectrum -> harmonic structure");
        B.b ("sp_freeze", "Spectral Freeze", g, false);
        B.i ("sp_harm", "Harmonic Count", g, 1, 64, 24);
        B.f ("sp_hspread", "Harmonic Spread", g, 0, 1, 0.2f);
        B.f ("sp_oddeven", "Odd/Even", g, -1, 1, 0);
        B.f ("sp_tilt", "Spectral Tilt", g, -1, 1, -0.3f);
        B.f ("sp_density", "Spectral Density", g, 0, 1, 1);
        B.f ("sp_tune", "Spectral Fundamental", g, -48, 48, 0, -1, "st");
        B.f ("sp_inharm", "Spectral Inharm", g, 0, 1, 0);
        B.f ("sp_random", "Spectral Random", g, 0, 1, 0);
        B.f ("sp_blur", "Spectral Blur", g, 0, 0.99f, 0.2f);
        B.f ("sp_shift", "Spectral Shift", g, -24, 24, 0, -1, "st");
        B.b ("gl_on", "Global Glide On", "Global Glide", false);
        B.f ("gl_time", "Global Glide Time", "Global Glide", 0.001f, 5, 0.2f, 0.5f, "s");
        B.c ("gl_curve", "Global Glide Curve", "Global Glide", { "Linear", "Exponential" }, 1);
        B.c ("gl_mode", "Global Glide Mode", "Global Glide", { "Const Time", "Const Rate" }, 0);
        B.b ("gl_legato", "Global Glide Legato", "Global Glide", false);
        B.f ("gl_range", "Global Glide Range", "Global Glide", 1, 48, 48, -1, "st");
        B.c ("c_poly", "Core Voicing", g, { "Mono + Glide", "Poly 8" }, 1,
             "Poly: every held note gets its own resonator bank and harmonic comb. Mono: one pitch with global glide");
    }

    // ---------------- Global filters
    L.gfilt = B.size();
    for (int k = 0; k < 2; ++k)
    {
        const auto p = std::string (k == 0 ? "fa_" : "fb_");
        const auto n = std::string (k == 0 ? "Filter A " : "Filter B ");
        const auto g = std::string (k == 0 ? "Filter A" : "Filter B");
        B.b (p + "on", n + "On", g, k == 0);
        B.c (p + "type", n + "Type", g, { "SVF LP", "SVF HP", "SVF BP", "SVF Notch", "SVF LP24", "Ladder", "Comb", "Formant" }, k == 0 ? 0 : 1);
        B.f (p + "cutoff", n + "Cutoff", g, 20, 20000, k == 0 ? 12000.0f : 40.0f, 1000, "Hz");
        B.f (p + "res", n + "Resonance", g, 0, 1, 0.1f);
        B.f (p + "drive", n + "Drive", g, 0, 1, 0);
        B.f (p + "keytrk", n + "Key Track", g, 0, 1, 0);
        B.f (p + "envamt", n + "Env Amount", g, -1, 1, 0);
        B.f (p + "modamt", n + "Mod Amount", g, 0, 1, 0);
        B.f (p + "modrate", n + "Mod Rate", g, 0.01f, 20, 0.5f, 1.0f, "Hz");
        B.f (p + "stereo", n + "Stereo Offset", g, -1, 1, 0);
    }
    L.filtGlobal = B.size();
    B.c ("f_routing", "Filter Routing", "Filters", { "Serial", "Parallel", "Split", "Dual Mono" }, 0);
    B.f ("fenv_a", "Filter Env Attack", "Filters", 0.001f, 20, 0.01f, 1.0f, "s");
    B.f ("fenv_d", "Filter Env Decay", "Filters", 0.001f, 20, 0.6f, 1.0f, "s");
    B.f ("fenv_s", "Filter Env Sustain", "Filters", 0, 1, 0.4f);
    B.f ("fenv_r", "Filter Env Release", "Filters", 0.001f, 30, 0.8f, 1.5f, "s");

    // ---------------- Pulse / Arp / Seq
    L.pulse = B.size();
    B.b ("pu_on", "Pulse On", "Pulse", false);
    B.c ("pu_mode", "Pulse Mode", "Pulse", { "Amplitude", "Spectral", "Filter", "Hybrid" }, 0);
    B.c ("pu_wave", "Pulse Wave", "Pulse", { "Sine", "Triangle", "Square", "Saw Up", "Saw Down", "Trapezoid", "Random", "Custom" }, 5);
    B.b ("pu_sync", "Pulse DAW Sync", "Pulse", true);
    B.c ("pu_div", "Pulse Division", "Pulse", names::divisions, 4);
    B.f ("pu_rate", "Pulse Free Rate", "Pulse", 0.05f, 30, 4, 2.0f, "Hz");
    B.f ("pu_depth", "Pulse Depth", "Pulse", 0, 1, 0.8f);
    B.f ("pu_gate", "Pulse Gate", "Pulse", 0.05f, 1, 0.5f);
    B.f ("pu_swing", "Pulse Swing", "Pulse", 0, 0.75f, 0);
    B.f ("pu_phase", "Pulse Phase", "Pulse", 0, 1, 0);
    B.f ("pu_stereo", "Pulse Stereo", "Pulse", 0, 1, 0, -1, "", "Right-channel phase offset");
    B.c ("pu_dest2", "Pulse Extra Dest", "Pulse", { "None", "Resonator Decay", "Harmonic Spread", "Noise Density", "Granular Density", "Stereo Width", "Delay Send", "Reverb Send" }, 0);
    for (int k = 0; k < kUserPoints; ++k)
        B.f ("pu_c" + std::to_string (k + 1), "Pulse Custom " + std::to_string (k + 1), "Pulse", 0, 1, (k % 4 == 0) ? 1.0f : ((k % 2) ? 0.0f : 0.55f), -1, "", "Step level of the Custom pulse shape");

    L.arp = B.size();
    B.b ("ar_on", "Arp On", "Arpeggiator", false);
    B.c ("ar_mode", "Arp Mode", "Arpeggiator", { "Up", "Down", "Up/Down", "Random", "Chord", "As Played" }, 0);
    B.c ("ar_div", "Arp Rate", "Arpeggiator", names::divisions, 4);
    B.i ("ar_oct", "Arp Octaves", "Arpeggiator", 1, 4, 1);
    B.f ("ar_gate", "Arp Gate", "Arpeggiator", 0.05f, 1, 0.6f);
    B.f ("ar_swing", "Arp Swing", "Arpeggiator", 0, 0.75f, 0);
    B.i ("ar_vel", "Arp Velocity", "Arpeggiator", 0, 127, 0, "0 = as played");
    B.b ("ar_latch", "Arp Latch", "Arpeggiator", false);
    B.b ("ar_midiout", "Arp MIDI Out", "Arpeggiator", false);

    L.seq = B.size();
    B.b ("sq_on", "Seq On", "Sequencer", false);
    B.i ("sq_len", "Seq Length", "Sequencer", 1, kSeqSteps, 16);
    B.c ("sq_div", "Seq Rate", "Sequencer", names::divisions, 4);
    B.f ("sq_swing", "Seq Swing", "Sequencer", 0, 0.75f, 0);
    B.f ("sq_gate", "Seq Gate", "Sequencer", 0.05f, 1, 0.5f);
    B.i ("sq_root", "Seq Root", "Sequencer", 24, 96, 48);
    L.seqStep = B.size();
    for (int s = 0; s < kSeqSteps; ++s)
    {
        const auto p = "sq" + std::to_string (s + 1) + "_";
        const auto n = "Step " + std::to_string (s + 1) + " ";
        B.b (p + "on", n + "On", "Sequencer Steps", (s % 4) != 3);
        B.i (p + "note", n + "Note", "Sequencer Steps", -24, 24, 0);
        B.f (p + "vel", n + "Velocity", "Sequencer Steps", 0, 1, 0.8f);
        B.f (p + "prob", n + "Probability", "Sequencer Steps", 0, 1, 1);
        B.i (p + "ratchet", n + "Ratchet", "Sequencer Steps", 1, 4, 1);
        B.b (p + "slide", n + "Slide", "Sequencer Steps", false);
        B.f (p + "mod", n + "Mod", "Sequencer Steps", 0, 1, 0);
    }

    // ---------------- Effects
    L.rev = B.size();
    B.b ("rv_on", "Reverb On", "Reverb", true);
    B.c ("rv_algo", "Reverb Algorithm", "Reverb", { "Studio Room", "Concert Hall", "Cathedral", "Plate", "Shimmer", "Infinite" }, 1);
    B.f ("rv_decay", "Reverb Decay", "Reverb", 0.1f, 120, 3.5f, 4.0f, "s");
    B.f ("rv_predelay", "Pre-Delay", "Reverb", 0, 500, 20, 80, "ms");
    B.f ("rv_size", "Reverb Size", "Reverb", 0, 1, 0.6f);
    B.f ("rv_diffusion", "Reverb Diffusion", "Reverb", 0, 1, 0.75f);
    B.f ("rv_moddepth", "Reverb Mod Depth", "Reverb", 0, 1, 0.3f);
    B.f ("rv_modrate", "Reverb Mod Rate", "Reverb", 0.01f, 5, 0.4f, 0.5f, "Hz");
    B.c ("rv_modshape", "Reverb Mod Shape", "Reverb", { "Sine", "Random", "Drift", "Complex" }, 2);
    B.f ("rv_earlylate", "Early/Late", "Reverb", 0, 1, 0.7f);
    B.f ("rv_width", "Reverb Width", "Reverb", 0, 1.5f, 1);
    B.b ("rv_freeze", "Reverb Freeze", "Reverb", false);
    B.f ("rv_duck", "Reverb Ducking", "Reverb", 0, 1, 0);
    B.f ("rv_lowcut", "Reverb Low Cut", "Reverb", 20, 2000, 80, 200, "Hz");
    B.f ("rv_highcut", "Reverb High Cut", "Reverb", 1000, 20000, 9000, 6000, "Hz");
    B.f ("rv_mix", "Reverb Mix", "Reverb", 0, 1, 0.25f);

    L.dly = B.size();
    B.b ("dl_on", "Delay On", "Delay", false);
    B.c ("dl_algo", "Delay Algorithm", "Delay", { "Analog", "Tape", "Digital", "Ping Pong", "Multi-Tap", "Diffusion" }, 2);
    B.f ("dl_timel", "Delay Time L", "Delay", 1, 10000, 375, 500, "ms");
    B.f ("dl_timer", "Delay Time R", "Delay", 1, 10000, 500, 500, "ms");
    B.b ("dl_sync", "Delay Sync", "Delay", true);
    B.c ("dl_divl", "Delay Div L", "Delay", names::divisions, 15);
    B.c ("dl_divr", "Delay Div R", "Delay", names::divisions, 2);
    B.f ("dl_fb", "Delay Feedback", "Delay", 0, 1.0f, 0.4f);
    B.f ("dl_cross", "Delay Crossfeed", "Delay", 0, 1, 0);
    B.f ("dl_width", "Delay Width", "Delay", 0, 1, 1);
    B.f ("dl_diffusion", "Delay Diffusion", "Delay", 0, 1, 0);
    B.f ("dl_sat", "Delay Saturation", "Delay", 0, 1, 0);
    B.f ("dl_moddepth", "Delay Mod Depth", "Delay", 0, 1, 0);
    B.f ("dl_modrate", "Delay Mod Rate", "Delay", 0.01f, 10, 0.5f, 1.0f, "Hz");
    B.c ("dl_modshape", "Delay Mod Shape", "Delay", { "Sine", "Triangle", "Random", "Smooth Random", "S&H", "Drift" }, 0);
    B.f ("dl_wow", "Wow", "Delay", 0, 1, 0);
    B.f ("dl_flutter", "Flutter", "Delay", 0, 1, 0);
    B.f ("dl_duck", "Delay Ducking", "Delay", 0, 1, 0);
    B.b ("dl_freeze", "Delay Freeze", "Delay", false);
    B.b ("dl_reverse", "Delay Reverse", "Delay", false);
    B.f ("dl_lowcut", "Delay Fb Low Cut", "Delay", 20, 2000, 60, 200, "Hz");
    B.f ("dl_highcut", "Delay Fb High Cut", "Delay", 500, 20000, 12000, 5000, "Hz");
    B.f ("dl_mix", "Delay Mix", "Delay", 0, 1, 0.25f);

    L.cho = B.size();
    B.b ("ch_on", "Chorus On", "Chorus", false);
    B.c ("ch_mode", "Chorus Mode", "Chorus", { "Chorus", "Ensemble", "Dimension", "Wide" }, 0);
    B.f ("ch_rate", "Chorus Rate", "Chorus", 0.01f, 10, 0.6f, 1.0f, "Hz");
    B.f ("ch_depth", "Chorus Depth", "Chorus", 0, 1, 0.4f);
    B.f ("ch_delay", "Chorus Delay", "Chorus", 1, 40, 12, -1, "ms");
    B.f ("ch_fb", "Chorus Feedback", "Chorus", -0.9f, 0.9f, 0);
    B.f ("ch_width", "Chorus Width", "Chorus", 0, 1, 1);
    B.i ("ch_voices", "Chorus Voices", "Chorus", 1, 6, 3);
    B.f ("ch_mix", "Chorus Mix", "Chorus", 0, 1, 0.4f);

    L.pha = B.size();
    B.b ("ph_on", "Phaser On", "Phaser", false);
    B.c ("ph_mode", "Phaser Mode", "Phaser", { "Phaser", "Flanger", "Jet Flanger" }, 0);
    B.f ("ph_rate", "Phaser Rate", "Phaser", 0.01f, 10, 0.25f, 1.0f, "Hz");
    B.f ("ph_depth", "Phaser Depth", "Phaser", 0, 1, 0.6f);
    B.f ("ph_fb", "Phaser Feedback", "Phaser", 0, 0.95f, 0.5f);
    B.i ("ph_stages", "Phaser Stages", "Phaser", 2, 12, 6);
    B.f ("ph_center", "Phaser Centre", "Phaser", 100, 8000, 900, 800, "Hz");
    B.f ("ph_stereo", "Phaser Stereo", "Phaser", 0, 1, 0.5f);
    B.f ("ph_mix", "Phaser Mix", "Phaser", 0, 1, 0.5f);

    L.sat = B.size();
    B.b ("sa_on", "Saturation On", "Saturation", false);
    B.c ("sa_mode", "Saturation Mode", "Saturation", { "Tape", "Tube", "Analog", "Soft Clip", "Hard Clip", "Digital" }, 0);
    B.f ("sa_drive", "Sat Drive", "Saturation", 0, 1, 0.3f);
    B.f ("sa_tone", "Sat Tone", "Saturation", -1, 1, 0);
    B.f ("sa_bias", "Sat Bias", "Saturation", -1, 1, 0);
    B.f ("sa_mix", "Sat Mix", "Saturation", 0, 1, 1);
    B.f ("sa_out", "Sat Output", "Saturation", -24, 12, 0, -1, "dB");
    B.c ("sa_quality", "Oversampling", "Saturation", { "1x", "2x", "4x" }, 1);

    L.gra = B.size();
    B.b ("gr_on", "Granular On", "Granular", false);
    B.f ("gr_size", "Grain Size", "Granular", 10, 500, 90, 100, "ms");
    B.f ("gr_density", "Grain Density", "Granular", 1, 100, 20, 20, "/s");
    B.f ("gr_pos", "Grain Position", "Granular", 0, 2000, 200, 400, "ms");
    B.f ("gr_pitch", "Grain Pitch", "Granular", -24, 24, 0, -1, "st");
    B.f ("gr_random", "Grain Random", "Granular", 0, 1, 0.3f);
    B.f ("gr_spread", "Grain Spread", "Granular", 0, 1, 0.7f);
    B.f ("gr_fb", "Grain Feedback", "Granular", 0, 0.9f, 0);
    B.b ("gr_freeze", "Grain Freeze", "Granular", false);
    B.f ("gr_mix", "Grain Mix", "Granular", 0, 1, 0.4f);

    L.sfx = B.size();
    B.b ("sx_on", "Spectral FX On", "Spectral FX", false);
    B.b ("sx_freeze", "SpecFX Freeze", "Spectral FX", false);
    B.f ("sx_shift", "SpecFX Pitch Shift", "Spectral FX", -24, 24, 0, -1, "st");
    B.f ("sx_blur", "SpecFX Blur", "Spectral FX", 0, 0.99f, 0.3f);
    B.f ("sx_fb", "SpecFX Feedback", "Spectral FX", 0, 0.95f, 0);
    B.f ("sx_morph", "SpecFX Morph", "Spectral FX", 0, 1, 0, -1, "", "Live spectrum <-> frozen spectrum");
    B.f ("sx_fshift", "SpecFX Freq Shift", "Spectral FX", -1000, 1000, 0, -1, "Hz");
    B.f ("sx_mix", "SpecFX Mix", "Spectral FX", 0, 1, 0.5f);
    B.b ("sx_align", "SpecFX Align Dry", "Spectral FX", true, "Delays the dry signal by the FFT latency (43 ms @ 48 kHz) so dry and wet line up");

    L.spa = B.size();
    B.b ("spa_on", "Spatial On", "Spatial", true);
    B.f ("spa_width", "Spatial Width", "Spatial", 0, 2, 1);
    B.f ("spa_ms", "Mid/Side Balance", "Spatial", -1, 1, 0);
    B.f ("spa_rot", "Stereo Rotation", "Spatial", -1, 1, 0);
    B.f ("spa_move", "Spatial Movement", "Spatial", 0, 1, 0);
    B.f ("spa_monobass", "Mono Bass Below", "Spatial", 20, 500, 20, 120, "Hz");
    B.f ("spa_balance", "Output Balance", "Spatial", -1, 1, 0);

    L.fxg = B.size();
    B.c ("fx_routing", "FX Routing", "Effects", { "Reverb > Delay", "Delay > Reverb", "Parallel", "Rev Fb > Delay", "Dly Fb > Reverb" }, 1);
    B.b ("itx_on", "Infinite Texture", "Effects", false);
    B.f ("itx_amount", "Texture Amount", "Effects", 0, 1, 0.7f);
    B.f ("itx_evolve", "Texture Evolve", "Effects", 0, 1, 0.4f);

    L.eqRvPre = B.size();  addEq (B, "rpe_", "Reverb Pre EQ");
    L.eqRvPost = B.size(); addEq (B, "rqe_", "Reverb Post EQ");
    L.eqDlPre = B.size();  addEq (B, "dpe_", "Delay Pre EQ");
    L.eqDlFb = B.size();   addEq (B, "dfe_", "Delay Feedback EQ");

    L.master = B.size();
    B.f ("m_volume", "Master Volume", "Master", -60, 6, -6, -12, "dB");
    B.f ("m_output", "Output Level", "Master", -24, 6, 0, -1, "dB");
    B.b ("m_clipguard", "Clip Guard", "Master", true, "Soft limiter at 0 dBFS");
    B.b ("m_mpe", "MPE Mode", "Master", false);
    L.total = B.size();

    Built r; r.defs = std::move (B.d); r.lay = L;
    for (int k = 0; k < (int) r.defs.size(); ++k) r.index[r.defs[(size_t) k].id] = k;
    return r;
}

const Built& built() { static const Built b = build(); return b; }
} // namespace

const std::vector<ParamDef>& paramDefs() { return built().defs; }
const Layout& layout() { return built().lay; }
int findParam (const std::string& id)
{
    const auto& m = built().index; auto it = m.find (id);
    return it == m.end() ? -1 : it->second;
}
} // namespace stoch
