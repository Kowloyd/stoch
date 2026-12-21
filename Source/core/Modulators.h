// Envelopes and LFOs.
#pragma once
#include "DspCommon.h"
#include "Params.h"

namespace stoch
{
// ADSR: linear-ish attack (overshoot target), exponential decay / release.
// Can be advanced per sample (next()) or per control block (advance(n)).
class Adsr
{
public:
    enum Stage { Idle, Attack, Decay, Sustain, Release };

    void setSampleRate (float r) { sr = r; }
    void set (float a, float d, float s, float r)
    {
        att = std::max (0.0005f, a); dec = std::max (0.001f, d); sus = clampv (s, 0.0f, 1.0f); rel = std::max (0.001f, r);
    }
    void gateOn (bool retrigger = true)
    {
        if (retrigger || stage == Idle || stage == Release) stage = Attack;
    }
    void gateOff() { if (stage != Idle) stage = Release; }
    void kill() { stage = Idle; v = 0; }
    bool active() const { return stage != Idle; }
    Stage getStage() const { return stage; }
    float value() const { return v; }

    float advance (int n)
    {
        const float fn = (float) n;
        switch (stage)
        {
            case Idle: v = 0; break;
            case Attack:
                v += fn / (att * sr) * 1.0f;
                if (v >= 1.0f) { v = 1.0f; stage = Decay; }
                break;
            case Decay:
            {
                const float c = std::exp (-fn * 4.6f / (dec * sr));
                v = sus + (v - sus) * c;
                if (v - sus < 1.0e-4f) { v = sus; stage = Sustain; }
                break;
            }
            case Sustain: v = sus; break;
            case Release:
            {
                const float c = std::exp (-fn * 6.9f / (rel * sr));
                v *= c;
                if (v < 1.0e-5f) { v = 0; stage = Idle; }
                break;
            }
        }
        return v;
    }
    inline float next() { return advance (1); }

private:
    float sr = 48000, att = 0.01f, dec = 0.3f, sus = 0.7f, rel = 0.3f, v = 0;
    Stage stage = Idle;
};

// --------------------------------------------------------------------------
// LFO evaluated at control rate.
struct LfoSettings
{
    bool  on = false, sync = false, bipolar = true;
    float rate = 1, depth = 1, phase = 0, fade = 0, delay = 0, offset = 0;
    int   div = 2, wave = 0, trig = 0; // trig: 0 free, 1 retrigger, 2 one-shot
    const float* user = nullptr;        // 16 points of the user-drawn waveform (wave 9)
};

class Lfo
{
public:
    void setSampleRate (float r) { sr = r; }
    void seed (uint32_t s) { rng.seed (s); held = rng.bipolar(); target = rng.bipolar(); }
    void noteOn (const LfoSettings& s)
    {
        if (s.trig != 0) { ph = s.phase; done = false; }
        age = 0;
    }
    void setPhase (float p) { ph = p - std::floor (p); }
    float getPhase() const { return ph; }

    // Advance by n samples; returns output in [-1,1] (or [0,1] if unipolar), scaled by depth and fades.
    float advance (const LfoSettings& s, int n, double bpm, double hostPpq, bool hostSync)
    {
        if (! s.on) { out = 0; return 0; }
        const float dt = (float) n / sr;
        float hz = s.rate;
        if (s.sync) hz = (float) (bpm / 60.0 / divisionBeats (s.div));

        if (s.sync && hostSync && s.trig == 0)
        {
            const double cycles = hostPpq / divisionBeats (s.div) + s.phase;
            const float  np = (float) (cycles - std::floor (cycles));
            if (np < ph - 0.5f) newCycle(); // wrapped
            ph = np;
        }
        else if (! done)
        {
            ph += hz * dt;
            if (ph >= 1.0f)
            {
                if (s.trig == 2) { ph = 1.0f; done = true; }
                else { ph -= std::floor (ph); newCycle(); }
            }
        }
        age += dt;

        curUser = s.user;
        float w = shape (s.wave, ph, dt, hz);
        if (! s.bipolar) w = 0.5f * (w + 1.0f);
        float env = 1.0f;
        if (age < s.delay) env = 0;
        else if (s.fade > 0.0f) env = clampv ((age - s.delay) / s.fade, 0.0f, 1.0f);
        out = clampv (w * s.depth * env + s.offset, -1.0f, 1.0f);
        return out;
    }
    float value() const { return out; }

    // Linear interpolation through 16 cyclic points
    static float userShape (const float* u, float p)
    {
        if (! u) return 0.0f;
        const float x = p * (float) kUserPoints;
        const int i0 = ((int) x) % kUserPoints, i1 = (i0 + 1) % kUserPoints;
        const float fr = x - std::floor (x);
        return clampv (u[i0] + (u[i1] - u[i0]) * fr, -1.0f, 1.0f);
    }

    // Pure function of phase used by the GUI to draw the waveform.
    static float preview (int wave, float p)
    {
        switch (wave)
        {
            case 0: return std::sin (kTwoPi * p);
            case 1: return 1.0f - 4.0f * std::fabs (p - 0.5f);
            case 2: return 2.0f * p - 1.0f;
            case 3: return 1.0f - 2.0f * p;
            case 4: return p < 0.5f ? 1.0f : -1.0f;
            case 5: return p < 0.2f ? 1.0f : -1.0f;
            default:
            {
                const float k = std::sin (p * 37.0f + std::floor (p * 6.0f) * 13.0f);
                return wave == 8 ? std::sin (kTwoPi * p * 1.7f) * 0.8f : (float) ((int) (k * 4.0f)) * 0.25f;
            }
        }
    }

private:
    void newCycle() { held = target; target = rng.bipolar(); }
    float shape (int wave, float p, float dt, float hz)
    {
        switch (wave)
        {
            case 6: // Random: new value per cycle, short slew
            {
                const float c = std::exp (-dt / 0.01f);
                rndSlew = held + (rndSlew - held) * c;
                return rndSlew;
            }
            case 7: return held;                         // Sample & Hold
            case 8:                                      // Smooth random (cosine interpolation)
            {
                const float t = 0.5f - 0.5f * std::cos (kPi * p);
                return lerp (held, target, t);
            }
            case 9: return userShape (curUser, p);         // user-drawn
            default: (void) hz; return preview (wave, p);
        }
    }
    float sr = 48000, ph = 0, age = 0, out = 0, held = 0, target = 0, rndSlew = 0;
    bool done = false;
    const float* curUser = nullptr;
    Rng rng;
};

inline LfoSettings readLfo (const float* p)
{
    // p points at the first field of an LF block
    LfoSettings s;
    s.on = p[0] > 0.5f; s.rate = p[1]; s.sync = p[2] > 0.5f; s.div = (int) p[3]; s.depth = p[4]; s.phase = p[5];
    s.fade = p[6]; s.delay = p[7]; s.offset = p[8]; s.wave = (int) p[9]; s.bipolar = p[10] > 0.5f; s.trig = (int) p[11];
    s.user = p + LF::User0;
    return s;
}
} // namespace stoch
