#include "ClassicSynth.h"

namespace stoch
{
namespace
{
const float kSsOffs[7] = { -0.11002313f, -0.06288439f, -0.01952356f, 0.0f, 0.01991221f, 0.06216538f, 0.10745242f };

inline float naiveWave (int wave, float ph, float inc, float pw)
{
    switch (wave)
    {
        case 0: return std::sin (kTwoPi * ph);
        case 1: { float t = 2.0f * ph - 1.0f; return 2.0f * std::fabs (t) - 1.0f; } // triangle (BLAMP-free; low alias)
        case 2: return 2.0f * ph - 1.0f - polyBlep (ph, inc);
        case 3: case 4:
        {
            const float w = wave == 3 ? 0.5f : pw;
            float v = ph < w ? 1.0f : -1.0f;
            v += polyBlep (ph, inc);
            float t2 = ph - w; if (t2 < 0.0f) t2 += 1.0f;
            v -= polyBlep (t2, inc);
            return v;
        }
        default: return 0.0f;
    }
}

struct Src { float v; bool bipolar; };

inline float applyCurve (int curve, float s)
{
    switch (curve)
    {
        case 1: return s * std::fabs (s);
        case 2: return (s < 0 ? -1.0f : 1.0f) * std::sqrt (std::fabs (s));
        case 3: { const float a = std::fabs (s); const float sm = a * a * (3.0f - 2.0f * a); return s < 0 ? -sm : sm; }
        default: return s;
    }
}
} // namespace

void ClassicSynth::prepare (float sampleRate)
{
    sr = sampleRate;
    (void) WavetableBank::get();
    for (int i = 0; i < kMaxVoices; ++i)
    {
        auto& v = voices[i];
        for (auto& e : v.env) e.setSampleRate (sr);
        for (int l = 0; l < kNumSynthLfo; ++l) { v.lfo[l].setSampleRate (sr); v.lfo[l].seed ((uint32_t) (i * 31 + l * 7 + 1)); }
        v.rng.seed ((uint32_t) (0xBEEF + i * 977));
        v.rndVoice = v.rng.bipolar();
    }
    for (int l = 0; l < kNumSynthLfo; ++l) { masterLfo[l].setSampleRate (sr); masterLfo[l].seed ((uint32_t) (900 + l)); }
    reset();
}

void ClassicSynth::reset()
{
    for (auto& v : voices)
    {
        v.active = false; v.fadeState = 0; v.pendNote = -1;
        for (auto& e : v.env) e.kill();
        for (int c = 0; c < 2; ++c) { v.lad[c].reset(); v.svA[c].reset(); v.svB[c].reset(); }
        v.amp.snap (0);
    }
    stackSize = 0; sustain = false;
}

int ClassicSynth::activeVoiceCount() const
{
    int n = 0; for (auto& v : voices) n += v.active ? 1 : 0; return n;
}

float ClassicSynth::envValue (int e) const { return voices[newestVoice].env[clampv (e, 0, 3)].value(); }

ClassicSynth::Voice* ClassicSynth::findVoiceFor (int note)
{
    for (auto& v : voices) if (v.active && ! v.released && v.note == note && v.fadeState == 0) return &v;
    return nullptr;
}

ClassicSynth::Voice* ClassicSynth::allocate()
{
    for (auto& v : voices) if (! v.active) return &v;
    // steal: quietest released voice, else oldest
    Voice* best = nullptr; float bestLevel = 2.0f;
    for (auto& v : voices) if (v.released && v.env[0].value() < bestLevel) { bestLevel = v.env[0].value(); best = &v; }
    if (! best) { uint64_t oldest = ~0ull; for (auto& v : voices) if (v.age < oldest) { oldest = v.age; best = &v; } }
    return best;
}

void ClassicSynth::setGlide (Voice& v, float from, float to, const float* p, bool allow)
{
    const int s = layout().synth;
    v.target = to;
    const bool on = p[s + SF::GlideOn] > 0.5f && allow && std::fabs (to - from) <= p[s + SF::GlideRange] + 0.01f;
    if (! on) { v.pitch = to; v.glideT = 1.0f; return; }
    v.glideFrom = from; v.pitch = from; v.glideT = 0.0f;
    const float time = std::max (0.001f, p[s + SF::GlideTime]);
    // Constant Rate: time is per octave
    const float dur = p[s + SF::GlideMode] > 0.5f ? time * std::max (0.05f, std::fabs (to - from) / 12.0f) : time;
    v.glideRate = 1.0f / (dur * sr);
}

void ClassicSynth::startVoice (Voice& v, int ch, int note, float vel, bool legato, const float* p)
{
    const int s = layout().synth;
    const int mode = (int) p[s + SF::VoiceMode];
    const float from = v.active ? v.pitch : lastNotePitch;
    const bool fingered = p[s + SF::GlideLegato] > 0.5f;
    bool anyHeld = false;
    if (isMono (mode)) anyHeld = stackSize > 1;
    else for (auto& o : voices) if (&o != &v && o.active && ! o.released) anyHeld = true;
    setGlide (v, from, (float) note, p, ! fingered || legato || anyHeld);

    const bool wasActive = v.active;
    v.active = true; v.released = false; v.sustained = false; v.note = note; v.ch = ch; v.vel = vel;
    v.age = ++counter; v.polyAT = 0; v.rndNote = v.rng.bipolar(); v.fade = 1.0f; v.fadeState = 0;
    newestVoice = (int) (&v - voices);

    if (! (legato && wasActive))
    {
        for (int e = 0; e < 4; ++e) v.env[e].gateOn (true);
        LfoSettings ls;
        for (int l = 0; l < kNumSynthLfo; ++l)
        {
            ls = readLfo (p + layout().synLfo + l * LF::Count);
            if (ls.trig == 0) v.lfo[l].setPhase (masterLfo[l].getPhase());
            v.lfo[l].noteOn (ls);
        }
        const float pr = p[s + SF::PhaseRand];
        for (auto& L : v.layer)
        {
            for (int o = 0; o < 3; ++o)
            {
                L.ph[o] = pr * v.rng.unipolar();
                for (int k = 0; k < 8; ++k) L.ss[o][k] = v.rng.unipolar(); // supersaw always free-phase
            }
            L.sub = L.ph[0] * 0.5f;
        }
        if (! wasActive) for (int c = 0; c < 2; ++c) { v.lad[c].reset(); v.svA[c].reset(); v.svB[c].reset(); }
    }
    lastNotePitch = (float) note;
}

void ClassicSynth::noteOn (int ch, int note, float vel, bool slide)
{
    const float* p = lastParams; if (! p) return;
    const int mode = (int) p[layout().synth + SF::VoiceMode];
    if (lastMode != -1 && mode != lastMode) { allNotesOff (false); }
    lastMode = mode;

    if (isMono (mode))
    {
        // note stack (last-note priority)
        for (int i = 0; i < stackSize; ++i) if (stack[i] == note) { for (int j = i; j < stackSize - 1; ++j) { stack[j] = stack[j + 1]; stackVel[j] = stackVel[j + 1]; } --stackSize; break; }
        if (stackSize < 32) { stack[stackSize] = note; stackVel[stackSize] = vel; ++stackSize; }
        Voice& v = voices[0];
        const bool legato = (isLegato (mode) || slide) && v.active && ! v.released && stackSize > 1;
        if (legato)
        {
            setGlide (v, v.pitch, (float) note, p, true);
            v.note = note; v.ch = ch; lastNotePitch = (float) note;
        }
        else
        {
            startVoice (v, ch, note, vel, false, p);
        }
        return;
    }

    Voice* v = allocate();
    if (! v) return;
    if (v->active && v->env[0].value() > 0.001f)
    {
        // click-free steal: fade out then start
        v->fadeState = 1; v->pendNote = note; v->pendCh = ch; v->pendVel = vel; v->pendLegato = false;
        return;
    }
    startVoice (*v, ch, note, vel, false, p);
}

void ClassicSynth::noteOff (int ch, int note)
{
    const float* p = lastParams; if (! p) return;
    const int mode = (int) p[layout().synth + SF::VoiceMode];
    (void) ch;
    if (isMono (mode))
    {
        int idx = -1;
        for (int i = 0; i < stackSize; ++i) if (stack[i] == note) idx = i;
        if (idx >= 0) { for (int j = idx; j < stackSize - 1; ++j) { stack[j] = stack[j + 1]; stackVel[j] = stackVel[j + 1]; } --stackSize; }
        Voice& v = voices[0];
        if (! v.active || v.note != note) return;
        if (stackSize > 0)
        {
            const int prev = stack[stackSize - 1];
            setGlide (v, v.pitch, (float) prev, p, true);
            v.note = prev; lastNotePitch = (float) prev;
            if (! isLegato (mode)) for (int e = 0; e < 4; ++e) v.env[e].gateOn (true);
        }
        else if (sustain) v.sustained = true;
        else { v.released = true; for (auto& e : v.env) e.gateOff(); }
        return;
    }
    for (auto& v : voices)
    {
        if (v.fadeState == 1 && v.pendNote == note) { v.pendNote = -1; continue; }
        if (v.active && ! v.released && v.note == note)
        {
            if (sustain) v.sustained = true;
            else { v.released = true; for (auto& e : v.env) e.gateOff(); }
        }
    }
}

void ClassicSynth::setSustain (bool on)
{
    sustain = on;
    if (! on)
        for (auto& v : voices)
            if (v.active && v.sustained) { v.sustained = false; v.released = true; for (auto& e : v.env) e.gateOff(); }
}

void ClassicSynth::allNotesOff (bool hard)
{
    stackSize = 0;
    for (auto& v : voices)
    {
        v.pendNote = -1; v.sustained = false;
        if (hard) { v.active = false; for (auto& e : v.env) e.kill(); v.fadeState = 0; }
        else if (v.active) { v.released = true; for (auto& e : v.env) e.gateOff(); }
    }
}

void ClassicSynth::polyAftertouch (int note, float val)
{
    for (auto& v : voices) if (v.active && v.note == note) v.polyAT = val;
}

void ClassicSynth::render (float* L, float* R, int n, const float* p, const MidiExpression& mx, const Transport& tr)
{
    lastParams = p;
    std::fill (L, L + n, 0.0f); std::fill (R, R + n, 0.0f);
    const int s = layout().synth;
    const int mode = (int) p[s + SF::VoiceMode];
    if (lastMode != -1 && mode != lastMode) allNotesOff (false); // release cleanly on mode change
    lastMode = mode;

    for (int l = 0; l < kNumSynthLfo; ++l)
    {
        LfoSettings ls = readLfo (p + layout().synLfo + l * LF::Count);
        ls.on = true; ls.delay = 0; ls.fade = 0; ls.trig = 0;
        masterLfo[l].advance (ls, n, tr.bpm, tr.ppq, tr.hostHasPpq);
    }
    evolvePh += p[s + SF::EvolveRate] * (float) n / sr;
    if (evolvePh > 1.0f) evolvePh -= 1.0f;

    if (p[s + SF::On] < 0.5f) return;

    float sendAcc = 0; int nAct = 0;
    for (auto& v : voices)
        if (v.active)
        {
            renderVoice (v, L, R, n, p, mx, tr);
            sendAcc += v.modOff[SDst::SpectralSend]; ++nAct;
            if (v.fadeState == 2)
            {
                v.fadeState = 0;
                if (v.pendNote >= 0) { const int pn = v.pendNote; v.pendNote = -1; v.active = false; for (auto& e : v.env) e.kill(); startVoice (v, v.pendCh, pn, v.pendVel, false, p); }
                else { v.active = false; for (auto& e : v.env) e.kill(); }
            }
        }
    sendMod = nAct ? sendAcc / (float) nAct : 0.0f;

    const float lvl = p[s + SF::Level];
    const float pan = p[s + SF::Pan];
    const float gl = std::cos ((pan + 1.0f) * kPi * 0.25f) * 1.4142f * lvl;
    const float gr = std::sin ((pan + 1.0f) * kPi * 0.25f) * 1.4142f * lvl;
    for (int i = 0; i < n; ++i) { L[i] *= gl; R[i] *= gr; }
}

void ClassicSynth::renderVoice (Voice& v, float* outL, float* outR, int n, const float* p, const MidiExpression& mx, const Transport& tr)
{
    const int s = layout().synth;
    auto P = [&] (int f) { return p[s + f]; };
    const int mode = (int) P (SF::VoiceMode);
    const bool mpe = p[layout().master + MS::Mpe] > 0.5f;
    const int chn = mpe ? clampv (v.ch, 0, 15) : 0;

    // ---- envelopes
    for (int e = 0; e < 4; ++e)
        v.env[e].set (P (SF::E1A + e * kEnvStride), P (SF::E1D + e * kEnvStride), P (SF::E1S + e * kEnvStride), P (SF::E1R + e * kEnvStride));
    const float ampStart = v.env[0].value();
    float envv[4];
    envv[0] = ampStart;
    for (int e = 1; e < 4; ++e) envv[e] = v.env[e].advance (n);

    // ---- modulation sources
    float lfoRateMul = 1.0f;
    float src[SSrc::Count]; bool bip[SSrc::Count];
    for (int k = 0; k < SSrc::Count; ++k) { src[k] = 0; bip[k] = false; }
    for (int e = 0; e < 4; ++e) src[SSrc::Env1 + e] = envv[e];
    src[SSrc::Env4] *= P (SF::E4X);
    for (int l = 0; l < kNumSynthLfo; ++l)
    {
        LfoSettings ls = readLfo (p + layout().synLfo + l * LF::Count);
        if (l == 0) ls.rate *= std::exp2 (clampv (v.modOff[SDst::LfoRate1], -1.0f, 1.0f) * 3.0f) * lfoRateMul;
        src[SSrc::Lfo1 + l] = v.lfo[l].advance (ls, n, tr.bpm, tr.ppq, tr.hostHasPpq);
        bip[SSrc::Lfo1 + l] = ls.bipolar;
    }
    src[SSrc::Velocity] = v.vel;
    src[SSrc::Aftertouch] = std::max (mx.channelAT, v.polyAT);
    src[SSrc::MpePressure] = mx.pressure[chn];
    src[SSrc::MpeTimbre] = mx.timbre[chn];
    src[SSrc::ModWheel] = mx.modWheel;
    src[SSrc::PitchBend] = mx.bend[chn]; bip[SSrc::PitchBend] = true;
    src[SSrc::KeyTrack] = ((float) v.note - 60.0f) / 60.0f; bip[SSrc::KeyTrack] = true;
    src[SSrc::RandVoice] = v.rndVoice; bip[SSrc::RandVoice] = true;
    src[SSrc::RandNote] = v.rndNote; bip[SSrc::RandNote] = true;
    for (int m = 0; m < kNumMacros; ++m) src[SSrc::Macro1 + m] = mx.macros[m];

    // ---- matrix
    float* off = v.modOff;
    for (int d = 0; d < SDst::Count; ++d) off[d] = 0;
    const int mb = layout().synMat;
    for (int sl = 0; sl < kNumSlots; ++sl)
    {
        const float* m = p + mb + sl * MF::Count;
        if (m[MF::On] < 0.5f) continue;
        const int si = (int) m[MF::Src], di = (int) m[MF::Dst];
        if (si <= 0 || di <= 0 || si >= SSrc::Count || di >= SDst::Count || m[MF::Amt] == 0.0f) continue;
        float x = src[si];
        const bool wantBip = m[MF::Pol] > 0.5f;
        if (wantBip && ! bip[si]) x = 2.0f * x - 1.0f;
        else if (! wantBip && bip[si]) x = 0.5f * (x + 1.0f);
        off[di] += m[MF::Amt] * applyCurve ((int) m[MF::Curve], x);
    }

    // ---- glide
    if (v.glideT < 1.0f)
    {
        v.glideT = std::min (1.0f, v.glideT + v.glideRate * (float) n);
        const float g = v.glideT;
        const float t = P (SF::GlideCurve) > 0.5f ? (1.0f - std::exp (-4.0f * g)) / (1.0f - std::exp (-4.0f)) : g;
        v.pitch = lerp (v.glideFrom, v.target, t);
    }
    else v.pitch = v.target;

    // ---- pitch & oscillator settings
    const float evo = std::sin (kTwoPi * evolvePh) * P (SF::Evolve);
    // MPE (lower zone): member-channel bend = +/-48 st per note, master channel (ch 1) bend = Bend Range for all notes
    const float bendSemis = mpe ? (chn > 0 ? mx.bend[chn] * 48.0f : 0.0f) + mx.bend[0] * P (SF::BendRange)
                                : mx.bend[0] * P (SF::BendRange);
    const float basePitch = v.pitch + bendSemis
                          + envv[2] * P (SF::E3X) + off[SDst::Pitch] * 24.0f;
    const int  oscMode = (int) P (SF::OscMode);
    const int  bank = (int) P (SF::WtBank);
    const float wtPos = clampv (P (SF::WtPos) + off[SDst::WtPos] + evo * 0.5f, 0.0f, 1.0f);
    const bool sync = P (SF::Sync) > 0.5f;
    const float fm = clampv (P (SF::FM) + off[SDst::FM], 0.0f, 1.0f);
    const float subL = clampv (P (SF::SubLevel) + off[SDst::Sub], 0.0f, 1.0f);
    const float subDiv = P (SF::SubOct) > 0.5f ? 0.25f : 0.5f;
    const float noiseL = clampv (P (SF::NoiseLevel) + off[SDst::Noise], 0.0f, 1.0f);
    const float ssDet = P (SF::SsDetune), ssMix = P (SF::SsMix);
    const float drift = P (SF::Drift);
    int   wave[3]; float lvl[3], pw[3], oscSemi[3];
    for (int o = 0; o < 3; ++o)
    {
        const int b = SF::O1Wave + o * kOscStride;
        wave[o] = oscMode == 1 ? 5 : (int) P (b);
        lvl[o]  = clampv (P (b + 3) + off[SDst::O1Level + o], 0.0f, 1.0f);
        pw[o]   = clampv (P (b + 4) + off[SDst::PW] * 0.45f + evo * 0.15f, 0.05f, 0.95f);
        oscSemi[o] = P (b + 1) + P (b + 2) * 0.01f + off[SDst::O1Pitch + o] * 24.0f;
    }

    const int U = isUnison (mode) ? clampv ((int) P (SF::UniVoices), 2, kMaxUnison) : 1;
    v.layers = U;
    const float maxDet = 0.6f * clampv (P (SF::UniDetune) + off[SDst::Detune], 0.0f, 1.5f);
    const float spread = clampv (P (SF::UniSpread) + off[SDst::Width], 0.0f, 1.0f);
    float gsum = 0;
    for (int k = 0; k < U; ++k)
    {
        Layer& Ly = v.layer[k];
        const float pos = U == 1 ? 0.0f : 2.0f * (float) k / (float) (U - 1) - 1.0f;
        Ly.detune = pos * maxDet;
        Ly.pan = clampv (pos * spread + off[SDst::Pan], -1.0f, 1.0f);
        const bool centre = (U & 1) ? (k == U / 2) : (k == U / 2 || k == U / 2 - 1);
        Ly.gain = (U > 1 && centre) ? 2.0f * P (SF::UniCenter) : 1.0f;
        gsum += Ly.gain * Ly.gain;
        // organic drift — slow smoothed random walk per oscillator
        for (int o = 0; o < 3; ++o)
        {
            Ly.drift[o] = clampv (Ly.drift[o] * 0.995f + v.rng.bipolar() * 0.02f, -1.0f, 1.0f);
        }
    }
    const float gnorm = 1.0f / std::sqrt (std::max (gsum, 1.0e-3f));
    if (U == 1) v.layer[0].pan = clampv (off[SDst::Pan], -1.0f, 1.0f);

    // ---- filter settings
    const int ftype = (int) P (SF::FltType);
    const float velF = 1.0f - P (SF::E2X) * (1.0f - v.vel);
    const float cutSemis = P (SF::KeyTrk) * ((float) v.note - 60.0f) + P (SF::FltEnvAmt) * envv[1] * velF * 96.0f + off[SDst::Cutoff] * 60.0f;
    const float cutoff = clampv (P (SF::Cutoff) * semisToRatio (cutSemis), 20.0f, sr * 0.45f);
    const float res = clampv (P (SF::Res) + off[SDst::Res], 0.0f, 1.0f);
    const float drv = clampv (P (SF::Drive) + off[SDst::Drive], 0.0f, 1.0f);
    for (int c = 0; c < 2; ++c)
    {
        if (ftype == 0) v.lad[c].set (cutoff, res, sr);
        else if (ftype == 2) { v.svA[c].set (cutoff, res * 0.8f, sr); v.svB[c].set (cutoff, res * 0.3f, sr); }
        else v.svA[c].set (cutoff, res, sr);
    }

    // ---- amplitude
    const float velA = 1.0f - P (SF::E1X) * (1.0f - v.vel);
    const float ampMod = clampv (1.0f + off[SDst::Amp], 0.0f, 2.0f);

    // per-layer increments (computed once per sub-block)
    float inc[kMaxUnison][3], subInc[kMaxUnison], panL[kMaxUnison], panR[kMaxUnison];
    for (int k = 0; k < U; ++k)
    {
        Layer& Ly = v.layer[k];
        for (int o = 0; o < 3; ++o)
        {
            const float semis = basePitch + oscSemi[o] + Ly.detune + Ly.drift[o] * drift * 0.3f;
            inc[k][o] = clampv (midiToHz (semis) / sr, 0.0f, 0.45f);
        }
        subInc[k] = inc[k][0] * subDiv;
        if (oscMode == 2)
            for (int o = 0; o < 3; ++o)
                for (int j = 0; j < 8; ++j)
                {
                    const float ji = j < 7 ? std::max (1.0e-6f, inc[k][o] * (1.0f + kSsOffs[j] * ssDet)) : 1.0e-3f;
                    Ly.ssInc[o][j] = ji; Ly.ssInv[o][j] = 1.0f / ji;
                    Ly.ssGain[o][j] = j == 7 ? 0.0f : (j == 3 ? (1.0f - 0.55f * ssMix) : 0.6f * ssMix) * 0.45f;
                }
        panL[k] = std::cos ((Ly.pan + 1.0f) * kPi * 0.25f) * Ly.gain * gnorm;
        panR[k] = std::sin ((Ly.pan + 1.0f) * kPi * 0.25f) * Ly.gain * gnorm;
    }

    const WavetableBank& wt = WavetableBank::get();
    bool oscActive[3];
    for (int q = 0; q < 3; ++q) oscActive[q] = lvl[q] > 0.0f || (q == 0 && fm > 0.0f && lvl[1] > 0.0f);
    float fadeStep = 0.0f;
    if (v.fadeState == 1) fadeStep = v.fade / (float) n;

    for (int i = 0; i < n; ++i)
    {
        float l = 0, r = 0;
        for (int k = 0; k < U; ++k)
        {
            Layer& Ly = v.layer[k];
            float o[3];
            bool wrapped = false;
            for (int q = 0; q < 3; ++q)
            {
                float& ph = Ly.ph[q];
                const float in = inc[k][q];
                ph += in;
                if (ph >= 1.0f) { ph -= 1.0f; if (q == 0) wrapped = true; }
                float syncCorr = 0.0f;
                if (q > 0 && sync && wrapped)
                {
                    // band-limited hard sync: reset at the exact sub-sample instant of the master wrap
                    // and smooth the resulting step with a polyBLEP residual scaled to its height
                    const float frac = clampv (Ly.ph[0] / std::max (inc[k][0], 1.0e-6f), 0.0f, 1.0f);
                    float pre = ph - in * frac; pre -= std::floor (pre);
                    auto pure = [&] (float x)
                    {
                        if (oscMode == 1 || wave[q] == 5) return wt.read (bank, wtPos, x, in);
                        switch (wave[q])
                        {
                            case 0: return std::sin (kTwoPi * x);
                            case 1: return 2.0f * std::fabs (2.0f * x - 1.0f) - 1.0f;
                            case 2: return 2.0f * x - 1.0f;
                            case 3: return x < 0.5f ? 1.0f : -1.0f;
                            default: return x < pw[q] ? 1.0f : -1.0f;
                        }
                    };
                    const float jump = pure (0.0f) - pure (pre);
                    const float jNat = (oscMode == 1 || wave[q] == 5 || wave[q] < 2) ? 0.0f : (wave[q] == 2 ? -2.0f : 2.0f); // step the naive osc already smooths at phase 0
                    ph = frac * in;
                    if (oscMode != 2) syncCorr = 0.5f * (jump - jNat) * polyBlep (ph, std::max (in, 1.0e-6f));
                }
                if (! oscActive[q]) { o[q] = 0.0f; continue; }   // silent oscillator: phase kept, no DSP
                float rp = ph;
                if (q == 1 && fm > 0.0f) { rp += fm * o[0] * 0.5f; rp -= std::floor (rp); }

                if (oscMode == 2) // supersaw stack: 8 lanes, branch-free so the compiler vectorises it
                {
                    float* sp = Ly.ss[q]; const float* ji = Ly.ssInc[q]; const float* iv = Ly.ssInv[q]; const float* gg = Ly.ssGain[q];
                    float acc = 0;
                    for (int j = 0; j < 8; ++j)
                    {
                        float t = sp[j] + ji[j];
                        t = t >= 1.0f ? t - 1.0f : t;
                        sp[j] = t;
                        const float u0 = t * iv[j], u1 = (t - 1.0f) * iv[j];
                        const float blep = t < ji[j] ? (2.0f * u0 - u0 * u0 - 1.0f) : (t > 1.0f - ji[j] ? (u1 * u1 + 2.0f * u1 + 1.0f) : 0.0f);
                        acc += (2.0f * t - 1.0f - blep) * gg[j];
                    }
                    o[q] = acc;
                }
                else if (wave[q] == 5) o[q] = wt.read (bank, wtPos, rp, in) + syncCorr;
                else o[q] = naiveWave (wave[q], rp, in, pw[q]) + syncCorr;
            }
            Ly.sub += subInc[k]; if (Ly.sub >= 1.0f) Ly.sub -= 1.0f;
            float x = o[0] * lvl[0] + o[1] * lvl[1] + o[2] * lvl[2];
            if (subL > 0.0f)
            {
                float sub = Ly.sub < 0.5f ? 1.0f : -1.0f;
                sub += polyBlep (Ly.sub, subInc[k]);
                float t2 = Ly.sub - 0.5f; if (t2 < 0) t2 += 1.0f; sub -= polyBlep (t2, subInc[k]);
                x += sub * subL * 0.7f;
            }
            if (noiseL > 0.0f) x += v.rng.bipolar() * noiseL * 0.5f;
            l += x * panL[k]; r += x * panR[k];
        }

        float y[2] = { l, r };
        for (int c = 0; c < 2; ++c)
        {
            float x = y[c];
            if (ftype == 0) { y[c] = v.lad[c].process (x, drv); continue; }
            if (drv > 0.001f) x = fastTanh (x * (1.0f + 4.0f * drv)) / (1.0f + 1.2f * drv);
            Svf& f = v.svA[c];
            f.tick (x);
            switch (ftype)
            {
                case 1: y[c] = f.lp; break;
                case 2: v.svB[c].tick (f.lp); y[c] = v.svB[c].lp; break;
                case 3: y[c] = f.hp; break;
                case 4: y[c] = f.bp; break;
                default: y[c] = f.lp + f.hp; break;
            }
        }

        const float a = v.env[0].next() * velA * ampMod * v.fade * 0.8f;
        if (v.fadeState == 1) v.fade = std::max (0.0f, v.fade - fadeStep);
        outL[i] += y[0] * a;
        outR[i] += y[1] * a;
    }
    if (v.fadeState == 1) v.fadeState = 2;
    if (! v.env[0].active() && v.fadeState == 0) v.active = false;
    (void) ampStart;
}
} // namespace stoch
