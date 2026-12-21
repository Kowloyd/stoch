#include "Pages.h"
#include "plugin/PluginProcessor.h"
#include "core/Params.h"

namespace stochui
{
using KS = KnobStyle;

// ============================================================================ Page base
void Page::paint (juce::Graphics& g)
{
    for (auto& s : secs)
    {
        auto r = s.r.toFloat().reduced (0.5f);
        g.setColour (col::panelHi.withAlpha (0.35f)); g.fillRoundedRectangle (r, 5.0f);
        g.setColour (col::line.withAlpha (0.75f)); g.drawRoundedRectangle (r, 5.0f, 1.0f);
        g.setFont (silkFont (11.0f));
        const int tw = (int) juce::GlyphArrangement::getStringWidth (silkFont (11.0f), s.title) + 12;
        auto tr = juce::Rectangle<int> (s.r.getX() + 10, s.r.getY() - 7, tw, 14);
        g.setColour (col::panel); g.fillRect (tr);
        g.setColour (col::silk); g.drawText (s.title, tr, juce::Justification::centred);
    }
    g.setFont (silkFont (10.0f, false));
    for (auto& n : notes) { g.setColour (col::silkDim); g.drawFittedText (n.title, n.r, juce::Justification::topLeft, 6); }
}

StochKnob* Page::knob (const juce::String& id, int cx, int y, KS st, int size, const juce::String& cap, int cellW)
{
    const int w = cellW > 0 ? cellW : std::max (size + 22, 56);
    auto* k = own (new StochKnob (proc, id, st, size, cap));
    k->setBounds (cx - w / 2, y, w, size + 14);
    return k;
}

StochSwitch* Page::lever (const juce::String& id, int cx, int y, const juce::String& cap)
{
    auto* s = own (new StochSwitch (proc, id, StochSwitch::Kind::Lever, cap));
    s->setBounds (cx - 18, y, 36, 50);
    return s;
}

StochSwitch* Page::led (const juce::String& id, int x, int y, int w, int h, const juce::String& cap)
{
    auto* s = own (new StochSwitch (proc, id, StochSwitch::Kind::Led, cap));
    s->setBounds (x, y, w, h);
    return s;
}

StochChoice* Page::choice (const juce::String& id, int x, int y, int w, const juce::String& cap, int h)
{
    auto* c = own (new StochChoice (proc, id, cap));
    c->setBounds (x, y, w, h + (cap.isNotEmpty() ? 13 : 0));
    return c;
}

juce::TextButton* Page::button (const juce::String& text, int x, int y, int w, int h, bool ledStyle)
{
    auto* b = own (new juce::TextButton (text));
    b->getProperties().set ("led", ledStyle);
    b->setBounds (x, y, w, h);
    return b;
}

// ============================================================================ ENGINES
EnginesPage::EnginesPage (StochProcessor& p) : Page (p)
{
    for (int e = 0; e < 8; ++e)
    {
        const int sx = 6 + e * 166, sy = 8;
        const juce::String pre = "n" + juce::String (e + 1) + "_";
        section (juce::String (e + 1) + "  " + juce::String (stoch::names::noiseEngines[(size_t) e]), { sx, sy, 164, 284 });
        led (pre + "on", sx + 8, sy + 16, 44, 20, "ON");
        led (pre + "mute", sx + 56, sy + 16, 30, 20, "M");
        led (pre + "solo", sx + 90, sy + 16, 30, 20, "S");
        const char* ids[11] = { "level", "pan", "width", "tune", "density", "color", "modamt", "modrate", "envamt", "seed", "send" };
        const char* caps[11] = { "LEVEL", "PAN", "WIDTH", "TUNE", "DENSITY", "COLOR", "MOD AMT", "MOD RATE", "ENV AMT", "SEED", "SPEC SEND" };
        for (int k = 0; k < 11; ++k)
        {
            const int c = k % 3, r = k / 3;
            const KS st = k == 0 ? KS::White : (k == 3 ? KS::Silver : (k == 10 ? KS::Blue : KS::Black));
            knob (pre + ids[k], sx + 28 + c * 54, sy + 46 + r * 58, st, 38, caps[k], 54);
        }
        choice (pre + "route", sx + 114, sy + 222, 44, "OUT", 20);
    }
    section ("NOISE ENV", { 1336, 8, 98, 284 });
    const char* ne[4] = { "nenv_a", "nenv_d", "nenv_s", "nenv_r" };
    const char* nc[4] = { "ATTACK", "DECAY", "SUSTAIN", "RELEASE" };
    for (int k = 0; k < 4; ++k) knob (ne[k], 1385, 22 + k * 66, KS::Black, 40, nc[k], 90);

    // ------------------------------------------------ Engine 9
    const int ay = 306;
    for (int o = 0; o < 3; ++o)
    {
        const int x = 6 + o * 218;
        const juce::String pre = "s_o" + juce::String (o + 1);
        section ("OSC " + juce::String (o + 1), { x, ay, 214, 160 });
        choice (pre + "wave", x + 10, ay + 18, 194, "WAVEFORM");
        const char* ids[4] = { "coarse", "fine", "level", "pw" };
        const char* caps[4] = { "COARSE", "FINE", "LEVEL", "PW" };
        for (int k = 0; k < 4; ++k) knob (pre + ids[k], x + 32 + k * 50, ay + 66, k == 2 ? KS::White : KS::Black, 40, caps[k], 50);
        if (o > 0) note (o == 1 ? "FM <- OSC 1  |  SYNC -> OSC 1" : "SYNC -> OSC 1", { x + 12, ay + 132, 190, 14 });
    }
    {
        const int x = 660;
        section ("OSC MODE", { x, ay, 250, 160 });
        choice ("s_oscmode", x + 10, ay + 18, 112, "MODE");
        choice ("s_wtbank", x + 128, ay + 18, 112, "WT BANK");
        knob ("s_wtpos", x + 35, ay + 66, KS::Silver, 40, "WT POS", 58);
        knob ("s_fm", x + 93, ay + 66, KS::Black, 40, "FM", 58);
        knob ("s_ssdetune", x + 151, ay + 66, KS::Black, 40, "SAW DET", 58);
        knob ("s_ssmix", x + 209, ay + 66, KS::Black, 40, "SAW MIX", 58);
        led ("s_sync", x + 10, ay + 130, 80, 20, "SYNC");
    }
    {
        const int x = 914;
        section ("SUB / NOISE", { x, ay, 120, 160 });
        choice ("s_suboct", x + 10, ay + 18, 100, "SUB OCT");
        knob ("s_sub", x + 33, ay + 66, KS::White, 40, "SUB", 54);
        knob ("s_noise", x + 87, ay + 66, KS::Black, 40, "NOISE", 54);
    }
    {
        const int x = 1038;
        section ("VOICE / UNISON", { x, ay, 214, 160 });
        choice ("s_voicemode", x + 10, ay + 18, 194, "VOICE MODE");
        const char* ids[4] = { "s_univoices", "s_unidetune", "s_unispread", "s_unicenter" };
        const char* caps[4] = { "LAYERS", "DETUNE", "SPREAD", "CENTRE" };
        for (int k = 0; k < 4; ++k) knob (ids[k], x + 32 + k * 50, ay + 66, KS::Black, 40, caps[k], 50);
        note ("8 VOICES MAX  |  LAYERS = OSC STACK PER NOTE", { x + 12, ay + 132, 194, 14 });
    }
    {
        const int x = 1256;
        section ("GLIDE", { x, ay, 178, 160 });
        led ("s_glideon", x + 10, ay + 18, 70, 20, "GLIDE");
        led ("s_glidelegato", x + 86, ay + 18, 82, 20, "FINGER");
        knob ("s_glidetime", x + 50, ay + 48, KS::Silver, 40, "TIME", 70);
        knob ("s_gliderange", x + 128, ay + 48, KS::Black, 40, "RANGE", 70);
        choice ("s_glidecurve", x + 10, ay + 112, 76, "CURVE", 20);
        choice ("s_glidemode", x + 92, ay + 112, 76, "MODE", 20);
    }

    const int by = 478;
    {
        const int x = 6;
        section ("FILTER", { x, by, 330, 188 });
        choice ("s_flttype", x + 10, by + 18, 140, "TYPE");
        knob ("s_cutoff", x + 52, by + 66, KS::White, 60, "CUTOFF", 90);
        knob ("s_res", x + 128, by + 82, KS::Silver, 42, "RESO", 56);
        knob ("s_drive", x + 180, by + 82, KS::Black, 42, "DRIVE", 52);
        knob ("s_keytrk", x + 232, by + 82, KS::Black, 42, "KEY TRK", 52);
        knob ("s_fltenv", x + 286, by + 82, KS::Blue, 42, "ENV AMT", 56);
        note ("ENV 2 SHAPES THE CUTOFF", { x + 170, by + 24, 150, 14 });
    }
    {
        const int x = 340;
        section ("ENVELOPES", { x, by, 470, 188 });
        const char* tn[4] = { "AMP", "FILTER", "PITCH", "MOD" };
        for (int t = 0; t < 4; ++t)
        {
            envTab[t] = button (tn[t], x + 10 + t * 56, by + 18, 52, 22, true);
            envTab[t]->setClickingTogglesState (false);
            envTab[t]->onClick = [this, t] { selectEnv (t); };
        }
        envDisp = own (new EnvDisplay (proc.state()));
        envDisp->setBounds (x + 10, by + 48, 222, 128);
        envK[0] = knob ("s_e1a", x + 278, by + 30, KS::Black, 42, "ATTACK", 62);
        envK[1] = knob ("s_e1d", x + 344, by + 30, KS::Black, 42, "DECAY", 62);
        envK[2] = knob ("s_e1s", x + 410, by + 30, KS::Black, 42, "SUSTAIN", 62);
        envK[3] = knob ("s_e1r", x + 278, by + 108, KS::Black, 42, "RELEASE", 62);
        envK[4] = knob ("s_e1x", x + 344, by + 108, KS::Blue, 42, "VELOCITY", 62);
        selectEnv (0);
    }
    {
        const int x = 814;
        section ("CHARACTER", { x, by, 300, 188 });
        const char* ids[6] = { "s_drift", "s_phaserand", "s_evolve", "s_evolverate", "s_bendrange", "s_send" };
        const char* caps[6] = { "DRIFT", "PHASE RND", "EVOLVE", "EVO RATE", "BEND RNG", "SPEC SEND" };
        for (int k = 0; k < 6; ++k) knob (ids[k], x + 50 + (k % 3) * 100, by + 28 + (k / 3) * 80, k == 0 ? KS::Silver : (k == 5 ? KS::Blue : KS::Black), 42, caps[k], 90);
    }
    {
        const int x = 1118;
        section ("ENGINE 9 OUTPUT", { x, by, 316, 188 });
        lever ("s_on", x + 36, by + 26, "ENGINE 9");
        choice ("s_route", x + 80, by + 30, 222, "OUTPUT ROUTING");
        knob ("s_level", x + 112, by + 90, KS::White, 54, "LEVEL", 80);
        knob ("s_pan", x + 214, by + 98, KS::Black, 42, "PAN", 70);
    }
}

void EnginesPage::selectEnv (int e)
{
    static const char* xcap[4] = { "VELOCITY", "VELOCITY", "PITCH AMT", "AMOUNT" };
    static const char* title[4] = { "ENV 1 | AMP", "ENV 2 | FILTER", "ENV 3 | PITCH", "ENV 4 | MOD" };
    const juce::String pre = "s_e" + juce::String (e + 1);
    const char* f[5] = { "a", "d", "s", "r", "x" };
    const char* caps[5] = { "ATTACK", "DECAY", "SUSTAIN", "RELEASE", xcap[e] };
    for (int k = 0; k < 5; ++k) envK[k]->bind (pre + f[k], caps[k]);
    envDisp->setParams ({ pre + "a", pre + "d", pre + "s", pre + "r" }, title[e]);
    for (int t = 0; t < 4; ++t) envTab[t]->setToggleState (t == e, juce::dontSendNotification);
}

// ============================================================================ SPECTRAL
SpectralPage::SpectralPage (StochProcessor& p) : Page (p)
{
    {
        const int x = 6, y = 8;
        section ("CORE", { x, y, 230, 312 });
        lever ("c_on", x + 40, y + 24, "CORE");
        choice ("c_mode", x + 78, y + 26, 140, "MODE");
        choice ("c_route", x + 78, y + 74, 140, "OUTPUT");
        knob ("c_blend", x + 62, y + 136, KS::Silver, 54, "HYBRID BLEND", 100);
        knob ("c_level", x + 166, y + 136, KS::White, 54, "LEVEL", 90);
        choice ("c_poly", x + 14, y + 214, 204, "VOICING");
        note ("Engines feed the core via SPEC SEND. Poly: each held note gets its own resonator bank / harmonic comb.", { x + 14, y + 256, 204, 52 });
    }
    {
        const int x = 240, y = 8;
        section ("RESONATOR", { x, y, 560, 312 });
        choice ("r_model", x + 12, y + 22, 160, "MODEL");
        const char* ids[9] = { "r_decay", "r_damping", "r_inharm", "r_gain", "r_density", "r_spread", "r_excite", "r_stereo", "r_tune" };
        const char* caps[9] = { "DECAY", "DAMPING", "INHARM", "RESONANCE", "MODES", "SPREAD", "EXCITE", "STEREO", "FUNDAMENTAL" };
        for (int k = 0; k < 9; ++k)
        {
            const int c = k < 5 ? k : k - 5, r = k < 5 ? 0 : 1;
            const KS st = k == 0 ? KS::White : (k == 8 ? KS::Silver : KS::Black);
            knob (ids[k], x + 62 + c * 108 + (r ? 54 : 0), y + 82 + r * 104, st, 50, caps[k], 104);
        }
    }
    {
        const int x = 804, y = 8;
        section ("GLOBAL GLIDE", { x, y, 260, 312 });
        led ("gl_on", x + 12, y + 22, 100, 22, "GLIDE");
        led ("gl_legato", x + 120, y + 22, 126, 22, "LEGATO ONLY");
        knob ("gl_time", x + 70, y + 66, KS::Silver, 54, "TIME", 100);
        knob ("gl_range", x + 190, y + 66, KS::Black, 54, "RANGE", 100);
        choice ("gl_curve", x + 12, y + 160, 112, "CURVE");
        choice ("gl_mode", x + 134, y + 160, 112, "MODE");
        note ("Coordinates pitch of resonator, spectral harmonics and the tonal noise engines (5-8). Engine 9 keeps its own glide.", { x + 14, y + 222, 232, 80 });
    }
    {
        const int x = 1068, y = 8;
        section ("CORE SENDS", { x, y, 366, 312 });
        for (int k = 0; k < 9; ++k)
        {
            const juce::String id = k < 8 ? "n" + juce::String (k + 1) + "_send" : juce::String ("s_send");
            const juce::String cap = k < 8 ? juce::String (stoch::names::noiseEngines[(size_t) k]) : juce::String ("ENGINE 9");
            knob (id, x + 62 + (k % 3) * 121, y + 26 + (k / 3) * 94, KS::Blue, 46, cap, 116);
        }
    }
    {
        const int x = 6, y = 332;
        section ("SPECTRAL", { x, y, 700, 334 });
        led ("sp_freeze", x + 12, y + 22, 110, 24, "FREEZE");
        note ("FFT 2048 | 75 % overlap | processed only when the mode uses it", { x + 136, y + 27, 400, 14 });
        const char* ids[11] = { "sp_morph", "sp_harm", "sp_hspread", "sp_oddeven", "sp_tilt", "sp_density", "sp_tune", "sp_inharm", "sp_random", "sp_blur", "sp_shift" };
        const char* caps[11] = { "MORPH", "HARMONICS", "H SPREAD", "ODD/EVEN", "TILT", "DENSITY", "FUNDAMENTAL", "INHARM", "RANDOM", "BLUR", "SHIFT" };
        for (int k = 0; k < 11; ++k)
        {
            const int c = k < 6 ? k : k - 6, r = k < 6 ? 0 : 1;
            const KS st = k == 0 ? KS::White : (k == 6 ? KS::Silver : KS::Black);
            knob (ids[k], x + 62 + c * 114 + (r ? 57 : 0), y + 70 + r * 120, st, 52, caps[k], 110);
        }
    }
    {
        const int x = 710, y = 332;
        section ("ANALYSER", { x, y, 724, 334 });
        auto* sv = own (new SpectrumView (proc));
        sv->setBounds (x + 10, y + 18, 704, 306);
    }
}

// ============================================================================ FILTER
FilterPage::FilterPage (StochProcessor& p) : Page (p)
{
    for (int f = 0; f < 2; ++f)
    {
        const int x = 6 + f * 716, y = 8;
        const juce::String pre = f == 0 ? "fa_" : "fb_";
        section (f == 0 ? "FILTER A" : "FILTER B", { x, y, 712, 322 });
        lever (pre + "on", x + 42, y + 26, "ON");
        choice (pre + "type", x + 86, y + 30, 170, "TYPE");
        knob (pre + "cutoff", x + 360, y + 24, KS::White, 84, "CUTOFF", 130);
        knob (pre + "res", x + 500, y + 36, KS::Silver, 62, "RESONANCE", 110);
        knob (pre + "drive", x + 620, y + 36, KS::Black, 62, "DRIVE", 100);
        const char* ids[5] = { "keytrk", "envamt", "modamt", "modrate", "stereo" };
        const char* caps[5] = { "KEY TRACK", "ENV AMOUNT", "MOD AMOUNT", "MOD RATE", "STEREO OFFSET" };
        for (int k = 0; k < 5; ++k) knob (pre + ids[k], x + 90 + k * 132, y + 176, k == 1 ? KS::Blue : KS::Black, 50, caps[k], 120);
    }
    {
        section ("RESPONSE", { 6, 342, 860, 324 });
        auto* fr = own (new FilterResponse (proc.state()));
        fr->setBounds (16, 360, 840, 296);
    }
    {
        const int x = 870, y = 342;
        section ("ROUTING", { x, y, 250, 324 });
        choice ("f_routing", x + 16, y + 26, 218, "FILTER ROUTING");
    }
    {
        const int x = 1124, y = 342;
        section ("FILTER ENVELOPE", { x, y, 310, 324 });
        auto* ed = own (new EnvDisplay (proc.state()));
        ed->setParams ({ "fenv_a", "fenv_d", "fenv_s", "fenv_r" }, "GLOBAL FILTER ENV");
        ed->setBounds (x + 10, y + 20, 290, 150);
        const char* ids[4] = { "fenv_a", "fenv_d", "fenv_s", "fenv_r" };
        const char* caps[4] = { "ATTACK", "DECAY", "SUSTAIN", "RELEASE" };
        for (int k = 0; k < 4; ++k) knob (ids[k], x + 44 + k * 74, y + 196, KS::Black, 46, caps[k], 74);
    }
}

void FilterPage::paint (juce::Graphics& g)
{
    Page::paint (g);
    const int x = 886, y = 410;
    const char* lines[4] = {
        "SERIAL     all engines -> A -> B",
        "PARALLEL   A-routed + half of A+B -> A,  B-routed + half -> B",
        "SPLIT      A -> A only,  B -> B only,  A+B -> A then B",
        "DUAL MONO  left channel -> A,  right channel -> B" };
    g.setFont (silkFont (10.0f, false));
    for (int i = 0; i < 4; ++i)
    {
        g.setColour (col::silkDim);
        g.drawFittedText (lines[i], x, y + i * 56, 220, 48, juce::Justification::topLeft, 3);
    }
    g.setColour (col::silk); g.setFont (silkFont (9.5f));
    g.drawFittedText ("Engines choose A+B / A / B / DIRECT with their OUT selector.", x, y + 228, 220, 30, juce::Justification::topLeft, 2);
}

// ============================================================================ MODULATION
void ModulationPage::buildLfo (LfoPanel& P, int x, int y, int count, const juce::String& base, const juce::String& title)
{
    P.count = count; P.prefixBase = base; P.title = title;
    for (int t = 0; t < count; ++t)
    {
        P.tabs[t] = button (juce::String (t + 1), x + 10 + t * 42, y + 20, 38, 22, false);
        P.tabs[t]->onClick = [this, &P, t] { selectLfo (P, t); };
    }
    const juce::String pre = base + "1_";
    P.on   = led (pre + "on", x + 10, y + 52, 70, 22, "ON");
    P.sync = led (pre + "sync", x + 86, y + 52, 70, 22, "SYNC");
    P.bip  = led (pre + "bipolar", x + 162, y + 52, 86, 22, "BIPOLAR");
    P.wave = choice (pre + "wave", x + 10, y + 84, 130, "WAVE");
    P.trig = choice (pre + "trig", x + 148, y + 84, 110, "TRIGGER");
    P.div  = choice (pre + "div", x + 266, y + 84, 90, "DIVISION");
    P.disp = own (new LfoDisplay (proc.state()));
    P.disp->setBounds (x + 10, y + 130, 240, 184);
    const char* f[6] = { "rate", "depth", "phase", "fade", "delay", "offset" };
    const char* c[6] = { "RATE", "DEPTH", "PHASE", "FADE IN", "DELAY", "OFFSET" };
    for (int k = 0; k < 6; ++k)
        P.k[k] = knob (pre + f[k], x + 300 + (k % 3) * 74, y + 136 + (k / 3) * 92, k == 0 ? KS::Silver : KS::Black, 46, c[k], 74);
    selectLfo (P, 0);
}

void ModulationPage::selectLfo (LfoPanel& P, int idx)
{
    const juce::String pre = P.prefixBase + juce::String (idx + 1) + "_";
    P.on->bind (pre + "on"); P.sync->bind (pre + "sync"); P.bip->bind (pre + "bipolar");
    P.wave->bind (pre + "wave"); P.trig->bind (pre + "trig"); P.div->bind (pre + "div");
    const char* f[6] = { "rate", "depth", "phase", "fade", "delay", "offset" };
    for (int k = 0; k < 6; ++k) P.k[k]->bind (pre + f[k]);
    P.disp->setPrefix (pre, P.title + " " + juce::String (idx + 1));
    for (int t = 0; t < P.count; ++t) P.tabs[t]->setToggleState (t == idx, juce::dontSendNotification);
}

void ModulationPage::selectGenv (int e)
{
    const juce::String pre = "g_e" + juce::String (e + 1);
    const char* f[4] = { "a", "d", "s", "r" };
    for (int k = 0; k < 4; ++k) genvK[k]->bind (pre + f[k]);
    genvDisp->setParams ({ pre + "a", pre + "d", pre + "s", pre + "r" }, "G-ENV " + juce::String (e + 1));
    for (int t = 0; t < 4; ++t) genvTab[t]->setToggleState (t == e, juce::dontSendNotification);
}

ModulationPage::ModulationPage (StochProcessor& p) : Page (p)
{
    section ("ENGINE 9 LFOs", { 6, 8, 524, 324 });
    buildLfo (synthLfo, 6, 8, 6, "s_l", "LFO");
    section ("GLOBAL LFOs", { 6, 342, 524, 324 });
    buildLfo (globLfo, 6, 342, 4, "g_l", "G-LFO");

    {
        const int x = 534, y = 8;
        section ("GLOBAL ENVELOPES", { x, y, 296, 324 });
        for (int t = 0; t < 4; ++t)
        {
            genvTab[t] = button (juce::String (t + 1), x + 10 + t * 42, y + 20, 38, 22);
            genvTab[t]->onClick = [this, t] { selectGenv (t); };
        }
        genvDisp = own (new EnvDisplay (proc.state()));
        genvDisp->setBounds (x + 10, y + 52, 276, 150);
        const char* f[4] = { "a", "d", "s", "r" };
        const char* c[4] = { "ATTACK", "DECAY", "SUSTAIN", "RELEASE" };
        for (int k = 0; k < 4; ++k) genvK[k] = knob (juce::String ("g_e1") + f[k], x + 44 + k * 69, y + 222, KS::Black, 44, c[k], 69);
        selectGenv (0);
    }
    {
        const int x = 534, y = 342;
        section ("MACROS", { x, y, 296, 324 });
        for (int m = 0; m < 4; ++m)
            knob ("macro" + juce::String (m + 1), x + 76 + (m % 2) * 144, y + 34 + (m / 2) * 142, KS::Silver, 72, "MACRO " + juce::String (m + 1), 130);
    }
    {
        const int x = 834, y = 8;
        matrixArea = { x, y, 600, 658 };
        section ("MODULATION MATRIX", matrixArea);
        matSel[0] = button ("ENGINE 9", x + 10, y + 20, 96, 24, true);
        matSel[1] = button ("GLOBAL", x + 110, y + 20, 96, 24, true);
        matSel[0]->onClick = [this] { showMatrix (true, matBank); };
        matSel[1]->onClick = [this] { showMatrix (false, matBank); };
        for (int b = 0; b < 4; ++b)
        {
            bankSel[b] = button (juce::String (b * 8 + 1) + "-" + juce::String (b * 8 + 8), x + 280 + b * 78, y + 20, 74, 24);
            bankSel[b]->onClick = [this, b] { showMatrix (matSynth, b); };
        }
        for (int r = 0; r < 8; ++r)
        {
            const int ry = y + 84 + r * 71;
            Row& R = rows[r];
            R.on    = led ("sm1_on", x + 36, ry + 18, 30, 22, "");
            R.src   = choice ("sm1_src", x + 74, ry + 18, 150);
            R.dst   = choice ("sm1_dst", x + 230, ry + 18, 150);
            R.amt   = knob ("sm1_amt", x + 418, ry + 2, KS::Blue, 36, "AMOUNT", 64);
            R.pol   = choice ("sm1_pol", x + 456, ry + 18, 66);
            R.curve = choice ("sm1_curve", x + 526, ry + 18, 66);
        }
        showMatrix (true, 0);
    }
}

void ModulationPage::showMatrix (bool synth, int bank)
{
    matSynth = synth; matBank = bank;
    const juce::String pre = synth ? "sm" : "gm";
    for (int r = 0; r < 8; ++r)
    {
        const juce::String s = pre + juce::String (bank * 8 + r + 1) + "_";
        rows[r].on->bind (s + "on"); rows[r].src->bind (s + "src"); rows[r].dst->bind (s + "dst");
        rows[r].amt->bind (s + "amt", "AMOUNT"); rows[r].pol->bind (s + "pol"); rows[r].curve->bind (s + "curve");
    }
    matSel[0]->setToggleState (synth, juce::dontSendNotification);
    matSel[1]->setToggleState (! synth, juce::dontSendNotification);
    for (int b = 0; b < 4; ++b) bankSel[b]->setToggleState (b == bank, juce::dontSendNotification);
    repaint();
}

void ModulationPage::paint (juce::Graphics& g)
{
    Page::paint (g);
    const int x = matrixArea.getX(), y = matrixArea.getY();
    g.setFont (silkFont (9.5f));
    g.setColour (col::silkDim);
    const int hy = y + 58;
    g.drawText ("#", x + 8, hy, 20, 14, juce::Justification::centred);
    g.drawText ("ON", x + 36, hy, 30, 14, juce::Justification::centred);
    g.drawText ("SOURCE", x + 74, hy, 150, 14, juce::Justification::centredLeft);
    g.drawText ("DESTINATION", x + 230, hy, 150, 14, juce::Justification::centredLeft);
    g.drawText ("POLARITY", x + 456, hy, 66, 14, juce::Justification::centredLeft);
    g.drawText ("CURVE", x + 526, hy, 66, 14, juce::Justification::centredLeft);
    for (int r = 0; r < 8; ++r)
    {
        const int ry = y + 84 + r * 71;
        g.setColour (col::line.withAlpha (0.35f)); g.drawHorizontalLine (ry + 64, (float) x + 8, (float) x + 592);
        g.setColour (col::silk); g.setFont (silkFont (11.0f));
        g.drawText (juce::String (matBank * 8 + r + 1), x + 6, ry + 18, 24, 22, juce::Justification::centred);
    }
}

// ============================================================================ EFFECTS
EffectsPage::EffectsPage (StochProcessor& p) : Page (p)
{
    {
        section ("FX ROUTING / INFINITE TEXTURE", { 6, 8, 1428, 62 });
        choice ("fx_routing", 20, 22, 200, "", 26);
        note ("CHAIN: SATURATION > CHORUS > PHASER > GRANULAR > SPECTRAL FX > [REVERB / DELAY] > SPATIAL", { 236, 30, 520, 14 });
        led ("itx_on", 780, 22, 180, 28, "INFINITE TEXTURE");
        knob ("itx_amount", 1010, 14, KS::Silver, 30, "AMOUNT", 70);
        knob ("itx_evolve", 1080, 14, KS::Black, 30, "EVOLVE", 70);
        note ("Chord > long reverb > modulated delay > spectral freeze (after 1.2 s held)", { 1130, 22, 296, 30 });
    }
    // Row 1
    {
        const int x = 6, y = 82;
        section ("REVERB", { x, y, 470, 290 });
        lever ("rv_on", x + 30, y + 18);
        choice ("rv_algo", x + 62, y + 20, 140, "ALGORITHM");
        choice ("rv_modshape", x + 210, y + 20, 110, "MOD SHAPE");
        led ("rv_freeze", x + 332, y + 33, 66, 22, "FRZ");
        auto* eqb = button ("EQ", x + 404, y + 33, 54, 22, true);
        eqb->setTooltip ("Reverb pre / post 6-band EQ");
        eqb->onClick = [this, eqb] { openCallout (*eqb, std::make_unique<EqPanel> (proc, juce::StringArray { "rpe_", "rqe_" }, juce::StringArray { "PRE-REVERB", "POST-REVERB" })); };
        const char* ids[12] = { "rv_decay", "rv_predelay", "rv_size", "rv_diffusion", "rv_earlylate", "rv_width",
                                "rv_moddepth", "rv_modrate", "rv_duck", "rv_lowcut", "rv_highcut", "rv_mix" };
        const char* caps[12] = { "DECAY", "PRE-DLY", "SIZE", "DIFFUSION", "EARLY/LATE", "WIDTH", "MOD DEPTH", "MOD RATE", "DUCKING", "LOW CUT", "HIGH CUT", "MIX" };
        for (int k = 0; k < 12; ++k)
            knob (ids[k], x + 42 + (k % 6) * 77, y + 84 + (k / 6) * 96, k == 0 ? KS::White : (k == 11 ? KS::Silver : KS::Black), 44, caps[k], 76);
    }
    {
        const int x = 480, y = 82;
        section ("DELAY", { x, y, 560, 290 });
        lever ("dl_on", x + 30, y + 18);
        choice ("dl_algo", x + 62, y + 20, 116, "ALGORITHM");
        choice ("dl_modshape", x + 186, y + 20, 116, "MOD SHAPE");
        choice ("dl_divl", x + 310, y + 20, 70, "DIV L");
        choice ("dl_divr", x + 388, y + 20, 70, "DIV R");
        const char* ids[16] = { "dl_timel", "dl_timer", "dl_fb", "dl_cross", "dl_width", "dl_diffusion", "dl_sat", "dl_mix",
                                "dl_moddepth", "dl_modrate", "dl_wow", "dl_flutter", "dl_duck", "dl_lowcut", "dl_highcut", "" };
        const char* caps[16] = { "TIME L", "TIME R", "FEEDBACK", "CROSS", "WIDTH", "DIFFUSION", "SATURATE", "MIX",
                                 "MOD DEPTH", "MOD RATE", "WOW", "FLUTTER", "DUCKING", "FB LOW CUT", "FB HI CUT", "" };
        for (int k = 0; k < 15; ++k)
            knob (ids[k], x + 40 + (k % 8) * 68, y + 76 + (k / 8) * 92, k == 2 ? KS::White : (k == 7 ? KS::Silver : KS::Black), 40, caps[k], 68);
        led ("dl_sync", x + 474, y + 172, 76, 22, "SYNC");
        led ("dl_freeze", x + 474, y + 200, 76, 22, "FREEZE");
        led ("dl_reverse", x + 474, y + 228, 76, 22, "REVERSE");
        auto* deq = button ("EQ", x + 474, y + 256, 76, 22, true);
        deq->setTooltip ("Delay pre EQ and feedback EQ (shapes every repeat)");
        deq->onClick = [this, deq] { openCallout (*deq, std::make_unique<EqPanel> (proc, juce::StringArray { "dpe_", "dfe_" }, juce::StringArray { "PRE-DELAY", "FEEDBACK" })); };
        note ("10 s max | feedback filtered, saturated and soft-limited", { x + 14, y + 264, 440, 14 });
    }
    {
        const int x = 1044, y = 82;
        section ("CHORUS / ENSEMBLE", { x, y, 390, 290 });
        lever ("ch_on", x + 30, y + 18);
        choice ("ch_mode", x + 62, y + 20, 160, "MODE");
        const char* ids[7] = { "ch_rate", "ch_depth", "ch_delay", "ch_fb", "ch_width", "ch_voices", "ch_mix" };
        const char* caps[7] = { "RATE", "DEPTH", "DELAY", "FEEDBACK", "WIDTH", "VOICES", "MIX" };
        for (int k = 0; k < 7; ++k) knob (ids[k], x + 52 + (k % 4) * 94, y + 84 + (k / 4) * 96, k == 6 ? KS::Silver : KS::Black, 46, caps[k], 90);
    }
    // Row 2
    const int y2 = 384;
    {
        const int x = 6;
        section ("PHASER / FLANGER", { x, y2, 300, 282 });
        lever ("ph_on", x + 30, y2 + 18);
        choice ("ph_mode", x + 62, y2 + 20, 140, "MODE");
        const char* ids[7] = { "ph_rate", "ph_depth", "ph_fb", "ph_stages", "ph_center", "ph_stereo", "ph_mix" };
        const char* caps[7] = { "RATE", "DEPTH", "FEEDBACK", "STAGES", "CENTRE", "STEREO", "MIX" };
        for (int k = 0; k < 7; ++k) knob (ids[k], x + 40 + (k % 4) * 72, y2 + 84 + (k / 4) * 94, k == 6 ? KS::Silver : KS::Black, 42, caps[k], 72);
    }
    {
        const int x = 310;
        section ("SATURATION", { x, y2, 290, 282 });
        lever ("sa_on", x + 30, y2 + 18);
        choice ("sa_mode", x + 62, y2 + 20, 110, "MODE");
        choice ("sa_quality", x + 180, y2 + 20, 96, "OVERSAMPLE");
        knob ("sa_drive", x + 62, y2 + 84, KS::White, 56, "DRIVE", 90);
        knob ("sa_tone", x + 150, y2 + 90, KS::Black, 42, "TONE", 76);
        knob ("sa_bias", x + 230, y2 + 90, KS::Black, 42, "BIAS", 76);
        knob ("sa_mix", x + 100, y2 + 184, KS::Silver, 42, "MIX", 76);
        knob ("sa_out", x + 190, y2 + 184, KS::Black, 42, "OUTPUT", 76);
    }
    {
        const int x = 604;
        section ("GRANULAR", { x, y2, 330, 282 });
        lever ("gr_on", x + 30, y2 + 18);
        led ("gr_freeze", x + 70, y2 + 33, 100, 22, "FREEZE");
        const char* ids[8] = { "gr_size", "gr_density", "gr_pos", "gr_pitch", "gr_random", "gr_spread", "gr_fb", "gr_mix" };
        const char* caps[8] = { "SIZE", "DENSITY", "POSITION", "PITCH", "RANDOM", "SPREAD", "FEEDBACK", "MIX" };
        for (int k = 0; k < 8; ++k) knob (ids[k], x + 44 + (k % 4) * 80, y2 + 84 + (k / 4) * 94, k == 7 ? KS::Silver : (k == 3 ? KS::Silver : KS::Black), 42, caps[k], 78);
    }
    {
        const int x = 938;
        section ("SPECTRAL FX", { x, y2, 250, 282 });
        lever ("sx_on", x + 30, y2 + 18);
        led ("sx_freeze", x + 70, y2 + 33, 84, 22, "FREEZE");
        led ("sx_align", x + 160, y2 + 33, 80, 22, "ALIGN");
        const char* ids[6] = { "sx_shift", "sx_blur", "sx_fb", "sx_morph", "sx_fshift", "sx_mix" };
        const char* caps[6] = { "SHIFT", "BLUR", "FEEDBACK", "MORPH", "FREQ SHIFT", "MIX" };
        for (int k = 0; k < 6; ++k) knob (ids[k], x + 44 + (k % 3) * 80, y2 + 84 + (k / 3) * 94, k == 5 ? KS::Silver : KS::Black, 42, caps[k], 78);
    }
    {
        const int x = 1192;
        section ("SPATIAL", { x, y2, 242, 282 });
        lever ("spa_on", x + 30, y2 + 18);
        const char* ids[6] = { "spa_width", "spa_ms", "spa_rot", "spa_move", "spa_monobass", "spa_balance" };
        const char* caps[6] = { "WIDTH", "MID/SIDE", "ROTATION", "MOVEMENT", "MONO BASS", "BALANCE" };
        for (int k = 0; k < 6; ++k) knob (ids[k], x + 42 + (k % 3) * 78, y2 + 84 + (k / 3) * 94, k == 0 ? KS::White : KS::Black, 42, caps[k], 76);
    }
}

// ============================================================================ BOTTOM BAR
BottomBar::BottomBar (StochProcessor& p) : Page (p)
{
    {
        const int x = 6, y = 10;
        section ("ARPEGGIATOR", { x, y, 270, 180 });
        lever ("ar_on", x + 30, y + 16);
        led ("ar_latch", x + 62, y + 16, 90, 20, "LATCH");
        led ("ar_midiout", x + 158, y + 16, 100, 20, "MIDI OUT");
        choice ("ar_mode", x + 62, y + 42, 96, "MODE", 20);
        choice ("ar_div", x + 164, y + 42, 94, "RATE", 20);
        const char* ids[4] = { "ar_oct", "ar_gate", "ar_swing", "ar_vel" };
        const char* caps[4] = { "OCTAVES", "GATE", "SWING", "VELOCITY" };
        for (int k = 0; k < 4; ++k) knob (ids[k], x + 38 + k * 64, y + 104, KS::Black, 36, caps[k], 64);
    }
    {
        const int x = 280, y = 10;
        section ("STEP SEQUENCER", { x, y, 640, 180 });
        lever ("sq_on", x + 30, y + 16);
        const char* ln[5] = { "NOTE", "VEL", "PROB", "RATCH", "MOD" };
        for (int l = 0; l < 5; ++l)
        {
            lanes[l] = button (ln[l], x + 62 + l * 48, y + 16, 45, 20, true);
            lanes[l]->onClick = [this, l] { selectLane (l); };
        }
        choice ("sq_div", x + 302, y + 16, 62, "", 20);
        auto* rnd = button ("RANDOM", x + 368, y + 16, 58, 20);
        rnd->setTooltip ("Randomise notes, velocities and on/off states of the visible 16 steps");
        rnd->onClick = [this]
        {
            juce::Random r;
            auto& st = proc.state();
            static const int scale[7] = { 0, 2, 3, 5, 7, 10, 12 };
            for (int s = 1; s <= 16; ++s)
            {
                const juce::String pre = "sq" + juce::String (page * 16 + s) + "_";
                if (auto* q = st.getParameter (pre + "note")) q->setValueNotifyingHost (q->convertTo0to1 ((float) scale[r.nextInt (7)] - (r.nextFloat() < 0.2f ? 12.0f : 0.0f)));
                if (auto* q = st.getParameter (pre + "vel")) q->setValueNotifyingHost (0.5f + 0.5f * r.nextFloat());
                if (auto* q = st.getParameter (pre + "on")) q->setValueNotifyingHost (r.nextFloat() < 0.75f ? 1.0f : 0.0f);
            }
        };
        pages[0] = button ("1-16", x + 430, y + 16, 46, 20, true);
        pages[1] = button ("17-32", x + 480, y + 16, 54, 20, true);
        pages[0]->onClick = [this] { selectPage (0); };
        pages[1]->onClick = [this] { selectPage (1); };
        for (int s = 0; s < 16; ++s)
        {
            const int sx = x + 62 + s * 30;
            stepOn[s] = led ("sq" + juce::String (s + 1) + "_on", sx, y + 44, 27, 16, "");
            bars[s] = own (new StepBar (proc, s));
            bars[s]->setBounds (sx, y + 64, 27, 92);
            stepSlide[s] = led ("sq" + juce::String (s + 1) + "_slide", sx, y + 158, 27, 14, "");
        }
        note ("SLIDE", { x + 14, y + 158, 44, 12 });
        knob ("sq_len", x + 570, y + 8, KS::Black, 26, "LENGTH", 44);
        knob ("sq_root", x + 614, y + 8, KS::Silver, 26, "ROOT", 44);
        knob ("sq_gate", x + 570, y + 56, KS::Black, 26, "GATE", 44);
        knob ("sq_swing", x + 614, y + 56, KS::Black, 26, "SWING", 44);
        patternBox = own (new juce::ComboBox());
        patternBox->setBounds (x + 548, y + 112, 88, 20);
        patternBox->setTooltip ("Pattern bank (64 slots, saved with the project and presets). * = stored");
        patternBox->onChange = [this]
        {
            const int slot = patternBox->getSelectedId() - 1;
            if (slot < 0) return;
            auto& pm = proc.presets();
            if (pm.patternStored (slot)) pm.loadPattern (slot); else pm.setCurrentPattern (slot);
        };
        auto* store = button ("STORE", x + 548, y + 136, 88, 22);
        store->setTooltip ("Store the current 32 steps + length into the selected pattern slot");
        store->onClick = [this] { proc.presets().storePattern (proc.presets().currentPattern()); refreshPatterns(); };
        selectLane (0);
        selectPage (0);
        refreshPatterns();
    }
    {
        const int x = 924, y = 10;
        section ("PULSE ENGINE", { x, y, 288, 180 });
        lever ("pu_on", x + 30, y + 16);
        choice ("pu_mode", x + 62, y + 16, 104, "MODE", 20);
        choice ("pu_wave", x + 172, y + 16, 104, "WAVE", 20);
        choice ("pu_div", x + 62, y + 54, 66, "DIV", 20);
        choice ("pu_dest2", x + 134, y + 54, 96, "EXTRA DEST", 20);
        auto* shp = button ("SHAPE", x + 234, y + 67, 46, 20);
        shp->setTooltip ("Edit the 16-step Custom pulse shape");
        shp->onClick = [this, shp] { openCallout (*shp, std::make_unique<PulseShapePanel> (proc)); };
        led ("pu_sync", x + 8, y + 72, 50, 20, "SYNC");
        const char* ids[6] = { "pu_rate", "pu_depth", "pu_gate", "pu_swing", "pu_phase", "pu_stereo" };
        const char* caps[6] = { "RATE", "DEPTH", "GATE", "SWING", "PHASE", "STEREO" };
        for (int k = 0; k < 6; ++k) knob (ids[k], x + 28 + k * 46, y + 112, k == 1 ? KS::White : KS::Black, 30, caps[k], 46);
    }
    {
        const int x = 1216, y = 10;
        section ("MASTER", { x, y, 218, 180 });
        knob ("m_volume", x + 44, y + 14, KS::Silver, 58, "VOLUME", 84);
        knob ("m_output", x + 44, y + 102, KS::Black, 36, "OUTPUT", 80);
        auto* meter = own (new LevelMeter (proc));
        meter->setBounds (x + 92, y + 16, 30, 156);
        auto* status = own (new StatusDisplay (proc));
        status->setBounds (x + 128, y + 16, 82, 62);
        led ("m_clipguard", x + 128, y + 84, 82, 20, "CLIP GUARD");
        led ("m_mpe", x + 128, y + 108, 82, 20, "MPE");
        auto* panic = button ("PANIC", x + 128, y + 136, 82, 30);
        panic->setTooltip ("All notes off, clear reverb / delay / spectral buffers");
        panic->onClick = [this] { proc.requestPanic(); };
    }
}

void BottomBar::selectLane (int l)
{
    static const char* f[5] = { "note", "vel", "prob", "ratchet", "mod" };
    lane = l;
    for (int s = 0; s < 16; ++s) bars[s]->bind ("sq" + juce::String (page * 16 + s + 1) + "_" + f[l], l == 0);
    for (int k = 0; k < 5; ++k) lanes[k]->setToggleState (k == l, juce::dontSendNotification);
}

void BottomBar::selectPage (int pg)
{
    page = pg;
    for (int s = 0; s < 16; ++s)
    {
        const juce::String id = "sq" + juce::String (pg * 16 + s + 1) + "_";
        stepOn[s]->bind (id + "on"); stepSlide[s]->bind (id + "slide");
        bars[s]->setStep (pg * 16 + s);
    }
    selectLane (lane);
    for (int k = 0; k < 2; ++k) pages[k]->setToggleState (k == pg, juce::dontSendNotification);
}

void BottomBar::refreshPatterns()
{
    auto& pm = proc.presets();
    patternBox->clear (juce::dontSendNotification);
    for (int i = 0; i < PresetManager::kPatterns; ++i) patternBox->addItem ("PAT " + juce::String (i + 1) + (pm.patternStored (i) ? " *" : ""), i + 1);
    patternBox->setSelectedId (pm.currentPattern() + 1, juce::dontSendNotification);
}

// ============================================================================ pop-up editors
void openCallout (juce::Component& anchor, std::unique_ptr<juce::Component> content)
{
    juce::Component* parent = &anchor;
    while (parent->getParentComponent() != nullptr && parent->getParentComponent()->getParentComponent() != nullptr)
        parent = parent->getParentComponent();     // the scaled editor content
    const auto area = parent->getLocalArea (&anchor, anchor.getLocalBounds());
    juce::CallOutBox::launchAsynchronously (std::move (content), area, parent);
}

EqPanel::EqPanel (StochProcessor& p, juce::StringArray prefixes, juce::StringArray titles) : Page (p), pre (prefixes), ttl (titles)
{
    setSize (780, 300);
    section ("PARAMETRIC EQ", { 6, 10, 768, 284 });
    for (int t = 0; t < 2; ++t)
    {
        tabs[t] = button (ttl[t], 16 + t * 130, 24, 124, 24, true);
        tabs[t]->onClick = [this, t] { select (t); };
    }
    on = led (pre[0] + "on", 280, 24, 70, 24, "ON");
    resp = own (new EqResponse (proc));
    resp->setBounds (16, 58, 334, 226);
    const char* f[15] = { "lc", "lsf", "lsg", "lmf", "lmg", "lmq", "mf", "mg", "mq", "hmf", "hmg", "hmq", "hsf", "hsg", "hc" };
    const char* c[15] = { "LOW CUT", "LS FREQ", "LS GAIN", "LM FREQ", "LM GAIN", "LM Q", "MID FREQ", "MID GAIN", "MID Q", "HM FREQ", "HM GAIN", "HM Q", "HS FREQ", "HS GAIN", "HIGH CUT" };
    // columns: cut | shelf | low-mid | mid | high-mid | shelf | cut
    const int colX[7] = { 388, 444, 500, 556, 612, 668, 724 };
    const int map[15][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 2, 0 }, { 2, 1 }, { 2, 2 }, { 3, 0 }, { 3, 1 }, { 3, 2 }, { 4, 0 }, { 4, 1 }, { 4, 2 }, { 5, 0 }, { 5, 1 }, { 6, 0 } };
    for (int i = 0; i < 15; ++i)
        k[i] = knob (pre[0] + f[i], colX[map[i][0]], 28 + map[i][1] * 86, map[i][1] == 1 ? KS::White : (map[i][1] == 2 ? KS::Black : KS::Silver), 36, c[i], 56);
    select (0);
}

void EqPanel::select (int t)
{
    const char* f[15] = { "lc", "lsf", "lsg", "lmf", "lmg", "lmq", "mf", "mg", "mq", "hmf", "hmg", "hmq", "hsf", "hsg", "hc" };
    on->bind (pre[t] + "on");
    for (int i = 0; i < 15; ++i) k[i]->bind (pre[t] + f[i]);
    resp->setPrefix (pre[t], ttl[t]);
    for (int i = 0; i < 2; ++i) tabs[i]->setToggleState (i == t, juce::dontSendNotification);
}

PulseShapePanel::PulseShapePanel (StochProcessor& p) : Page (p)
{
    setSize (560, 190);
    section ("PULSE CUSTOM SHAPE  (WAVE = CUSTOM: ONE STEP PER PULSE)", { 6, 10, 548, 174 });
    for (int s = 0; s < 16; ++s)
    {
        auto* b = own (new StepBar (proc, -1));
        b->bind ("pu_c" + juce::String (s + 1), false);
        b->setBounds (20 + s * 33, 30, 30, 140);
    }
}
} // namespace stochui
