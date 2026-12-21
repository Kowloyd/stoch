#include "NoiseEngines.h"

namespace stoch
{
void NoiseEngine::prepare (float sampleRate, NoiseType t)
{
    sr = sampleRate; kind = t;
    glitchBuf.assign (4096, 0.0f);
    reset();
}

void NoiseEngine::reset()
{
    for (int c = 0; c < 2; ++c)
    {
        ch[c] = Chan {};
        ch[c].rng.seed (0xA341u + 7919u * (uint32_t) c + 104729u * (uint32_t) kind);
        ch[c].lfsr = 0x4A5Bu + (uint32_t) c * 0x1234u;
        mBp[c].reset(); mHp[c].reset();
    }
    ctl.seed (0x51ED27u + (uint32_t) kind);
    for (auto& p : parts) p.on = false;
    lx = 1.0; ly = 1.01; lz = 1.02;
    gL.snap (0); gR.snap (0);
    dcL.reset(); dcR.reset();
    std::fill (glitchBuf.begin(), glitchBuf.end(), 0.0f);
    glitchLeft = 0; walk = 0;
}

void NoiseEngine::reseed (uint32_t s)
{
    ch[0].rng.seed (s * 2u + 1u);
    ch[1].rng.seed (s * 2u + 2u);
    ch[0].lfsr = 1u + (s & 0x7FFFu); ch[1].lfsr = 3u + ((s * 7u) & 0x7FFFu);
    ctl.seed (s + 99u);
    lx = 1.0 + 0.001 * (double) (s % 97); ly = 1.0; lz = 1.0;
}

float NoiseEngine::nextMod (float rate, int n, bool smoothRandom)
{
    modPh += rate * (float) n / sr;
    if (modPh >= 1.0f) { modPh -= std::floor (modPh); modRndA = modRndB; modRndB = ctl.bipolar(); }
    if (smoothRandom) { const float t = 0.5f - 0.5f * std::cos (kPi * modPh); return lerp (modRndA, modRndB, t); }
    return std::sin (kTwoPi * modPh);
}

float NoiseEngine::pinkOf (Chan& c, float w)
{
    // Paul Kellet's refined 7-stage pink filter (-3 dB/oct)
    c.pk[0] = 0.99886f * c.pk[0] + w * 0.0555179f;
    c.pk[1] = 0.99332f * c.pk[1] + w * 0.0750759f;
    c.pk[2] = 0.96900f * c.pk[2] + w * 0.1538520f;
    c.pk[3] = 0.86650f * c.pk[3] + w * 0.3104856f;
    c.pk[4] = 0.55000f * c.pk[4] + w * 0.5329522f;
    c.pk[5] = -0.7616f * c.pk[5] - w * 0.0168980f;
    const float p = c.pk[0] + c.pk[1] + c.pk[2] + c.pk[3] + c.pk[4] + c.pk[5] + c.pk[6] + w * 0.5362f;
    c.pk[6] = w * 0.115926f;
    return p * 0.11f;
}

// Sparse white excitation shared by engines 1–4, then engine-specific colouring.
float NoiseEngine::source (Chan& c, float dens, float color, float modv)
{
    float w = c.rng.bipolar();
    const float p = std::max (0.0005f, dens * dens * dens);
    if (p < 0.999f) w = (c.rng.unipolar() < p) ? w / std::sqrt (p) : 0.0f;

    switch (kind)
    {
        case NoiseType::White: return w * 0.5f;
        case NoiseType::Pink:
        {
            // Adjustable slope: colour < 0 leans toward brown, > 0 toward white.
            const float pk = pinkOf (c, w);
            c.brown = undenorm (c.brown * 0.995f + w * 0.05f);
            const float slope = clampv (color + modv * 0.3f, -1.0f, 1.0f);
            return slope >= 0 ? lerp (pk, w * 0.35f, slope) : lerp (pk, c.brown * 0.8f, -slope);
        }
        case NoiseType::Brown:
        {
            // Leaky random walk; "walk" adds controlled instability to the leak.
            const float leak = 0.997f - 0.004f * clampv (walk, 0.0f, 1.0f);
            c.brown = undenorm (c.brown * leak + w * 0.045f);
            c.brown = clampv (c.brown, -2.5f, 2.5f);
            return c.brown * 0.6f;
        }
        case NoiseType::BlueViolet:
        {
            const float violet = (w - c.prevW) * 0.35f; c.prevW = w;
            const float pk = pinkOf (c, w);
            const float blue = (pk - c.prevP) * 2.2f; c.prevP = pk;
            const float t = 0.5f * (clampv (color, -1.0f, 1.0f) + 1.0f);
            return lerp (blue, violet, t);
        }
        default: return w * 0.5f;
    }
}

void NoiseEngine::render (float* L, float* R, int n, const NoiseControl& c, const float* env)
{
    const float panL = std::cos ((c.pan + 1.0f) * kPi * 0.25f) * 1.4142f;
    const float panR = std::sin ((c.pan + 1.0f) * kPi * 0.25f) * 1.4142f;
    gL.begin (c.level * panL, n); gR.begin (c.level * panR, n);

    if (kind == NoiseType::Metallic) { renderMetallic (L, R, n, c, env); return; }
    if (kind == NoiseType::Particle) { renderParticle (L, R, n, c, env); return; }
    if (kind == NoiseType::Chaos)    { renderChaos (L, R, n, c, env); return; }

    const float modv  = nextMod (c.modRate, n, kind == NoiseType::Pink || kind == NoiseType::Brown) * c.modAmt;
    const float color = clampv (c.color + modv, -1.0f, 1.0f);
    const float dens  = clampv (c.density * (1.0f + 0.5f * modv), 0.0f, 1.0f);
    walk = 0.98f * walk + 0.02f * (0.5f + 0.5f * modv);

    const float pivot = 1000.0f * semisToRatio (c.tune);
    const float gh = std::exp2 (2.5f * color), gl = std::exp2 (-2.5f * color);
    const float norm = 1.0f / std::sqrt (0.5f * (gh * gh + gl * gl));
    for (auto& k : ch) k.tilt.setCutoff (pivot, sr);
    const float w = clampv (c.width, 0.0f, 1.0f);
    const float wComp = std::sqrt (2.0f / (1.0f + w * w));

    if (kind == NoiseType::Digital)
    {
        // Bit-based LFSR noise, sample-rate reduction, quantisation, data glitches.
        const float rate  = clampv (60.0f * std::exp2 (c.density * 9.0f) * semisToRatio (c.tune + (c.note - 60.0f) * 0.5f), 20.0f, sr * 0.5f);
        const float c01   = 0.5f * (clampv (c.color + modv * 0.5f, -1.0f, 1.0f) + 1.0f);
        const float steps = std::exp2 (16.0f - c01 * 15.0f) * 0.5f;
        const bool shortMode = c01 > 0.75f;
        for (int i = 0; i < n; ++i)
        {
            float o[2];
            for (int k = 0; k < 2; ++k)
            {
                Chan& h = ch[k];
                h.holdPh += rate / sr;
                if (h.holdPh >= 1.0f)
                {
                    h.holdPh -= 1.0f;
                    const uint32_t bit = ((h.lfsr ^ (h.lfsr >> (shortMode ? 6 : 1))) & 1u);
                    h.lfsr = ((h.lfsr >> 1) | (bit << 14)) & 0x7FFFu;
                    const float raw = (float) (int) (h.lfsr & 0xFFu) / 127.5f - 1.0f;
                    h.held = std::round (raw * steps) / steps;
                }
                o[k] = h.held * 0.45f;
            }
            // glitch: occasional stutter of the recent past
            float m = 0.5f * (o[0] + o[1]);
            glitchBuf[(size_t) glitchW] = m; glitchW = (glitchW + 1) & 4095;
            if (glitchLeft <= 0 && c.modAmt > 0.001f && ctl.unipolar() < c.modAmt * c.modAmt * 0.0008f)
            {
                glitchLen = 64 << (int) (ctl.unipolar() * 5.0f); glitchLeft = glitchLen * (1 + (int) (ctl.unipolar() * 4.0f));
                glitchPos = (glitchW - glitchLen) & 4095;
            }
            if (glitchLeft > 0)
            {
                const float g = glitchBuf[(size_t) ((glitchPos + (glitchLen - (glitchLeft % glitchLen))) & 4095)];
                o[0] = o[1] = g; --glitchLeft;
            }
            const float mid = 0.5f * (o[0] + o[1]), side = 0.5f * (o[0] - o[1]) * w;
            const float e = (1.0f - c.envAmt) + c.envAmt * env[i];
            L[i] = (mid + side) * wComp * gL.next() * e;
            R[i] = (mid - side) * wComp * gR.next() * e;
        }
        return;
    }

    for (int i = 0; i < n; ++i)
    {
        float o[2];
        for (int k = 0; k < 2; ++k)
        {
            const float x  = source (ch[k], dens, color, modv);
            const float lp = ch[k].tilt.lp (x);
            o[k] = (kind == NoiseType::Pink || kind == NoiseType::BlueViolet) ? x : (lp * gl + (x - lp) * gh) * norm;
        }
        const float mid = 0.5f * (o[0] + o[1]), side = 0.5f * (o[0] - o[1]) * w;
        const float e = (1.0f - c.envAmt) + c.envAmt * env[i];
        L[i] = (mid + side) * wComp * gL.next() * e;
        R[i] = (mid - side) * wComp * gR.next() * e;
    }
}

// Engine 5: clusters of inharmonic square partials (cymbal-like ratios) + resonant band-pass.
void NoiseEngine::renderMetallic (float* L, float* R, int n, const NoiseControl& c, const float* env)
{
    static const float ratios[12] = { 1.0f, 1.4471f, 1.6170f, 1.9265f, 2.5028f, 2.6637f,
                                      3.1150f, 3.7230f, 4.2610f, 5.0170f, 5.4230f, 6.1470f };
    const float modv = nextMod (c.modRate, n, false) * c.modAmt;
    const float base = 280.0f * semisToRatio (c.tune + (c.note - 60.0f));
    const int   np   = 2 + (int) std::round (clampv (c.density, 0.0f, 1.0f) * 10.0f);
    const float bpHz = clampv (2500.0f * std::exp2 (2.2f * c.color + modv), 200.0f, sr * 0.45f);
    for (int k = 0; k < 2; ++k) { mBp[k].set (bpHz, 0.72f, sr); mHp[k].setCutoff (bpHz * 0.35f, sr); }
    float inc[2][12];
    for (int k = 0; k < 2; ++k)
        for (int p = 0; p < np; ++p)
        {
            const float detune = 1.0f + (k == 1 ? 0.006f * c.width : 0.0f) + 0.02f * modv * (float) (p % 3);
            inc[k][p] = std::min (0.45f, base * ratios[p] * detune / sr);
        }
    const float g = 1.6f / std::sqrt ((float) np);
    for (int i = 0; i < n; ++i)
    {
        const float e = (1.0f - c.envAmt) + c.envAmt * env[i];
        float o[2];
        for (int k = 0; k < 2; ++k)
        {
            float s = 0;
            for (int p = 0; p < np; ++p)
            {
                float& ph = mPh[k][p];
                ph += inc[k][p]; if (ph >= 1.0f) ph -= 1.0f;
                float sq = ph < 0.5f ? 1.0f : -1.0f;
                sq += polyBlep (ph, inc[k][p]);
                float t2 = ph + 0.5f; if (t2 >= 1.0f) t2 -= 1.0f;
                sq -= polyBlep (t2, inc[k][p]);
                s += sq;
            }
            s = s * g * (1.0f + 0.25f * ch[k].rng.bipolar()); // ring with noise
            mBp[k].tick (s);
            o[k] = mHp[k].hp (mBp[k].bp) * 0.5f;
        }
        L[i] = o[0] * gL.next() * e;
        R[i] = o[1] * gR.next() * e;
    }
}

// Engine 6: stochastic particles — Poisson-timed grains with random pitch and position.
void NoiseEngine::renderParticle (float* L, float* R, int n, const NoiseControl& c, const float* env)
{
    const float modv   = nextMod (c.modRate, n, true) * c.modAmt;
    const float d      = clampv (c.density * (1.0f + 0.7f * modv), 0.0f, 1.0f);
    const float lambda = 1.0f + d * d * 2500.0f;                  // particles / second
    const float grain  = 0.001f * std::exp2 ((c.color + 1.0f) * 3.5f); // 1 ms … 128 ms
    const float base   = 900.0f * semisToRatio (c.tune + (c.note - 60.0f));
    const float dec    = std::exp (-6.9f / (grain * sr));
    const float pSpawn = lambda / sr;
    for (int i = 0; i < n; ++i)
    {
        if (ctl.unipolar() < pSpawn)
            for (auto& p : parts)
                if (! p.on)
                {
                    p.on = true; p.ph = 0; p.amp = 0.4f + 0.6f * ctl.unipolar(); p.dec = dec;
                    p.inc = std::min (0.45f, base * std::exp2 (ctl.bipolar() * 1.2f) / sr);
                    const float pos = ctl.bipolar() * c.width;
                    p.pl = std::cos ((pos + 1.0f) * kPi * 0.25f); p.pr = std::sin ((pos + 1.0f) * kPi * 0.25f);
                    p.nmix = ctl.unipolar();
                    break;
                }
        float l = 0, r = 0;
        for (auto& p : parts)
        {
            if (! p.on) continue;
            p.ph += p.inc; if (p.ph >= 1.0f) p.ph -= 1.0f;
            const float s = (std::sin (kTwoPi * p.ph) * (1.0f - p.nmix) + ch[0].rng.bipolar() * p.nmix) * p.amp;
            p.amp *= p.dec;
            if (p.amp < 1.0e-4f) p.on = false;
            l += s * p.pl; r += s * p.pr;
        }
        const float e = (1.0f - c.envAmt) + c.envAmt * env[i];
        L[i] = l * 0.5f * gL.next() * e;
        R[i] = r * 0.5f * gR.next() * e;
    }
}

// Engine 7: Lorenz attractor at audio rate. Colour = instability (rho), modulation = evolution.
void NoiseEngine::renderChaos (float* L, float* R, int n, const NoiseControl& c, const float* env)
{
    const float modv = nextMod (c.modRate, n, true) * c.modAmt;
    const double rho = 24.5 + 18.0 * (0.5 * (c.color + 1.0)) + 8.0 * modv;
    const double sigma = 10.0, beta = 8.0 / 3.0;
    const double speed = 220.0 * std::exp2 ((c.tune + (c.note - 60.0f)) / 12.0) / sr; // Lorenz time per sample
    const int sub = std::max (1, (int) std::ceil (speed / 0.004));
    const double dt = speed / sub;
    const float grit = clampv (1.0f - c.density, 0.0f, 1.0f);
    for (int i = 0; i < n; ++i)
    {
        for (int s = 0; s < sub; ++s)
        {
            // Heun (RK2) integration
            const double dx1 = sigma * (ly - lx), dy1 = lx * (rho - lz) - ly, dz1 = lx * ly - beta * lz;
            const double xe = lx + dx1 * dt, ye = ly + dy1 * dt, ze = lz + dz1 * dt;
            const double dx2 = sigma * (ye - xe), dy2 = xe * (rho - ze) - ye, dz2 = xe * ye - beta * ze;
            lx += 0.5 * (dx1 + dx2) * dt; ly += 0.5 * (dy1 + dy2) * dt; lz += 0.5 * (dz1 + dz2) * dt;
        }
        if (! std::isfinite (lx) || std::fabs (lx) > 500.0) { lx = 1.0; ly = 1.0; lz = 1.0; }
        float xl = (float) (lx / 20.0), yr = (float) (ly / 27.0);
        if (grit > 0.0f)
        {
            xl = lerp (xl, xl > 0 ? 0.6f : -0.6f, grit * grit);
            yr = lerp (yr, yr > 0 ? 0.6f : -0.6f, grit * grit);
        }
        const float w = c.width;
        const float l = dcL.process (lerp (xl, 0.5f * (xl + yr), 1.0f - w));
        const float r = dcR.process (lerp (yr, 0.5f * (xl + yr), 1.0f - w));
        const float e = (1.0f - c.envAmt) + c.envAmt * env[i];
        L[i] = l * 0.6f * gL.next() * e;
        R[i] = r * 0.6f * gR.next() * e;
    }
}
} // namespace stoch
