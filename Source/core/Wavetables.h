// Shared, immutable, band-limited wavetable banks (built once, used by all voices).
#pragma once
#include "DspCommon.h"

namespace stoch
{
class WavetableBank
{
public:
    static constexpr int kBanks = 6, kFrames = 8, kMips = 11, kSize = 2048;

    static const WavetableBank& get(); // thread-safe lazy construction (call once off the audio thread)

    // pos 0..1 morphs across frames; inc = phase increment per sample (cycles)
    inline float read (int bank, float pos, float phase, float inc) const
    {
        bank = clampv (bank, 0, kBanks - 1);
        const float fpos = clampv (pos, 0.0f, 1.0f) * (float) (kFrames - 1);
        const int f0 = std::min ((int) fpos, kFrames - 2);
        const float ff = fpos - (float) f0;
        const float hmax = 0.5f / std::max (inc, 1.0e-6f);
        int mip = (int) std::ceil (std::log2 (1023.0f / std::max (hmax, 1.0f)));
        mip = clampv (mip, 0, kMips - 1);
        const float x = phase * (float) kSize;
        const int   i0 = (int) x & (kSize - 1);
        const int   i1 = (i0 + 1) & (kSize - 1);
        const float fr = x - std::floor (x);
        const float* a = table (bank, f0, mip);
        const float* b = table (bank, f0 + 1, mip);
        const float va = a[i0] + (a[i1] - a[i0]) * fr;
        const float vb = b[i0] + (b[i1] - b[i0]) * fr;
        return va + (vb - va) * ff;
    }

    const float* table (int bank, int frame, int mip) const
    {
        return data.data() + ((size_t) ((bank * kFrames + frame) * kMips + mip)) * kSize;
    }

private:
    WavetableBank();
    std::vector<float> data;
};
} // namespace stoch
