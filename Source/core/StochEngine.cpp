#include "StochEngine.h"

namespace stoch
{
namespace
{
struct DstInfo { int idx = -1; bool hz = false; float mn = 0, mx = 1; };
DstInfo dstInfo[GDst::Count];

inline float applyCurveG (int curve, float s)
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

StochEngine::StochEngine()
{
    const auto& defs = paramDefs();
    base.resize (defs.size());
    for (size_t i = 0; i < defs.size(); ++i) base[i] = defs[i].def;
    work = base;

    const auto& L = layout();
    auto set = [&] (int d, int idx)
    {
        dstInfo[d].idx = idx;
        const auto& pd = defs[(size_t) idx];
        dstInfo[d].hz = pd.unit == "Hz"; dstInfo[d].mn = pd.min; dstInfo[d].mx = pd.max;
    };
    for (int e = 0; e < kNumNoise; ++e)
    {
        set (GDst::NLevel1 + e, pNoise (e, NF::Level));
        set (GDst::NDensity1 + e, pNoise (e, NF::Density));
        set (GDst::NColor1 + e, pNoise (e, NF::Color));
        set (GDst::NPan1 + e, pNoise (e, NF::Pan));
    }
    set (GDst::SynthLevel, pSyn (SF::Level));   set (GDst::SynthCutoff, pSyn (SF::Cutoff));
    set (GDst::ResDecay, pCore (CF::ResDecay)); set (GDst::ResDamping, pCore (CF::ResDamping)); set (GDst::ResInharm, pCore (CF::ResInharm));
    set (GDst::SpMorph, pCore (CF::SpMorph));   set (GDst::SpTilt, pCore (CF::SpTilt)); set (GDst::SpHSpread, pCore (CF::SpHSpread));
    set (GDst::SpDensity, pCore (CF::SpDensity)); set (GDst::CoreBlend, pCore (CF::Blend)); set (GDst::CoreLevel, pCore (CF::Level));
    set (GDst::FACutoff, pFilt (0, GF::Cutoff)); set (GDst::FARes, pFilt (0, GF::Res));
    set (GDst::FBCutoff, pFilt (1, GF::Cutoff)); set (GDst::FBRes, pFilt (1, GF::Res));
    set (GDst::RevMix, L.rev + RV::Mix); set (GDst::DlyMix, L.dly + DL::Mix); set (GDst::DlyFeedback, L.dly + DL::Feedback);
    set (GDst::ChoMix, L.cho + CH::Mix); set (GDst::GrDensity, L.gra + GR::Density); set (GDst::GrPosition, L.gra + GR::Position);
    set (GDst::SxShift, L.sfx + SX::Shift); set (GDst::SpaWidth, L.spa + SP::Width); set (GDst::SpaRotation, L.spa + SP::Rotation);
    for (int d = 0; d < GDst::Count; ++d) gIdx[d] = dstInfo[d].idx;
}

void StochEngine::prepare (double sampleRate, int)
{
    sr = sampleRate;
    const float fs = (float) sr;
    for (int e = 0; e < kNumNoise; ++e) noise[e].prepare (fs, (NoiseType) e);
    synth.prepare (fs);
    synth.render (tL, tR, 1, work.data(), mx, Transport {}); // binds parameter source
    for (auto& r : res) r.prepare (fs);
    for (auto& v : cv) v.env.setSampleRate (fs);
    for (auto& d : sxDry) d.allocate (SpectralProcessor::kN + 8);
    spectral.prepare (fs, 12); specFx.prepare (fs, 11);
    for (auto& f : filt) for (auto& c : f) c.prepare (fs);
    reverb.prepare (fs); delay.prepare (fs); chorus.prepare (fs); phaser.prepare (fs); sat.prepare (fs); gran.prepare (fs); spatial.prepare (fs);
    pulse.prepare (fs); arp.reset(); seq.reset();
    analyzer.prepare();
    noiseEnv.setSampleRate (fs); filterEnv.setSampleRate (fs);
    for (auto& e : gEnv) e.setSampleRate (fs);
    for (int l = 0; l < kNumGlobLfo; ++l) { gLfo[l].setSampleRate (fs); gLfo[l].seed ((uint32_t) (77 + l)); }
    rng.seed (8086);
    panic();
}

void StochEngine::panic()
{
    synth.allNotesOff (true);
    noiseEnv.kill(); filterEnv.kill(); for (auto& e : gEnv) e.kill();
    arp.reset(); seq.reset();
    stackN = keys = physN = 0; sustain = false;
    for (auto& n : noise) n.reset();
    for (auto& r : res) r.reset();
    for (auto& v : cv) { v.active = v.held = v.sustained = false; v.env.kill(); v.gain = 0; }
    spectral.reset(); specFx.reset();
    for (auto& d : sxDry) d.clear();
    for (auto& f : filt) for (auto& c : f) c.reset();
    reverb.reset(); delay.reset(); chorus.reset(); phaser.reset(); sat.reset(); gran.reset();
    std::fill (std::begin (prevRevL), std::end (prevRevL), 0.0f); std::fill (std::begin (prevRevR), std::end (prevRevR), 0.0f);
    std::fill (std::begin (prevDlyL), std::end (prevDlyL), 0.0f); std::fill (std::begin (prevDlyR), std::end (prevDlyR), 0.0f);
    heldKeys.store (0);
}

// ---------------------------------------------------------------------------- MIDI
void StochEngine::handleMidi (const MidiMsg& m)
{
    const int st = m.status & 0xF0, ch = m.status & 0x0F;
    const bool mpe = base[(size_t) (layout().master + MS::Mpe)] > 0.5f;
    const bool arpOn = base[(size_t) (layout().arp + AF::On)] > 0.5f;
    const bool seqOn = base[(size_t) (layout().seq + QF::On)] > 0.5f;
    auto physOn = [&] (int note, float vel)
    {
        midiActivity.fetch_add (1, std::memory_order_relaxed);
        if (seqOn) { for (int i = 0; i < physN; ++i) if (phys[i] == note) return; if (physN < 32) phys[physN++] = note; return; }
        if (arpOn) { arp.noteOn (note, vel); return; }
        playNoteOn (ch, note, vel, false);
    };
    auto physOff = [&] (int note)
    {
        if (seqOn) { for (int i = 0; i < physN; ++i) if (phys[i] == note) { for (int j = i; j < physN - 1; ++j) phys[j] = phys[j + 1]; --physN; break; } return; }
        if (arpOn) { arp.noteOff (note); return; }
        playNoteOff (ch, note);
    };
    switch (st)
    {
        case 0x90: if (m.d2 > 0) physOn (m.d1, (float) m.d2 / 127.0f); else physOff (m.d1); break;
        case 0x80: physOff (m.d1); break;
        case 0xA0: synth.polyAftertouch (m.d1, (float) m.d2 / 127.0f); break;
        case 0xB0:
            switch (m.d1)
            {
                case 1:  mx.modWheel = (float) m.d2 / 127.0f; break;
                case 11: expression = (float) m.d2 / 127.0f; break;
                case 64:
                {
                    const bool on = m.d2 >= 64;
                    if (sustain && ! on) for (auto& c : cv) if (c.sustained) { c.sustained = false; c.env.gateOff(); }
                    if (sustain && ! on) { synth.setSustain (false); if (keys == 0) { noiseEnv.gateOff(); filterEnv.gateOff(); for (auto& e : gEnv) e.gateOff(); } }
                    else synth.setSustain (on);
                    sustain = on; break;
                }
                case 74: mx.timbre[mpe ? ch : 0] = (float) m.d2 / 127.0f; break;
                case 120: case 123: synth.allNotesOff (m.d1 == 120); arp.reset(); stackN = keys = physN = 0; noiseEnv.gateOff(); filterEnv.gateOff(); for (auto& e : gEnv) e.gateOff(); break;
                default: break;
            }
            break;
        case 0xD0:
            mx.pressure[mpe ? ch : 0] = (float) m.d1 / 127.0f;
            if (! mpe) mx.channelAT = (float) m.d1 / 127.0f;
            break;
        case 0xE0:
        {
            const float b = (float) (((int) m.d2 << 7 | (int) m.d1) - 8192) / 8192.0f;
            mx.bend[mpe ? ch : 0] = clampv (b, -1.0f, 1.0f);
            break;
        }
        default: break;
    }
}

void StochEngine::coreNoteOn (int note)
{
    CoreVoice* v = nullptr;
    for (auto& c : cv) if (c.active && c.note == note) v = &c;           // same note: retrigger
    if (! v) for (auto& c : cv) if (! c.active) { v = &c; break; }      // free slot
    if (! v) { v = &cv[0]; for (auto& c : cv) if (c.age < v->age) v = &c; } // steal oldest
    const int idx = (int) (v - cv);
    if (v->active && v->note != note) res[idx].reset();
    v->active = true; v->held = true; v->sustained = false; v->note = note; v->age = ++cvAge; v->quiet = 0;
    v->env.gateOn (true);
    if (work[(size_t) pCore (CF::On)] > 0.5f) res[idx].excite (work[(size_t) pCore (CF::ResExcite)]);
}

void StochEngine::coreNoteOff (int note)
{
    for (auto& c : cv)
        if (c.active && c.held && c.note == note)
        {
            c.held = false;
            if (sustain) c.sustained = true; else c.env.gateOff();
        }
}

void StochEngine::playNoteOn (int ch, int note, float vel, bool slide)
{
    const float* p = work.data();
    synth.noteOn (ch, note, vel, slide);
    coreNoteOn (note);
    const bool wasHeld = keys > 0;
    {   // sounding-note stack (global pitch tracking)
        bool dup = false; for (int i = 0; i < stackN; ++i) if (stack[i] == note) dup = true;
        if (! dup && stackN < 32) stack[stackN++] = note;
    }
    ++keys;
    if (! (slide && wasHeld))
    {
        noiseEnv.gateOn (true); filterEnv.gateOn (true);
        for (auto& e : gEnv) e.gateOn (true);
        if (p[pCore (CF::On)] > 0.5f && p[pCore (CF::Poly)] < 0.5f) res[0].excite (p[pCore (CF::ResExcite)]);
        for (int e = 0; e < kNumNoise; ++e)
        {
            const int sd = (int) p[pNoise (e, NF::Seed)];
            if (sd > 0) noise[e].reseed ((uint32_t) sd);
        }
    }
    for (int l = 0; l < kNumGlobLfo; ++l) { LfoSettings s = readLfo (p + layout().gLfo + l * LF::Count); gLfo[l].noteOn (s); }

    // global glide (tonal components: resonator, spectral, tonal noise engines)
    const bool on = p[pCore (CF::GlOn)] > 0.5f;
    const bool legatoOnly = p[pCore (CF::GlLegato)] > 0.5f;
    const float to = (float) note;
    if (on && (! legatoOnly || wasHeld) && std::fabs (to - gPitch) <= p[pCore (CF::GlRange)] + 0.01f)
    {
        gFrom = gPitch; gTarget = to; gT = 0;
        const float t = std::max (0.001f, p[pCore (CF::GlTime)]);
        const float dur = p[pCore (CF::GlMode)] > 0.5f ? t * std::max (0.05f, std::fabs (to - gFrom) / 12.0f) : t;
        gRate = 1.0f / (dur * (float) sr);
    }
    else { gPitch = gTarget = to; gT = 1; }

    lastVel = vel; rndNote = rng.bipolar();
    itxFrozen = false; heldTime = 0;
    heldKeys.store (keys, std::memory_order_relaxed);
}

void StochEngine::playNoteOff (int ch, int note)
{
    synth.noteOff (ch, note);
    coreNoteOff (note);
    for (int i = 0; i < stackN; ++i) if (stack[i] == note) { for (int j = i; j < stackN - 1; ++j) stack[j] = stack[j + 1]; --stackN; break; }
    keys = std::max (0, keys - 1);
    if (stackN > 0 && gT >= 1.0f) { gTarget = (float) stack[stackN - 1]; gFrom = gPitch; gT = 0; gRate = 1.0f / (0.03f * (float) sr); }
    if (keys == 0 && ! sustain) { noiseEnv.gateOff(); filterEnv.gateOff(); for (auto& e : gEnv) e.gateOff(); }
    heldKeys.store (keys, std::memory_order_relaxed);
}

// ---------------------------------------------------------------------------- modulation
void StochEngine::applyGlobalMod()
{
    for (int d = 1; d < GDst::Count; ++d)
    {
        const DstInfo& di = dstInfo[d];
        if (di.idx < 0) continue;
        const float b = base[(size_t) di.idx];
        const float o = goff[d];
        if (o == 0.0f) { work[(size_t) di.idx] = b; continue; }
        const float v = di.hz ? b * std::exp2 (o * 5.0f) : b + o * (di.mx - di.mn);
        work[(size_t) di.idx] = clampv (v, di.mn, di.mx);
    }
}

void StochEngine::routeTo (int route, const float* l, const float* r, int n, float gain)
{
    if (route >= 4) return; // "Core": the signal reaches the core through its send only
    float* dl = route == 0 ? abL : route == 1 ? aL : route == 2 ? bL : dL;
    float* dr = route == 0 ? abR : route == 1 ? aR : route == 2 ? bR : dR;
    for (int i = 0; i < n; ++i) { dl[i] += l[i] * gain; dr[i] += r[i] * gain; }
}

// ---------------------------------------------------------------------------- process
void StochEngine::process (float* L, float* R, int n, const MidiMsg* midi, int numMidi, const Transport& tr, NoteSink* midiOut)
{
    std::copy (base.begin(), base.end(), work.begin());
    const double pps = tr.bpm / 60.0 / sr;
    const bool hostClock = tr.playing && tr.hostHasPpq;
    if (hostClock) freePpq = tr.ppq;
    if (midiOut) midiOut->clear();
    int ev = 0;
    for (int pos = 0; pos < n;)
    {
        const int len = std::min (kSubBlock, n - pos);
        while (ev < numMidi && midi[ev].offset < pos + len) handleMidi (midi[ev++]);
        const double ppq = hostClock ? tr.ppq + (double) pos * pps : freePpq;
        NoteSink* sink = midiOut;
        int before = sink ? sink->count : 0;
        chunk (L + pos, R + pos, len, tr, ppq, pps, sink);
        if (sink) for (int k = before; k < sink->count; ++k) sink->ev[k].offset += pos;
        if (! hostClock) freePpq += (double) len * pps;
        pos += len;
    }
    while (ev < numMidi) handleMidi (midi[ev++]);
    wasPlaying = tr.playing;
}

void StochEngine::chunk (float* L, float* R, int n, const Transport& trIn, double ppq, double pps, NoteSink* midiOut)
{
    const Layout& Lo = layout();
    float* p = work.data();
    const float fs = (float) sr;
    Transport tr = trIn; tr.ppq = ppq;
    const bool synced = true; // ppq always valid (host or free-running clock)

    // ---- arpeggiator / sequencer
    const bool arpOn = base[(size_t) (Lo.arp + AF::On)] > 0.5f;
    const bool seqOn = base[(size_t) (Lo.seq + QF::On)] > 0.5f;
    NoteSink gen;
    if (seqOn)
    {
        const bool run = trIn.playing || physN > 0;
        if (run)
        {
            int lowest = 128; for (int i = 0; i < physN; ++i) lowest = std::min (lowest, phys[i]);
            seq.process (n, ppq, pps, p, physN > 0 ? lowest - 60 : 0, gen, rng);
        }
        else seq.allOff (gen, 0);
        seqStep.store (run ? seq.step : -1, std::memory_order_relaxed);
    }
    else if (seqWasOn) { seq.allOff (gen, 0); seq.reset(); physN = 0; seqStep.store (-1); }
    if (arpOn && ! seqOn) arp.process (n, ppq, pps, p, gen, rng);
    else if (arpWasOn && ! arpOn) { arp.allOff (gen, 0); arp.reset(); }
    arpWasOn = arpOn; seqWasOn = seqOn;
    const bool midiOutOn = p[Lo.arp + AF::MidiOut] > 0.5f;
    for (int k = 0; k < gen.count; ++k)
    {
        const NoteEvent& e = gen.ev[k];
        if (e.on) playNoteOn (0, e.note, e.vel, e.slide); else playNoteOff (0, e.note);
        if (midiOut && midiOutOn) midiOut->push (e);
    }

    // ---- global modulators
    float glfo[kNumGlobLfo]; bool glfoBip[kNumGlobLfo];
    for (int l = 0; l < kNumGlobLfo; ++l)
    {
        const LfoSettings s = readLfo (p + Lo.gLfo + l * LF::Count);
        glfo[l] = gLfo[l].advance (s, n, tr.bpm, ppq, synced); glfoBip[l] = s.bipolar;
    }
    float genv[kNumGlobEnv];
    for (int e = 0; e < kNumGlobEnv; ++e)
    {
        gEnv[e].set (p[pGEnv (e, GE::A)], p[pGEnv (e, GE::D)], p[pGEnv (e, GE::S)], p[pGEnv (e, GE::R)]);
        genv[e] = gEnv[e].advance (n);
    }
    {   // slow Lorenz "Chaos" source
        const double dt = 0.35 * n / sr;
        const double dx = 10.0 * (chy - chx), dy = chx * (28.0 - chz) - chy, dz = chx * chy - 8.0 / 3.0 * chz;
        chx += dx * dt; chy += dy * dt; chz += dz * dt;
        if (! std::isfinite (chx)) { chx = 0.1; chy = 0; chz = 0; }
        chaosV = clampv ((float) (chx / 20.0), -1.0f, 1.0f);
    }
    const bool pulseOn = p[Lo.pulse + PF::On] > 0.5f;
    float pv = 1.0f;
    if (pulseOn)
    {
        pulse.process (pgL, pgR, n, p, ppq, pps, synced);
        float acc = 0; for (int i = 0; i < n; ++i) acc += pgL[i]; pv = acc / (float) n;
    }
    pulseValue.store (pulseOn ? pv : 1.0f, std::memory_order_relaxed);

    // ---- global matrix
    float src[GSrc::Count]; bool bip[GSrc::Count];
    for (int k = 0; k < GSrc::Count; ++k) { src[k] = 0; bip[k] = false; }
    for (int e = 0; e < kNumGlobEnv; ++e) src[GSrc::GEnv1 + e] = genv[e];
    for (int l = 0; l < kNumGlobLfo; ++l) { src[GSrc::GLfo1 + l] = glfo[l]; bip[GSrc::GLfo1 + l] = glfoBip[l]; }
    float maxP = 0; for (float v : mx.pressure) maxP = std::max (maxP, v);
    float maxT = 0; for (float v : mx.timbre) maxT = std::max (maxT, v);
    src[GSrc::Velocity] = lastVel; src[GSrc::Aftertouch] = mx.channelAT; src[GSrc::MpePressure] = maxP; src[GSrc::MpeTimbre] = maxT;
    src[GSrc::ModWheel] = mx.modWheel; src[GSrc::PitchBend] = mx.bend[0]; bip[GSrc::PitchBend] = true;
    src[GSrc::KeyTrack] = (gPitch - 60.0f) / 60.0f; bip[GSrc::KeyTrack] = true;
    src[GSrc::Random] = rndNote; bip[GSrc::Random] = true;
    src[GSrc::Chaos] = chaosV; bip[GSrc::Chaos] = true;
    src[GSrc::EnvFollow] = clampv (follow * 2.0f, 0.0f, 1.0f);
    src[GSrc::Pulse] = pv; src[GSrc::SeqMod] = seq.modValue;
    for (int m = 0; m < kNumMacros; ++m) { src[GSrc::Macro1 + m] = base[(size_t) (Lo.macro + m)]; mx.macros[m] = base[(size_t) (Lo.macro + m)]; }

    for (auto& o : goff) o = 0;
    for (int sl = 0; sl < kNumSlots; ++sl)
    {
        const float* m = p + Lo.gMat + sl * MF::Count;
        if (m[MF::On] < 0.5f) continue;
        const int si = (int) m[MF::Src], di = (int) m[MF::Dst];
        if (si <= 0 || di <= 0 || si >= GSrc::Count || di >= GDst::Count || m[MF::Amt] == 0.0f) continue;
        float x = src[si];
        const bool wantBip = m[MF::Pol] > 0.5f;
        if (wantBip && ! bip[si]) x = 2.0f * x - 1.0f; else if (! wantBip && bip[si]) x = 0.5f * (x + 1.0f);
        goff[di] += m[MF::Amt] * applyCurveG ((int) m[MF::Curve], x);
    }
    // ---- pulse engine destinations
    if (pulseOn)
    {
        const int mode = (int) p[Lo.pulse + PF::Mode];
        const float dip = 1.0f - pv; // 0 at pulse peak
        if (mode == 2 || mode == 3) { goff[GDst::FACutoff] -= dip * 0.6f; goff[GDst::FBCutoff] -= dip * 0.6f; goff[GDst::SynthCutoff] -= dip * 0.6f; }
        if (mode == 1 || mode == 3) { goff[GDst::SpDensity] -= dip; goff[GDst::SpHSpread] += dip * 0.5f; }
        switch ((int) p[Lo.pulse + PF::Dest2])
        {
            case 1: goff[GDst::ResDecay] -= dip * 0.3f; break;
            case 2: goff[GDst::SpHSpread] += dip * 0.6f; break;
            case 3: for (int e = 0; e < kNumNoise; ++e) goff[GDst::NDensity1 + e] -= dip; break;
            case 4: goff[GDst::GrDensity] -= dip * 0.8f; break;
            case 5: goff[GDst::SpaWidth] -= dip * 0.5f; break;
            case 6: goff[GDst::DlyMix] -= dip * 0.5f; break;
            case 7: goff[GDst::RevMix] -= dip * 0.5f; break;
            default: break;
        }
    }
    applyGlobalMod();

    // ---- global pitch (glide)
    if (gT < 1.0f)
    {
        gT = std::min (1.0f, gT + gRate * (float) n);
        const float t = p[pCore (CF::GlCurve)] > 0.5f ? (1.0f - std::exp (-4.0f * gT)) / (1.0f - std::exp (-4.0f)) : gT;
        gPitch = lerp (gFrom, gTarget, t);
    }
    else gPitch = gTarget;
    globalPitch.store (gPitch, std::memory_order_relaxed);

    // ---- envelopes
    noiseEnv.set (p[Lo.noiseEnv + NE::A], p[Lo.noiseEnv + NE::D], p[Lo.noiseEnv + NE::S], p[Lo.noiseEnv + NE::R]);
    for (int i = 0; i < n; ++i) envBuf[i] = noiseEnv.next();
    filterEnv.set (p[Lo.filtGlobal + FG::EA], p[Lo.filtGlobal + FG::ED], p[Lo.filtGlobal + FG::ES], p[Lo.filtGlobal + FG::ER]);
    const float fe = filterEnv.advance (n);

    for (float* b : { aL, aR, bL, bR, abL, abR, dL, dR, cInL, cInR }) std::fill (b, b + n, 0.0f);

    // ---- engines 1–8
    bool anySolo = false;
    for (int e = 0; e < kNumNoise; ++e) if (p[pNoise (e, NF::On)] > 0.5f && p[pNoise (e, NF::Solo)] > 0.5f) anySolo = true;
    for (int e = 0; e < kNumNoise; ++e)
    {
        const float* q = p + pNoise (e, 0);
        if (q[NF::On] < 0.5f || q[NF::Mute] > 0.5f || (anySolo && q[NF::Solo] < 0.5f)) continue;
        NoiseControl c;
        c.level = q[NF::Level]; c.pan = q[NF::Pan]; c.width = q[NF::Width]; c.tune = q[NF::Tune]; c.density = q[NF::Density];
        c.color = q[NF::Color]; c.modAmt = q[NF::ModAmt]; c.modRate = q[NF::ModRate]; c.envAmt = q[NF::EnvAmt]; c.note = gPitch;
        noise[e].render (tL, tR, n, c, envBuf);
        routeTo ((int) q[NF::Route], tL, tR, n, 1.0f);
        const float send = q[NF::Send];
        if (send > 0.0f) for (int i = 0; i < n; ++i) { cInL[i] += tL[i] * send; cInR[i] += tR[i] * send; }
    }

    // ---- engine 9
    synth.render (tL, tR, n, p, mx, tr);
    voiceCount.store (synth.activeVoiceCount(), std::memory_order_relaxed);
    if (p[pSyn (SF::On)] > 0.5f)
    {
        routeTo ((int) p[pSyn (SF::Route)], tL, tR, n, 1.0f);
        const float send = clampv (p[pSyn (SF::Send)] + synth.voiceSpectralSend(), 0.0f, 1.0f);
        if (send > 0.0f) for (int i = 0; i < n; ++i) { cInL[i] += tL[i] * send; cInR[i] += tR[i] * send; }
    }

    // ---- spectral / resonator core
    const bool corePoly = p[pCore (CF::Poly)] > 0.5f;
    float cvG0[8] {}, cvG1[8] {};
    for (int v = 0; v < 8; ++v)
    {
        auto& c = cv[v];
        if (! c.active) continue;
        c.env.set (p[Lo.noiseEnv + NE::A], p[Lo.noiseEnv + NE::D], p[Lo.noiseEnv + NE::S], std::max (p[Lo.noiseEnv + NE::R], 0.05f));
        cvG0[v] = c.gain; cvG1[v] = c.env.advance (n); c.gain = cvG1[v];
    }
    if (p[pCore (CF::On)] > 0.5f)
    {
        const int mode = (int) p[pCore (CF::Mode)];
        if (mode != 1)
        {
            Resonator::Settings rs;
            rs.model = (int) p[pCore (CF::ResModel)]; rs.decay = p[pCore (CF::ResDecay)]; rs.damping = p[pCore (CF::ResDamping)];
            rs.inharm = p[pCore (CF::ResInharm)]; rs.gain = p[pCore (CF::ResGain)]; rs.count = (int) p[pCore (CF::ResDensity)];
            rs.spread = p[pCore (CF::ResSpread)]; rs.excite = p[pCore (CF::ResExcite)]; rs.stereo = p[pCore (CF::ResStereo)];
            rs.tuneSemis = p[pCore (CF::ResTune)];
            std::fill (cOutL, cOutL + n, 0.0f); std::fill (cOutR, cOutR + n, 0.0f);
            if (! corePoly) { res[0].update (rs, gPitch); res[0].process (cInL, cInR, cOutL, cOutR, n); }
            else
                for (int v = 0; v < 8; ++v)
                {
                    auto& c = cv[v];
                    if (! c.active) continue;
                    res[v].update (rs, (float) c.note);
                    const float pk = res[v].process (cInL, cInR, cOutL, cOutR, n, cvG0[v], cvG1[v]);
                    if (! c.env.active() && pk < 1.0e-4f) { if (++c.quiet > 8) c.active = false; } else c.quiet = 0;
                }
            const float norm = corePoly ? 0.6f : 1.0f; // headroom for 8 summed banks
            for (int i = 0; i < n; ++i) { cOutL[i] *= norm; cOutR[i] *= norm; }
        }
        if (mode != 0)
        {
            SpectralProcessor::Settings ss;
            ss.harmonic = true; ss.morph = p[pCore (CF::SpMorph)]; ss.freeze = p[pCore (CF::SpFreeze)] > 0.5f;
            ss.harmonics = (int) p[pCore (CF::SpHarm)]; ss.hSpread = p[pCore (CF::SpHSpread)]; ss.oddEven = p[pCore (CF::SpOddEven)];
            ss.tilt = p[pCore (CF::SpTilt)]; ss.density = p[pCore (CF::SpDensity)]; ss.inharm = p[pCore (CF::SpInharm)];
            ss.random = p[pCore (CF::SpRandom)]; ss.blur = p[pCore (CF::SpBlur)]; ss.shiftSemis = p[pCore (CF::SpShift)];
            ss.fundamentalHz = midiToHz (gPitch + p[pCore (CF::SpTune)]);
            if (corePoly)
            {
                int k = 0;
                for (int v = 0; v < 8; ++v)
                    if (cv[v].active) { ss.noteHz[k] = midiToHz ((float) cv[v].note + p[pCore (CF::SpTune)]); ss.noteGain[k] = cvG1[v]; ++k; }
                ss.numNotes = std::max (1, k);
                if (k == 0) { ss.noteHz[0] = ss.fundamentalHz; ss.noteGain[0] = 0.0f; }
                if (mode == 1) for (int v = 0; v < 8; ++v) if (cv[v].active && ! cv[v].env.active()) cv[v].active = false;
            }
            spectral.process (cInL, cInR, sOutL, sOutR, n, ss);
        }
        const float blend = mode == 0 ? 0.0f : (mode == 1 ? 1.0f : p[pCore (CF::Blend)]);
        const float lvl = p[pCore (CF::Level)];
        for (int i = 0; i < n; ++i)
        {
            const float rl = mode == 1 ? 0.0f : cOutL[i], rr = mode == 1 ? 0.0f : cOutR[i];
            const float sl = mode == 0 ? 0.0f : sOutL[i], sr2 = mode == 0 ? 0.0f : sOutR[i];
            tL[i] = (rl * (1.0f - blend) + sl * blend) * lvl;
            tR[i] = (rr * (1.0f - blend) + sr2 * blend) * lvl;
        }
        routeTo ((int) p[pCore (CF::Route)], tL, tR, n, 1.0f);
    }
    else
        for (auto& c : cv) if (c.active && ! c.env.active()) c.active = false;

    // ---- global filters
    const int routing = (int) p[Lo.filtGlobal + FG::Routing];
    bool fon[2];
    for (int k = 0; k < 2; ++k)
    {
        const float* q = p + pFilt (k, 0);
        fon[k] = q[GF::On] > 0.5f;
        if (! fon[k]) continue;
        fltLfoPh[k] += q[GF::ModRate] * (float) n / fs; if (fltLfoPh[k] > 1.0f) fltLfoPh[k] -= 1.0f;
        const float oct = q[GF::KeyTrk] * (gPitch - 60.0f) / 12.0f + q[GF::EnvAmt] * fe * 8.0f + q[GF::ModAmt] * 3.0f * std::sin (kTwoPi * fltLfoPh[k]);
        const float hz = q[GF::Cutoff] * std::exp2 (oct);
        filt[k][0].set ((int) q[GF::Type], clampv (hz, 20.0f, fs * 0.45f), q[GF::Res], q[GF::Drive], fs);
        filt[k][1].set ((int) q[GF::Type], clampv (hz * std::exp2 (q[GF::StereoOff]), 20.0f, fs * 0.45f), q[GF::Res], q[GF::Drive], fs);
    }
    auto runF = [&] (int k, float* l, float* r)
    {
        if (! fon[k]) return;
        for (int i = 0; i < n; ++i) { l[i] = filt[k][0].process (l[i]); r[i] = filt[k][1].process (r[i]); }
    };
    switch (routing)
    {
        case 0: // serial
            for (int i = 0; i < n; ++i) { xL[i] = aL[i] + bL[i] + abL[i]; xR[i] = aR[i] + bR[i] + abR[i]; }
            runF (0, xL, xR); runF (1, xL, xR);
            break;
        case 1: // parallel
            for (int i = 0; i < n; ++i)
            {
                xL[i] = aL[i] + abL[i] * 0.7071f; xR[i] = aR[i] + abR[i] * 0.7071f;
                yL[i] = bL[i] + abL[i] * 0.7071f; yR[i] = bR[i] + abR[i] * 0.7071f;
            }
            runF (0, xL, xR); runF (1, yL, yR);
            for (int i = 0; i < n; ++i) { xL[i] += yL[i]; xR[i] += yR[i]; }
            break;
        case 2: // split: A-routed -> A, B-routed -> B, A+B-routed -> A then B
            runF (0, abL, abR); runF (1, abL, abR); runF (0, aL, aR); runF (1, bL, bR);
            for (int i = 0; i < n; ++i) { xL[i] = aL[i] + bL[i] + abL[i]; xR[i] = aR[i] + bR[i] + abR[i]; }
            break;
        default: // dual mono: left through A, right through B
            for (int i = 0; i < n; ++i) { xL[i] = aL[i] + bL[i] + abL[i]; xR[i] = aR[i] + bR[i] + abR[i]; }
            if (fon[0]) for (int i = 0; i < n; ++i) xL[i] = filt[0][0].process (xL[i]);
            if (fon[1]) for (int i = 0; i < n; ++i) xR[i] = filt[1][1].process (xR[i]);
            break;
    }
    const int pmode = (int) p[Lo.pulse + PF::Mode];
    const bool ampPulse = pulseOn && (pmode == 0 || pmode == 3);
    for (int i = 0; i < n; ++i)
    {
        exprSm += (expression - exprSm) * 0.002f;
        float l = (xL[i] + dL[i]) * exprSm, r = (xR[i] + dR[i]) * exprSm;
        if (ampPulse) { l *= pgL[i]; r *= pgR[i]; }
        L[i] = l; R[i] = r;
        const float a = std::fabs (l) + std::fabs (r);
        follow = a > follow ? follow + (a - follow) * 0.01f : follow * 0.9995f;
    }
    envFollow.store (follow, std::memory_order_relaxed);

    // ---- effects
    const bool itx = p[Lo.fxg + FX::ItxOn] > 0.5f;
    const float itxA = p[Lo.fxg + FX::ItxAmount], itxE = p[Lo.fxg + FX::ItxEvolve];
    if (keys > 0) heldTime += (double) n / sr;

    if (p[Lo.sat + SA::On] > 0.5f)
    {
        Saturation::Settings s; const float* q = p + Lo.sat;
        s.mode = (int) q[SA::Mode]; s.drive = q[SA::Drive]; s.tone = q[SA::Tone]; s.bias = q[SA::Bias]; s.mix = q[SA::Mix]; s.outDb = q[SA::Output]; s.quality = (int) q[SA::Quality];
        sat.process (L, R, n, s);
    }
    if (p[Lo.cho + CH::On] > 0.5f)
    {
        Chorus::Settings s; const float* q = p + Lo.cho;
        s.mode = (int) q[CH::Mode]; s.rate = q[CH::Rate]; s.depth = q[CH::Depth]; s.delayMs = q[CH::Delay]; s.feedback = q[CH::Feedback];
        s.width = q[CH::Width]; s.voices = (int) q[CH::Voices]; s.mix = q[CH::Mix];
        chorus.process (L, R, n, s);
    }
    if (p[Lo.pha + PH::On] > 0.5f)
    {
        Phaser::Settings s; const float* q = p + Lo.pha;
        s.mode = (int) q[PH::Mode]; s.rate = q[PH::Rate]; s.depth = q[PH::Depth]; s.feedback = q[PH::Feedback]; s.stages = (int) q[PH::Stages];
        s.center = q[PH::Center]; s.stereo = q[PH::Stereo]; s.mix = q[PH::Mix];
        phaser.process (L, R, n, s);
    }
    if (p[Lo.gra + GR::On] > 0.5f)
    {
        Granular::Settings s; const float* q = p + Lo.gra;
        s.sizeMs = q[GR::Size]; s.density = q[GR::Density]; s.posMs = q[GR::Position]; s.pitch = q[GR::Pitch]; s.random = q[GR::Random];
        s.spread = q[GR::Spread]; s.feedback = q[GR::Feedback]; s.freeze = q[GR::Freeze] > 0.5f; s.mix = q[GR::Mix];
        gran.process (L, R, n, s);
    }

    auto runSpecFx = [&]
    {
        const bool on = p[Lo.sfx + SX::On] > 0.5f || itx;
        if (! on) return;
        SpectralProcessor::Settings s; const float* q = p + Lo.sfx;
        s.harmonic = false; s.freeze = q[SX::Freeze] > 0.5f; s.shiftSemis = q[SX::Shift]; s.blur = q[SX::Blur]; s.feedback = q[SX::Feedback];
        s.morph = q[SX::Morph]; s.freqShiftHz = q[SX::FreqShift];
        float mix = q[SX::Mix];
        if (itx)
        {
            if (! itxFrozen && heldTime > 1.2) itxFrozen = true;
            s.freeze = s.freeze || itxFrozen;
            s.blur = std::max (s.blur, 0.6f + 0.35f * itxE);
            s.shiftSemis += 0.3f * itxE * std::sin (kTwoPi * (float) std::fmod (ppq * 0.0625, 1.0));
            mix = std::max (mix, itxFrozen ? 0.3f + 0.5f * itxA : 0.0f);
        }
        specFx.process (L, R, yL, yR, n, s);
        if (! sxWasOn) { sxDry[0].clear(); sxDry[1].clear(); }
        sxWasOn = true;
        const bool align = q[SX::Align] > 0.5f;
        for (int i = 0; i < n; ++i)
        {
            sxDry[0].push (L[i]); sxDry[1].push (R[i]);
            const float dl = align ? sxDry[0].tap (SpectralProcessor::kN) : L[i];
            const float dr = align ? sxDry[1].tap (SpectralProcessor::kN) : R[i];
            L[i] = dl * (1.0f - mix) + yL[i] * mix; R[i] = dr * (1.0f - mix) + yR[i] * mix;
        }
    };
    if (! (p[Lo.sfx + SX::On] > 0.5f || itx)) sxWasOn = false;
    if (! itx) runSpecFx();

    const bool revOn = p[Lo.rev + RV::On] > 0.5f || itx;
    const bool dlyOn = p[Lo.dly + DL::On] > 0.5f || itx;
    Reverb::Settings rs; Delay::Settings ds;
    {
        const float* q = p + Lo.rev;
        rs.algo = (int) q[RV::Algo]; rs.decay = q[RV::Decay]; rs.preDelayMs = q[RV::PreDelay]; rs.size = q[RV::Size]; rs.diffusion = q[RV::Diffusion];
        rs.modDepth = q[RV::ModDepth]; rs.modRate = q[RV::ModRate]; rs.modShape = (int) q[RV::ModShape]; rs.earlyLate = q[RV::EarlyLate];
        rs.width = q[RV::Width]; rs.freeze = q[RV::Freeze] > 0.5f; rs.duck = q[RV::Duck]; rs.lowCut = q[RV::LowCut]; rs.highCut = q[RV::HighCut]; rs.mix = q[RV::Mix];
        rs.preEq = p + Lo.eqRvPre; rs.postEq = p + Lo.eqRvPost;
        const float* d = p + Lo.dly;
        ds.algo = (int) d[DL::Algo];
        if (d[DL::Sync] > 0.5f)
        {
            ds.timeL = (float) (divisionBeats ((int) d[DL::DivL]) * 60000.0 / tr.bpm);
            ds.timeR = (float) (divisionBeats ((int) d[DL::DivR]) * 60000.0 / tr.bpm);
        }
        else { ds.timeL = d[DL::TimeL]; ds.timeR = d[DL::TimeR]; }
        ds.timeL = std::min (ds.timeL, 10000.0f); ds.timeR = std::min (ds.timeR, 10000.0f);
        ds.feedback = d[DL::Feedback]; ds.cross = d[DL::Crossfeed]; ds.width = d[DL::Width]; ds.diffusion = d[DL::Diffusion]; ds.sat = d[DL::Saturation];
        ds.modDepth = d[DL::ModDepth]; ds.modRate = d[DL::ModRate]; ds.modShape = (int) d[DL::ModShape]; ds.wow = d[DL::Wow]; ds.flutter = d[DL::Flutter];
        ds.duck = d[DL::Duck]; ds.freeze = d[DL::Freeze] > 0.5f; ds.reverse = d[DL::Reverse] > 0.5f; ds.lowCut = d[DL::FbLowCut]; ds.highCut = d[DL::FbHighCut]; ds.mix = d[DL::Mix];
        ds.preEq = p + Lo.eqDlPre; ds.fbEq = p + Lo.eqDlFb;
        if (! (p[Lo.dly + DL::On] > 0.5f)) ds.mix = 0.0f; // ITX may force the delay; keep user mix only if enabled
        if (itx)
        {
            rs.decay = std::max (rs.decay, 6.0f + 90.0f * itxA); rs.mix = std::max (rs.mix, 0.35f + 0.4f * itxA); rs.modDepth = std::max (rs.modDepth, 0.5f);
            ds.feedback = std::max (ds.feedback, 0.45f + 0.4f * itxA); ds.modDepth = std::max (ds.modDepth, 0.2f + 0.5f * itxE);
            ds.mix = std::max (ds.mix, 0.25f);
        }
    }
    const int fxr = (int) p[Lo.fxg + FX::Routing];
    if (revOn && dlyOn)
    {
        switch (fxr)
        {
            case 0: reverb.process (L, R, n, rs); delay.process (L, R, n, ds); break;
            case 1: delay.process (L, R, n, ds); reverb.process (L, R, n, rs); break;
            case 2:
            {
                std::copy (L, L + n, xL); std::copy (R, R + n, xR);
                Reverb::Settings r1 = rs; r1.mix = 1.0f; Delay::Settings d1 = ds; d1.mix = 1.0f;
                std::copy (L, L + n, yL); std::copy (R, R + n, yR);
                reverb.process (xL, xR, n, r1); delay.process (yL, yR, n, d1);
                const float dry = 1.0f - 0.5f * (rs.mix + ds.mix);
                for (int i = 0; i < n; ++i) { L[i] = L[i] * dry + xL[i] * rs.mix + yL[i] * ds.mix; R[i] = R[i] * dry + xR[i] * rs.mix + yR[i] * ds.mix; }
                break;
            }
            case 3: // reverb wet feeds the delay input (previous chunk)
                for (int i = 0; i < n; ++i) { prevRevL[i] *= 0.4f; prevRevR[i] *= 0.4f; }
                delay.process (L, R, n, ds, prevRevL, prevRevR);
                reverb.process (L, R, n, rs);
                std::copy (reverb.wetL.begin(), reverb.wetL.begin() + n, prevRevL); std::copy (reverb.wetR.begin(), reverb.wetR.begin() + n, prevRevR);
                break;
            default: // delay wet feeds the reverb input (previous chunk)
                for (int i = 0; i < n; ++i) { prevDlyL[i] *= 0.5f; prevDlyR[i] *= 0.5f; }
                reverb.process (L, R, n, rs, prevDlyL, prevDlyR);
                delay.process (L, R, n, ds);
                std::copy (delay.wetL.begin(), delay.wetL.begin() + n, prevDlyL); std::copy (delay.wetR.begin(), delay.wetR.begin() + n, prevDlyR);
                break;
        }
    }
    else if (revOn) reverb.process (L, R, n, rs);
    else if (dlyOn) delay.process (L, R, n, ds);
    if (itx) runSpecFx();

    if (p[Lo.spa + SP::On] > 0.5f)
    {
        Spatial::Settings s; const float* q = p + Lo.spa;
        s.width = q[SP::Width]; s.ms = q[SP::MidSide]; s.rotation = q[SP::Rotation]; s.movement = q[SP::Movement]; s.monoBass = q[SP::MonoBass]; s.balance = q[SP::Balance];
        spatial.process (L, R, n, s);
    }

    // ---- master
    const float target = 2.0f * dbToGain (p[Lo.master + MS::Volume]) * dbToGain (p[Lo.master + MS::Output]); // +6 dB make-up (gain staging)
    const float step = (target - masterSm) / (float) n;
    const bool guard = p[Lo.master + MS::ClipGuard] > 0.5f;
    float pkL = 0, pkR = 0; bool bad = false;
    for (int i = 0; i < n; ++i)
    {
        masterSm += step;
        float l = L[i] * masterSm, r = R[i] * masterSm;
        if (! std::isfinite (l) || ! std::isfinite (r)) { bad = true; l = r = 0; }
        if (guard)
        {
            auto lim = [] (float x) { const float a = std::fabs (x); return a < 0.8f ? x : (x < 0 ? -1.0f : 1.0f) * (0.8f + 0.2f * fastTanh ((a - 0.8f) / 0.2f)); };
            l = lim (l); r = lim (r);
        }
        else { l = clampv (l, -4.0f, 4.0f); r = clampv (r, -4.0f, 4.0f); }
        L[i] = l; R[i] = r;
        pkL = std::max (pkL, std::fabs (l)); pkR = std::max (pkR, std::fabs (r));
    }
    if (bad) { reverb.reset(); delay.reset(); gran.reset(); specFx.reset(); spectral.reset(); for (auto& r : res) r.reset(); for (auto& f : filt) for (auto& c : f) c.reset(); }
    peakL.store (std::max (pkL, peakL.load (std::memory_order_relaxed)), std::memory_order_relaxed);
    peakR.store (std::max (pkR, peakR.load (std::memory_order_relaxed)), std::memory_order_relaxed);
    analyzer.push (L, R, n);
}
} // namespace stoch
