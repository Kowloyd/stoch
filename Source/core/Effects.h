// Effects: reverb, delay, chorus/ensemble, phaser/flanger, saturation, granular, spatial.
// All buffers are preallocated in prepare(); process() never allocates.
#pragma once
#include "DspCommon.h"
#include "Filters.h"
#include "Params.h"

namespace stoch
{
// --------------------------------------------------------------------------
// Simple delay-line pitch shifter (two crossfaded read heads).
class PitchShifter
{
public:
    void prepare (float sr) { dl.allocate ((int) (sr * 0.1f)); win = sr * 0.05f; }
    void reset() { dl.clear(); ph = 0; }
    inline float process (float x, float ratio)
    {
        dl.push (x);
        ph += (1.0f - ratio) / win; ph -= std::floor (ph);
        const float p2 = ph + 0.5f - std::floor (ph + 0.5f);
        const float a = dl.read (ph * win + 1.0f), b = dl.read (p2 * win + 1.0f);
        const float wa = std::sin (kPi * ph), wb = std::sin (kPi * p2);
        return a * wa * wa + b * wb * wb;
    }
private:
    DelayLine dl; float win = 2400, ph = 0;
};

struct Allpass
{
    DelayLine dl; int len = 100; float g = 0.5f;
    void prepare (int maxLen) { dl.allocate (maxLen); }
    inline float process (float x)
    {
        const float d = dl.tap (len - 1);
        const float y = -g * x + d;
        dl.push (undenorm (x + g * y));
        return y;
    }
};

// --------------------------------------------------------------------------
// RBJ biquad (stereo state) and the 6-band parametric EQ (+ 12 dB/oct low / high cut).
struct Biquad
{
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    float z1[2] {}, z2[2] {};
    inline float process (int c, float x)
    {
        const float y = b0 * x + z1[c];
        z1[c] = undenorm (b1 * x - a1 * y + z2[c]);
        z2[c] = undenorm (b2 * x - a2 * y);
        return y;
    }
    void reset() { z1[0] = z1[1] = z2[0] = z2[1] = 0; }
    enum Kind { Peak, LowShelf, HighShelf, HighPass, LowPass };
    static void design (Kind k, float f, float gainDb, float q, float sr, float* c); // c = b0 b1 b2 a1 a2
    void set (Kind k, float f, float gainDb, float q, float sr) { float c[5]; design (k, f, gainDb, q, sr, c); b0 = c[0]; b1 = c[1]; b2 = c[2]; a1 = c[3]; a2 = c[4]; }
};

class ParamEq
{
public:
    void prepare (float s) { sr = s; reset(); for (auto& v : last) v = -12345.0f; }
    void reset() { for (auto& b : band) b.reset(); }
    void update (const float* p);              // p -> EQ block (EQ::Count floats)
    bool isOn() const { return on; }
    inline float process (int c, float x) { if (! on) return x; for (int i = 0; i < 7; ++i) if (use[i]) x = band[i].process (c, x); return x; }
    static float responseDb (const float* p, float sr, float hz); // for the GUI
private:
    Biquad band[7]; bool use[7] {}; bool on = false;
    float last[EQ::Count] {}; float sr = 48000;
};

// --------------------------------------------------------------------------
class Reverb
{
public:
    struct Settings { int algo = 1; float decay = 3.5f, preDelayMs = 20, size = 0.6f, diffusion = 0.75f, modDepth = 0.3f, modRate = 0.4f;
                      int modShape = 2; float earlyLate = 0.7f, width = 1, duck = 0, lowCut = 80, highCut = 9000, mix = 0.25f; bool freeze = false;
                      const float* preEq = nullptr; const float* postEq = nullptr; };
    void prepare (float sr);
    void reset();
    // in-place on L/R; extraIn = additional wet-only input (for routing feedback)
    void process (float* L, float* R, int n, const Settings& s, const float* extraL = nullptr, const float* extraR = nullptr);
    float lastWetL = 0, lastWetR = 0; // last loop output (for cross-feedback routing)
    std::vector<float> wetL, wetR;    // wet signal of the last block

private:
    float sr = 48000;
    DelayLine line[8], pre;
    Allpass diff[4];
    OnePole lp[8], hp[8];
    PitchShifter shim[2];
    ParamEq eqPre, eqPost;
    float modPh[8] {}, modVal[8] {}, modTgt[8] {}, drift[8] {}, duckEnv = 0;
    Rng rng;
};

// --------------------------------------------------------------------------
class Delay
{
public:
    struct Settings { int algo = 2; float timeL = 375, timeR = 500, feedback = 0.4f, cross = 0, width = 1, diffusion = 0, sat = 0, modDepth = 0, modRate = 0.5f;
                      int modShape = 0; float wow = 0, flutter = 0, duck = 0, lowCut = 60, highCut = 12000, mix = 0.25f; bool freeze = false, reverse = false;
                      const float* preEq = nullptr; const float* fbEq = nullptr; };
    void prepare (float sr);
    void reset();
    void process (float* L, float* R, int n, const Settings& s, const float* extraL = nullptr, const float* extraR = nullptr);
    std::vector<float> wetL, wetR;

private:
    float modValue (int shape, float dt);
    float sr = 48000;
    DelayLine dl[2];
    Allpass ap[2][3];
    OnePole lp[2], hp[2], wowLp;
    ParamEq pre, fbEq;
    float tSm[2] { 0.3f, 0.3f }, modPh = 0, wowPh = 0, rnd = 0, rndT = 0, rndPh = 0, flut = 0, duckEnv = 0;
    float revT[2] {};
    Rng rng;
};

// --------------------------------------------------------------------------
class Chorus
{
public:
    struct Settings { int mode = 0; float rate = 0.6f, depth = 0.4f, delayMs = 12, feedback = 0, width = 1; int voices = 3; float mix = 0.4f; };
    void prepare (float fs) { sr = fs; for (auto& d : dl) d.allocate ((int) (sr * 0.1f)); reset(); }
    void reset() { for (auto& d : dl) d.clear(); ph = 0; fb[0] = fb[1] = 0; }
    void process (float* L, float* R, int n, const Settings& s);
private:
    float sr = 48000, ph = 0, ph2 = 0, fb[2] {};
    DelayLine dl[2];
};

// --------------------------------------------------------------------------
class Phaser
{
public:
    struct Settings { int mode = 0; float rate = 0.25f, depth = 0.6f, feedback = 0.5f; int stages = 6; float center = 900, stereo = 0.5f, mix = 0.5f; };
    void prepare (float fs) { sr = fs; for (auto& d : dl) d.allocate ((int) (sr * 0.03f)); reset(); }
    void reset() { for (auto& c : z) for (auto& v : c) v = 0; fb[0] = fb[1] = 0; ph = 0; for (auto& d : dl) d.clear(); }
    void process (float* L, float* R, int n, const Settings& s);
private:
    float sr = 48000, ph = 0, fb[2] {};
    float z[2][12] {};
    DelayLine dl[2];
};

// --------------------------------------------------------------------------
class Oversampler2x
{
public:
    static constexpr int kTaps = 31;
    Oversampler2x();
    inline void up (float x, float& a, float& b)
    {
        push (hu, x);
        a = 2.0f * dot (hu, 0); b = 2.0f * dot (hu, 1);
    }
    inline float down (float a, float b) { push (hd, a); push (hd, b); return dot (hd, 2); }
    void reset() { for (auto& v : hu) v = 0; for (auto& v : hd) v = 0; }
private:
    float h[kTaps] {}, hu[kTaps] {}, hd[kTaps] {};
    static inline void push (float* d, float x) { for (int i = kTaps - 1; i > 0; --i) d[i] = d[i - 1]; d[0] = x; }
    inline float dot (const float* d, int phase) const
    {
        float s = 0;
        if (phase == 2) { for (int i = 0; i < kTaps; ++i) s += h[i] * d[i]; return s; }
        for (int i = phase; i < kTaps; i += 2) s += h[i] * d[(i - phase) / 2]; // polyphase on zero-stuffed input
        return s;
    }
};

class Saturation
{
public:
    struct Settings { int mode = 0; float drive = 0.3f, tone = 0, bias = 0, mix = 1, outDb = 0; int quality = 1; };
    void prepare (float fs) { sr = fs; reset(); }
    void reset() { for (int c = 0; c < 2; ++c) { os1[c].reset(); os2a[c].reset(); os2b[c].reset(); dc[c].reset(); tl[c].reset(); } }
    void process (float* L, float* R, int n, const Settings& s);
    static float shape (int mode, float x);
private:
    float sr = 48000;
    Oversampler2x os1[2], os2a[2], os2b[2];
    DcBlock dc[2]; OnePole tl[2];
};

// --------------------------------------------------------------------------
class Granular
{
public:
    struct Settings { float sizeMs = 90, density = 20, posMs = 200, pitch = 0, random = 0.3f, spread = 0.7f, feedback = 0, mix = 0.4f; bool freeze = false; };
    void prepare (float sr);
    void reset();
    void process (float* L, float* R, int n, const Settings& s);
private:
    struct Grain { bool on = false; float pos = 0, inc = 1, len = 1, t = 0, gl = 0.7f, gr = 0.7f; };
    float sr = 48000; std::vector<float> buf[2]; int w = 0, size = 1;
    Grain grains[24]; Rng rng; float fbL = 0, fbR = 0;
};

// --------------------------------------------------------------------------
class Spatial
{
public:
    struct Settings { float width = 1, ms = 0, rotation = 0, movement = 0, monoBass = 20, balance = 0; };
    void prepare (float fs) { sr = fs; lp.reset(); ph = 0; }
    void process (float* L, float* R, int n, const Settings& s);
private:
    float sr = 48000, ph = 0; OnePole lp;
};
} // namespace stoch
