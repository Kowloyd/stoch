// Filters: TPT state-variable (Cytomic/Zavalishin), ZDF ladder, tuned comb, formant.
#pragma once
#include "DspCommon.h"

namespace stoch
{
// --------------------------------------------------------------------------
struct Svf
{
    float ic1 = 0, ic2 = 0, a1 = 1, a2 = 0, a3 = 0, k = 2;
    float lp = 0, bp = 0, hp = 0;

    void set (float hz, float res, float sr)
    {
        const float g = std::tan (kPi * clampv (hz, 10.0f, sr * 0.48f) / sr);
        k  = 2.0f - 1.98f * clampv (res, 0.0f, 1.0f);
        a1 = 1.0f / (1.0f + g * (g + k));
        a2 = g * a1;
        a3 = g * a2;
    }
    inline void tick (float v0)
    {
        const float v3 = v0 - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = undenorm (2.0f * v1 - ic1);
        ic2 = undenorm (2.0f * v2 - ic2);
        lp = v2; bp = v1; hp = v0 - k * v1 - v2;
    }
    void reset() { ic1 = ic2 = 0; }
};

// --------------------------------------------------------------------------
// Zero-delay-feedback 4-pole ladder with tanh drive in the feedback path.
struct Ladder
{
    float s[4] {}, G = 0.5f, k = 0;
    void set (float hz, float res, float sr)
    {
        const float g = std::tan (kPi * clampv (hz, 10.0f, sr * 0.45f) / sr);
        G = g / (1.0f + g);
        k = 3.95f * clampv (res, 0.0f, 1.0f);
    }
    inline float process (float x, float drive)
    {
        const float G2 = G * G, G4 = G2 * G2;
        const float b1 = (1 - G) * s[0], b2 = (1 - G) * s[1], b3 = (1 - G) * s[2], b4 = (1 - G) * s[3];
        // Linear ZDF solution of the loop, then a nonlinear input stage
        const float S = G2 * G * b1 + G2 * b2 + G * b3 + b4;
        const float y4 = (G4 * x + S) / (1.0f + k * G4);
        float u  = fastTanh ((x - k * y4) * (1.0f + 3.0f * drive)) / (1.0f + 1.5f * drive);
        u *= (1.0f + 0.5f * k * 0.25f); // gain compensation for passband loss
        float in = u;
        for (int i = 0; i < 4; ++i)
        {
            const float v = (in - s[i]) * G;
            const float y = v + s[i];
            s[i] = undenorm (y + v);
            in = y;
        }
        return in;
    }
    void reset() { s[0] = s[1] = s[2] = s[3] = 0; }
};

// --------------------------------------------------------------------------
// Tuned feedback comb (cutoff = fundamental of the comb), with damping.
struct Comb
{
    DelayLine dl; OnePole damp; float fb = 0, delay = 100;
    void prepare (float sr) { dl.allocate ((int) (sr / 15.0f)); }
    void set (float hz, float res, float sr)
    {
        delay = clampv (sr / clampv (hz, 20.0f, sr * 0.45f) - 1.0f, 1.0f, (float) dl.size() - 4.0f);
        fb = 0.98f * clampv (res, 0.0f, 1.0f);
        damp.setCutoff (sr * 0.3f, sr);
    }
    inline float process (float x)
    {
        const float y = dl.read (delay);
        dl.push (undenorm (x + damp.lp (y) * fb));
        return 0.6f * (x + y);
    }
    void reset() { dl.clear(); damp.reset(); }
};

// --------------------------------------------------------------------------
// Three-band formant filter. Cutoff sweeps continuously across vowels A-E-I-O-U.
struct Formant
{
    Svf b[3];
    void set (float hz, float res, float sr)
    {
        static const float F[5][3] = { { 800, 1150, 2900 }, { 400, 1600, 2700 }, { 270, 2140, 2950 }, { 450, 800, 2830 }, { 325, 700, 2530 } };
        const float t = clampv ((std::log2 (clampv (hz, 20.0f, 20000.0f)) - std::log2 (20.0f)) / 10.0f, 0.0f, 0.999f) * 4.0f;
        const int i = (int) t; const float fr = t - (float) i;
        for (int k = 0; k < 3; ++k)
            b[k].set (lerp (F[i][k], F[std::min (4, i + 1)][k], fr), 0.6f + 0.38f * res, sr);
    }
    inline float process (float x)
    {
        float y = 0; const float g[3] = { 1.0f, 0.7f, 0.45f };
        for (int k = 0; k < 3; ++k) { b[k].tick (x); y += b[k].bp * g[k]; }
        return y * 1.4f;
    }
    void reset() { for (auto& f : b) f.reset(); }
};

// --------------------------------------------------------------------------
// Mono multimode filter used by the global filter section (one per channel).
struct MultiFilter
{
    enum Type { SvfLP, SvfHP, SvfBP, SvfNotch, SvfLP24, LadderLP, CombT, FormantT };
    Svf a, b; Ladder lad; Comb comb; Formant form;
    int type = 0; float drive = 0;

    void prepare (float sr) { comb.prepare (sr); reset(); }
    void set (int t, float hz, float res, float drv, float sr)
    {
        if (t != type) reset();
        type = t; drive = drv;
        switch (t)
        {
            case LadderLP: lad.set (hz, res, sr); break;
            case CombT:    comb.set (hz, res, sr); break;
            case FormantT: form.set (hz, res, sr); break;
            case SvfLP24:  a.set (hz, res * 0.8f, sr); b.set (hz, res * 0.3f, sr); break;
            default:       a.set (hz, res, sr); break;
        }
    }
    inline float process (float x)
    {
        if (drive > 0.001f && type != LadderLP) x = fastTanh (x * (1.0f + 4.0f * drive)) / (1.0f + 1.2f * drive);
        switch (type)
        {
            case SvfLP:    a.tick (x); return a.lp;
            case SvfHP:    a.tick (x); return a.hp;
            case SvfBP:    a.tick (x); return a.bp;
            case SvfNotch: a.tick (x); return a.lp + a.hp;
            case SvfLP24:  a.tick (x); b.tick (a.lp); return b.lp;
            case LadderLP: return lad.process (x, drive);
            case CombT:    return comb.process (x);
            case FormantT: return form.process (x);
            default:       return x;
        }
    }
    void reset() { a.reset(); b.reset(); lad.reset(); comb.reset(); form.reset(); }
};
} // namespace stoch
