#include "Widgets.h"
#include "plugin/PluginProcessor.h"
#include "core/Modulators.h"
#include "core/Params.h"
#include "core/Effects.h"
#include <complex>

namespace stochui
{
namespace
{
juce::String tipFor (const juce::String& id, juce::RangedAudioParameter* p)
{
    juce::String t = p ? p->getName (64) : id;
    const int i = stoch::findParam (id.toStdString());
    if (i >= 0 && ! stoch::paramDefs()[(size_t) i].tip.empty()) t << " - " << stoch::paramDefs()[(size_t) i].tip;
    return t;
}
} // namespace

// ============================================================================ StochKnob
StochKnob::StochKnob (StochProcessor& p, const juce::String& paramId, KnobStyle style, int size, const juce::String& cap)
    : proc (p), knobSize (size)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.22f, juce::MathConstants<float>::pi * 2.78f, true);
    slider.setMouseDragSensitivity (220);
    slider.setVelocityBasedMode (false);
    slider.getProperties().set ("style", (int) style);
    slider.addListener (this);
    addAndMakeVisible (slider);
    bind (paramId, cap);
    startTimerHz (8);
}

StochKnob::~StochKnob() { slider.removeListener (this); }

void StochKnob::bind (const juce::String& paramId, const juce::String& cap)
{
    att.reset();
    id = paramId;
    auto* p = proc.state().getParameter (paramId);
    jassert (p != nullptr);
    if (cap.isNotEmpty()) caption = cap;
    else if (p && caption.isEmpty()) caption = p->getName (24).toUpperCase();
    if (p)
    {
        att = std::make_unique<APVTS::SliderAttachment> (proc.state(), paramId, slider);
        slider.setDoubleClickReturnValue (true, p->convertFrom0to1 (p->getDefaultValue()));
        slider.setTooltip (tipFor (paramId, p) + "\nDouble-click: default  |  Right-click: MIDI learn");
    }
    paramIndex = stoch::findParam (paramId.toStdString());
    repaint();
}

void StochKnob::resized()
{
    const int w = getWidth();
    slider.setBounds ((w - knobSize) / 2, 0, knobSize, knobSize);
}

void StochKnob::timerCallback()
{
    const bool nowLearning = proc.learnTarget() == paramIndex && paramIndex >= 0;
    if (nowLearning != learning || nowLearning || showValueUntil != 0) { learning = nowLearning; repaint(); }
    if (showValueUntil != 0 && juce::Time::getMillisecondCounter() > showValueUntil) { showValueUntil = 0; repaint(); }
}

void StochKnob::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().withTrimmedTop (knobSize + 1);
    const bool showValue = hover || slider.isMouseButtonDown() || showValueUntil != 0;
    if (learning)
    {
        const bool blink = (juce::Time::getMillisecondCounter() / 300) % 2 == 0;
        g.setColour (blink ? col::danger : col::silkDim);
        g.setFont (silkFont (10.0f)); g.drawFittedText ("LEARN", r, juce::Justification::centredTop, 1);
        return;
    }
    if (showValue)
    {
        g.setColour (col::displayTxt);
        g.setFont (silkFont (10.5f, false));
        g.drawFittedText (slider.getTextFromValue (slider.getValue()), r, juce::Justification::centredTop, 1, 0.8f);
    }
    else
    {
        g.setColour (col::silk);
        g.setFont (silkFont (knobSize >= 52 ? 10.5f : 9.5f));
        g.drawFittedText (caption, r, juce::Justification::centredTop, 1, 0.7f);
    }
    if (paramIndex >= 0)
        if (const int cc = proc.ccForParam (paramIndex); cc >= 0)
        {
            g.setColour (col::accent.withAlpha (0.8f)); g.setFont (silkFont (8.0f, false));
            g.drawText ("CC" + juce::String (cc), getLocalBounds().removeFromTop (10), juce::Justification::topRight);
        }
}

void StochKnob::KnobSlider::mouseDown (const juce::MouseEvent& e)
{
    if (! e.mods.isPopupMenu()) { juce::Slider::mouseDown (e); return; }
    auto& pr = owner.proc;
    const int pi = owner.paramIndex;
    juce::PopupMenu m;
    const int cc = pr.ccForParam (pi);
    m.addSectionHeader (owner.caption);
    m.addItem (1, "MIDI Learn");
    m.addItem (2, cc >= 0 ? "Clear MIDI mapping (CC " + juce::String (cc) + ")" : "Clear MIDI mapping", cc >= 0);
    m.addItem (3, "Reset to default");
    juce::Component::SafePointer<StochKnob> safe (&owner);
    m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this), [safe, pi] (int r)
    {
        if (! safe) return;
        auto& p = safe->proc;
        if (r == 1) p.armMidiLearn (pi);
        if (r == 2) p.clearMidiLearn (pi);
        if (r == 3) if (auto* prm = p.state().getParameter (safe->id)) prm->setValueNotifyingHost (prm->getDefaultValue());
        safe->repaint();
    });
}

// ============================================================================ StochSwitch
StochSwitch::StochSwitch (StochProcessor& p, const juce::String& paramId, Kind k, const juce::String& cap)
    : proc (p), kind (k), caption (cap)
{
    btn.getProperties().set ("style", k == Kind::Lever ? "lever" : "led");
    if (k == Kind::Led) btn.setButtonText (cap);
    addAndMakeVisible (btn);
    bind (paramId);
}

void StochSwitch::bind (const juce::String& paramId)
{
    att.reset();
    if (auto* p = proc.state().getParameter (paramId))
    {
        att = std::make_unique<APVTS::ButtonAttachment> (proc.state(), paramId, btn);
        btn.setTooltip (tipFor (paramId, p));
    }
}

void StochSwitch::resized()
{
    if (kind == Kind::Lever) btn.setBounds (getLocalBounds().withTrimmedBottom (caption.isEmpty() ? 0 : 13));
    else btn.setBounds (getLocalBounds());
}

void StochSwitch::paint (juce::Graphics& g)
{
    if (kind == Kind::Lever && caption.isNotEmpty())
    {
        g.setColour (col::silk); g.setFont (silkFont (9.5f));
        g.drawFittedText (caption, getLocalBounds().removeFromBottom (12), juce::Justification::centred, 1, 0.7f);
    }
}

// ============================================================================ StochChoice
StochChoice::StochChoice (StochProcessor& p, const juce::String& paramId, const juce::String& cap) : proc (p), caption (cap)
{
    addAndMakeVisible (combo);
    bind (paramId);
}

void StochChoice::bind (const juce::String& paramId)
{
    att.reset();
    combo.clear (juce::dontSendNotification);
    if (auto* c = dynamic_cast<juce::AudioParameterChoice*> (proc.state().getParameter (paramId)))
    {
        combo.addItemList (c->choices, 1);
        att = std::make_unique<APVTS::ComboBoxAttachment> (proc.state(), paramId, combo);
        combo.setTooltip (tipFor (paramId, c));
    }
    else jassertfalse;
}

void StochChoice::resized()
{
    auto r = getLocalBounds();
    if (caption.isNotEmpty()) r.removeFromTop (13);
    combo.setBounds (r);
}

void StochChoice::paint (juce::Graphics& g)
{
    if (caption.isEmpty()) return;
    g.setColour (col::silkDim); g.setFont (silkFont (9.0f));
    g.drawText (caption, getLocalBounds().removeFromTop (12), juce::Justification::centredLeft);
}

// ============================================================================ displays
void TimedDisplay::paintFrame (juce::Graphics& g, juce::Rectangle<float>& r)
{
    r = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (col::display); g.fillRoundedRectangle (r, 4.0f);
    juce::ColourGradient inner (juce::Colours::black.withAlpha (0.7f), 0, r.getY(), juce::Colours::transparentBlack, 0, r.getY() + 10, false);
    g.setGradientFill (inner); g.fillRoundedRectangle (r, 4.0f);
    g.setColour (juce::Colour (0xff3a3b3f)); g.drawRoundedRectangle (r, 4.0f, 1.0f);
    // faint grid
    g.setColour (col::accent.withAlpha (0.06f));
    for (int i = 1; i < 8; ++i) { const float x = r.getX() + r.getWidth() * (float) i / 8.0f; g.drawVerticalLine ((int) x, r.getY() + 2, r.getBottom() - 2); }
    for (int i = 1; i < 4; ++i) { const float y = r.getY() + r.getHeight() * (float) i / 4.0f; g.drawHorizontalLine ((int) y, r.getX() + 2, r.getRight() - 2); }
    r = r.reduced (6.0f, 5.0f);
}

static float rawVal (APVTS& s, const juce::String& id)
{
    if (auto* v = s.getRawParameterValue (id)) return v->load();
    return 0.0f;
}

void EnvDisplay::paint (juce::Graphics& g)
{
    juce::Rectangle<float> r; paintFrame (g, r);
    if (ids.size() < 4) return;
    const float a = rawVal (state, ids[0]), d = rawVal (state, ids[1]), s = rawVal (state, ids[2]), rel = rawVal (state, ids[3]);
    auto t = [] (float sec) { return std::sqrt (std::max (0.0005f, sec)); };
    const float ta = t (a), td = t (d), tr = t (rel), hold = 0.6f;
    const float total = ta + td + hold + tr;
    const float W = r.getWidth(), H = r.getHeight() - 10.0f;
    auto X = [&] (float tt) { return r.getX() + tt / total * W; };
    auto Y = [&] (float v) { return r.getY() + 10.0f + (1.0f - v) * H; };
    juce::Path p; p.startNewSubPath (X (0), Y (0));
    p.lineTo (X (ta), Y (1));
    const int steps = 24;
    for (int i = 1; i <= steps; ++i) { const float u = (float) i / steps; p.lineTo (X (ta + td * u), Y (s + (1.0f - s) * std::exp (-4.6f * u))); }
    p.lineTo (X (ta + td + hold), Y (s));
    for (int i = 1; i <= steps; ++i) { const float u = (float) i / steps; p.lineTo (X (ta + td + hold + tr * u), Y (s * std::exp (-6.9f * u))); }
    juce::Path fill (p); fill.lineTo (X (total), Y (0)); fill.closeSubPath();
    g.setGradientFill (juce::ColourGradient (col::accent.withAlpha (0.30f), 0, r.getY(), col::accent.withAlpha (0.02f), 0, r.getBottom(), false));
    g.fillPath (fill);
    g.setColour (col::accent); g.strokePath (p, juce::PathStrokeType (1.6f));
    g.setColour (col::silkDim); g.setFont (silkFont (9.0f));
    g.drawText (label, r.removeFromTop (10), juce::Justification::topLeft);
}

void LfoDisplay::paint (juce::Graphics& g)
{
    juce::Rectangle<float> r; paintFrame (g, r);
    const int wave = (int) rawVal (state, prefix + "wave");
    const float phase = rawVal (state, prefix + "phase"), depth = rawVal (state, prefix + "depth"), off = rawVal (state, prefix + "offset");
    const bool bip = rawVal (state, prefix + "bipolar") > 0.5f, on = rawVal (state, prefix + "on") > 0.5f;
    float userPts[stoch::kUserPoints];
    for (int k = 0; k < stoch::kUserPoints; ++k) userPts[k] = rawVal (state, prefix + "u" + juce::String (k + 1));
    if (wave == 9)
    {
        g.setColour (col::accent.withAlpha (0.25f));
        for (int k = 0; k < stoch::kUserPoints * 2; ++k)
        {
            const float px = r.getX() + r.getWidth() * (float) k / (float) (stoch::kUserPoints * 2);
            const float py = r.getCentreY() - userPts[k % stoch::kUserPoints] * r.getHeight() * 0.42f;
            g.fillEllipse (px - 2.5f, py - 2.5f, 5.0f, 5.0f);
        }
    }
    juce::Path p;
    const int N = 200;
    for (int i = 0; i <= N; ++i)
    {
        const float x = (float) i / N * 2.0f; // two cycles
        float ph = x + phase; ph -= std::floor (ph);
        float v = wave == 9 ? stoch::Lfo::userShape (userPts, ph) : stoch::Lfo::preview (wave, ph);
        if (! bip) v = 0.5f * (v + 1.0f);
        v = juce::jlimit (-1.0f, 1.0f, v * depth + off);
        const float px = r.getX() + r.getWidth() * (float) i / N, py = r.getCentreY() - v * r.getHeight() * 0.42f;
        if (i == 0) p.startNewSubPath (px, py); else p.lineTo (px, py);
    }
    g.setColour (col::line.withAlpha (0.5f)); g.drawHorizontalLine ((int) r.getCentreY(), r.getX(), r.getRight());
    g.setColour (on ? col::accent : col::silkDim.withAlpha (0.6f)); g.strokePath (p, juce::PathStrokeType (1.6f));
    g.setColour (col::silkDim); g.setFont (silkFont (9.0f));
    g.drawText (label + (on ? "" : "  (OFF)") + (wave == 9 ? "   DRAW TO EDIT" : ""), r.toNearestInt(), juce::Justification::topLeft);
}

void LfoDisplay::edit (const juce::MouseEvent& e, bool start)
{
    if ((int) rawVal (state, prefix + "wave") != 9) return;
    auto r = getLocalBounds().toFloat().reduced (6.5f, 5.5f);
    const float half = r.getWidth() * 0.5f;
    const float x = std::fmod (juce::jmax (0.0f, (float) e.x - r.getX()), half);
    const int idx = juce::jlimit (0, stoch::kUserPoints - 1, (int) (x / half * (float) stoch::kUserPoints + 0.5f) % stoch::kUserPoints);
    const float v = juce::jlimit (-1.0f, 1.0f, (r.getCentreY() - (float) e.y) / (r.getHeight() * 0.42f));
    if (auto* p = state.getParameter (prefix + "u" + juce::String (idx + 1)))
    {
        if (start || idx != lastPoint) { if (lastPoint >= 0 && ! start) if (auto* q = state.getParameter (prefix + "u" + juce::String (lastPoint + 1))) q->endChangeGesture(); p->beginChangeGesture(); }
        p->setValueNotifyingHost (p->convertTo0to1 (v));
        lastPoint = idx;
    }
    repaint();
}

void LfoDisplay::mouseUp (const juce::MouseEvent&)
{
    if (lastPoint >= 0) if (auto* q = state.getParameter (prefix + "u" + juce::String (lastPoint + 1))) q->endChangeGesture();
    lastPoint = -1;
}

void EqResponse::paint (juce::Graphics& g)
{
    juce::Rectangle<float> r; paintFrame (g, r);
    float blk[stoch::EQ::Count];
    static const char* f[stoch::EQ::Count] = { "on", "lc", "lsf", "lsg", "lmf", "lmg", "lmq", "mf", "mg", "mq", "hmf", "hmg", "hmq", "hsf", "hsg", "hc" };
    for (int i = 0; i < stoch::EQ::Count; ++i) blk[i] = rawVal (proc.state(), prefix + f[i]);
    const float sr = (float) std::max (44100.0, proc.engine().sampleRate());
    auto yOf = [&] (float db) { return juce::jmap (juce::jlimit (-24.0f, 24.0f, db), 24.0f, -24.0f, r.getY(), r.getBottom()); };
    g.setColour (col::line.withAlpha (0.5f)); g.drawHorizontalLine ((int) yOf (0), r.getX(), r.getRight());
    juce::Path p; const int N = 220;
    for (int i = 0; i <= N; ++i)
    {
        const float hz = 20.0f * std::pow (1000.0f, (float) i / N);
        const float x = r.getX() + r.getWidth() * (float) i / N, y = yOf (stoch::ParamEq::responseDb (blk, sr, hz));
        if (i == 0) p.startNewSubPath (x, y); else p.lineTo (x, y);
    }
    g.setColour (blk[0] > 0.5f ? col::accent : col::silkDim.withAlpha (0.5f)); g.strokePath (p, juce::PathStrokeType (2.0f));
    g.setColour (col::silkDim); g.setFont (silkFont (9.0f, false));
    g.drawText (title + (blk[0] > 0.5f ? "" : "  (OFF)") + "   +/-24 dB", r.toNearestInt(), juce::Justification::topLeft);
}

float FilterResponse::magnitude (const juce::String& pre, float f) const
{
    using C = std::complex<float>;
    const int type = (int) rawVal (state, pre + "type");
    const float fc = rawVal (state, pre + "cutoff"), res = rawVal (state, pre + "res");
    const C s (0.0f, f / std::max (fc, 1.0f));
    const float k = 2.0f - 1.98f * res;
    auto lp2 = [&] (float kk) { return C (1.0f) / (s * s + kk * s + C (1.0f)); };
    switch (type)
    {
        case 0: return std::abs (lp2 (k));
        case 1: return std::abs (s * s / (s * s + k * s + C (1.0f)));
        case 2: return std::abs (s / (s * s + k * s + C (1.0f)));
        case 3: return std::abs ((s * s + C (1.0f)) / (s * s + k * s + C (1.0f)));
        case 4: return std::abs (lp2 (2.0f - 1.98f * res * 0.8f) * lp2 (2.0f - 1.98f * res * 0.3f));
        case 5: { const float kk = 3.95f * res; const C one (1.0f); const C d = (one + s) * (one + s) * (one + s) * (one + s) + C (kk); return std::abs (C (1.0f + 0.35f * kk) / d); }
        case 6: { const float fb = 0.98f * res; const float w = juce::MathConstants<float>::twoPi * f / std::max (fc, 1.0f); return 0.6f * std::abs (C (1.0f) + std::polar (1.0f, -w) / (C (1.0f) - fb * std::polar (1.0f, -w))); }
        default:
        {
            static const float F[5][3] = { { 800, 1150, 2900 }, { 400, 1600, 2700 }, { 270, 2140, 2950 }, { 450, 800, 2830 }, { 325, 700, 2530 } };
            const float t = juce::jlimit (0.0f, 0.999f, (std::log2 (juce::jlimit (20.0f, 20000.0f, fc)) - std::log2 (20.0f)) / 10.0f) * 4.0f;
            const int i = (int) t; const float fr = t - (float) i;
            float m = 0; const float gains[3] = { 1.0f, 0.7f, 0.45f };
            for (int b = 0; b < 3; ++b)
            {
                const float ff = juce::jmap (fr, F[i][b], F[std::min (4, i + 1)][b]);
                const float kk = 2.0f - 1.98f * (0.6f + 0.38f * res);
                const C ss (0.0f, f / ff);
                m += gains[b] * std::abs (ss / (ss * ss + kk * ss + C (1.0f)));
            }
            return m * 1.4f;
        }
    }
}

void FilterResponse::paint (juce::Graphics& g)
{
    juce::Rectangle<float> r; paintFrame (g, r);
    const float dbTop = 24.0f, dbBot = -48.0f;
    auto yOf = [&] (float mag) { const float db = juce::jlimit (dbBot, dbTop, 20.0f * std::log10 (std::max (1e-5f, mag))); return juce::jmap (db, dbTop, dbBot, r.getY(), r.getBottom()); };
    g.setColour (col::line.withAlpha (0.4f)); g.drawHorizontalLine ((int) yOf (1.0f), r.getX(), r.getRight());
    const bool aOn = rawVal (state, "fa_on") > 0.5f, bOn = rawVal (state, "fb_on") > 0.5f;
    const int routing = (int) rawVal (state, "f_routing");
    juce::Path pa, pb, pt;
    const int N = 240;
    for (int i = 0; i <= N; ++i)
    {
        const float f = 20.0f * std::pow (1000.0f, (float) i / N);
        const float ma = aOn ? magnitude ("fa_", f) : 1.0f, mb = bOn ? magnitude ("fb_", f) : 1.0f;
        const float mt = routing == 0 ? ma * mb : 0.5f * (ma + mb);
        const float x = r.getX() + r.getWidth() * (float) i / N;
        if (i == 0) { pa.startNewSubPath (x, yOf (ma)); pb.startNewSubPath (x, yOf (mb)); pt.startNewSubPath (x, yOf (mt)); }
        else { pa.lineTo (x, yOf (ma)); pb.lineTo (x, yOf (mb)); pt.lineTo (x, yOf (mt)); }
    }
    g.setColour (col::silk.withAlpha (aOn ? 0.45f : 0.12f)); g.strokePath (pa, juce::PathStrokeType (1.0f));
    g.setColour (col::capBlue.withAlpha (bOn ? 0.45f : 0.12f)); g.strokePath (pb, juce::PathStrokeType (1.0f));
    g.setColour (col::accent); g.strokePath (pt, juce::PathStrokeType (2.0f));
    g.setColour (col::silkDim); g.setFont (silkFont (9.0f, false));
    for (float f : { 100.0f, 1000.0f, 10000.0f })
    {
        const float x = r.getX() + r.getWidth() * std::log (f / 20.0f) / std::log (1000.0f);
        g.drawText (f >= 1000 ? juce::String ((int) f / 1000) + "k" : juce::String ((int) f), (int) x - 15, (int) r.getBottom() - 11, 30, 10, juce::Justification::centred);
    }
    g.drawText ("A  -  B  -  " + juce::String (routing == 0 ? "SERIAL" : routing == 1 ? "PARALLEL" : routing == 2 ? "SPLIT" : "DUAL MONO"), r.toNearestInt(), juce::Justification::topLeft);
}

void SpectrumView::paint (juce::Graphics& g)
{
    juce::Rectangle<float> r; paintFrame (g, r);
    constexpr int K = 1024;
    if ((int) bins.size() != K) { bins.assign (K, 0.0f); smooth.assign (K, 0.0f); }
    proc.engine().readSpectrum (bins.data(), K);
    const float sr = (float) proc.engine().sampleRate();
    const float binHz = sr / 2048.0f;
    juce::Path p; bool started = false;
    const int N = (int) r.getWidth();
    for (int i = 0; i < N; ++i)
    {
        const float f = 20.0f * std::pow (1000.0f, (float) i / (float) N);
        const float f2 = 20.0f * std::pow (1000.0f, (float) (i + 1) / (float) N);
        const float kb = f / binHz;
        const int k0 = juce::jlimit (1, K - 2, (int) kb), k1 = juce::jlimit (k0, K - 1, (int) (f2 / binHz));
        float m;
        if (k1 > k0) { m = 0; for (int k = k0; k <= k1; ++k) m = std::max (m, bins[(size_t) k]); }   // several bins per pixel: peak
        else { const float fr = kb - (float) k0; m = bins[(size_t) k0] * (1.0f - fr) + bins[(size_t) k0 + 1] * fr; } // interpolate
        smooth[(size_t) i % (size_t) K] = std::max (m, smooth[(size_t) i % (size_t) K] * 0.85f);
        const float db = juce::jlimit (-96.0f, 0.0f, 20.0f * std::log10 (smooth[(size_t) i % (size_t) K] + 1e-6f));
        const float y = juce::jmap (db, 0.0f, -96.0f, r.getY(), r.getBottom());
        const float x = r.getX() + (float) i;
        if (! started) { p.startNewSubPath (x, y); started = true; } else p.lineTo (x, y);
    }
    juce::Path fill (p); fill.lineTo (r.getRight(), r.getBottom()); fill.lineTo (r.getX(), r.getBottom()); fill.closeSubPath();
    g.setGradientFill (juce::ColourGradient (col::accent.withAlpha (0.35f), 0, r.getY(), col::accent.withAlpha (0.02f), 0, r.getBottom(), false));
    g.fillPath (fill);
    g.setColour (col::accent); g.strokePath (p, juce::PathStrokeType (1.3f));
    // harmonic markers of the global (glided) pitch
    const float f0 = 440.0f * std::exp2 ((proc.engine().globalPitch.load() + rawVal (proc.state(), "sp_tune") - 69.0f) / 12.0f);
    const int H = (int) rawVal (proc.state(), "sp_harm");
    g.setColour (col::silk.withAlpha (0.18f));
    for (int h = 1; h <= H; ++h)
    {
        const float f = f0 * (float) h; if (f > 20000.0f) break;
        const float x = r.getX() + r.getWidth() * std::log (f / 20.0f) / std::log (1000.0f);
        g.drawVerticalLine ((int) x, r.getBottom() - 8.0f, r.getBottom());
    }
    g.setColour (col::silkDim); g.setFont (silkFont (9.0f, false));
    g.drawText ("OUTPUT SPECTRUM  |  ticks = harmonics of current pitch", r.toNearestInt(), juce::Justification::topLeft);
}

void LevelMeter::timerCallback()
{
    auto& e = proc.engine();
    const float pl = e.peakL.exchange (0.0f), pr = e.peakR.exchange (0.0f);
    l = std::max (pl, l * 0.86f); r = std::max (pr, r * 0.86f);
    if (pl > holdL || pr > holdR || ++holdT > 45) { holdL = std::max (pl, holdT > 45 ? 0.0f : holdL); holdR = std::max (pr, holdT > 45 ? 0.0f : holdR); holdT = 0; }
    if (isShowing()) repaint();
}

void LevelMeter::paint (juce::Graphics& g)
{
    juce::Rectangle<float> area; paintFrame (g, area);
    auto bar = [&] (juce::Rectangle<float> b, float v, float hold)
    {
        const int segs = 24;
        const float sh = b.getHeight() / segs;
        const float db = 20.0f * std::log10 (std::max (v, 1e-5f));
        const float lit = juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f) * segs;
        for (int i = 0; i < segs; ++i)
        {
            auto s = juce::Rectangle<float> (b.getX(), b.getBottom() - (i + 1) * sh + 1, b.getWidth(), sh - 1.5f);
            const juce::Colour c = i >= segs - 2 ? col::danger : (i >= segs - 6 ? col::led : col::accent);
            g.setColour ((float) i < lit ? c : c.withAlpha (0.08f));
            g.fillRect (s);
        }
        const float hdb = 20.0f * std::log10 (std::max (hold, 1e-5f));
        const float hy = b.getBottom() - juce::jlimit (0.0f, 1.0f, (hdb + 60.0f) / 60.0f) * b.getHeight();
        g.setColour (col::led.withAlpha (0.8f)); g.drawHorizontalLine ((int) hy, b.getX(), b.getRight());
    };
    const float w = (area.getWidth() - 4.0f) / 2.0f;
    bar ({ area.getX(), area.getY(), w, area.getHeight() }, l, holdL);
    bar ({ area.getX() + w + 4.0f, area.getY(), w, area.getHeight() }, r, holdR);
}

void StatusDisplay::timerCallback()
{
    const int m = proc.engine().midiActivity.load();
    if (m != lastMidi) { lastMidi = m; midiFlash = 4; }
    else if (midiFlash > 0) --midiFlash;
    if (isShowing()) repaint();
}

void StatusDisplay::paint (juce::Graphics& g)
{
    juce::Rectangle<float> r; paintFrame (g, r);
    auto& e = proc.engine();
    const int v = e.voiceCount.load();
    const float cpu = proc.cpuLoad.load() * 100.0f;
    g.setFont (silkFont (10.5f, false));
    auto row = [&] (int i) { return juce::Rectangle<float> (r.getX(), r.getY() + (float) i * r.getHeight() / 3.0f, r.getWidth(), r.getHeight() / 3.0f).toNearestInt(); };
    g.setColour (col::silkDim); g.drawText ("VOICES", row (0), juce::Justification::centredLeft);
    g.setColour (col::displayTxt); g.drawText (juce::String (v) + " / 8", row (0), juce::Justification::centredRight);
    g.setColour (col::silkDim); g.drawText ("CPU", row (1), juce::Justification::centredLeft);
    g.setColour (cpu > 70.0f ? col::danger : col::displayTxt); g.drawText (juce::String (cpu, 1) + " %", row (1), juce::Justification::centredRight);
    g.setColour (col::silkDim); g.drawText ("MIDI", row (2), juce::Justification::centredLeft);
    StochLookAndFeel::drawLed (g, { r.getRight() - 6.0f, (float) row (2).getCentreY() }, 3.2f, midiFlash > 0);
}

// ============================================================================ StepBar
StepBar::StepBar (StochProcessor& p, int s) : proc (p), step (s) { startTimerHz (20); }

void StepBar::bind (const juce::String& id, bool bipolar)
{
    param = proc.state().getParameter (id);
    bip = bipolar;
    if (param) setTooltip (param->getName (40));
    repaint();
}

void StepBar::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (1.0f);
    const bool cur = step >= 0 && proc.engine().seqStep.load() == step;
    g.setColour (col::display); g.fillRoundedRectangle (r, 2.0f);
    g.setColour (cur ? col::led.withAlpha (0.85f) : juce::Colour (0xff3a3b3f)); g.drawRoundedRectangle (r, 2.0f, cur ? 1.4f : 0.8f);
    if (! param) return;
    const float v = param->getValue();
    auto in = r.reduced (2.0f);
    juce::Rectangle<float> fill;
    if (bip)
    {
        const float mid = in.getCentreY(), y = in.getBottom() - v * in.getHeight();
        fill = juce::Rectangle<float> (in.getX(), std::min (mid, y), in.getWidth(), std::abs (mid - y) + 1.0f);
        g.setColour (col::line.withAlpha (0.6f)); g.drawHorizontalLine ((int) mid, in.getX(), in.getRight());
    }
    else fill = in.withTrimmedTop (in.getHeight() * (1.0f - v));
    g.setColour (cur ? col::led : col::accent.withAlpha (0.8f));
    g.fillRect (fill);
    g.setColour (col::silkDim); g.setFont (silkFont (8.5f, false));
    g.drawText (param->getCurrentValueAsText(), getLocalBounds().removeFromBottom (11), juce::Justification::centred);
}

void StepBar::setFromY (float y)
{
    if (! param) return;
    const auto r = getLocalBounds().toFloat().reduced (3.0f);
    param->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, (r.getBottom() - y) / r.getHeight()));
}

void StepBar::mouseDown (const juce::MouseEvent& e) { if (param) { param->beginChangeGesture(); setFromY ((float) e.y); } }
void StepBar::mouseDrag (const juce::MouseEvent& e) { setFromY ((float) e.y); }
void StepBar::mouseUp (const juce::MouseEvent&) { if (param) param->endChangeGesture(); }
void StepBar::mouseDoubleClick (const juce::MouseEvent&) { if (param) param->setValueNotifyingHost (param->getDefaultValue()); }
} // namespace stochui
