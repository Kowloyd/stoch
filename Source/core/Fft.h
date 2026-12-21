// Minimal, allocation-free (after init) radix-2 complex FFT.
// Stereo real signals are processed as one complex FFT (L + iR) — halves the cost.
#pragma once
#include "DspCommon.h"
#include <complex>

namespace stoch
{
using cpx = std::complex<float>;

class Fft
{
public:
    void init (int order)
    {
        n = 1 << order;
        tw.resize ((size_t) n / 2);
        for (int k = 0; k < n / 2; ++k)
            tw[(size_t) k] = std::polar (1.0f, -kTwoPi * (float) k / (float) n);
        rev.resize ((size_t) n);
        for (int i = 0; i < n; ++i)
        {
            int r = 0;
            for (int b = 0; b < order; ++b) if (i & (1 << b)) r |= 1 << (order - 1 - b);
            rev[(size_t) i] = r;
        }
    }
    int size() const { return n; }

    // In-place. inverse = true performs unscaled inverse transform.
    void transform (cpx* d, bool inverse) const
    {
        for (int i = 0; i < n; ++i) { const int r = rev[(size_t) i]; if (r > i) std::swap (d[i], d[r]); }
        for (int len = 2; len <= n; len <<= 1)
        {
            const int half = len >> 1, step = n / len;
            for (int i = 0; i < n; i += len)
                for (int j = 0; j < half; ++j)
                {
                    cpx w = tw[(size_t) (j * step)];
                    if (inverse) w = std::conj (w);
                    const cpx u = d[i + j], v = d[i + j + half] * w;
                    d[i + j] = u + v; d[i + j + half] = u - v;
                }
        }
    }

private:
    int n = 0;
    std::vector<cpx> tw;
    std::vector<int> rev;
};
} // namespace stoch
