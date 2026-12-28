#define _USE_MATH_DEFINES // M_PI on MSVC
// STOCH core DSP tests — framework-free, compiled with any C++20 compiler.
// Build:  see tests/CMakeLists.txt  (target: stoch_core_tests)
#include "../Source/core/StochEngine.h"
#include "../Source/plugin/FactoryPresets.h"
#include <chrono>
#include <memory>
#include <cstdio>
#include <set>
#include <string>

using namespace stoch;
// Engines are heap-allocated in the tests: MSVC does not share stack slots between scopes, and
// 15 engines x 68 KB in main() exceed the 1 MB default Windows stack.

static int failures = 0, passes = 0;
#define CHECK(cond, msg) do { if (cond) { ++passes; std::printf ("  [ok]   %s\n", msg); } else { ++failures; std::printf ("  [FAIL] %s  (%s:%d)\n", msg, __FILE__, __LINE__); } } while (0)

static void setP (StochEngine& e, const char* id, float v)
{
    const int i = findParam (id);
    if (i < 0) { std::printf ("unknown param %s\n", id); ++failures; return; }
    e.params()[i] = v;
}

struct Render
{
    std::vector<float> L, R;
    float peak() const { float p = 0; for (size_t i = 0; i < L.size(); ++i) p = std::max (p, std::max (std::fabs (L[i]), std::fabs (R[i]))); return p; }
    float rms() const { double s = 0; for (size_t i = 0; i < L.size(); ++i) s += L[i] * L[i] + R[i] * R[i]; return (float) std::sqrt (s / (2.0 * (double) L.size() + 1)); }
    bool finite() const { for (size_t i = 0; i < L.size(); ++i) if (! std::isfinite (L[i]) || ! std::isfinite (R[i])) return false; return true; }
};

// Render `seconds` with a MIDI script: list of (time, status, d1, d2)
struct Ev { double t; uint8_t s, a, b; };
static Render run (StochEngine& e, double seconds, std::vector<Ev> evs, double bpm = 120, bool playing = false, int block = 256)
{
    Render r; const int total = (int) (seconds * e.sampleRate());
    r.L.resize ((size_t) total); r.R.resize ((size_t) total);
    std::sort (evs.begin(), evs.end(), [] (const Ev& a, const Ev& b) { return a.t < b.t; });
    size_t ei = 0; double ppq = 0;
    std::vector<MidiMsg> mm;
    for (int pos = 0; pos < total; pos += block)
    {
        const int n = std::min (block, total - pos);
        mm.clear();
        while (ei < evs.size() && evs[ei].t * e.sampleRate() < pos + n)
        {
            MidiMsg m; m.offset = std::max (0, (int) (evs[ei].t * e.sampleRate()) - pos); m.status = evs[ei].s; m.d1 = evs[ei].a; m.d2 = evs[ei].b;
            mm.push_back (m); ++ei;
        }
        Transport tr; tr.bpm = bpm; tr.playing = playing; tr.hostHasPpq = playing; tr.ppq = ppq;
        NoteSink out;
        e.process (r.L.data() + pos, r.R.data() + pos, n, mm.data(), (int) mm.size(), tr, &out);
        ppq += n * bpm / 60.0 / e.sampleRate();
    }
    return r;
}

static void silenceAll (StochEngine& e)
{
    for (int k = 1; k <= 8; ++k) setP (e, ("n" + std::to_string (k) + "_on").c_str(), 0);
    setP (e, "s_on", 0); setP (e, "rv_on", 0); setP (e, "spa_on", 0); setP (e, "fa_on", 0); setP (e, "fb_on", 0);
}

static void writeWav (const char* path, const Render& r, int sr)
{
    FILE* f = std::fopen (path, "wb"); if (! f) return;
    const uint32_t n = (uint32_t) r.L.size(), data = n * 4;
    auto w32 = [&] (uint32_t v) { std::fwrite (&v, 4, 1, f); };
    auto w16 = [&] (uint16_t v) { std::fwrite (&v, 2, 1, f); };
    std::fwrite ("RIFF", 1, 4, f); w32 (36 + data); std::fwrite ("WAVEfmt ", 1, 8, f);
    w32 (16); w16 (1); w16 (2); w32 ((uint32_t) sr); w32 ((uint32_t) sr * 4); w16 (4); w16 (16);
    std::fwrite ("data", 1, 4, f); w32 (data);
    for (uint32_t i = 0; i < n; ++i)
    {
        const int16_t a = (int16_t) std::lrint (clampv (r.L[i], -1.0f, 1.0f) * 32767.0f);
        const int16_t b = (int16_t) std::lrint (clampv (r.R[i], -1.0f, 1.0f) * 32767.0f);
        std::fwrite (&a, 2, 1, f); std::fwrite (&b, 2, 1, f);
    }
    std::fclose (f);
}

int main (int argc, char** argv)
{
    const bool demo = argc > 1 && std::string (argv[1]) == "--demo";
    if (argc > 1 && std::string (argv[1]) == "--params-md")
    {
        std::printf ("# STOCH Parameter Reference\n\nGenerated from `Source/core/Params.cpp` (single source of truth) by `stoch_core_tests --params-md`.\n");
        std::printf ("All %d parameters are host-automatable. Values are native units; choice lists in brackets.\n", (int) paramDefs().size());
        std::string group;
        for (const auto& d : paramDefs())
        {
            if (d.group != group)
            {
                group = d.group;
                std::printf ("\n## %s\n\n| ID | Name | Type | Range | Default | Notes |\n|---|---|---|---|---|---|\n", group.c_str());
            }
            std::string type = d.type == PType::Bool ? "bool" : d.type == PType::Choice ? "choice" : d.type == PType::Int ? "int" : "float";
            std::string range;
            if (d.type == PType::Choice) { range = "["; for (size_t i = 0; i < d.choices.size(); ++i) range += (i ? ", " : "") + d.choices[i]; range += "]"; }
            else if (d.type == PType::Bool) range = "off / on";
            else { char b[64]; std::snprintf (b, sizeof b, "%g … %g %s", d.min, d.max, d.unit.c_str()); range = b; }
            std::string def;
            if (d.type == PType::Choice) def = d.choices[(size_t) d.def];
            else if (d.type == PType::Bool) def = d.def > 0.5f ? "on" : "off";
            else { char b[32]; std::snprintf (b, sizeof b, "%g", d.def); def = b; }
            std::printf ("| `%s` | %s | %s | %s | %s | %s |\n", d.id.c_str(), d.name.c_str(), type.c_str(), range.c_str(), def.c_str(), d.tip.c_str());
        }
        return 0;
    }
    std::printf ("STOCH core tests\n");

    // ---------------------------------------------------------------- params
    {
        std::printf ("Parameters\n");
        const auto& d = paramDefs();
        std::set<std::string> ids; bool rangeOk = true;
        for (auto& p : d) { ids.insert (p.id); if (p.def < p.min || p.def > p.max || p.min >= p.max) rangeOk = false; }
        CHECK (ids.size() == d.size(), "parameter IDs are unique");
        CHECK (rangeOk, "every default lies inside its range");
        CHECK ((int) d.size() == layout().total, "layout total matches table");
        std::printf ("         %d parameters\n", (int) d.size());
    }

    // ---------------------------------------------------------------- FFT
    {
        std::printf ("FFT\n");
        Fft f; f.init (11); std::vector<cpx> x (2048), y;
        Rng r; for (auto& v : x) v = cpx (r.bipolar(), r.bipolar());
        y = x; f.transform (y.data(), false); f.transform (y.data(), true);
        float err = 0; for (int i = 0; i < 2048; ++i) err = std::max (err, std::abs (y[(size_t) i] / 2048.0f - x[(size_t) i]));
        CHECK (err < 1e-4f, "forward+inverse round trip error < 1e-4");
    }

    // ---------------------------------------------------------------- noise engines
    {
        std::printf ("Noise engines 1-8\n");
        for (int t = 0; t < 8; ++t)
        {
            NoiseEngine ne; ne.prepare (48000, (NoiseType) t);
            NoiseControl c; c.level = 0.8f; c.envAmt = 0; c.note = 60;
            std::vector<float> L (48000), R (48000), env (kSubBlock, 1.0f);
            for (int i = 0; i < 48000; i += kSubBlock) ne.render (L.data() + i, R.data() + i, kSubBlock, c, env.data());
            double s = 0, m = 0; bool fin = true;
            for (int i = 0; i < 48000; ++i) { s += L[(size_t) i] * L[(size_t) i]; m += L[(size_t) i]; fin &= std::isfinite (L[(size_t) i]); }
            const float rms = (float) std::sqrt (s / 48000.0), dc = (float) (m / 48000.0);
            char msg[160]; std::snprintf (msg, sizeof msg, "engine %d %-12s rms %.3f  dc %+.4f", t + 1, names::noiseEngines[(size_t) t].c_str(), rms, dc);
            CHECK (fin && rms > 0.01f && rms < 1.0f && std::fabs (dc) < 0.1f, msg);
        }
    }

    // ---------------------------------------------------------------- oscillator accuracy
    {
        std::printf ("Engine 9\n");
        auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512); silenceAll (e);
        setP (e, "s_on", 1); setP (e, "s_o1wave", 0); setP (e, "s_o2level", 0); setP (e, "s_o3level", 0); setP (e, "s_drift", 0);
        setP (e, "s_cutoff", 20000); setP (e, "s_flttype", 1); setP (e, "s_res", 0); setP (e, "s_fltenv", 0); setP (e, "s_keytrk", 0); setP (e, "s_drive", 0);
        auto r = run (e, 1.0, { { 0.0, 0x90, 69, 100 } });
        int zc = 0; for (size_t i = 24000; i + 1 < 48000; ++i) if (r.L[i] <= 0 && r.L[i + 1] > 0) ++zc;
        const float hz = (float) zc / 0.5f;
        char msg[100]; std::snprintf (msg, sizeof msg, "A4 sine measured %.1f Hz (expected 440)", hz);
        CHECK (std::fabs (hz - 440.0f) < 3.0f, msg);

        // polyphony limit
        auto pOwner = std::make_unique<StochEngine>(); StochEngine& p = *pOwner; p.prepare (48000, 512); silenceAll (p); setP (p, "s_on", 1);
        std::vector<Ev> ev; for (int k = 0; k < 12; ++k) ev.push_back ({ 0.01 * k, 0x90, (uint8_t) (48 + k), 100 });
        run (p, 0.3, ev);
        CHECK (p.voiceCount.load() <= kMaxVoices && p.voiceCount.load() >= 7, "12 held notes -> at most 8 voices (voice stealing)");

        // unison + supersaw sanity
        auto uOwner = std::make_unique<StochEngine>(); StochEngine& u = *uOwner; u.prepare (48000, 512); silenceAll (u); setP (u, "s_on", 1); setP (u, "s_voicemode", 3); setP (u, "s_univoices", 8); setP (u, "s_oscmode", 2);
        auto ru = run (u, 0.5, { { 0, 0x90, 60, 100 }, { 0, 0x90, 64, 100 }, { 0, 0x90, 67, 100 } });
        CHECK (ru.finite() && ru.rms() > 0.01f, "unison x8 supersaw chord renders");

        // mono glide: pitch must pass through intermediate frequencies
        auto gOwner = std::make_unique<StochEngine>(); StochEngine& g = *gOwner; g.prepare (48000, 512); silenceAll (g); setP (g, "s_on", 1); setP (g, "s_voicemode", 2);
        setP (g, "s_glideon", 1); setP (g, "s_glidetime", 0.5f); setP (g, "s_glidecurve", 0); setP (g, "s_o1wave", 0); setP (g, "s_o2level", 0); setP (g, "s_drift", 0);
        setP (g, "s_cutoff", 20000); setP (g, "s_flttype", 1); setP (g, "s_fltenv", 0); setP (g, "s_keytrk", 0);
        auto rg = run (g, 1.0, { { 0.0, 0x90, 57, 100 }, { 0.3, 0x90, 69, 100 } });
        int z2 = 0; for (size_t i = (size_t) (0.5 * 48000); i < (size_t) (0.6 * 48000); ++i) if (rg.L[i] <= 0 && rg.L[i + 1] > 0) ++z2;
        const float mid = (float) z2 / 0.1f;
        std::snprintf (msg, sizeof msg, "legato glide mid-point %.0f Hz (between 220 and 440)", mid);
        CHECK (mid > 250 && mid < 420, msg);
    }

    // ---------------------------------------------------------------- envelopes and LFOs
    {
        std::printf ("Modulators\n");
        Adsr a; a.setSampleRate (48000); a.set (0.1f, 0.2f, 0.5f, 0.3f); a.gateOn();
        int n = 0; while (a.getStage() == Adsr::Attack && n < 48000) { a.next(); ++n; }
        CHECK (std::abs (n - 4800) < 50, "attack 100 ms reaches peak in 100 ms");
        for (int i = 0; i < 48000; ++i) a.next();
        CHECK (std::fabs (a.value() - 0.5f) < 1e-3f, "decay settles at sustain level");
        a.gateOff(); for (int i = 0; i < 48000; ++i) a.next();
        CHECK (! a.active(), "release reaches idle");

        Lfo l; l.setSampleRate (48000); LfoSettings s; s.on = true; s.rate = 2.0f; s.wave = 2; // saw up
        float prev = -2; int wraps = 0;
        for (int i = 0; i < 48000; i += 32) { const float v = l.advance (s, 32, 120, 0, false); if (v < prev - 1.0f) ++wraps; prev = v; }
        CHECK (wraps == 2, "2 Hz LFO wraps twice per second");
        Lfo ls; ls.setSampleRate (48000); s.sync = true; s.div = 2; s.trig = 0; // 1/4 at 120 bpm = 2 Hz, host locked
        wraps = 0; prev = -2; double ppq = 0;
        for (int i = 0; i < 52800; i += 32) { const float v = ls.advance (s, 32, 120, ppq, true); ppq += 32.0 * 2.0 / 48000.0; if (v < prev - 1.0f) ++wraps; prev = v; }
        CHECK (wraps == 2, "tempo-synced 1/4 LFO follows host PPQ");
    }

    // ---------------------------------------------------------------- filters / resonator
    {
        std::printf ("Filters and resonator stability\n");
        bool ok = true; Rng r;
        for (int t = 0; t < 8; ++t)
        {
            MultiFilter f; f.prepare (48000); f.set (t, 1000, 1.0f, 1.0f, 48000);
            for (int i = 0; i < 96000; ++i) { const float y = f.process (r.bipolar()); if (! std::isfinite (y) || std::fabs (y) > 50.0f) ok = false; }
        }
        CHECK (ok, "all 8 filter types bounded at max resonance + drive");
        Ladder lad; lad.set (500, 1.0f, 48000); float pk = 0;
        for (int i = 0; i < 96000; ++i) pk = std::max (pk, std::fabs (lad.process (i == 0 ? 1.0f : 0.0f, 0.0f)));
        CHECK (std::isfinite (pk) && pk < 10.0f, "ladder self-oscillation stays bounded");

        Resonator rs; rs.prepare (48000);
        for (int m = 0; m < 7; ++m)
        {
            Resonator::Settings s; s.model = m; s.decay = 20; s.gain = 1; s.count = 24; rs.update (s, 36);
            std::vector<float> in (48000, 0.0f), oL (48000), oR (48000); in[0] = 1.0f;
            rs.process (in.data(), in.data(), oL.data(), oR.data(), 48000);
            bool f = true; for (float v : oL) f &= std::isfinite (v) && std::fabs (v) <= 1.0f;
            if (! f) ok = false;
        }
        CHECK (ok, "resonator: 7 models x 24 modes x 20 s decay stable");
    }

    // ---------------------------------------------------------------- spectral
    {
        std::printf ("Spectral processor\n");
        SpectralProcessor sp; sp.prepare (48000);
        SpectralProcessor::Settings s; s.harmonic = false; s.morph = 0; s.blur = 0;
        std::vector<float> in (48000), oL (48000), oR (48000);
        for (int i = 0; i < 48000; ++i) in[(size_t) i] = std::sin (kTwoPi * 440.0f * (float) i / 48000.0f) * 0.5f;
        for (int i = 0; i < 48000; i += 32) sp.process (in.data() + i, in.data() + i, oL.data() + i, oR.data() + i, 32, s);
        float err = 0;
        for (int i = 10000; i < 40000; ++i) err = std::max (err, std::fabs (oL[(size_t) i] - in[(size_t) (i - sp.latency())]));
        char msg[100]; std::snprintf (msg, sizeof msg, "identity STFT reconstruction error %.5f (latency %d)", err, sp.latency());
        CHECK (err < 2e-3f, msg);

        // harmonic mask: white noise -> energy concentrated at harmonics of 220 Hz
        SpectralProcessor h; h.prepare (48000);
        SpectralProcessor::Settings hs; hs.harmonic = true; hs.morph = 1; hs.harmonics = 8; hs.hSpread = 0; hs.fundamentalHz = 220; hs.blur = 0;
        Rng r; for (auto& v : in) v = r.bipolar() * 0.3f;
        for (int i = 0; i < 48000; i += 32) h.process (in.data() + i, in.data() + i, oL.data() + i, oR.data() + i, 32, hs);
        auto band = [&] (float f) { double re = 0, im = 0; for (int i = 20000; i < 44000; ++i) { const double ph = 2 * M_PI * f * i / 48000.0; re += oL[(size_t) i] * std::cos (ph); im += oL[(size_t) i] * std::sin (ph); } return std::sqrt (re * re + im * im); };
        const double on = band (440), off = band (330);
        std::snprintf (msg, sizeof msg, "noise -> harmonic structure: 440 Hz / 330 Hz ratio %.1f", on / std::max (1e-9, off));
        CHECK (on > off * 4.0, msg);
    }

    // ---------------------------------------------------------------- effects
    {
        std::printf ("Effects\n");
        Reverb rv; rv.prepare (48000);
        Reverb::Settings s; s.decay = 2.0f; s.mix = 1.0f; s.preDelayMs = 0; s.duck = 0;
        std::vector<float> L (48000 * 4, 0.0f), R (48000 * 4, 0.0f); L[0] = R[0] = 1.0f;
        for (size_t i = 0; i < L.size(); i += 32) rv.process (L.data() + i, R.data() + i, 32, s);
        auto energy = [&] (int a, int b) { double e = 0; for (int i = a; i < b; ++i) e += L[(size_t) i] * L[(size_t) i]; return e; };
        const double e1 = energy (4800, 14400), e2 = energy (4800 + 96000, 14400 + 96000);
        const double dropDb = 10.0 * std::log10 (e1 / std::max (1e-20, e2));
        char msg[120]; std::snprintf (msg, sizeof msg, "reverb T60=2 s: energy drop over 2 s = %.1f dB (target ~60)", dropDb);
        CHECK (dropDb > 40 && dropDb < 85, msg);

        for (int algo = 0; algo < 6; ++algo)
        {
            Reverb r2; r2.prepare (48000); Reverb::Settings x; x.algo = algo; x.decay = 120; x.mix = 1;
            std::vector<float> a (48000 * 6), b (48000 * 6); Rng rr;
            for (size_t i = 0; i < a.size(); ++i) { a[i] = i < 48000 ? rr.bipolar() : 0.0f; b[i] = a[i]; }
            for (size_t i = 0; i < a.size(); i += 32) r2.process (a.data() + i, b.data() + i, 32, x);
            float pk = 0; bool f = true; for (float v : a) { pk = std::max (pk, std::fabs (v)); f &= std::isfinite (v); }
            std::snprintf (msg, sizeof msg, "reverb algo %d at 120 s decay bounded (peak %.2f)", algo, pk);
            CHECK (f && pk < 8.0f, msg);
        }

        Delay d; d.prepare (48000); Delay::Settings ds; ds.feedback = 1.0f; ds.mix = 1; ds.timeL = 50; ds.timeR = 70; ds.sat = 0.5f;
        std::vector<float> a (48000 * 10), b (48000 * 10); Rng rr;
        for (size_t i = 0; i < a.size(); ++i) { a[i] = rr.bipolar() * 0.9f; b[i] = a[i]; }
        for (size_t i = 0; i < a.size(); i += 32) d.process (a.data() + i, b.data() + i, 32, ds);
        float pk = 0; for (float v : a) pk = std::max (pk, std::fabs (v));
        std::snprintf (msg, sizeof msg, "delay feedback 100 %% with constant input bounded (peak %.2f)", pk);
        CHECK (std::isfinite (pk) && pk < 3.0f, msg);
    }

    // ---------------------------------------------------------------- polyphonic core, MPE, dry align
    {
        std::printf ("Polyphonic core / MPE / Spectral FX alignment\n");
        // band power around f, averaged over 4096-sample Hann windows (works for tonal noise bands too)
        auto toneAt = [] (const Render& r, float f, size_t a, size_t b)
        {
            double acc = 0; int nw = 0;
            for (size_t w0 = a; w0 + 4096 <= b; w0 += 2048, ++nw)
            {
                double re = 0, im = 0;
                for (size_t i = 0; i < 4096; ++i)
                {
                    const double win = 0.5 - 0.5 * std::cos (2 * M_PI * (double) i / 4096.0), ph = 2 * M_PI * f * (double) (w0 + i) / 48000.0;
                    re += r.L[w0 + i] * win * std::cos (ph); im += r.L[w0 + i] * win * std::sin (ph);
                }
                acc += (re * re + im * im);
            }
            return std::sqrt (acc / std::max (1, nw)) / 4096.0;
        };
        for (int mode = 0; mode < 2; ++mode)
        {
            auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512); silenceAll (e);
            setP (e, "n1_on", 1); setP (e, "n1_envamt", 0); setP (e, "n1_send", 1); setP (e, "n1_route", 4); setP (e, "n1_level", 0.5f);
            setP (e, "c_on", 1); setP (e, "c_mode", (float) mode); setP (e, "c_route", 3); setP (e, "r_model", 4); setP (e, "r_decay", 2); setP (e, "sp_harm", 6);
            setP (e, "sp_hspread", 0); setP (e, "nenv_s", 1);
            auto r = run (e, 2.0, { { 0.0, 0x90, 72, 100 }, { 0.05, 0x90, 76, 100 }, { 0.1, 0x90, 79, 100 } });
            const double a = toneAt (r, midiToHz (72), 48000, 96000), b = toneAt (r, midiToHz (76), 48000, 96000), c = toneAt (r, midiToHz (79), 48000, 96000);
            const double off = std::max (toneAt (r, 590.0f, 48000, 96000), toneAt (r, 722.0f, 48000, 96000));
            char msg[200]; std::snprintf (msg, sizeof msg, "poly %s: C5/E5/G5 all present (%.4f %.4f %.4f vs between-notes %.4f)", mode ? "spectral" : "resonator", a, b, c, off);
            CHECK (a > off * 2 && b > off * 2 && c > off * 2, msg);
        }
        {
            auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512); silenceAll (e);
            setP (e, "s_on", 1); setP (e, "m_mpe", 1); setP (e, "s_o1wave", 0); setP (e, "s_o2level", 0); setP (e, "s_drift", 0); setP (e, "s_bendrange", 2);
            setP (e, "s_cutoff", 20000); setP (e, "s_flttype", 1); setP (e, "s_fltenv", 0); setP (e, "s_keytrk", 0);
            // note on member channel 2, master bend +max on channel 1 (= +2 st), member bend +1/4 (= +12 st)
            auto r = run (e, 1.0, { { 0.0, 0x91, 57, 100 }, { 0.0, 0xE0, 127, 127 }, { 0.0, 0xE1, 0, 80 } });
            int zc = 0; for (size_t i = 24000; i + 1 < 48000; ++i) if (r.L[i] <= 0 && r.L[i + 1] > 0) ++zc;
            const float hz = zc / 0.5f, expect = midiToHz (57.0f + 2.0f + 48.0f * (float) ((80 << 7) - 8192) / 8192.0f);
            char msg[160]; std::snprintf (msg, sizeof msg, "MPE: master bend + member bend -> %.0f Hz (expected %.0f)", hz, expect);
            CHECK (std::fabs (hz - expect) < expect * 0.02f, msg);
        }
        {
            auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512); silenceAll (e);
            setP (e, "sx_on", 1); setP (e, "sx_mix", 0.0f); setP (e, "sx_align", 1); setP (e, "n1_on", 1); setP (e, "n1_envamt", 1); setP (e, "n1_route", 3);
            setP (e, "nenv_a", 0.001f); setP (e, "nenv_d", 0.002f); setP (e, "nenv_s", 0); setP (e, "nenv_r", 0.001f);
            auto r = run (e, 0.5, { { 0.1, 0x90, 60, 127 }, { 0.101, 0x80, 60, 0 } });
            size_t first = 0; for (size_t i = 0; i < r.L.size(); ++i) if (std::fabs (r.L[i]) > 1e-3f) { first = i; break; }
            const long lag = (long) first - 4800;
            char msg[120]; std::snprintf (msg, sizeof msg, "Spectral FX ALIGN: dry delayed by %ld samples (FFT latency %d)", lag, SpectralProcessor::kN);
            CHECK (std::abs (lag - SpectralProcessor::kN) < 64, msg);
        }
        {
            auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512); silenceAll (e);
            setP (e, "s_on", 1); setP (e, "s_sync", 1); setP (e, "s_o1level", 0); setP (e, "s_o2level", 1); setP (e, "s_o2coarse", 7); setP (e, "s_o2fine", 37); setP (e, "s_o2wave", 2);
            setP (e, "s_cutoff", 20000); setP (e, "s_flttype", 1); setP (e, "s_fltenv", 0); setP (e, "s_drift", 0);
            auto r = run (e, 1.0, { { 0, 0x90, 84, 100 } });
            // energy at harmonics of the master vs. everything else (alias floor)
            const float f0 = midiToHz (84);
            double harm = 0; for (int h = 1; h * f0 < 20000; ++h) harm += toneAt (r, h * f0, 12000, 36000);
            double alias = 0; int na = 0; for (float f = 300; f < 20000; f += 377.0f) { bool nearH = std::fabs (std::fmod (f, f0) - f0 * 0.5f) < f0 * 0.4f; if (nearH) { alias += toneAt (r, f, 12000, 36000); ++na; } }
            alias /= std::max (1, na);
            char msg[150]; std::snprintf (msg, sizeof msg, "band-limited hard sync @ C6: harmonic/alias ratio %.0f", harm / std::max (1e-9, alias));
            CHECK (r.finite() && harm > alias * 20, msg);
        }
    }

    // ---------------------------------------------------------------- EQ / user shapes
    {
        std::printf ("Parametric EQ / user LFO / custom pulse\n");
        std::vector<float> eq (EQ::Count, 0.0f);
        eq[EQ::On] = 1; eq[EQ::LowCut] = 20; eq[EQ::LsF] = 120; eq[EQ::LmF] = 350; eq[EQ::LmQ] = 1; eq[EQ::MF] = 1000; eq[EQ::MG] = 12; eq[EQ::MQ] = 1;
        eq[EQ::HmF] = 3500; eq[EQ::HmQ] = 1; eq[EQ::HsF] = 8000; eq[EQ::HighCut] = 20000;
        ParamEq pe; pe.prepare (48000); pe.update (eq.data());
        auto gainAt = [&] (float hz)
        {
            pe.reset(); double in = 0, out = 0;
            for (int i = 0; i < 48000; ++i) { const float x = std::sin (kTwoPi * hz * i / 48000.0f); const float y = pe.process (0, x); if (i > 4800) { in += x * x; out += y * y; } }
            return 10.0 * std::log10 (out / in);
        };
        const double g1k = gainAt (1000), g100 = gainAt (100);
        char msg[140]; std::snprintf (msg, sizeof msg, "EQ +12 dB @1 kHz: measured %.1f dB at 1 kHz, %.1f dB at 100 Hz (GUI curve %.1f dB)", g1k, g100, ParamEq::responseDb (eq.data(), 48000, 1000));
        CHECK (std::fabs (g1k - 12.0) < 0.5 && std::fabs (g100) < 1.0 && std::fabs (ParamEq::responseDb (eq.data(), 48000, 1000) - 12.0f) < 0.5f, msg);
        eq[EQ::MG] = 0; eq[EQ::HighCut] = 2000; pe.update (eq.data());
        const double g8k = gainAt (8000);
        std::snprintf (msg, sizeof msg, "EQ high cut 2 kHz: %.1f dB at 8 kHz", g8k);
        CHECK (g8k < -20.0, msg);

        float pts[16]; for (int k = 0; k < 16; ++k) pts[k] = (k < 8) ? 1.0f : -1.0f;
        Lfo l; l.setSampleRate (48000); LfoSettings s; s.on = true; s.rate = 1; s.wave = 9; s.user = pts;
        int hi = 0, lo = 0;
        for (int i = 0; i < 48000; i += 32) { const float v = l.advance (s, 32, 120, 0, false); if (v > 0.9f) ++hi; if (v < -0.9f) ++lo; }
        CHECK (hi > 500 && lo > 500, "user-drawn LFO follows its 16 points");

        auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512); silenceAll (e);
        setP (e, "n1_on", 1); setP (e, "n1_envamt", 0); setP (e, "pu_on", 1); setP (e, "pu_wave", 7); setP (e, "pu_depth", 1); setP (e, "pu_gate", 1); setP (e, "pu_div", 3);
        for (int k = 1; k <= 16; ++k) setP (e, ("pu_c" + std::to_string (k)).c_str(), (k % 2) ? 1.0f : 0.0f);
        auto r = run (e, 2.0, {}, 120, true);
        double eOn = 0, eOff = 0;
        for (int i = 2000; i < 10000; ++i) eOn += r.L[(size_t) i] * r.L[(size_t) i];        // step 1 (level 1)
        for (int i = 14000; i < 22000; ++i) eOff += r.L[(size_t) i] * r.L[(size_t) i];      // step 2 (level 0)
        std::snprintf (msg, sizeof msg, "custom pulse pattern: step 1 / step 2 energy ratio %.0f", eOn / std::max (1e-12, eOff));
        CHECK (eOn > eOff * 100.0, msg);
    }

    // ---------------------------------------------------------------- arp / seq timing
    {
        std::printf ("Arpeggiator / Sequencer / host sync\n");
        auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512); silenceAll (e); setP (e, "s_on", 1);
        setP (e, "ar_on", 1); setP (e, "ar_div", 4); setP (e, "ar_midiout", 1);
        // count arp note-ons via MIDI out over 2 s at 120 bpm, 1/16 -> 8/s
        int ons = 0; double ppq = 0;
        std::vector<float> L (512), R (512);
        for (int pos = 0; pos < 96000; pos += 512)
        {
            std::vector<MidiMsg> mm;
            if (pos == 0) { mm.push_back ({ 0, 0x90, 60, 100 }); mm.push_back ({ 0, 0x90, 64, 100 }); }
            Transport tr; tr.bpm = 120; tr.playing = true; tr.hostHasPpq = true; tr.ppq = ppq;
            NoteSink out; e.process (L.data(), R.data(), 512, mm.data(), (int) mm.size(), tr, &out);
            for (int k = 0; k < out.count; ++k) ons += out.ev[k].on ? 1 : 0;
            ppq += 512 * 2.0 / 48000.0;
        }
        char msg[100]; std::snprintf (msg, sizeof msg, "arp 1/16 @120 bpm: %d note-ons in 2 s (expected 16)", ons);
        CHECK (std::abs (ons - 16) <= 1, msg);

        auto sOwner = std::make_unique<StochEngine>(); StochEngine& s = *sOwner; s.prepare (48000, 512); silenceAll (s); setP (s, "s_on", 1); setP (s, "sq_on", 1); setP (s, "ar_midiout", 1);
        ons = 0; ppq = 0;
        for (int pos = 0; pos < 96000; pos += 512)
        {
            Transport tr; tr.bpm = 120; tr.playing = true; tr.hostHasPpq = true; tr.ppq = ppq;
            NoteSink out; s.process (L.data(), R.data(), 512, nullptr, 0, tr, &out);
            for (int k = 0; k < out.count; ++k) ons += out.ev[k].on ? 1 : 0;
            ppq += 512 * 2.0 / 48000.0;
        }
        std::snprintf (msg, sizeof msg, "sequencer 16 steps (12 active) @ 1/16: %d notes in 2 s (expected 12)", ons);
        CHECK (std::abs (ons - 12) <= 1, msg);

        auto s2Owner = std::make_unique<StochEngine>(); StochEngine& s2 = *s2Owner; s2.prepare (48000, 512); silenceAll (s2); setP (s2, "s_on", 1); setP (s2, "sq_on", 1); setP (s2, "ar_midiout", 1);
        setP (s2, "sq_len", 32); for (int k = 1; k <= 32; ++k) setP (s2, ("sq" + std::to_string (k) + "_on").c_str(), 1);
        setP (s2, "sq32_note", 7);
        std::vector<int> notes; ppq = 0;
        for (int pos = 0; pos < 4 * 48000 + 6000; pos += 512)
        {
            Transport tr; tr.bpm = 120; tr.playing = true; tr.hostHasPpq = true; tr.ppq = ppq;
            NoteSink out; s2.process (L.data(), R.data(), 512, nullptr, 0, tr, &out);
            for (int k = 0; k < out.count; ++k) if (out.ev[k].on) notes.push_back (out.ev[k].note);
            ppq += 512 * 2.0 / 48000.0;
        }
        std::snprintf (msg, sizeof msg, "32-step mode: %d notes in 4.1 s, step 32 = note %d, step 33 wraps to %d (expected 33, 55, 48)",
                       (int) notes.size(), notes.size() > 31 ? notes[31] : -1, notes.size() > 32 ? notes[32] : -1);
        CHECK (notes.size() >= 33 && notes[31] == 55 && notes[32] == 48, msg);
    }

    // ---------------------------------------------------------------- full engine stress + CPU
    {
        std::printf ("Full engine stress\n");
        auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512);
        for (int k = 1; k <= 8; ++k) { setP (e, ("n" + std::to_string (k) + "_on").c_str(), 1); setP (e, ("n" + std::to_string (k) + "_level").c_str(), 0.3f);
                                       setP (e, ("n" + std::to_string (k) + "_send").c_str(), 0.5f); setP (e, ("n" + std::to_string (k) + "_route").c_str(), 0); }
        setP (e, "s_voicemode", 3); setP (e, "s_univoices", 8); setP (e, "s_oscmode", 2); setP (e, "s_o3level", 0.5f);
        setP (e, "c_on", 1); setP (e, "c_mode", 2);
        for (auto* id : { "ch_on", "ph_on", "sa_on", "gr_on", "sx_on", "dl_on", "rv_on", "pu_on" }) setP (e, id, 1);
        setP (e, "f_routing", 1); setP (e, "fb_on", 1);
        setP (e, "sm1_src", SSrc::Lfo1); setP (e, "sm1_dst", SDst::Cutoff); setP (e, "sm1_amt", 0.5f); setP (e, "s_l1_on", 1);
        setP (e, "gm1_src", GSrc::GLfo1); setP (e, "gm1_dst", GDst::SpMorph); setP (e, "gm1_amt", 0.5f); setP (e, "g_l1_on", 1);
        std::vector<Ev> ev; Rng r;
        for (int k = 0; k < 60; ++k)
        {
            const uint8_t note = (uint8_t) (36 + (r.nextU() % 48));
            ev.push_back ({ k * 0.08, 0x90, note, 110 }); ev.push_back ({ k * 0.08 + 0.3, 0x80, note, 0 });
        }
        ev.push_back ({ 1.0, 0xB0, 64, 127 }); ev.push_back ({ 3.0, 0xB0, 64, 0 });
        ev.push_back ({ 2.0, 0xE0, 0, 127 });
        const auto t0 = std::chrono::steady_clock::now();
        auto rr = run (e, 6.0, ev, 120, true);
        const double secs = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count();
        char msg[160]; std::snprintf (msg, sizeof msg, "everything on (8 noise, 8-voice x8 unison supersaw, hybrid core, all FX): finite, peak %.2f", rr.peak());
        CHECK (rr.finite() && rr.peak() <= 1.0001f && rr.rms() > 0.01f, msg);
        std::printf ("         worst-case CPU: %.1f %% of one core in real time (6 s rendered in %.2f s)\n", 100.0 * secs / 6.0, secs);

        // rapid sample-rate changes / panic
        bool ok = true;
        for (double fs : { 44100.0, 96000.0, 48000.0, 192000.0 })
        {
            e.prepare (fs, 1024); auto r2 = run (e, 0.3, { { 0, 0x90, 60, 100 } }, 120, false, 999);
            ok &= r2.finite();
        }
        e.panic();
        CHECK (ok, "sample-rate changes 44.1/96/48/192 kHz and odd block size (999)");
    }

    // ---------------------------------------------------------------- factory presets
    {
        std::printf ("Factory presets\n");
        for (const auto& fp : factoryPresets())
        {
            auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512);
            bool idsOk = true;
            for (auto& [id, v] : fp.values)
            {
                const int i = findParam (id);
                if (i < 0) { idsOk = false; std::printf ("         unknown id %s\n", id); continue; }
                const auto& d = paramDefs()[(size_t) i];
                if (v < d.min || v > d.max) { idsOk = false; std::printf ("         %s out of range\n", id); }
                e.params()[i] = v;
            }
            auto r = run (e, 3.0, { { 0.0, 0x90, 48, 100 }, { 0.0, 0x90, 55, 100 }, { 0.0, 0x90, 64, 100 }, { 2.0, 0x80, 48, 0 }, { 2.0, 0x80, 55, 0 }, { 2.0, 0x80, 64, 0 } }, 120, true);
            char msg[160]; std::snprintf (msg, sizeof msg, "%-18s %-12s rms %.3f peak %.2f", fp.name, fp.category, r.rms(), r.peak());
            CHECK (idsOk && r.finite() && r.rms() > 0.005f && r.peak() <= 1.0001f, msg);
        }
    }

    // ---------------------------------------------------------------- demo
    if (demo)
    {
        std::printf ("Rendering demo (factory presets)...\n");
        Render all;
        const char* pick[] = { "Ivory Strings", "Crystal Arp", "Glass Resonance", "Spectral Ghosts", "Ladder Bass", "Brown Earth Drone" };
        for (const char* name : pick)
        {
            const FactoryPreset* fp = nullptr;
            for (auto& f : factoryPresets()) if (std::string (f.name) == name) fp = &f;
            if (! fp) continue;
            auto eOwner = std::make_unique<StochEngine>(); StochEngine& e = *eOwner; e.prepare (48000, 512);
            for (auto& [id, v] : fp->values) e.params()[findParam (id)] = v;
            std::vector<Ev> ev;
            const std::string n = name;
            if (n == "Ladder Bass")
            {
                const uint8_t line[] = { 36, 36, 48, 36, 43, 36, 46, 48, 36, 36, 51, 36, 43, 41, 39, 43 };
                for (int k = 0; k < 24; ++k) { ev.push_back ({ k * 0.25, 0x90, line[k % 16], (uint8_t) (k % 4 ? 90 : 120) }); ev.push_back ({ k * 0.25 + 0.2, 0x80, line[k % 16], 0 }); }
            }
            else if (n == "Glass Resonance")
            {
                const uint8_t mel[] = { 72, 79, 76, 84, 74, 81, 79, 88 };
                for (int k = 0; k < 8; ++k) { ev.push_back ({ k * 0.5, 0x90, mel[k], 100 }); ev.push_back ({ k * 0.5 + 0.1, 0x80, mel[k], 0 }); }
            }
            else
            {
                const uint8_t c1[] = { 48, 55, 62, 67 }, c2[] = { 45, 52, 60, 64 };
                for (int k = 0; k < 4; ++k) { ev.push_back ({ 0.0, 0x90, c1[k], 95 }); ev.push_back ({ 2.6, 0x80, c1[k], 0 });
                                              ev.push_back ({ 2.7, 0x90, c2[k], 95 }); ev.push_back ({ 5.0, 0x80, c2[k], 0 }); }
            }
            auto r = run (e, 6.5, ev, 110, true);
            float pk = std::max (1e-4f, r.peak());
            for (size_t i = 0; i < r.L.size(); ++i)
            {
                const float fade = i > r.L.size() - 9600 ? (float) (r.L.size() - i) / 9600.0f : 1.0f;
                all.L.push_back (r.L[i] / pk * 0.89f * fade); all.R.push_back (r.R[i] / pk * 0.89f * fade);
            }
            std::printf ("  %s\n", name);
        }
        writeWav ("stoch_demo.wav", all, 48000);
        std::printf ("  wrote stoch_demo.wav (%.1f s, each section normalised to -1 dBFS)\n", (double) all.L.size() / 48000.0);
    }

    std::printf ("\n%d passed, %d failed\n", passes, failures);
    return failures ? 1 : 0;
}
