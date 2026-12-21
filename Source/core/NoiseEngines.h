// Engines 1–8: stochastic noise generators.
#pragma once
#include "DspCommon.h"
#include "Filters.h"

namespace stoch
{
enum class NoiseType { White, Pink, Brown, BlueViolet, Metallic, Particle, Chaos, Digital };

struct NoiseControl
{
    float level = 0.5f, pan = 0, width = 0.5f, tune = 0, density = 1, color = 0;
    float modAmt = 0, modRate = 0.3f, envAmt = 1;
    float note = 60.0f; // global (glided) pitch, MIDI note units — tonal engines track it
};

class NoiseEngine
{
public:
    void prepare (float sampleRate, NoiseType t);
    void reset();
    void reseed (uint32_t seed);              // called on note-on when seed > 0
    // Writes (does not add) n samples. env[] = noise envelope per sample.
    void render (float* L, float* R, int n, const NoiseControl& c, const float* env);
    NoiseType type() const { return kind; }

private:
    struct Chan
    {
        Rng rng;
        float pk[7] {};        // pink (Kellet) states
        float brown = 0, prevW = 0, prevP = 0;
        OnePole tilt;
        uint32_t lfsr = 1;
        float lfsrOut = 0, holdPh = 0, held = 0;
        float lx = 0, ly = 0, lz = 0; // unused per-channel slots
    };

    float source (Chan& ch, float dens, float color, float modv);
    float pinkOf (Chan& ch, float w);
    void  renderMetallic (float* L, float* R, int n, const NoiseControl& c, const float* env);
    void  renderParticle (float* L, float* R, int n, const NoiseControl& c, const float* env);
    void  renderChaos (float* L, float* R, int n, const NoiseControl& c, const float* env);

    NoiseType kind = NoiseType::White;
    float sr = 48000;
    Chan ch[2];
    Rng ctl;
    // modulation LFO
    float modPh = 0, modRndA = 0, modRndB = 0;
    float nextMod (float rate, int n, bool smoothRandom);
    // smoothing
    Ramp gL, gR;
    // brown instability
    float walk = 0;
    // metallic
    float mPh[2][12] {};
    Svf mBp[2]; OnePole mHp[2];
    // particle pool
    struct Particle { bool on = false; float ph = 0, inc = 0, amp = 0, dec = 0.999f, pl = 0, pr = 0, nmix = 0.5f; };
    Particle parts[32];
    // chaos (Lorenz)
    double lx = 1.0, ly = 1.0, lz = 1.0;
    DcBlock dcL, dcR;
    // digital glitch
    std::vector<float> glitchBuf; int glitchW = 0, glitchLen = 0, glitchPos = 0, glitchLeft = 0;
};
} // namespace stoch
