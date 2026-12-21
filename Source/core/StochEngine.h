// STOCH top-level DSP engine. Framework-independent: the plugin layer feeds it
// parameter values (native units), raw MIDI bytes and host transport info.
#pragma once
#include "ClassicSynth.h"
#include "Effects.h"
#include "Filters.h"
#include "Modulators.h"
#include "NoiseEngines.h"
#include "Params.h"
#include "Resonator.h"
#include "Rhythm.h"
#include "Spectral.h"
#include <atomic>

namespace stoch
{
struct MidiMsg { int offset = 0; uint8_t status = 0, d1 = 0, d2 = 0; };

// Output spectrum analyser for the GUI (runs at a low hop rate).
class Analyzer
{
public:
    static constexpr int kN = 2048, kBins = kN / 2;
    void prepare() { fft.init (11); ring.assign (kN, 0.0f); work.assign (kN, cpx()); win.resize (kN);
                     for (int i = 0; i < kN; ++i) win[(size_t) i] = 0.5f - 0.5f * std::cos (kTwoPi * (float) i / kN);
                     mags.reset (new std::atomic<float>[kBins]); for (int i = 0; i < kBins; ++i) mags[i].store (0); }
    void push (const float* L, const float* R, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            ring[(size_t) w] = 0.5f * (L[i] + R[i]); w = (w + 1) & (kN - 1);
            if (++cnt >= 1024) { cnt = 0; run(); }
        }
    }
    void read (float* dst, int count) const { for (int i = 0; i < count && i < kBins; ++i) dst[i] = mags ? mags[i].load (std::memory_order_relaxed) : 0.0f; }
private:
    void run()
    {
        for (int i = 0; i < kN; ++i) work[(size_t) i] = cpx (ring[(size_t) ((w + i) & (kN - 1))] * win[(size_t) i], 0);
        fft.transform (work.data(), false);
        for (int k = 0; k < kBins; ++k)
        {
            const float m = std::abs (work[(size_t) k]) * (2.0f / (kN * 0.5f));
            const float old = mags[k].load (std::memory_order_relaxed);
            mags[k].store (std::max (m, old * 0.7f), std::memory_order_relaxed);
        }
    }
    Fft fft; std::vector<float> ring, win; std::vector<cpx> work; int w = 0, cnt = 0;
    std::unique_ptr<std::atomic<float>[]> mags;
};

class StochEngine
{
public:
    StochEngine();
    void prepare (double sampleRate, int maxBlock);
    float* params() { return base.data(); }       // plugin writes native values here before process()
    int numParams() const { return (int) base.size(); }

    void process (float* L, float* R, int n, const MidiMsg* midi, int numMidi, const Transport& tr, NoteSink* midiOut);
    void panic();

    // ---- telemetry (read by GUI, relaxed atomics)
    std::atomic<float> peakL { 0 }, peakR { 0 };
    std::atomic<int>   voiceCount { 0 }, midiActivity { 0 }, seqStep { -1 }, heldKeys { 0 };
    std::atomic<float> pulseValue { 1 }, envFollow { 0 }, globalPitch { 60 };
    void readSpectrum (float* dst, int count) const { analyzer.read (dst, count); }
    double sampleRate() const { return sr; }

private:
    void chunk (float* L, float* R, int n, const Transport& tr, double ppq, double pps, NoteSink* midiOut);
    void handleMidi (const MidiMsg& m);
    void playNoteOn (int ch, int note, float vel, bool slide);
    void playNoteOff (int ch, int note);
    void applyGlobalMod();
    void routeTo (int route, const float* l, const float* r, int n, float gain);
    void coreNoteOn (int note);
    void coreNoteOff (int note);
    struct CoreVoice { bool active = false, held = false, sustained = false; int note = 60; uint64_t age = 0; Adsr env; float gain = 0; int quiet = 0; };
    CoreVoice cv[8]; uint64_t cvAge = 0;
    DelayLine sxDry[2]; bool sxWasOn = false;

    double sr = 48000;
    std::vector<float> base, work;
    NoiseEngine noise[kNumNoise];
    ClassicSynth synth;
    Resonator res[8];               // [0] = mono core; [0..7] = poly core voices
    SpectralProcessor spectral, specFx;
    MultiFilter filt[2][2];
    Reverb reverb; Delay delay; Chorus chorus; Phaser phaser; Saturation sat; Granular gran; Spatial spatial;
    PulseEngine pulse; Arpeggiator arp; StepSequencer seq;
    Analyzer analyzer;
    Adsr noiseEnv, filterEnv, gEnv[kNumGlobEnv];
    Lfo gLfo[kNumGlobLfo];
    MidiExpression mx;
    Rng rng;

    // working buffers (kSubBlock)
    float tL[kSubBlock] {}, tR[kSubBlock] {}, envBuf[kSubBlock] {};
    float aL[kSubBlock] {}, aR[kSubBlock] {}, bL[kSubBlock] {}, bR[kSubBlock] {}, abL[kSubBlock] {}, abR[kSubBlock] {}, dL[kSubBlock] {}, dR[kSubBlock] {};
    float cInL[kSubBlock] {}, cInR[kSubBlock] {}, cOutL[kSubBlock] {}, cOutR[kSubBlock] {}, sOutL[kSubBlock] {}, sOutR[kSubBlock] {};
    float pgL[kSubBlock] {}, pgR[kSubBlock] {}, xL[kSubBlock] {}, xR[kSubBlock] {}, yL[kSubBlock] {}, yR[kSubBlock] {};
    float prevRevL[kSubBlock] {}, prevRevR[kSubBlock] {}, prevDlyL[kSubBlock] {}, prevDlyR[kSubBlock] {};

    float goff[GDst::Count] {};
    int   gIdx[GDst::Count] {};
    int   keys = 0; bool sustain = false; int stack[32] {}; int stackN = 0; int phys[32] {}; int physN = 0;
    float lastVel = 0.8f, rndNote = 0, chaosV = 0, follow = 0;
    double chx = 0.1, chy = 0, chz = 0;
    float gPitch = 60, gFrom = 60, gTarget = 60, gT = 1, gRate = 0;
    double freePpq = 0; bool wasPlaying = false;
    float fltLfoPh[2] {};
    float expression = 1.0f, exprSm = 1.0f;
    double heldTime = 0; bool itxFrozen = false;
    float masterSm = 0.5f;
    bool arpWasOn = false, seqWasOn = false;
};
} // namespace stoch
