// STOCH — Hybrid Stochastic Spectral Synthesizer
// Core DSP utilities. This directory (Source/core) is 100 % platform- and
// framework-independent C++20: no JUCE, no OS headers, no allocation in
// any process() function.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace stoch
{
constexpr float kPi    = 3.14159265358979323846f;
constexpr float kTwoPi = 6.28318530717958647692f;

constexpr int kMaxVoices   = 8;   // Engine 9 polyphony (spec: max 8)
constexpr int kMaxUnison   = 8;   // oscillator layers per voice in unison modes
constexpr int kSubBlock    = 32;  // control-rate granularity in samples
constexpr int kNumNoise    = 8;
constexpr int kNumSynthLfo = 6;
constexpr int kNumGlobLfo  = 4;
constexpr int kNumGlobEnv  = 4;
constexpr int kNumSlots    = 32;  // modulation-matrix slots (each matrix)
constexpr int kNumMacros   = 4;
constexpr int kSeqSteps    = 32;  // sequencer steps (16- or 32-step patterns)
constexpr int kUserPoints  = 16;  // user-drawn LFO / pulse shape points
constexpr int kSeqPatterns = 64;

template <typename T> inline T clampv (T v, T lo, T hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float lerp (float a, float b, float t) { return a + (b - a) * t; }
inline float dbToGain (float db) { return db <= -96.0f ? 0.0f : std::pow (10.0f, db * 0.05f); }
inline float midiToHz (float note) { return 440.0f * std::exp2 ((note - 69.0f) / 12.0f); }
inline float semisToRatio (float s) { return std::exp2 (s / 12.0f); }

// Denormal guard for feedback states (independent of FTZ CPU flags).
inline float undenorm (float x) { return (std::fabs (x) < 1.0e-15f) ? 0.0f : x; }

// Fast, smooth tanh approximation (Padé, clamped). |error| < 0.5 % for |x|<3.
inline float fastTanh (float x)
{
    x = clampv (x, -3.0f, 3.0f);
    const float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

inline float softClip (float x) { return x / (1.0f + std::fabs (x)); }

// --------------------------------------------------------------------------
// Random: xorshift32 — deterministic, seedable, allocation free.
struct Rng
{
    uint32_t s = 0x9E3779B9u;
    void seed (uint32_t v) { s = v ? v * 2654435761u + 0x6D2B79F5u : 0x9E3779B9u; if (! s) s = 1; }
    inline uint32_t nextU()
    {
        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        return s;
    }
    inline float bipolar() { return (float) (int32_t) nextU() * (1.0f / 2147483648.0f); } // [-1,1)
    inline float unipolar() { return (float) (nextU() >> 8) * (1.0f / 16777216.0f); }       // [0,1)
};

// --------------------------------------------------------------------------
// One-pole parameter smoother (per-sample or per-block).
struct Smoother
{
    float cur = 0, target = 0, coef = 0.999f;
    void setTime (float seconds, float rate) { coef = std::exp (-1.0f / std::max (1.0f, seconds * rate)); }
    void reset (float v) { cur = target = v; }
    inline float next() { cur = target + (cur - target) * coef; return cur; }
};

// Linear ramp across one sub-block — used for click-free gain changes.
struct Ramp
{
    float cur = 0, step = 0;
    void begin (float target, int n) { step = (target - cur) / (float) std::max (1, n); }
    inline float next() { cur += step; return cur; }
    void snap (float v) { cur = v; step = 0; }
};

// DC blocker
struct DcBlock
{
    float x1 = 0, y1 = 0, r = 0.995f;
    inline float process (float x) { const float y = x - x1 + r * y1; x1 = x; y1 = undenorm (y); return y; }
    void reset() { x1 = y1 = 0; }
};

// One-pole low-pass (TPT)
struct OnePole
{
    float g = 0.5f, s = 0;
    void setCutoff (float hz, float sr) { const float w = std::tan (kPi * clampv (hz, 5.0f, sr * 0.49f) / sr); g = w / (1.0f + w); }
    inline float lp (float x) { const float v = (x - s) * g; const float y = v + s; s = undenorm (y + v); return y; }
    inline float hp (float x) { return x - lp (x); }
    void reset() { s = 0; }
};

// PolyBLEP residual for band-limited discontinuities
inline float polyBlep (float t, float dt)
{
    if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}

// Fractional-delay ring buffer (preallocated in prepare()).
struct DelayLine
{
    std::vector<float> buf;
    int mask = 0, w = 0;
    void allocate (int minSamples)
    {
        int n = 1; while (n < minSamples + 4) n <<= 1;
        buf.assign ((size_t) n, 0.0f); mask = n - 1; w = 0;
    }
    void clear() { std::fill (buf.begin(), buf.end(), 0.0f); }
    inline void push (float x) { buf[(size_t) w] = x; w = (w + 1) & mask; }
    inline float tap (int d) const { return buf[(size_t) ((w - 1 - d) & mask)]; }
    // Linear interpolated read, d in samples (>= 0)
    inline float read (float d) const
    {
        const int   i = (int) d;
        const float f = d - (float) i;
        const float a = buf[(size_t) ((w - 1 - i) & mask)];
        const float b = buf[(size_t) ((w - 2 - i) & mask)];
        return a + (b - a) * f;
    }
    // Cubic (Hermite) interpolation for modulated reads
    inline float readCubic (float d) const
    {
        const int   i = (int) d;
        const float f = d - (float) i;
        const float xm1 = buf[(size_t) ((w - i) & mask)];
        const float x0  = buf[(size_t) ((w - 1 - i) & mask)];
        const float x1  = buf[(size_t) ((w - 2 - i) & mask)];
        const float x2  = buf[(size_t) ((w - 3 - i) & mask)];
        const float c1 = 0.5f * (x1 - xm1);
        const float c2 = xm1 - 2.5f * x0 + 2.0f * x1 - 0.5f * x2;
        const float c3 = 0.5f * (x2 - xm1) + 1.5f * (x0 - x1);
        return ((c3 * f + c2) * f + c1) * f + x0;
    }
    int size() const { return mask + 1; }
};

// Host transport information handed to the core every block.
struct Transport
{
    double bpm = 120.0;
    double ppq = 0.0;        // quarter notes at block start
    bool   playing = false;
    bool   hostHasPpq = false;
    int    timeSigNum = 4, timeSigDen = 4;
};

// Tempo divisions shared by LFO / pulse / arp / seq / delay
// Values in quarter notes.
inline double divisionBeats (int idx)
{
    static const double d[] = {
        4.0, 2.0, 1.0, 0.5, 0.25, 0.125,                 // 1/1 .. 1/32
        8.0 / 3.0, 4.0 / 3.0, 2.0 / 3.0, 1.0 / 3.0, 1.0 / 6.0, 1.0 / 12.0, // triplets
        6.0, 3.0, 1.5, 0.75, 0.375, 0.1875               // dotted
    };
    return d[clampv (idx, 0, (int) (sizeof (d) / sizeof (d[0])) - 1)];
}
} // namespace stoch
