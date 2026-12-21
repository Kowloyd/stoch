// STOCH — parameter table.
// Single source of truth for every automatable parameter. The plugin layer
// builds the JUCE AudioProcessorValueTreeState from this table and the core
// reads a flat float array (native units) indexed by the Layout offsets.
#pragma once

#include <string>
#include <vector>

namespace stoch
{
enum class PType { Float, Bool, Choice, Int };

struct ParamDef
{
    std::string id, name, group, unit;
    PType type = PType::Float;
    float min = 0, max = 1, def = 0;
    float centre = -1;                 // skew centre (Float only); <0 = linear
    std::vector<std::string> choices;  // Choice only
    std::string tip;                   // GUI tooltip
};

// ---- per-block field enums ------------------------------------------------
namespace NF { enum { On, Level, Pan, Width, Tune, Density, Color, ModAmt, ModRate, EnvAmt, Seed, Mute, Solo, Route, Send, Count }; }
namespace NE { enum { A, D, S, R, Count }; } // noise amp envelope (shared by engines 1–8)

namespace SF { enum {
    On, Level, Pan, Route, Send,
    OscMode, WtBank, WtPos, Sync, FM, SubLevel, SubOct, NoiseLevel, SsDetune, SsMix,
    O1Wave, O1Coarse, O1Fine, O1Level, O1PW,
    O2Wave, O2Coarse, O2Fine, O2Level, O2PW,
    O3Wave, O3Coarse, O3Fine, O3Level, O3PW,
    VoiceMode, UniVoices, UniDetune, UniSpread, UniCenter,
    GlideOn, GlideTime, GlideCurve, GlideMode, GlideLegato, GlideRange,
    FltType, Cutoff, Res, Drive, KeyTrk, FltEnvAmt,
    E1A, E1D, E1S, E1R, E1X,   // X: velocity sensitivity
    E2A, E2D, E2S, E2R, E2X,   // X: velocity sensitivity (amount = FltEnvAmt)
    E3A, E3D, E3S, E3R, E3X,   // X: pitch amount (semitones)
    E4A, E4D, E4S, E4R, E4X,   // X: modulation amount
    Drift, PhaseRand, Evolve, EvolveRate, BendRange,
    Count }; }
constexpr int kOscStride = 5;
constexpr int kEnvStride = 5;

namespace LF { enum { On, Rate, Sync, Div, Depth, Phase, Fade, Delay, Offset, Wave, Bipolar, Trig, User0, Count = User0 + 16 }; }
namespace MF { enum { On, Src, Dst, Amt, Pol, Curve, Count }; }
namespace GE { enum { A, D, S, R, Count }; }

namespace CF { enum {
    On, Mode, Blend, Level, Route,
    ResModel, ResDecay, ResDamping, ResInharm, ResGain, ResDensity, ResSpread, ResExcite, ResStereo, ResTune,
    SpMorph, SpFreeze, SpHarm, SpHSpread, SpOddEven, SpTilt, SpDensity, SpTune, SpInharm, SpRandom, SpBlur, SpShift,
    GlOn, GlTime, GlCurve, GlMode, GlLegato, GlRange, Poly,
    Count }; }

namespace GF { enum { On, Type, Cutoff, Res, Drive, KeyTrk, EnvAmt, ModAmt, ModRate, StereoOff, Count }; }
namespace FG { enum { Routing, EA, ED, ES, ER, Count }; }

namespace PF { enum { On, Mode, Wave, Sync, Div, Rate, Depth, Gate, Swing, Phase, Stereo, Dest2, Custom0, Count = Custom0 + 16 }; }
namespace AF { enum { On, Mode, Div, Octaves, Gate, Swing, Velocity, Latch, MidiOut, Count }; }
namespace QF { enum { On, Length, Div, Swing, Gate, Root, Count }; }
namespace QS { enum { On, Note, Vel, Prob, Ratchet, Slide, Mod, Count }; }

namespace RV { enum { On, Algo, Decay, PreDelay, Size, Diffusion, ModDepth, ModRate, ModShape, EarlyLate, Width, Freeze, Duck, LowCut, HighCut, Mix, Count }; }
namespace DL { enum { On, Algo, TimeL, TimeR, Sync, DivL, DivR, Feedback, Crossfeed, Width, Diffusion, Saturation, ModDepth, ModRate, ModShape, Wow, Flutter, Duck, Freeze, Reverse, FbLowCut, FbHighCut, Mix, Count }; }
namespace CH { enum { On, Mode, Rate, Depth, Delay, Feedback, Width, Voices, Mix, Count }; }
namespace PH { enum { On, Mode, Rate, Depth, Feedback, Stages, Center, Stereo, Mix, Count }; }
namespace SA { enum { On, Mode, Drive, Tone, Bias, Mix, Output, Quality, Count }; }
namespace GR { enum { On, Size, Density, Position, Pitch, Random, Spread, Feedback, Freeze, Mix, Count }; }
namespace SX { enum { On, Freeze, Shift, Blur, Feedback, Morph, FreqShift, Mix, Align, Count }; }
namespace SP { enum { On, Width, MidSide, Rotation, Movement, MonoBass, Balance, Count }; }
// 6-band parametric EQ (+ low / high cut) used 4x: reverb pre/post, delay pre/feedback
namespace EQ { enum { On, LowCut, LsF, LsG, LmF, LmG, LmQ, MF, MG, MQ, HmF, HmG, HmQ, HsF, HsG, HighCut, Count }; }
namespace FX { enum { Routing, ItxOn, ItxAmount, ItxEvolve, Count }; }
namespace MS { enum { Volume, Output, ClipGuard, Mpe, Count }; }

struct Layout
{
    int noise, noiseEnv, synth, synLfo, synMat, gLfo, gEnv, gMat, macro,
        core, gfilt, filtGlobal, pulse, arp, seq, seqStep,
        rev, dly, cho, pha, sat, gra, sfx, spa, fxg, eqRvPre, eqRvPost, eqDlPre, eqDlFb, master, total;
};

const std::vector<ParamDef>& paramDefs();
const Layout& layout();
int findParam (const std::string& id); // -1 if unknown

inline int pNoise (int e, int f)   { return layout().noise + e * NF::Count + f; }
inline int pSyn (int f)            { return layout().synth + f; }
inline int pSynLfo (int l, int f)  { return layout().synLfo + l * LF::Count + f; }
inline int pSynMat (int s, int f)  { return layout().synMat + s * MF::Count + f; }
inline int pGLfo (int l, int f)    { return layout().gLfo + l * LF::Count + f; }
inline int pGEnv (int e, int f)    { return layout().gEnv + e * GE::Count + f; }
inline int pGMat (int s, int f)    { return layout().gMat + s * MF::Count + f; }
inline int pCore (int f)           { return layout().core + f; }
inline int pFilt (int k, int f)    { return layout().gfilt + k * GF::Count + f; }
inline int pStep (int s, int f)    { return layout().seqStep + s * QS::Count + f; }

// ---- choice lists shared with the GUI ---------------------------------------
namespace names
{
    extern const std::vector<std::string> noiseEngines;   // display names, engines 1–8
    extern const std::vector<std::string> synthModSources;
    extern const std::vector<std::string> synthModDests;
    extern const std::vector<std::string> globalModSources;
    extern const std::vector<std::string> globalModDests;
    extern const std::vector<std::string> divisions;
    extern const std::vector<std::string> lfoWaves;
}

// Synth matrix: sources / destinations
namespace SSrc { enum { None, Env1, Env2, Env3, Env4, Lfo1, Lfo2, Lfo3, Lfo4, Lfo5, Lfo6, Velocity, Aftertouch, MpePressure, MpeTimbre,
                        ModWheel, PitchBend, KeyTrack, RandVoice, RandNote, Macro1, Macro2, Macro3, Macro4, Count }; }
namespace SDst { enum { None, Pitch, O1Pitch, O2Pitch, O3Pitch, Detune, PW, WtPos, O1Level, O2Level, O3Level, Cutoff, Res, Amp, Pan,
                        Width, FM, Drive, Sub, Noise, SpectralSend, LfoRate1, Count }; }
// Global matrix
namespace GSrc { enum { None, GEnv1, GEnv2, GEnv3, GEnv4, GLfo1, GLfo2, GLfo3, GLfo4, Velocity, Aftertouch, MpePressure, MpeTimbre,
                        ModWheel, PitchBend, KeyTrack, Random, Chaos, EnvFollow, Pulse, SeqMod, Macro1, Macro2, Macro3, Macro4, Count }; }
namespace GDst { enum {
    None,
    NLevel1, NLevel8 = NLevel1 + 7,
    NDensity1, NDensity8 = NDensity1 + 7,
    NColor1, NColor8 = NColor1 + 7,
    NPan1, NPan8 = NPan1 + 7,
    SynthLevel, SynthCutoff,
    ResDecay, ResDamping, ResInharm, SpMorph, SpTilt, SpHSpread, SpDensity, CoreBlend, CoreLevel,
    FACutoff, FARes, FBCutoff, FBRes,
    RevMix, DlyMix, DlyFeedback, ChoMix, GrDensity, GrPosition, SxShift, SpaWidth, SpaRotation,
    Count }; }
} // namespace stoch
