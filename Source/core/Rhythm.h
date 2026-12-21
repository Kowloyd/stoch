// Rhythmic Pulse Engine, Arpeggiator, Step Sequencer — all locked to the host PPQ clock.
#pragma once
#include "DspCommon.h"
#include "Params.h"
#include <climits>

namespace stoch
{
struct NoteEvent { int offset = 0; int note = 60; float vel = 0.8f; bool on = true; bool slide = false; };

struct NoteSink
{
    NoteEvent ev[96]; int count = 0;
    void push (const NoteEvent& e) { if (count < 96) ev[count++] = e; }
    void clear() { count = 0; }
};

// Shared step clock: returns index of the latest step whose (swung) start <= ppq.
inline long long swungStep (double ppq, double L, double swing, double& start)
{
    long long k = (long long) std::floor (ppq / L);
    auto trig = [&] (long long s) { return (double) s * L + ((s & 1) ? swing * L * 0.5 : 0.0); };
    if (ppq < trig (k)) --k;
    start = trig (k);
    return k;
}

// --------------------------------------------------------------------------
class PulseEngine
{
public:
    void prepare (float sampleRate) { sr = sampleRate; rng.seed (5150); }
    // Writes per-sample gain curve for L and R (0..1, already depth-scaled: 1 = no attenuation).
    void process (float* gl, float* gr, int n, const float* p, double ppq, double ppqPerSample, bool synced)
    {
        const int b = layout().pulse;
        const int wave = (int) p[b + PF::Wave];
        const float depth = p[b + PF::Depth], gate = p[b + PF::Gate], swing = p[b + PF::Swing], ph0 = p[b + PF::Phase], st = p[b + PF::Stereo];
        const bool sync = p[b + PF::Sync] > 0.5f && synced;
        const double divB = divisionBeats ((int) p[b + PF::Div]);
        const float slew = 1.0f - std::exp (-1.0f / (0.0015f * sr));
        custom = p + b + PF::Custom0;
        for (int i = 0; i < n; ++i)
        {
            double cyc;
            if (sync) cyc = (ppq + (double) i * ppqPerSample) / divB;
            else { freePh += p[b + PF::Rate] / sr; cyc = freePh; }
            for (int c = 0; c < 2; ++c)
            {
                double x = cyc + ph0 + (c ? st * 0.5 : 0.0);
                const long long k = (long long) std::floor (x);
                float u = (float) (x - (double) k);
                float g;
                const float sw = swing * 0.5f;
                if ((k & 1) && sw > 0.0f && u < sw) g = shape (wave, 0.999f, gate, k - 1, c);
                else
                {
                    if ((k & 1) && sw > 0.0f) u = (u - sw) / (1.0f - sw);
                    g = shape (wave, u, gate, k, c);
                }
                const float target = 1.0f - depth * (1.0f - g);
                sm[c] += (target - sm[c]) * slew;
            }
            gl[i] = sm[0]; gr[i] = sm[1];
        }
        value = sm[0];
        if (! sync && freePh > 1.0e6) freePh -= std::floor (freePh);
    }
    float value = 1.0f; // last left-channel value (also a global mod source)

private:
    float shape (int wave, float u, float gate, long long cycle, int c)
    {
        switch (wave)
        {
            case 0: return 0.5f + 0.5f * std::cos (kTwoPi * u);
            case 1: return 1.0f - 2.0f * std::fabs (u - 0.5f);
            case 2: return u < gate ? 1.0f : 0.0f;
            case 3: return u;
            case 4: return 1.0f - u;
            case 5:
            {
                const float a = 0.08f, r = 0.12f;
                if (u < a) return u / a;
                if (u < gate) return 1.0f;
                if (u < gate + r) return 1.0f - (u - gate) / r;
                return 0.0f;
            }
            case 7: // custom: one step per pulse, 16-step level pattern, gated
            {
                const int i = (int) (((cycle % kUserPoints) + kUserPoints) % kUserPoints);
                return u < gate ? clampv (custom[i], 0.0f, 1.0f) : 0.0f;
            }
            default:
                if (cycle != lastCycle[c]) { lastCycle[c] = cycle; rndV[c] = rng.unipolar(); }
                return u < gate ? rndV[c] : 0.0f;
        }
    }
    float sr = 48000, sm[2] { 1, 1 }, rndV[2] {};
    long long lastCycle[2] { -1, -1 };
    double freePh = 0;
    const float* custom = nullptr;
    Rng rng;
};

// --------------------------------------------------------------------------
class Arpeggiator
{
public:
    void reset() { nHeld = 0; nLatched = 0; lastStep = LLONG_MIN; playing = 0; idx = 0; dir = 1; anyPhysical = false; }
    void noteOn (int note, float vel)
    {
        if (latch && ! anyPhysical) nLatched = 0; // new chord replaces latched one
        anyPhysical = true;
        add (held, nHeld, note, vel);
        if (latch) add (latched, nLatched, note, vel);
    }
    void noteOff (int note)
    {
        remove (held, nHeld, note);
        if (nHeld == 0) anyPhysical = false;
    }
    bool hasNotes() const { return (latch ? nLatched : nHeld) > 0; }

    void process (int n, double ppq, double pps, const float* p, NoteSink& out, Rng& rng)
    {
        const int b = layout().arp;
        latch = p[b + AF::Latch] > 0.5f;
        if (! latch) nLatched = 0;
        const Item* src = latch ? latched : held;
        const int cnt = latch ? nLatched : nHeld;
        const double L = divisionBeats ((int) p[b + AF::Div]);
        const double swing = p[b + AF::Swing];
        const float gate = p[b + AF::Gate];
        const int fixedVel = (int) p[b + AF::Velocity];

        for (int i = 0; i < n; ++i)
        {
            const double t = ppq + (double) i * pps;
            // gate off
            if (playing > 0 && t >= offAt) { for (int k = 0; k < playing; ++k) out.push ({ i, playNotes[k], 0, false, false }); playing = 0; }
            if (cnt == 0) { lastStep = LLONG_MIN; continue; }
            double start;
            const long long k = swungStep (t, L, swing, start);
            if (k == lastStep) continue;
            lastStep = k;
            for (int j = 0; j < playing; ++j) out.push ({ i, playNotes[j], 0, false, false });
            playing = 0;
            // build the pattern
            int seq[64]; float vels[64]; int m = 0;
            build (src, cnt, (int) p[b + AF::Octaves], (int) p[b + AF::Mode], seq, vels, m);
            if (m == 0) continue;
            const int mode = (int) p[b + AF::Mode];
            auto velOf = [&] (float v) { return fixedVel > 0 ? (float) fixedVel / 127.0f : v; };
            if (mode == 4) // chord
            {
                for (int j = 0; j < cnt && playing < 16; ++j) { out.push ({ i, src[j].note, velOf (src[j].vel), true, false }); playNotes[playing++] = src[j].note; }
            }
            else
            {
                int pick;
                if (mode == 3) pick = (int) (rng.unipolar() * (float) m) % m;
                else { idx = idx % m; pick = idx; idx = (idx + 1) % m; }
                out.push ({ i, seq[pick], velOf (vels[pick]), true, false });
                playNotes[playing++] = seq[pick];
            }
            offAt = start + L * gate * 0.98;
        }
    }
    void allOff (NoteSink& out, int offset) { for (int j = 0; j < playing; ++j) out.push ({ offset, playNotes[j], 0, false, false }); playing = 0; }

private:
    struct Item { int note; float vel; };
    static void add (Item* a, int& n, int note, float vel) { for (int i = 0; i < n; ++i) if (a[i].note == note) return; if (n < 32) a[n++] = { note, vel }; }
    static void remove (Item* a, int& n, int note) { for (int i = 0; i < n; ++i) if (a[i].note == note) { for (int j = i; j < n - 1; ++j) a[j] = a[j + 1]; --n; return; } }
    void build (const Item* src, int cnt, int octaves, int mode, int* seq, float* vels, int& m)
    {
        Item s[32]; for (int i = 0; i < cnt; ++i) s[i] = src[i];
        if (mode != 5) std::sort (s, s + cnt, [] (const Item& a, const Item& b) { return a.note < b.note; });
        int base[64]; float bv[64]; int nb = 0;
        for (int o = 0; o < clampv (octaves, 1, 4); ++o)
            for (int i = 0; i < cnt && nb < 64; ++i) { base[nb] = clampv (s[i].note + 12 * o, 0, 127); bv[nb] = s[i].vel; ++nb; }
        m = 0;
        if (mode == 1) { for (int i = nb - 1; i >= 0; --i) { seq[m] = base[i]; vels[m++] = bv[i]; } }
        else if (mode == 2)
        {
            for (int i = 0; i < nb; ++i) { seq[m] = base[i]; vels[m++] = bv[i]; }
            for (int i = nb - 2; i >= 1 && m < 64; --i) { seq[m] = base[i]; vels[m++] = bv[i]; }
        }
        else { for (int i = 0; i < nb; ++i) { seq[m] = base[i]; vels[m++] = bv[i]; } }
    }
    Item held[32] {}, latched[32] {};
    int nHeld = 0, nLatched = 0, idx = 0, dir = 1, playing = 0;
    int playNotes[16] {};
    long long lastStep = LLONG_MIN;
    double offAt = 0;
    bool latch = false, anyPhysical = false;
};

// --------------------------------------------------------------------------
class StepSequencer
{
public:
    void reset() { lastTrig = LLONG_MIN; curNote = -1; modValue = 0; step = 0; }
    void process (int n, double ppq, double pps, const float* p, int transpose, NoteSink& out, Rng& rng)
    {
        const int b = layout().seq;
        const int len = clampv ((int) p[b + QF::Length], 1, kSeqSteps);
        const double L = divisionBeats ((int) p[b + QF::Div]);
        const double swing = p[b + QF::Swing];
        const float gate = p[b + QF::Gate];
        const int root = (int) p[b + QF::Root];
        for (int i = 0; i < n; ++i)
        {
            const double t = ppq + (double) i * pps;
            if (curNote >= 0 && ! curSlide && t >= offAt) { out.push ({ i, curNote, 0, false, false }); curNote = -1; }
            double start;
            const long long k = swungStep (t, L, swing, start);
            const int s = (int) (((k % len) + len) % len);
            const int rat = clampv ((int) p[pStep (s, QS::Ratchet)], 1, 4);
            const double sub = L / rat;
            const long long r = (long long) std::floor ((t - start) / sub);
            const long long trigId = k * 4 + std::min<long long> (r, rat - 1);
            if (trigId == lastTrig) continue;
            lastTrig = trigId;
            step = s;
            modValue = p[pStep (s, QS::Mod)];
            if (p[pStep (s, QS::On)] < 0.5f) continue;
            if (r == 0 && rng.unipolar() > p[pStep (s, QS::Prob)]) { skipStep = k; continue; }
            if (skipStep == k) continue;
            const int note = clampv (root + (int) p[pStep (s, QS::Note)] + transpose, 0, 127);
            const float vel = clampv (p[pStep (s, QS::Vel)], 0.01f, 1.0f);
            const bool slideIn = curSlide && curNote >= 0;
            out.push ({ i, note, vel, true, slideIn });
            if (curNote >= 0 && curNote != note) out.push ({ i, curNote, 0, false, false });
            else if (curNote == note && ! slideIn) { /* retrigger same note: off was sent at gate */ }
            curNote = note;
            curSlide = p[pStep (s, QS::Slide)] > 0.5f && rat == 1;
            offAt = start + (double) r * sub + sub * gate * 0.98;
        }
    }
    void allOff (NoteSink& out, int offset) { if (curNote >= 0) out.push ({ offset, curNote, 0, false, false }); curNote = -1; curSlide = false; }
    float modValue = 0;
    int step = 0;

private:
    long long lastTrig = LLONG_MIN, skipStep = LLONG_MIN;
    int curNote = -1; bool curSlide = false; double offAt = 0;
};
} // namespace stoch
