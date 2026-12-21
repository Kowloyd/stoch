#include "Wavetables.h"
#include "Fft.h"

namespace stoch
{
namespace
{
// Harmonic amplitude (sine phase) for bank b, frame position t in [0,1], harmonic h >= 1.
float harmonicAmp (int b, float t, int h, const float* organic)
{
    const float fh = (float) h;
    switch (b)
    {
        case 0: // Basic: sine -> triangle -> saw -> square
        {
            const float sine = h == 1 ? 1.0f : 0.0f;
            const float tri  = (h & 1) ? ((((h - 1) / 2) & 1) ? -1.0f : 1.0f) * 8.0f / (kPi * kPi * fh * fh) : 0.0f;
            const float saw  = 2.0f / (kPi * fh) * ((h & 1) ? 1.0f : -1.0f);
            const float sq   = (h & 1) ? 4.0f / (kPi * fh) : 0.0f;
            const float s = t * 3.0f;
            if (s < 1.0f) return lerp (sine, tri, s);
            if (s < 2.0f) return lerp (tri, saw, s - 1.0f);
            return lerp (saw, sq, s - 2.0f);
        }
        case 1: // Harmonic organ: growing number of harmonics
        {
            const float n = 1.0f + t * 40.0f;
            const float w = clampv (n - fh + 1.0f, 0.0f, 1.0f);
            return w / std::sqrt (fh);
        }
        case 2: // Vocal: formant envelope sweeping A-E-I-O-U (f0 ~ 110 Hz)
        {
            static const float F[5][3] = { { 800, 1150, 2900 }, { 400, 1600, 2700 }, { 270, 2140, 2950 }, { 450, 800, 2830 }, { 325, 700, 2530 } };
            const float s = t * 4.0f; const int i = std::min (3, (int) s); const float fr = s - (float) i;
            const float hz = fh * 110.0f; float a = 0;
            for (int k = 0; k < 3; ++k)
            {
                const float f = lerp (F[i][k], F[i + 1][k], fr);
                const float bw = 80.0f + 0.08f * f;
                a += std::exp (-0.5f * (hz - f) * (hz - f) / (bw * bw)) * (k == 0 ? 1.0f : 0.6f);
            }
            return a / std::sqrt (fh) + (h == 1 ? 0.3f : 0.0f);
        }
        case 3: // Bell: sparse odd/prime partials, brightness rises with t
        {
            static const int P[] = { 1, 2, 3, 5, 7, 9, 11, 13, 17, 19, 23, 29, 31 };
            for (int k = 0; k < 13; ++k) if (P[k] == h) return std::pow (0.82f - 0.3f * (1.0f - t), (float) k) * (k % 2 ? -1.0f : 1.0f);
            return 0.0f;
        }
        case 4: // Digital: pulse with sweeping width plus aliasing-style odd emphasis
        {
            const float w = 0.5f - 0.46f * t;
            return 2.0f / (kPi * fh) * std::sin (kPi * fh * w) * (1.0f + 0.5f * t * ((h % 3) == 0 ? 1.0f : 0.0f));
        }
        default: // Organic: interpolate between random spectra
        {
            const float s = t * 3.0f; const int i = std::min (2, (int) s); const float fr = s - (float) i;
            const float a0 = organic[i * 64 + std::min (h, 63)], a1 = organic[(i + 1) * 64 + std::min (h, 63)];
            return lerp (a0, a1, fr) / fh;
        }
    }
}
} // namespace

const WavetableBank& WavetableBank::get()
{
    static const WavetableBank bank;
    return bank;
}

WavetableBank::WavetableBank()
{
    data.assign ((size_t) kBanks * kFrames * kMips * kSize, 0.0f);
    Fft fft; fft.init (11); // 2048
    std::vector<cpx> buf ((size_t) kSize);
    float organic[4 * 64];
    Rng r; r.seed (1234);
    for (float& v : organic) v = 0.2f + r.unipolar();

    for (int b = 0; b < kBanks; ++b)
        for (int f = 0; f < kFrames; ++f)
        {
            const float t = (float) f / (float) (kFrames - 1);
            float peak0 = 0.0f;
            for (int m = 0; m < kMips; ++m)
            {
                const int hmax = std::max (1, 1023 >> m);
                std::fill (buf.begin(), buf.end(), cpx (0, 0));
                for (int h = 1; h <= hmax; ++h)
                {
                    float a = harmonicAmp (b, t, h, organic);
                    // gentle roll-off near the mip limit avoids Gibbs ringing
                    const float edge = (float) h / (float) hmax;
                    if (edge > 0.75f) a *= 0.5f + 0.5f * std::cos (kPi * (edge - 0.75f) / 0.25f);
                    buf[(size_t) h] = cpx (0.0f, -0.5f * a);
                    buf[(size_t) (kSize - h)] = cpx (0.0f, 0.5f * a);
                }
                fft.transform (buf.data(), true);
                float* dst = data.data() + ((size_t) ((b * kFrames + f) * kMips + m)) * kSize;
                float peak = 0;
                for (int i = 0; i < kSize; ++i) { dst[i] = buf[(size_t) i].real(); peak = std::max (peak, std::fabs (dst[i])); }
                if (m == 0) peak0 = std::max (peak, 1.0e-6f);
                for (int i = 0; i < kSize; ++i) dst[i] /= peak0;
            }
        }
}
} // namespace stoch
