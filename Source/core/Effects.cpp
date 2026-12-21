#include "Effects.h"
#include <complex>

namespace stoch
{
// ============================================================================ EQ
void Biquad::design (Kind k, float f, float g, float q, float sr, float* c)
{
    f = clampv (f, 10.0f, sr * 0.45f); q = std::max (0.1f, q);
    const float w = kTwoPi * f / sr, cw = std::cos (w), sw = std::sin (w);
    const float A = std::pow (10.0f, g / 40.0f);
    float b0, b1, b2, a0, a1, a2;
    switch (k)
    {
        case Peak:
        {
            const float al = sw / (2.0f * q);
            b0 = 1 + al * A; b1 = -2 * cw; b2 = 1 - al * A; a0 = 1 + al / A; a1 = -2 * cw; a2 = 1 - al / A; break;
        }
        case LowShelf: case HighShelf:
        {
            const float al = sw / 2.0f * std::sqrt (2.0f), sa = 2.0f * std::sqrt (A) * al;
            if (k == LowShelf)
            { b0 = A * ((A + 1) - (A - 1) * cw + sa); b1 = 2 * A * ((A - 1) - (A + 1) * cw); b2 = A * ((A + 1) - (A - 1) * cw - sa);
              a0 = (A + 1) + (A - 1) * cw + sa; a1 = -2 * ((A - 1) + (A + 1) * cw); a2 = (A + 1) + (A - 1) * cw - sa; }
            else
            { b0 = A * ((A + 1) + (A - 1) * cw + sa); b1 = -2 * A * ((A - 1) + (A + 1) * cw); b2 = A * ((A + 1) + (A - 1) * cw - sa);
              a0 = (A + 1) - (A - 1) * cw + sa; a1 = 2 * ((A - 1) - (A + 1) * cw); a2 = (A + 1) - (A - 1) * cw - sa; }
            break;
        }
        case HighPass:
        {
            const float al = sw / (2.0f * 0.7071f);
            b0 = (1 + cw) * 0.5f; b1 = -(1 + cw); b2 = (1 + cw) * 0.5f; a0 = 1 + al; a1 = -2 * cw; a2 = 1 - al; break;
        }
        default:
        {
            const float al = sw / (2.0f * 0.7071f);
            b0 = (1 - cw) * 0.5f; b1 = 1 - cw; b2 = (1 - cw) * 0.5f; a0 = 1 + al; a1 = -2 * cw; a2 = 1 - al; break;
        }
    }
    c[0] = b0 / a0; c[1] = b1 / a0; c[2] = b2 / a0; c[3] = a1 / a0; c[4] = a2 / a0;
}

void ParamEq::update (const float* p)
{
    if (! p) { on = false; return; }
    on = p[EQ::On] > 0.5f;
    if (! on) return;
    bool same = true;
    for (int i = 0; i < EQ::Count; ++i) if (p[i] != last[i]) { same = false; last[i] = p[i]; }
    if (same) return;
    use[0] = p[EQ::LowCut] > 20.5f;   if (use[0]) band[0].set (Biquad::HighPass, p[EQ::LowCut], 0, 0.707f, sr);
    use[1] = p[EQ::LsG] != 0.0f;      if (use[1]) band[1].set (Biquad::LowShelf, p[EQ::LsF], p[EQ::LsG], 0.707f, sr);
    use[2] = p[EQ::LmG] != 0.0f;      if (use[2]) band[2].set (Biquad::Peak, p[EQ::LmF], p[EQ::LmG], p[EQ::LmQ], sr);
    use[3] = p[EQ::MG] != 0.0f;       if (use[3]) band[3].set (Biquad::Peak, p[EQ::MF], p[EQ::MG], p[EQ::MQ], sr);
    use[4] = p[EQ::HmG] != 0.0f;      if (use[4]) band[4].set (Biquad::Peak, p[EQ::HmF], p[EQ::HmG], p[EQ::HmQ], sr);
    use[5] = p[EQ::HsG] != 0.0f;      if (use[5]) band[5].set (Biquad::HighShelf, p[EQ::HsF], p[EQ::HsG], 0.707f, sr);
    use[6] = p[EQ::HighCut] < 19900.0f; if (use[6]) band[6].set (Biquad::LowPass, p[EQ::HighCut], 0, 0.707f, sr);
}

float ParamEq::responseDb (const float* p, float sr, float hz)
{
    if (p[EQ::On] < 0.5f) return 0.0f;
    struct B { Biquad::Kind k; float f, g, q; bool on; };
    const B bands[7] = { { Biquad::HighPass, p[EQ::LowCut], 0, 0.707f, p[EQ::LowCut] > 20.5f },
                         { Biquad::LowShelf, p[EQ::LsF], p[EQ::LsG], 0.707f, p[EQ::LsG] != 0 },
                         { Biquad::Peak, p[EQ::LmF], p[EQ::LmG], p[EQ::LmQ], p[EQ::LmG] != 0 },
                         { Biquad::Peak, p[EQ::MF], p[EQ::MG], p[EQ::MQ], p[EQ::MG] != 0 },
                         { Biquad::Peak, p[EQ::HmF], p[EQ::HmG], p[EQ::HmQ], p[EQ::HmG] != 0 },
                         { Biquad::HighShelf, p[EQ::HsF], p[EQ::HsG], 0.707f, p[EQ::HsG] != 0 },
                         { Biquad::LowPass, p[EQ::HighCut], 0, 0.707f, p[EQ::HighCut] < 19900.0f } };
    const float w = kTwoPi * hz / sr;
    const std::complex<float> z1 = std::polar (1.0f, -w), z2 = std::polar (1.0f, -2.0f * w);
    float db = 0;
    for (auto& b : bands)
    {
        if (! b.on) continue;
        float c[5]; Biquad::design (b.k, b.f, b.g, b.q, sr, c);
        const auto h = (c[0] + c[1] * z1 + c[2] * z2) / (1.0f + c[3] * z1 + c[4] * z2);
        db += 20.0f * std::log10 (std::max (1e-6f, std::abs (h)));
    }
    return db;
}

// ============================================================================ Reverb
namespace
{
const int kRevBase[8] = { 1557, 1617, 1491, 1422, 1277, 1356, 1188, 1116 }; // samples @ 48 kHz
const int kDiffBase[4] = { 142, 107, 379, 277 };
const float kAlgoSize[6] = { 0.45f, 1.3f, 2.4f, 0.75f, 1.7f, 2.0f };

inline void hadamard8 (float* x)
{
    for (int h = 1; h < 8; h <<= 1)
        for (int i = 0; i < 8; i += h << 1)
            for (int j = i; j < i + h; ++j) { const float a = x[j], b = x[j + h]; x[j] = a + b; x[j + h] = a - b; }
    const float k = 0.35355339f; // 1/sqrt(8)
    for (int i = 0; i < 8; ++i) x[i] *= k;
}
} // namespace

void Reverb::prepare (float s)
{
    sr = s;
    const float sc = sr / 48000.0f;
    for (int i = 0; i < 8; ++i) line[i].allocate ((int) ((float) kRevBase[i] * sc * 2.4f * 1.5f + 64.0f * sc + 64));
    pre.allocate ((int) (sr * 0.6f));
    for (int i = 0; i < 4; ++i) diff[i].prepare ((int) ((float) kDiffBase[i] * sc * 4.0f) + 8);
    for (auto& p : shim) p.prepare (sr);
    eqPre.prepare (sr); eqPost.prepare (sr);
    wetL.assign (4096, 0.0f); wetR.assign (4096, 0.0f);
    rng.seed (31337);
    reset();
}

void Reverb::reset()
{
    for (auto& l : line) l.clear();
    pre.clear();
    for (auto& d : diff) d.dl.clear();
    for (int i = 0; i < 8; ++i) { lp[i].reset(); hp[i].reset(); modPh[i] = (float) i / 8.0f; modVal[i] = modTgt[i] = drift[i] = 0; }
    for (auto& p : shim) p.reset();
    eqPre.reset(); eqPost.reset();
    duckEnv = 0; lastWetL = lastWetR = 0;
}

void Reverb::process (float* L, float* R, int n, const Settings& s, const float* exL, const float* exR)
{
    const float sc = sr / 48000.0f;
    const int algo = clampv (s.algo, 0, 5);
    const float sizeF = kAlgoSize[algo] * (0.5f + s.size);
    const bool infinite = algo == 5;
    const bool freeze = s.freeze;
    const float t60 = infinite ? 1.0e6f : std::max (0.1f, s.decay);
    float len[8], g[8];
    const float modSamples = s.modDepth * 18.0f * sc * (algo == 3 ? 0.5f : 1.0f);
    for (int i = 0; i < 8; ++i)
    {
        len[i] = std::min ((float) kRevBase[i] * sc * sizeF, (float) line[i].size() - modSamples - 8.0f);
        g[i] = freeze ? 1.0f : std::pow (10.0f, -3.0f * len[i] / (t60 * sr));
        if (infinite && ! freeze) g[i] = 0.9995f;
        lp[i].setCutoff (freeze ? 20000.0f : s.highCut, sr);
        hp[i].setCutoff (freeze ? 5.0f : s.lowCut, sr);
    }
    const float dg = (algo == 3 ? 0.72f : 0.62f) * s.diffusion;
    for (int i = 0; i < 4; ++i) { diff[i].len = std::max (1, (int) ((float) kDiffBase[i] * sc * std::min (2.5f, sizeF))); diff[i].g = dg; }
    const int preD = std::min ((int) (s.preDelayMs * 0.001f * sr), pre.size() - 8);
    const float early = algo == 3 ? 0.0f : 1.0f - s.earlyLate;
    const float late = algo == 3 ? 1.0f : s.earlyLate;
    const float shimmer = algo == 4 ? 0.35f : 0.0f;
    const float dt = 1.0f / sr;
    eqPre.update (s.preEq); eqPost.update (s.postEq);

    for (int i = 0; i < n; ++i)
    {
        const float dryL = L[i], dryR = R[i];
        float inM = freeze ? 0.0f : 0.5f * (dryL + dryR);
        if (exL) inM += freeze ? 0.0f : 0.5f * (exL[i] + exR[i]);
        inM = eqPre.process (0, inM);
        pre.push (inM);
        const float pd = pre.tap (preD);
        // early reflections: sparse taps after the pre-delay
        float eL = 0, eR = 0;
        if (early > 0.0f)
        {
            static const float et[6] = { 0.0043f, 0.0097f, 0.0151f, 0.0228f, 0.0319f, 0.0413f };
            for (int k = 0; k < 6; ++k)
            {
                const int d = std::min (pre.size() - 2, preD + (int) (et[k] * sr * std::min (2.0f, sizeF)));
                const float v = pre.tap (d) * (0.9f - 0.12f * (float) k);
                if (k & 1) eR += v; else eL += v;
            }
        }
        float x = pd;
        for (auto& d : diff) x = d.process (x);

        float v[8];
        for (int k = 0; k < 8; ++k)
        {
            // modulation inside the delay structure
            float m = 0;
            switch (s.modShape)
            {
                case 0: modPh[k] += s.modRate * dt * (1.0f + 0.07f * (float) k); if (modPh[k] > 1.0f) modPh[k] -= 1.0f; m = std::sin (kTwoPi * modPh[k]); break;
                case 1: modPh[k] += s.modRate * dt; if (modPh[k] > 1.0f) { modPh[k] -= 1.0f; modTgt[k] = rng.bipolar(); } modVal[k] += (modTgt[k] - modVal[k]) * 0.0005f; m = modVal[k]; break;
                case 2: drift[k] = clampv (drift[k] + rng.bipolar() * 0.002f * s.modRate, -1.0f, 1.0f); modVal[k] += (drift[k] - modVal[k]) * 0.001f; m = modVal[k]; break;
                default: modPh[k] += s.modRate * dt * (1.0f + 0.13f * (float) k); if (modPh[k] > 1.0f) { modPh[k] -= 1.0f; modTgt[k] = rng.bipolar(); }
                         modVal[k] += (modTgt[k] - modVal[k]) * 0.0003f;
                         m = 0.5f * std::sin (kTwoPi * modPh[k]) + 0.3f * std::sin (kTwoPi * modPh[k] * 2.71f) + 0.4f * modVal[k]; break;
            }
            v[k] = line[k].readCubic (len[k] + modSamples * (1.0f + m) + 1.0f);
        }
        const float outL = (v[0] + v[2] + v[4] + v[6]) * 0.35f;
        const float outR = (v[1] + v[3] + v[5] + v[7]) * 0.35f;
        hadamard8 (v);
        float sh = 0;
        if (shimmer > 0.0f) sh = 0.5f * (shim[0].process (outL, 2.0f) + shim[1].process (outR, 2.0f)) * shimmer;
        for (int k = 0; k < 8; ++k)
        {
            float y = hp[k].hp (lp[k].lp (v[k])) * g[k];
            y = (infinite || freeze || s.decay > 20.0f) ? fastTanh (y * 0.5f) * 2.0f : y; // runaway protection
            line[k].push (undenorm (y + x * ((k & 1) ? 0.6f : -0.6f) + sh));
        }
        float wl = outL * late + eL * early * 0.5f;
        float wr = outR * late + eR * early * 0.5f;
        // width (M/S)
        const float mid = 0.5f * (wl + wr), side = 0.5f * (wl - wr) * s.width;
        wl = eqPost.process (0, mid + side); wr = eqPost.process (1, mid - side);
        // ducking from dry input
        const float a = std::fabs (dryL) + std::fabs (dryR);
        duckEnv = a > duckEnv ? duckEnv + (a - duckEnv) * 0.01f : duckEnv * 0.9997f;
        const float dk = 1.0f - s.duck * clampv (duckEnv * 3.0f, 0.0f, 1.0f);
        wl *= dk; wr *= dk;
        if (i < (int) wetL.size()) { wetL[(size_t) i] = wl; wetR[(size_t) i] = wr; }
        lastWetL = wl; lastWetR = wr;
        L[i] = dryL * (1.0f - s.mix) + wl * s.mix;
        R[i] = dryR * (1.0f - s.mix) + wr * s.mix;
    }
}

// ============================================================================ Delay
void Delay::prepare (float s)
{
    sr = s;
    for (auto& d : dl) d.allocate ((int) (sr * 10.5f));
    for (int c = 0; c < 2; ++c) for (int k = 0; k < 3; ++k) ap[c][k].prepare ((int) (sr * 0.03f));
    wetL.assign (4096, 0.0f); wetR.assign (4096, 0.0f);
    pre.prepare (sr); fbEq.prepare (sr);
    rng.seed (99);
    reset();
}

void Delay::reset()
{
    for (auto& d : dl) d.clear();
    for (int c = 0; c < 2; ++c) { lp[c].reset(); hp[c].reset(); for (auto& a : ap[c]) a.dl.clear(); revT[c] = 0; }
    tSm[0] = tSm[1] = -1.0f; duckEnv = 0;
    pre.reset(); fbEq.reset();
}

float Delay::modValue (int shape, float dt)
{
    modPh += dt; if (modPh >= 1.0f) { modPh -= 1.0f; rnd = rndT; rndT = rng.bipolar(); }
    switch (shape)
    {
        case 0: return std::sin (kTwoPi * modPh);
        case 1: return 1.0f - 4.0f * std::fabs (modPh - 0.5f);
        case 2: return rndT;
        case 3: return lerp (rnd, rndT, 0.5f - 0.5f * std::cos (kPi * modPh));
        case 4: return rnd;
        default: rndPh = clampv (rndPh + rng.bipolar() * 0.01f, -1.0f, 1.0f); return rndPh;
    }
}

void Delay::process (float* L, float* R, int n, const Settings& s, const float* exL, const float* exR)
{
    const int algo = clampv (s.algo, 0, 5);
    const float maxD = (float) dl[0].size() - 16.0f;
    const float target[2] = { clampv (s.timeL * 0.001f * sr, 1.0f, maxD), clampv (s.timeR * 0.001f * sr, 1.0f, maxD) };
    if (tSm[0] < 0) { tSm[0] = target[0]; tSm[1] = target[1]; }
    float hc = s.highCut, sat = s.sat, wow = s.wow, flt = s.flutter, diffA = s.diffusion;
    if (algo == 0) { hc = std::min (hc, 4500.0f); sat = std::max (sat, 0.3f); }
    if (algo == 1) { hc = std::min (hc, 7000.0f); sat = std::max (sat, 0.35f); wow = std::max (wow, 0.15f); flt = std::max (flt, 0.15f); }
    if (algo == 5) diffA = std::max (diffA, 0.7f);
    for (int c = 0; c < 2; ++c) { lp[c].setCutoff (s.freeze ? 20000.0f : hc, sr); hp[c].setCutoff (s.freeze ? 5.0f : s.lowCut, sr); }
    for (int c = 0; c < 2; ++c) for (int k = 0; k < 3; ++k) { ap[c][k].len = (int) (sr * (0.0051f + 0.0037f * (float) k + 0.0011f * (float) c)); ap[c][k].g = 0.65f * diffA; }
    const float fb = s.freeze ? 1.0f : std::min (s.feedback, 0.995f);
    const float dt = 1.0f / sr;
    const float smooth = 1.0f - std::exp (-dt / 0.08f);
    const bool pingpong = algo == 3;
    pre.update (s.preEq); fbEq.update (s.fbEq);

    for (int i = 0; i < n; ++i)
    {
        const float dryL = L[i], dryR = R[i];
        float inL = s.freeze ? 0.0f : dryL, inR = s.freeze ? 0.0f : dryR;
        if (exL) { inL += exL[i]; inR += exR[i]; }
        inL = pre.process (0, inL); inR = pre.process (1, inR);
        if (pingpong) { inL = 0.5f * (inL + inR); inR = 0.0f; }

        const float m = modValue (s.modShape, s.modRate * dt) * s.modDepth * 0.005f * sr;
        wowPh += 0.55f * dt; if (wowPh > 1.0f) wowPh -= 1.0f;
        flut = flut * 0.995f + rng.bipolar() * 0.005f;
        const float wf = std::sin (kTwoPi * wowPh) * wow * 0.004f * sr + flut * flt * 0.004f * sr * 8.0f;

        float y[2];
        for (int c = 0; c < 2; ++c)
        {
            tSm[c] += (target[c] - tSm[c]) * smooth;
            const float d = clampv (tSm[c] + m * (c ? -1.0f : 1.0f) + wf, 1.0f, maxD);
            if (s.reverse)
            {
                // two overlapped reverse readers (hann windows sum to 1)
                revT[c] += 1.0f; if (revT[c] >= d) revT[c] -= d;
                const float t1 = revT[c], t2 = std::fmod (revT[c] + 0.5f * d, d);
                const float w1 = std::sin (kPi * t1 / d), w2 = std::sin (kPi * t2 / d);
                y[c] = dl[c].read (clampv (d + 2.0f * t1 - d, 1.0f, maxD)) * w1 * w1 + dl[c].read (clampv (2.0f * t2, 1.0f, maxD)) * w2 * w2;
            }
            else if (algo == 4)
                y[c] = dl[c].read (d) * 0.55f + dl[c].read (d * 0.75f) * 0.3f + dl[c].read (d * 0.5f) * 0.2f;
            else
                y[c] = dl[c].readCubic (d);
        }

        float f[2];
        for (int c = 0; c < 2; ++c)
        {
            float x = hp[c].hp (lp[c].lp (y[c]));
            if (! s.freeze) x = fbEq.process (c, x);   // feedback EQ shapes every repeat
            if (sat > 0.0f) x = fastTanh (x * (1.0f + 3.0f * sat)) / (1.0f + 1.5f * sat);
            if (diffA > 0.01f) for (auto& a : ap[c]) x = a.process (x);
            f[c] = x;
        }
        float fL = f[0], fR = f[1];
        if (pingpong) std::swap (fL, fR);
        const float cr = s.cross;
        const float nL = fL * (1.0f - cr) + fR * cr, nR = fR * (1.0f - cr) + fL * cr;
        // feedback safety: soft clip of the recirculating signal
        dl[0].push (undenorm (fastTanh ((inL + nL * fb) * 0.8f) * 1.25f));
        dl[1].push (undenorm (fastTanh ((inR + nR * fb) * 0.8f) * 1.25f));

        float wl = y[0], wr = y[1];
        const float mid = 0.5f * (wl + wr), side = 0.5f * (wl - wr) * s.width;
        wl = mid + side; wr = mid - side;
        const float a = std::fabs (dryL) + std::fabs (dryR);
        duckEnv = a > duckEnv ? duckEnv + (a - duckEnv) * 0.01f : duckEnv * 0.9997f;
        const float dk = 1.0f - s.duck * clampv (duckEnv * 3.0f, 0.0f, 1.0f);
        wl *= dk; wr *= dk;
        if (i < (int) wetL.size()) { wetL[(size_t) i] = wl; wetR[(size_t) i] = wr; }
        L[i] = dryL * (1.0f - s.mix) + wl * s.mix;
        R[i] = dryR * (1.0f - s.mix) + wr * s.mix;
    }
}

// ============================================================================ Chorus
void Chorus::process (float* L, float* R, int n, const Settings& s)
{
    const int V = clampv (s.voices, 1, 6);
    const float dt = 1.0f / sr;
    for (int i = 0; i < n; ++i)
    {
        const float x[2] = { L[i], R[i] };
        dl[0].push (undenorm (x[0] + fb[0] * s.feedback));
        dl[1].push (undenorm (x[1] + fb[1] * s.feedback));
        ph += s.rate * dt; if (ph > 1.0f) ph -= 1.0f;
        ph2 += 5.8f * dt; if (ph2 > 1.0f) ph2 -= 1.0f;
        float wet[2] = { 0, 0 };
        for (int v = 0; v < V; ++v)
        {
            const float off = (float) v / (float) V;
            float lfo = std::sin (kTwoPi * (ph + off));
            float base = s.delayMs, depth = s.depth;
            if (s.mode == 1) lfo = 0.8f * lfo + 0.2f * std::sin (kTwoPi * (ph2 + off)); // ensemble: slow + fast
            if (s.mode == 2) { depth *= 0.3f; base *= 0.6f; }                           // dimension: shallow
            const float dms = std::max (0.5f, base + lfo * depth * base * 0.45f);
            const int c = v & 1;
            float d = dms * 0.001f * sr;
            if (s.mode == 3 && c == 1) d += 0.012f * sr * s.width;                    // wide: Haas offset
            const float y = dl[c].readCubic (std::min (d, (float) dl[c].size() - 8.0f));
            const float pan = (c ? 1.0f : -1.0f) * s.width;
            wet[0] += y * (0.5f - 0.5f * pan); wet[1] += y * (0.5f + 0.5f * pan);
        }
        const float g = 1.4f / (float) V;
        wet[0] *= g; wet[1] *= g;
        if (s.mode == 2) { const float a = wet[0], b = wet[1]; wet[0] = a - 0.3f * b; wet[1] = b - 0.3f * a; }
        fb[0] = wet[0]; fb[1] = wet[1];
        L[i] = x[0] * (1.0f - s.mix * 0.5f) + wet[0] * s.mix;
        R[i] = x[1] * (1.0f - s.mix * 0.5f) + wet[1] * s.mix;
    }
}

// ============================================================================ Phaser / Flanger
void Phaser::process (float* L, float* R, int n, const Settings& s)
{
    const float dt = 1.0f / sr;
    const int st = clampv (s.stages, 2, 12);
    for (int i = 0; i < n; ++i)
    {
        ph += s.rate * dt; if (ph > 1.0f) ph -= 1.0f;
        float x[2] = { L[i], R[i] };
        for (int c = 0; c < 2; ++c)
        {
            const float lfo = std::sin (kTwoPi * (ph + (c ? s.stereo * 0.5f : 0.0f)));
            float y;
            if (s.mode == 0)
            {
                const float f = clampv (s.center * std::exp2 (lfo * s.depth * 2.5f), 30.0f, sr * 0.45f);
                const float t = std::tan (kPi * f / sr);
                const float a = (t - 1.0f) / (t + 1.0f);
                float u = x[c] + fb[c] * s.feedback;
                for (int k = 0; k < st; ++k) { const float o = a * u + z[c][k]; z[c][k] = undenorm (u - a * o); u = o; }
                fb[c] = u; y = u;
            }
            else
            {
                const float ms = 0.3f + (1.0f + lfo) * 0.5f * s.depth * 7.0f;
                const float sgn = s.mode == 2 ? -1.0f : 1.0f;
                const float d = dl[c].readCubic (ms * 0.001f * sr);
                dl[c].push (undenorm (x[c] + sgn * d * s.feedback));
                y = d;
            }
            x[c] = x[c] * (1.0f - 0.5f * s.mix) + y * s.mix * 0.7f;
        }
        L[i] = x[0]; R[i] = x[1];
    }
}

// ============================================================================ Saturation
Oversampler2x::Oversampler2x()
{
    const int M = kTaps - 1; float sum = 0;
    for (int i = 0; i < kTaps; ++i)
    {
        const float t = (float) (i - M / 2) * 0.5f;
        const float sinc = t == 0.0f ? 1.0f : std::sin (kPi * t) / (kPi * t);
        const float w = 0.42f - 0.5f * std::cos (kTwoPi * (float) i / (float) M) + 0.08f * std::cos (2.0f * kTwoPi * (float) i / (float) M);
        h[i] = sinc * w; sum += h[i];
    }
    for (auto& v : h) v /= sum;
}

float Saturation::shape (int mode, float x)
{
    switch (mode)
    {
        case 0: return fastTanh (x + 0.08f * x * x);                                     // tape (soft, slight even)
        case 1: return x >= 0 ? 1.0f - std::exp (-x) : -0.85f * (1.0f - std::exp (0.9f * x)); // tube (asymmetric)
        case 2: return x / (1.0f + std::fabs (x));                                       // analog
        case 3: { const float a = clampv (x, -1.0f, 1.0f); return 1.5f * a - 0.5f * a * a * a; } // soft clip
        case 4: return clampv (x, -1.0f, 1.0f);                                          // hard clip
        default: { const float f = std::sin (x * 1.3f); return std::round (f * 64.0f) / 64.0f; } // digital fold + quantise
    }
}

void Saturation::process (float* L, float* R, int n, const Settings& s)
{
    const float pre = dbToGain (s.drive * 36.0f);
    const float comp = 1.0f / (1.0f + s.drive * 1.5f);
    const float out = dbToGain (s.outDb);
    const float bias = s.bias * 0.4f;
    for (int c = 0; c < 2; ++c) tl[c].setCutoff (1200.0f, sr);
    const float gh = std::exp2 (1.5f * s.tone), gl = std::exp2 (-1.5f * s.tone);
    float* ch[2] = { L, R };
    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < n; ++i)
        {
            const float dry = ch[c][i];
            const float x = dry * pre + bias;
            float y;
            if (s.quality == 0) y = shape (s.mode, x);
            else
            {
                float a, b; os1[c].up (x, a, b);
                if (s.quality == 2)
                {
                    float a1, a2, b1, b2;
                    os2a[c].up (a, a1, a2); os2b[c].up (b, b1, b2);
                    a = os2a[c].down (shape (s.mode, a1), shape (s.mode, a2));
                    b = os2b[c].down (shape (s.mode, b1), shape (s.mode, b2));
                }
                else { a = shape (s.mode, a); b = shape (s.mode, b); }
                y = os1[c].down (a, b);
            }
            y = dc[c].process (y) * comp;
            const float lo = tl[c].lp (y);
            y = (lo * gl + (y - lo) * gh) / std::sqrt (0.5f * (gl * gl + gh * gh));
            ch[c][i] = (dry * (1.0f - s.mix) + y * s.mix) * out;
        }
}

// ============================================================================ Granular
void Granular::prepare (float s)
{
    sr = s; size = 1; while (size < (int) (sr * 4.0f)) size <<= 1;
    buf[0].assign ((size_t) size, 0.0f); buf[1].assign ((size_t) size, 0.0f);
    rng.seed (2024); reset();
}
void Granular::reset()
{
    std::fill (buf[0].begin(), buf[0].end(), 0.0f); std::fill (buf[1].begin(), buf[1].end(), 0.0f);
    for (auto& g : grains) g.on = false;
    w = 0; fbL = fbR = 0;
}
void Granular::process (float* L, float* R, int n, const Settings& s)
{
    const int mask = size - 1;
    const float spawnP = s.density / sr;
    for (int i = 0; i < n; ++i)
    {
        const float dryL = L[i], dryR = R[i];
        if (! s.freeze)
        {
            buf[0][(size_t) w] = undenorm (dryL + fbL * s.feedback);
            buf[1][(size_t) w] = undenorm (dryR + fbR * s.feedback);
            w = (w + 1) & mask;
        }
        if (rng.unipolar() < spawnP)
            for (auto& g : grains)
                if (! g.on)
                {
                    g.on = true; g.t = 0;
                    g.len = std::max (32.0f, s.sizeMs * 0.001f * sr * (1.0f + 0.3f * s.random * rng.bipolar()));
                    g.inc = semisToRatio (s.pitch + s.random * 0.6f * rng.bipolar());
                    const float back = (s.posMs * 0.001f * sr) * (1.0f + s.random * 0.5f * rng.unipolar()) + g.len * std::max (0.0f, g.inc - 1.0f) + 64.0f;
                    g.pos = (float) w - std::min (back, (float) size - g.len * 2.0f - 64.0f);
                    const float pan = rng.bipolar() * s.spread;
                    g.gl = std::cos ((pan + 1.0f) * kPi * 0.25f); g.gr = std::sin ((pan + 1.0f) * kPi * 0.25f);
                    break;
                }
        float wl = 0, wr = 0;
        for (auto& g : grains)
        {
            if (! g.on) continue;
            const float p = g.pos + g.t * g.inc;
            const float fp = std::floor (p);
            const int i0 = ((int) fp) & mask, i1 = (i0 + 1) & mask;
            const float fr = p - fp;
            const float env = std::sin (kPi * g.t / g.len);
            const float e2 = env * env;
            const float vl = (buf[0][(size_t) i0] + (buf[0][(size_t) i1] - buf[0][(size_t) i0]) * fr) * e2;
            const float vr = (buf[1][(size_t) i0] + (buf[1][(size_t) i1] - buf[1][(size_t) i0]) * fr) * e2;
            wl += (vl + vr) * 0.5f * g.gl * 1.41f; wr += (vl + vr) * 0.5f * g.gr * 1.41f;
            g.t += 1.0f; if (g.t >= g.len) g.on = false;
        }
        const float norm = 1.0f / std::sqrt (std::max (1.0f, s.density * s.sizeMs * 0.001f));
        wl *= norm; wr *= norm;
        fbL = fastTanh (wl); fbR = fastTanh (wr);
        L[i] = dryL * (1.0f - s.mix) + wl * s.mix;
        R[i] = dryR * (1.0f - s.mix) + wr * s.mix;
    }
}

// ============================================================================ Spatial
void Spatial::process (float* L, float* R, int n, const Settings& s)
{
    lp.setCutoff (s.monoBass, sr);
    const float midG = std::min (1.0f, 1.0f - s.ms), sideG = std::min (1.0f, 1.0f + s.ms) * s.width;
    const float balL = std::min (1.0f, 1.0f - s.balance), balR = std::min (1.0f, 1.0f + s.balance);
    const float dt = 1.0f / sr;
    for (int i = 0; i < n; ++i)
    {
        float m = 0.5f * (L[i] + R[i]), sd = 0.5f * (L[i] - R[i]);
        if (s.monoBass > 21.0f) sd -= lp.lp (sd);   // mono compatibility below the crossover
        m *= midG; sd *= sideG;
        float l = m + sd, r = m - sd;
        ph += (0.05f + 0.6f * s.movement) * dt; if (ph > 1.0f) ph -= 1.0f;
        const float ang = s.rotation * kPi * 0.25f + (s.movement > 0.001f ? std::sin (kTwoPi * ph) * s.movement * kPi * 0.25f : 0.0f);
        if (std::fabs (ang) > 1.0e-4f)
        {
            const float c = std::cos (ang), sn = std::sin (ang);
            const float a = l * c - r * sn, b = l * sn + r * c; l = a; r = b;
        }
        L[i] = l * balL; R[i] = r * balR;
    }
}
} // namespace stoch
