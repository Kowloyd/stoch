// STFT spectral processor (N = 2048, 75 % overlap, stereo packed into one complex FFT).
// Used twice: as the Spectral Core (harmonic structuring of noise) and as Spectral FX.
#pragma once
#include "DspCommon.h"
#include "Fft.h"
#include <atomic>
#include <memory>

namespace stoch
{
class SpectralProcessor
{
public:
    static constexpr int kOrder = 11, kN = 1 << kOrder, kHop = kN / 4, kBins = kN / 2 + 1;

    struct Settings
    {
        bool  harmonic = false;   // true = Spectral Core harmonic mask
        float morph = 1;          // core: raw -> harmonic, fx: live -> frozen
        bool  freeze = false;
        int   harmonics = 24;
        float hSpread = 0.2f, oddEven = 0, tilt = 0, density = 1, inharm = 0, random = 0;
        float blur = 0, shiftSemis = 0, freqShiftHz = 0, feedback = 0;
        float fundamentalHz = 261.6f;
        int   numNotes = 0;                 // > 0: polyphonic mask, one harmonic comb per note
        float noteHz[8] {}, noteGain[8] {};
    };

    void prepare (float sampleRate, int order = kOrder); // order 11 = 2048 (FX), 12 = 4096 (core)
    void reset();
    void process (const float* inL, const float* inR, float* outL, float* outR, int n, const Settings& s);
    int  latency() const { return N; }
    int  fftSize() const { return N; }

    // Display (GUI thread may read concurrently; relaxed atomics)
    void readDisplay (float* dst, int count) const;

private:
    void frame (const Settings& s);

    float sr = 48000;
    int N = kN, H = kHop, B = kBins;
    Fft fft;
    std::vector<float> win, inRing[2], outRing[2];
    std::vector<cpx> buf, XL, XR;
    std::vector<float> magL, magR, smL, smR, frzL, frzR, fbL, fbR, mask, tmp, phAcc, hRand;
    int wIdx = 0, rIdx = 0, hopCount = 0;
    bool wasFrozen = false, haveFrozen = false;
    Rng rng;
    float lastF0 = -1;
    std::unique_ptr<std::atomic<float>[]> display;
};
} // namespace stoch
