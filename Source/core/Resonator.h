// MIDI-tracked modal resonator bank (up to 24 two-pole modes, stereo distributed).
// Structure-of-arrays layout so the inner mode loop auto-vectorises (SSE/AVX/NEON) on every platform.
#pragma once
#include "DspCommon.h"

namespace stoch
{
class Resonator
{
public:
    static constexpr int kModes = 24;
    enum Model { Metal, Glass, Wood, Membrane, Strings, Tubes, Complex };

    void prepare (float sampleRate)
    {
        sr = sampleRate; rng.seed (777);
        for (int m = 0; m < kModes; ++m) jitter[m] = rng.bipolar();
        reset();
    }
    void reset()
    {
        for (int m = 0; m < kModes; ++m) y1L[m] = y2L[m] = y1R[m] = y2R[m] = 0;
        burst = 0;
    }
    void excite (float amount) { burstAmp = amount; burst = (int) (0.004f * sr); }

    struct Settings { int model = 4; float decay = 1.5f, damping = 0.4f, inharm = 0, gain = 0.6f, spread = 0.1f, excite = 0.3f, stereo = 0.6f, tuneSemis = 0; int count = 12; };

    void update (const Settings& s, float notePitch)
    {
        st = s;
        const float f0 = midiToHz (notePitch + s.tuneSemis);
        float maxR = 1.0f;
        for (int m = 0; m < s.count && m < kModes; ++m) maxR = std::max (maxR, ratio (s.model, m + 1));
        used = 0;
        for (int m = 0; m < kModes; ++m)
        {
            float r = ratio (s.model, m + 1);
            r = std::pow (r, 1.0f + 0.15f * s.inharm);
            r *= 1.0f + 0.03f * s.spread * jitter[m];
            const float f = f0 * r;
            if (m >= s.count || f > sr * 0.45f || f < 15.0f)
            {
                a1[m] = a2[m] = b0[m] = 0; // silent slot: state decays to zero, no branch in the audio loop
                continue;
            }
            const float t60 = s.decay / (1.0f + s.damping * 6.0f * (r - 1.0f) / maxR * 4.0f);
            const float rr  = std::exp (-6.9078f / (std::max (0.005f, t60) * sr));
            a1[m] = 2.0f * rr * std::cos (kTwoPi * f / sr);
            a2[m] = rr * rr;
            b0[m] = std::sqrt (1.0f - rr * rr) * 0.7f / std::sqrt ((float) (m + 1)) * modelWeight (s.model, m);
            const float pan = (m & 1 ? 1.0f : -1.0f) * s.stereo * (0.3f + 0.7f * std::fabs (jitter[m]));
            gl[m] = std::cos ((pan + 1.0f) * kPi * 0.25f); gr[m] = std::sin ((pan + 1.0f) * kPi * 0.25f);
            xl[m] = (1.0f - gl[m]) * 0.3f; xr[m] = (1.0f - gr[m]) * 0.3f;
            used = m + 1;
        }
    }

    // inGain ramps linearly from g0 to g1 across the block (per-voice gating in Poly mode).
    // Output is ADDED to outL/outR. Returns the block peak (for voice freeing).
    float process (const float* inL, const float* inR, float* outL, float* outR, int n, float g0 = 1.0f, float g1 = 1.0f)
    {
        const float og = 2.0f * st.gain;
        const int M = used;
        float peak = 0;
        const float gStep = (g1 - g0) / (float) std::max (1, n);
        float g = g0;
        for (int i = 0; i < n; ++i)
        {
            float x0 = inL[i] * g, x1 = inR[i] * g;
            g += gStep;
            if (burst > 0) { const float b = rng.bipolar() * burstAmp; x0 += b; x1 += b; --burst; }
            float l = 0, r = 0;
            for (int m = 0; m < M; ++m)          // vectorisable: modes are independent
            {
                const float yl = b0[m] * x0 + a1[m] * y1L[m] - a2[m] * y2L[m];
                const float yr = b0[m] * x1 + a1[m] * y1R[m] - a2[m] * y2R[m];
                y2L[m] = y1L[m]; y1L[m] = yl;
                y2R[m] = y1R[m]; y1R[m] = yr;
                l += yl * gl[m] + yr * xl[m];
                r += yr * gr[m] + yl * xr[m];
            }
            const float ol = fastTanh (l * og), orr = fastTanh (r * og);
            outL[i] += ol; outR[i] += orr;
            peak = std::max (peak, std::max (std::fabs (ol), std::fabs (orr)));
        }
        for (int m = 0; m < M; ++m) { y1L[m] = undenorm (y1L[m]); y2L[m] = undenorm (y2L[m]); y1R[m] = undenorm (y1R[m]); y2R[m] = undenorm (y2R[m]); }
        return peak;
    }

    static float ratio (int model, int m)
    {
        static const float bessel[24] = { 1.000f, 1.594f, 2.136f, 2.296f, 2.653f, 2.918f, 3.156f, 3.501f, 3.600f, 3.652f, 4.060f, 4.154f,
                                          4.601f, 4.832f, 4.903f, 5.131f, 5.412f, 5.977f, 6.150f, 6.209f, 6.536f, 6.596f, 7.000f, 7.123f };
        const float fm = (float) m;
        switch (model)
        {
            case Metal:    return (2.0f * fm + 1.0f) * (2.0f * fm + 1.0f) / 9.0f;
            case Glass:    return std::pow (fm, 1.4f);
            case Wood:     return fm * fm * (1.0f - 0.02f * (fm - 1.0f));
            case Membrane: return bessel[clampv (m - 1, 0, 23)];
            case Strings:  return fm;
            case Tubes:    return 2.0f * fm - 1.0f;
            default:       return fm * (1.0f + 0.13f * std::sin (fm * 1.7f));
        }
    }

private:
    static float modelWeight (int model, int m)
    {
        if (model == Wood) return m == 0 ? 1.4f : 0.6f;
        if (model == Glass) return 1.0f + 0.2f * (float) (m % 3);
        return 1.0f;
    }
    float a1[kModes] {}, a2[kModes] {}, b0[kModes] {}, gl[kModes] {}, gr[kModes] {}, xl[kModes] {}, xr[kModes] {};
    float y1L[kModes] {}, y2L[kModes] {}, y1R[kModes] {}, y2R[kModes] {};
    float jitter[kModes] {};
    Settings st;
    float sr = 48000, burstAmp = 0;
    int burst = 0, used = 0;
    Rng rng;
};
} // namespace stoch
