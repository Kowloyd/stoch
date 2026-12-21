// Engine 9 — Classic synth engine (8 voices max, up to 8 unison layers per voice).
#pragma once
#include "DspCommon.h"
#include "Filters.h"
#include "Modulators.h"
#include "Params.h"
#include "Wavetables.h"

namespace stoch
{
struct MidiExpression
{
    float bend[16] {}, pressure[16] {}, timbre[16] {};
    float modWheel = 0, channelAT = 0;
    float macros[kNumMacros] {};
};

class ClassicSynth
{
public:
    void prepare (float sampleRate);
    void reset();

    void noteOn (int ch, int note, float vel, bool slide = false);
    void noteOff (int ch, int note);
    void setSustain (bool on);
    void allNotesOff (bool hard);
    void polyAftertouch (int note, float v);

    // n <= kSubBlock. Writes stereo output (and spectral-send scaled copy).
    void render (float* L, float* R, int n, const float* p, const MidiExpression& mx, const Transport& tr);

    int   activeVoiceCount() const;
    float lastPitch() const { return lastNotePitch; }
    float voiceSpectralSend() const { return sendMod; }

    // GUI helper: envelope stage values of the most recent voice
    float envValue (int e) const;

private:
    struct Layer
    {
        float ph[3] {}, sub = 0;
        float ss[3][8] {};                         // supersaw phases (8 lanes, lane 7 silent)
        float ssInc[3][8] {}, ssInv[3][8] {}, ssGain[3][8] {}; // per sub-block, SIMD-friendly
        float drift[3] {}, pan = 0, gain = 1, detune = 0;
    };
    struct Voice
    {
        bool active = false, released = false, sustained = false;
        int note = 60, ch = 0; float vel = 0.8f, polyAT = 0;
        uint64_t age = 0;
        float pitch = 60, target = 60, glideFrom = 60, glideT = 1, glideRate = 0;
        Adsr env[4];
        Lfo lfo[kNumSynthLfo];
        Layer layer[kMaxUnison];
        int layers = 1;
        float rndVoice = 0, rndNote = 0;
        Ladder lad[2]; Svf svA[2], svB[2];
        Ramp amp; float fade = 1.0f; int fadeState = 0; // 0 none, 1 fading out for steal
        int pendNote = -1, pendCh = 0; float pendVel = 0; bool pendLegato = false;
        Rng rng;
        float modOff[SDst::Count] {};
    };

    void startVoice (Voice& v, int ch, int note, float vel, bool legato, const float* p);
    void setGlide (Voice& v, float from, float to, const float* p, bool allow);
    void renderVoice (Voice& v, float* L, float* R, int n, const float* p, const MidiExpression& mx, const Transport& tr);
    Voice* findVoiceFor (int note);
    Voice* allocate();
    bool isMono (int mode) const { return mode == 1 || mode == 2 || mode == 4; }
    bool isLegato (int mode) const { return mode == 2 || mode == 4; }
    bool isUnison (int mode) const { return mode == 3 || mode == 4; }

    float sr = 48000;
    Voice voices[kMaxVoices];
    uint64_t counter = 0;
    int stack[32] {}; int stackSize = 0; float stackVel[32] {};
    bool sustain = false;
    int lastMode = -1;
    float lastNotePitch = 60;
    float evolvePh = 0, sendMod = 0;
    Lfo masterLfo[kNumSynthLfo];
    const float* lastParams = nullptr;
    int newestVoice = 0;
};
} // namespace stoch
