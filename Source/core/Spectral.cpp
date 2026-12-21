#include "Spectral.h"
#include <memory>

namespace stoch
{
void SpectralProcessor::prepare (float sampleRate, int order)
{
    sr = sampleRate;
    N = 1 << order; H = N / 4; B = N / 2 + 1;
    fft.init (order);
    win.resize (N);
    for (int i = 0; i < N; ++i) win[(size_t) i] = 0.5f - 0.5f * std::cos (kTwoPi * (float) i / (float) N);
    for (int c = 0; c < 2; ++c) { inRing[c].assign (N, 0.0f); outRing[c].assign (N, 0.0f); }
    buf.assign (N, cpx (0, 0));
    XL.assign (B, cpx (0, 0)); XR.assign (B, cpx (0, 0));
    for (auto* v : { &magL, &magR, &smL, &smR, &frzL, &frzR, &fbL, &fbR, &mask, &tmp, &phAcc })
        v->assign (B, 0.0f);
    hRand.assign (128, 0.0f);
    display.reset (new std::atomic<float>[B]);
    for (int k = 0; k < B; ++k) display[k].store (0.0f, std::memory_order_relaxed);
    rng.seed (4242);
    reset();
}

void SpectralProcessor::reset()
{
    for (int c = 0; c < 2; ++c) { std::fill (inRing[c].begin(), inRing[c].end(), 0.0f); std::fill (outRing[c].begin(), outRing[c].end(), 0.0f); }
    for (auto* v : { &smL, &smR, &frzL, &frzR, &fbL, &fbR }) std::fill (v->begin(), v->end(), 0.0f);
    wIdx = rIdx = hopCount = 0; wasFrozen = haveFrozen = false; lastF0 = -1;
    for (auto& h : hRand) h = rng.unipolar();
}

void SpectralProcessor::readDisplay (float* dst, int count) const
{
    if (! display) { std::fill (dst, dst + count, 0.0f); return; }
    for (int i = 0; i < count && i < B; ++i) dst[i] = display[i].load (std::memory_order_relaxed);
}

void SpectralProcessor::process (const float* inL, const float* inR, float* outL, float* outR, int n, const Settings& s)
{
    for (int i = 0; i < n; ++i)
    {
        inRing[0][(size_t) wIdx] = inL[i];
        inRing[1][(size_t) wIdx] = inR[i];
        wIdx = (wIdx + 1) & (N - 1);
        outL[i] = outRing[0][(size_t) rIdx]; outRing[0][(size_t) rIdx] = 0.0f;
        outR[i] = outRing[1][(size_t) rIdx]; outRing[1][(size_t) rIdx] = 0.0f;
        rIdx = (rIdx + 1) & (N - 1);
        if (++hopCount >= H) { hopCount = 0; frame (s); }
    }
}

void SpectralProcessor::frame (const Settings& s)
{
    // 1. analysis
    for (int i = 0; i < N; ++i)
    {
        const int j = (wIdx + i) & (N - 1);
        buf[(size_t) i] = cpx (inRing[0][(size_t) j] * win[(size_t) i], inRing[1][(size_t) j] * win[(size_t) i]);
    }
    fft.transform (buf.data(), false);

    // 2. split into L/R half spectra
    for (int k = 0; k < B; ++k)
    {
        const cpx Z = buf[(size_t) k], Zc = std::conj (buf[(size_t) ((N - k) & (N - 1))]);
        XL[(size_t) k] = (Z + Zc) * 0.5f;
        XR[(size_t) k] = (Z - Zc) * cpx (0.0f, -0.5f);
        magL[(size_t) k] = std::abs (XL[(size_t) k]);
        magR[(size_t) k] = std::abs (XR[(size_t) k]);
    }

    const float binHz = sr / (float) N;

    // 3. harmonic mask (Spectral Core)
    float maskGain = 1.0f;
    if (s.harmonic)
    {
        lastF0 = s.fundamentalHz;
        std::fill (mask.begin(), mask.end(), 0.0f);
        const float sigma = 0.6f + s.hSpread * 7.0f;
        const float Binh = s.inharm * s.inharm * 0.002f;
        const int nNotes = s.numNotes > 0 ? std::min (s.numNotes, 8) : 1;
        for (int nn = 0; nn < nNotes; ++nn)
        {
        const float f0 = s.numNotes > 0 ? s.noteHz[nn] : s.fundamentalHz;
        const float ng = s.numNotes > 0 ? s.noteGain[nn] : 1.0f;
        if (ng <= 1.0e-4f) continue;
        for (int h = 1; h <= s.harmonics && h < 128; ++h)
        {
            const float fh = f0 * (float) h * std::sqrt (1.0f + Binh * (float) (h * h));
            const float c = fh / binHz;
            if (c >= (float) (B - 2)) break;
            float a = std::pow ((float) h, s.tilt * 1.5f);
            if (h > 1) a *= (h & 1) ? clampv (1.0f - s.oddEven, 0.0f, 1.0f) : clampv (1.0f + s.oddEven, 0.0f, 1.0f);
            const float dEdge = clampv ((s.density - hRand[(size_t) h]) * 8.0f + 0.5f, 0.0f, 1.0f);
            a *= (h == 1) ? 1.0f : dEdge;
            if (s.random > 0) a *= clampv (1.0f + s.random * rng.bipolar(), 0.0f, 2.0f);
            if (a <= 1.0e-4f) continue;
            const int k0 = std::max (0, (int) (c - 4.0f * sigma)), k1 = std::min (B - 1, (int) (c + 4.0f * sigma) + 1);
            for (int k = k0; k <= k1; ++k)
            {
                const float d = ((float) k - c) / sigma;
                mask[(size_t) k] += ng * a * std::exp (-0.5f * d * d);
            }
        }
        }
        float mx = 1.0e-6f; double e2 = 0;
        // (with no sounding notes the mask stays zero -> the core is silent in Poly mode)
        for (float m : mask) mx = std::max (mx, m);
        for (auto& m : mask) { m /= mx; e2 += (double) m * m; }
        maskGain = clampv (1.0f / std::sqrt ((float) (e2 / B) + 1.0e-4f) * 0.35f, 1.0f, 12.0f);
        if (s.numNotes > 0)
        {   // poly: overall level follows the loudest sounding note (so releases fade out)
            float maxW = 0; for (int nn = 0; nn < nNotes; ++nn) maxW = std::max (maxW, s.noteGain[nn]);
            maskGain *= maxW;
        }
        for (int k = 0; k < B; ++k)
        {
            const float m = lerp (1.0f, mask[(size_t) k] * maskGain, s.morph);
            magL[(size_t) k] *= m; magR[(size_t) k] *= m;
        }
    }

    // 4. pitch shift / frequency shift (magnitude remap)
    const float ratio = semisToRatio (s.shiftSemis);
    const float binOff = s.freqShiftHz / binHz;
    if (std::fabs (s.shiftSemis) > 0.01f || std::fabs (binOff) > 0.01f)
        for (auto* m : { &magL, &magR })
        {
            for (int k = 0; k < B; ++k)
            {
                const float srcK = (float) k / ratio - binOff;
                const int i0 = (int) std::floor (srcK);
                const float fr = srcK - (float) i0;
                float v = 0;
                if (i0 >= 0 && i0 + 1 < B) v = (*m)[(size_t) i0] * (1.0f - fr) + (*m)[(size_t) i0 + 1] * fr;
                tmp[(size_t) k] = v;
            }
            std::copy (tmp.begin(), tmp.end(), m->begin());
        }

    // 5. blur (temporal smearing) and feedback
    for (int k = 0; k < B; ++k)
    {
        smL[(size_t) k] = undenorm (s.blur * smL[(size_t) k] + (1.0f - s.blur) * magL[(size_t) k]);
        smR[(size_t) k] = undenorm (s.blur * smR[(size_t) k] + (1.0f - s.blur) * magR[(size_t) k]);
        float l = smL[(size_t) k] + s.feedback * fbL[(size_t) k];
        float r = smR[(size_t) k] + s.feedback * fbR[(size_t) k];
        if (s.feedback > 0.0f)
        {
            // feedback safety: soft ceiling (full-scale sine ~ N/4 in these units)
            const float ceil = (float) N * 0.5f;
            l = l > ceil ? ceil + std::log1p (l - ceil) : l;
            r = r > ceil ? ceil + std::log1p (r - ceil) : r;
        }
        magL[(size_t) k] = l; magR[(size_t) k] = r;
    }

    // 6. freeze
    if (s.freeze && ! wasFrozen) { std::copy (magL.begin(), magL.end(), frzL.begin()); std::copy (magR.begin(), magR.end(), frzR.begin()); haveFrozen = true; }
    wasFrozen = s.freeze;
    const bool useFrozen = haveFrozen && (s.freeze || (! s.harmonic && s.morph > 0.0f));
    const float frzAmt = s.freeze ? 1.0f : (s.harmonic ? 0.0f : s.morph);

    // 7. resynthesis
    for (int k = 0; k < B; ++k)
    {
        float ml = magL[(size_t) k], mr = magR[(size_t) k];
        cpx yl, yr;
        if (useFrozen && frzAmt > 0.0f)
        {
            phAcc[(size_t) k] += kTwoPi * (float) k * (float) H / (float) N + 0.4f * rng.bipolar();
            if (phAcc[(size_t) k] > 1000.0f) phAcc[(size_t) k] -= kTwoPi * 159.0f;
            const cpx rot = std::polar (1.0f, phAcc[(size_t) k]);
            const float fl = frzL[(size_t) k], fr = frzR[(size_t) k];
            const cpx liveL = std::abs (XL[(size_t) k]) > 1e-9f ? XL[(size_t) k] / std::abs (XL[(size_t) k]) * ml : cpx (0, 0);
            const cpx liveR = std::abs (XR[(size_t) k]) > 1e-9f ? XR[(size_t) k] / std::abs (XR[(size_t) k]) * mr : cpx (0, 0);
            yl = liveL * (1.0f - frzAmt) + rot * fl * frzAmt;
            yr = liveR * (1.0f - frzAmt) + rot * fr * frzAmt;
            ml = std::abs (yl); mr = std::abs (yr);
        }
        else
        {
            const float al = std::abs (XL[(size_t) k]), ar = std::abs (XR[(size_t) k]);
            yl = al > 1e-9f ? XL[(size_t) k] * (ml / al) : cpx (0, 0);
            yr = ar > 1e-9f ? XR[(size_t) k] * (mr / ar) : cpx (0, 0);
            if (al <= 1e-9f && ml > 0) yl = std::polar (ml, kTwoPi * rng.unipolar());
            if (ar <= 1e-9f && mr > 0) yr = std::polar (mr, kTwoPi * rng.unipolar());
        }
        fbL[(size_t) k] = ml * 0.98f; fbR[(size_t) k] = mr * 0.98f;
        if (k == 0 || k == B - 1) { yl = cpx (yl.real(), 0); yr = cpx (yr.real(), 0); }
        XL[(size_t) k] = yl; XR[(size_t) k] = yr;
        display[k].store (0.5f * (ml + mr), std::memory_order_relaxed);
    }

    // 8. recombine (L + iR) and inverse FFT
    const cpx I (0.0f, 1.0f);
    for (int k = 0; k < B; ++k)
    {
        buf[(size_t) k] = XL[(size_t) k] + I * XR[(size_t) k];
        if (k > 0 && k < N / 2) buf[(size_t) (N - k)] = std::conj (XL[(size_t) k]) + I * std::conj (XR[(size_t) k]);
    }
    fft.transform (buf.data(), true);
    const float norm = 1.0f / ((float) N * 1.5f);
    for (int i = 0; i < N; ++i)
    {
        const int j = (rIdx + i) & (N - 1);
        outRing[0][(size_t) j] += buf[(size_t) i].real() * win[(size_t) i] * norm;
        outRing[1][(size_t) j] += buf[(size_t) i].imag() * win[(size_t) i] * norm;
    }
}
} // namespace stoch
