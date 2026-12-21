#include "StochLookAndFeel.h"

namespace stochui
{
juce::Font silkFont (float height, bool bold)
{
    auto f = juce::Font (juce::FontOptions (height, bold ? juce::Font::bold : juce::Font::plain));
    return f.withExtraKerningFactor (bold ? 0.06f : 0.02f);
}

StochLookAndFeel::StochLookAndFeel()
{
    setColour (juce::PopupMenu::backgroundColourId, col::panelLo);
    setColour (juce::PopupMenu::textColourId, col::silk);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, col::panelHi.brighter (0.15f));
    setColour (juce::PopupMenu::highlightedTextColourId, col::led);
    setColour (juce::PopupMenu::headerTextColourId, col::accent);
    setColour (juce::ComboBox::textColourId, col::displayTxt);
    setColour (juce::ComboBox::backgroundColourId, col::display);
    setColour (juce::ComboBox::outlineColourId, col::line);
    setColour (juce::ComboBox::arrowColourId, col::silkDim);
    setColour (juce::TextButton::textColourOffId, col::silk);
    setColour (juce::TextButton::textColourOnId, col::led);
    setColour (juce::TextEditor::backgroundColourId, col::display);
    setColour (juce::TextEditor::textColourId, col::displayTxt);
    setColour (juce::TextEditor::outlineColourId, col::line);
    setColour (juce::TextEditor::focusedOutlineColourId, col::accent);
    setColour (juce::TextEditor::highlightColourId, col::accent.withAlpha (0.35f));
    setColour (juce::CaretComponent::caretColourId, col::led);
    setColour (juce::ListBox::backgroundColourId, col::display);
    setColour (juce::ListBox::outlineColourId, col::line);
    setColour (juce::Label::textColourId, col::silk);
    setColour (juce::AlertWindow::backgroundColourId, col::panel);
    setColour (juce::AlertWindow::textColourId, col::silk);
    setColour (juce::AlertWindow::outlineColourId, col::line);
    setColour (juce::TooltipWindow::backgroundColourId, col::display);
    setColour (juce::TooltipWindow::textColourId, col::displayTxt);
    setColour (juce::ScrollBar::thumbColourId, col::silkDim);
}

// ----------------------------------------------------------------------------- knobs
void StochLookAndFeel::drawKnob (juce::Graphics& g, juce::Rectangle<float> r, float pos, KnobStyle style, bool enabled)
{
    const float startA = juce::MathConstants<float>::pi * 1.22f;
    const float endA   = juce::MathConstants<float>::pi * 2.78f;
    const float ang = startA + pos * (endA - startA);
    const auto c = r.getCentre();
    const float R = std::min (r.getWidth(), r.getHeight()) * 0.5f;

    // value ring printed on the panel
    {
        juce::Path track, val;
        const float rr = R - 1.5f;
        track.addCentredArc (c.x, c.y, rr, rr, 0, startA, endA, true);
        g.setColour (juce::Colour (0xff2e2f33));
        g.strokePath (track, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        val.addCentredArc (c.x, c.y, rr, rr, 0, startA, ang, true);
        g.setColour (enabled ? col::accent.withAlpha (0.9f) : col::silkDim.withAlpha (0.4f));
        g.strokePath (val, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    const float kr = R - 5.0f; // knob radius
    // drop shadow
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillEllipse (c.x - kr + 1.5f, c.y - kr + 3.0f, kr * 2.0f, kr * 2.0f);

    auto body = juce::Rectangle<float> (kr * 2.0f, kr * 2.0f).withCentre (c);
    const float topR = kr * (style == KnobStyle::Black ? 0.80f : 0.86f);
    auto top = juce::Rectangle<float> (topR * 2.0f, topR * 2.0f).withCentre (c.translated (0, -0.6f));

    juce::Colour pointer = juce::Colours::white;
    switch (style)
    {
        case KnobStyle::Black:
        case KnobStyle::Blue:
        {
            // knurled skirt
            juce::ColourGradient sk (juce::Colour (0xff3a3b3f), c.x - kr, c.y - kr, juce::Colour (0xff050506), c.x + kr, c.y + kr, false);
            g.setGradientFill (sk); g.fillEllipse (body);
            g.setColour (juce::Colours::black.withAlpha (0.55f));
            const int ribs = 36;
            for (int i = 0; i < ribs; ++i)
            {
                const float a = (float) i / ribs * juce::MathConstants<float>::twoPi;
                g.drawLine (c.x + std::cos (a) * topR, c.y + std::sin (a) * topR, c.x + std::cos (a) * kr, c.y + std::sin (a) * kr, 0.7f);
            }
            if (style == KnobStyle::Black)
            {
                juce::ColourGradient tf (juce::Colour (0xff2b2c2f), c.x, c.y - topR, juce::Colour (0xff0f1011), c.x, c.y + topR, false);
                g.setGradientFill (tf); g.fillEllipse (top);
                g.setColour (juce::Colours::white.withAlpha (0.08f)); g.drawEllipse (top.reduced (0.5f), 1.0f);
                pointer = juce::Colour (0xfff2f2ee);
            }
            else
            {
                juce::ColourGradient tf (col::capBlue.brighter (0.25f), c.x - topR * 0.4f, c.y - topR * 0.6f, col::capBlue.darker (0.35f), c.x + topR * 0.5f, c.y + topR, true);
                g.setGradientFill (tf); g.fillEllipse (top);
                g.setColour (juce::Colours::white.withAlpha (0.35f)); g.drawEllipse (top.reduced (1.0f), 1.0f);
                pointer = juce::Colour (0xff3c4550);
            }
            break;
        }
        case KnobStyle::White:
        {
            juce::ColourGradient sk (juce::Colour (0xffd4d4cf), c.x - kr, c.y - kr, juce::Colour (0xff8f8f8a), c.x + kr, c.y + kr, false);
            g.setGradientFill (sk); g.fillEllipse (body);
            juce::ColourGradient tf (juce::Colour (0xfffbfbf7), c.x - topR * 0.3f, c.y - topR * 0.7f, juce::Colour (0xffcfcfc9), c.x + topR * 0.4f, c.y + topR, true);
            g.setGradientFill (tf); g.fillEllipse (top);
            g.setColour (juce::Colours::black.withAlpha (0.15f)); g.drawEllipse (top, 0.8f);
            pointer = juce::Colour (0xff17181a);
            break;
        }
        case KnobStyle::Silver:
        {
            juce::ColourGradient sk (juce::Colour (0xffb9bcbe), c.x - kr, c.y - kr, juce::Colour (0xff55595c), c.x + kr, c.y + kr, false);
            g.setGradientFill (sk); g.fillEllipse (body);
            // brushed aluminium: concentric fine rings + anisotropic highlight wedges
            juce::ColourGradient tf (col::silverHi, c.x, c.y - topR, col::silverLo, c.x, c.y + topR, false);
            g.setGradientFill (tf); g.fillEllipse (top);
            g.saveState();
            juce::Path clip; clip.addEllipse (top); g.reduceClipRegion (clip);
            for (int k = 0; k < 4; ++k)
            {
                const float a0 = juce::MathConstants<float>::pi * (0.25f + 0.5f * (float) k);
                juce::Path wedge; wedge.startNewSubPath (c);
                wedge.addCentredArc (c.x, c.y, topR, topR, 0, a0 - 0.32f, a0 + 0.32f);
                wedge.closeSubPath();
                g.setColour ((k & 1) ? juce::Colours::black.withAlpha (0.10f) : juce::Colours::white.withAlpha (0.30f));
                g.fillPath (wedge);
            }
            g.setColour (juce::Colours::white.withAlpha (0.06f));
            for (float rr = 2.0f; rr < topR; rr += 1.6f) g.drawEllipse (c.x - rr, c.y - rr, rr * 2, rr * 2, 0.5f);
            g.restoreState();
            g.setColour (juce::Colours::black.withAlpha (0.35f)); g.drawEllipse (top, 0.8f);
            pointer = juce::Colour (0xff1d1f21);
            break;
        }
    }

    // pointer line
    const float p0 = topR * 0.18f, p1 = topR * 0.92f;
    const float dx = std::cos (ang - juce::MathConstants<float>::halfPi), dy = std::sin (ang - juce::MathConstants<float>::halfPi);
    g.setColour (enabled ? pointer : pointer.withAlpha (0.4f));
    g.drawLine (c.x + dx * p0, c.y - 0.6f + dy * p0, c.x + dx * p1, c.y - 0.6f + dy * p1, std::max (2.0f, kr * 0.11f));
}

void StochLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float, float, juce::Slider& s)
{
    const int st = (int) s.getProperties().getWithDefault ("style", 0);
    drawKnob (g, juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h), pos, (KnobStyle) st, s.isEnabled());
}

// ----------------------------------------------------------------------------- toggles
void StochLookAndFeel::drawLever (juce::Graphics& g, juce::Rectangle<float> r, bool on)
{
    const auto c = r.getCentre();
    const float s = std::min (r.getWidth(), r.getHeight());
    const float nut = s * 0.30f;
    // hex nut (chrome)
    juce::Path hex;
    for (int i = 0; i < 6; ++i)
    {
        const float a = juce::MathConstants<float>::pi / 3.0f * (float) i + juce::MathConstants<float>::pi / 6.0f;
        const auto pt = juce::Point<float> (c.x + std::cos (a) * nut, c.y + std::sin (a) * nut);
        if (i == 0) hex.startNewSubPath (pt); else hex.lineTo (pt);
    }
    hex.closeSubPath();
    g.setColour (juce::Colours::black.withAlpha (0.5f)); g.fillPath (hex, juce::AffineTransform::translation (1.0f, 2.0f));
    juce::ColourGradient cg (col::silverHi, c.x - nut, c.y - nut, juce::Colour (0xff5d6164), c.x + nut, c.y + nut, false);
    g.setGradientFill (cg); g.fillPath (hex);
    g.setColour (juce::Colour (0xff0c0c0d)); g.fillEllipse (c.x - nut * 0.55f, c.y - nut * 0.55f, nut * 1.1f, nut * 1.1f);
    // bat lever
    const float len = s * 0.46f;
    const auto tip = juce::Point<float> (c.x, on ? c.y - len : c.y + len);
    juce::Path lever;
    lever.startNewSubPath (c.x - nut * 0.32f, c.y); lever.lineTo (tip.x - nut * 0.22f, tip.y);
    lever.lineTo (tip.x + nut * 0.22f, tip.y); lever.lineTo (c.x + nut * 0.32f, c.y); lever.closeSubPath();
    juce::ColourGradient lg (juce::Colour (0xfff4f5f6), c.x - nut * 0.3f, c.y, juce::Colour (0xff7d8184), c.x + nut * 0.3f, c.y, false);
    g.setColour (juce::Colours::black.withAlpha (0.45f)); g.fillPath (lever, juce::AffineTransform::translation (1.5f, 2.0f));
    g.setGradientFill (lg); g.fillPath (lever);
    const float br = nut * 0.34f;
    juce::ColourGradient bg (juce::Colours::white, tip.x - br * 0.5f, tip.y - br * 0.5f, juce::Colour (0xff8a8e91), tip.x + br, tip.y + br, true);
    g.setGradientFill (bg); g.fillEllipse (tip.x - br, tip.y - br, br * 2, br * 2);
}

void StochLookAndFeel::drawLed (juce::Graphics& g, juce::Point<float> c, float r, bool on)
{
    if (on)
    {
        juce::ColourGradient glow (col::ledGlow.withAlpha (0.55f), c.x, c.y, col::ledGlow.withAlpha (0.0f), c.x + r * 3.2f, c.y, true);
        g.setGradientFill (glow); g.fillEllipse (c.x - r * 3.2f, c.y - r * 3.2f, r * 6.4f, r * 6.4f);
        g.setColour (col::led); g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
        g.setColour (juce::Colours::white); g.fillEllipse (c.x - r * 0.45f, c.y - r * 0.55f, r * 0.8f, r * 0.8f);
    }
    else
    {
        g.setColour (juce::Colour (0xff2c2e31)); g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
        g.setColour (juce::Colours::white.withAlpha (0.12f)); g.fillEllipse (c.x - r * 0.5f, c.y - r * 0.7f, r * 0.9f, r * 0.7f);
    }
    g.setColour (juce::Colours::black.withAlpha (0.6f)); g.drawEllipse (c.x - r, c.y - r, r * 2, r * 2, 0.8f);
}

void StochLookAndFeel::drawScrew (juce::Graphics& g, juce::Point<float> c, float r)
{
    juce::ColourGradient sg (juce::Colour (0xffd8dadc), c.x - r, c.y - r, juce::Colour (0xff5b5e61), c.x + r, c.y + r, false);
    g.setColour (juce::Colours::black.withAlpha (0.6f)); g.fillEllipse (c.x - r + 0.8f, c.y - r + 1.2f, r * 2, r * 2);
    g.setGradientFill (sg); g.fillEllipse (c.x - r, c.y - r, r * 2, r * 2);
    g.setColour (juce::Colour (0xff2a2b2d));
    g.drawLine (c.x - r * 0.6f, c.y - r * 0.6f, c.x + r * 0.6f, c.y + r * 0.6f, 1.4f);
    g.drawLine (c.x - r * 0.6f, c.y + r * 0.6f, c.x + r * 0.6f, c.y - r * 0.6f, 1.4f);
}

void StochLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool hl, bool)
{
    const auto style = b.getProperties().getWithDefault ("style", "led").toString();
    auto r = b.getLocalBounds().toFloat();
    if (style == "lever")
    {
        drawLever (g, r, b.getToggleState());
        return;
    }
    // LED push button: small dark cap with an LED and caption
    auto cap = r.reduced (1.0f);
    juce::ColourGradient bg (juce::Colour (0xff333438), cap.getX(), cap.getY(), juce::Colour (0xff17181a), cap.getX(), cap.getBottom(), false);
    g.setColour (juce::Colours::black.withAlpha (0.6f)); g.fillRoundedRectangle (cap.translated (0, 1.5f), 3.0f);
    g.setGradientFill (bg); g.fillRoundedRectangle (cap, 3.0f);
    g.setColour (hl ? col::silkDim : juce::Colour (0xff45464a)); g.drawRoundedRectangle (cap, 3.0f, 0.8f);
    const bool on = b.getToggleState();
    const float ledR = std::min (3.0f, cap.getHeight() * 0.18f);
    const auto text = b.getButtonText();
    if (text.isEmpty())
        drawLed (g, cap.getCentre(), ledR + 0.5f, on);
    else
    {
        drawLed (g, { cap.getX() + 8.0f, cap.getCentreY() }, ledR, on);
        g.setColour (on ? col::led : col::silk);
        g.setFont (silkFont (std::min (11.0f, cap.getHeight() * 0.55f)));
        g.drawFittedText (text, cap.withTrimmedLeft (14.0f).toNearestInt(), juce::Justification::centred, 1);
    }
}

void StochLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool hl, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool on = b.getToggleState();
    g.setColour (juce::Colours::black.withAlpha (0.6f)); g.fillRoundedRectangle (r.translated (0, down ? 0.5f : 1.5f), 3.0f);
    juce::ColourGradient bg (juce::Colour (down ? 0xff202124 : 0xff35363a), r.getX(), r.getY(), juce::Colour (0xff18191b), r.getX(), r.getBottom(), false);
    g.setGradientFill (bg); g.fillRoundedRectangle (r, 3.0f);
    g.setColour (on ? col::accent.withAlpha (0.7f) : (hl ? col::silkDim : juce::Colour (0xff47484c)));
    g.drawRoundedRectangle (r, 3.0f, on ? 1.2f : 0.8f);
    if (b.getProperties().getWithDefault ("led", false))
        drawLed (g, { r.getX() + 9.0f, r.getCentreY() }, 2.6f, on);
}

void StochLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& b, bool, bool)
{
    const bool led = b.getProperties().getWithDefault ("led", false);
    auto r = b.getLocalBounds().reduced (3, 1);
    if (led) r.removeFromLeft (12);
    g.setFont (silkFont (std::min (12.0f, (float) b.getHeight() * 0.48f)));
    g.setColour (b.getToggleState() ? col::led : (b.isEnabled() ? col::silk : col::silkDim));
    g.drawFittedText (b.getButtonText(), r, juce::Justification::centred, 1);
}

// ----------------------------------------------------------------------------- combo / popup
void StochLookAndFeel::drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& box)
{
    auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (0.5f);
    g.setColour (col::display); g.fillRoundedRectangle (r, 3.0f);
    juce::ColourGradient inner (juce::Colours::black.withAlpha (0.6f), 0, 0, juce::Colours::transparentBlack, 0, 6, false);
    g.setGradientFill (inner); g.fillRoundedRectangle (r, 3.0f);
    g.setColour (box.hasKeyboardFocus (true) ? col::accent : juce::Colour (0xff3d3e42)); g.drawRoundedRectangle (r, 3.0f, 0.9f);
    juce::Path tri; const float ax = (float) w - 10.0f, ay = (float) h * 0.5f;
    tri.addTriangle (ax - 3.5f, ay - 2.0f, ax + 3.5f, ay - 2.0f, ax, ay + 2.5f);
    g.setColour (col::silkDim); g.fillPath (tri);
}

void StochLookAndFeel::positionComboBoxText (juce::ComboBox& box, juce::Label& l)
{
    l.setBounds (4, 0, box.getWidth() - 18, box.getHeight());
    l.setFont (getComboBoxFont (box));
    l.setJustificationType (juce::Justification::centredLeft);
}

void StochLookAndFeel::drawPopupMenuBackground (juce::Graphics& g, int w, int h)
{
    g.fillAll (col::panelLo);
    g.setColour (col::line); g.drawRect (0, 0, w, h);
}

void StochLookAndFeel::drawTooltip (juce::Graphics& g, const juce::String& text, int w, int h)
{
    g.fillAll (col::display);
    g.setColour (col::accent.withAlpha (0.6f)); g.drawRect (0, 0, w, h);
    g.setColour (col::displayTxt); g.setFont (silkFont (12.5f, false));
    g.drawFittedText (text, 6, 2, w - 12, h - 4, juce::Justification::centredLeft, 4);
}

juce::Rectangle<int> StochLookAndFeel::getTooltipBounds (const juce::String& text, juce::Point<int> pos, juce::Rectangle<int> parent)
{
    const int w = juce::jmin (360, (int) juce::GlyphArrangement::getStringWidth (silkFont (12.5f, false), text) + 18);
    const int lines = 1 + (int) juce::GlyphArrangement::getStringWidth (silkFont (12.5f, false), text) / 340;
    const int h = 8 + lines * 16;
    return juce::Rectangle<int> (pos.x > parent.getCentreX() ? pos.x - (w + 12) : pos.x + 18, pos.y + 18, w, h).constrainedWithin (parent);
}

void StochLookAndFeel::drawScrollbar (juce::Graphics& g, juce::ScrollBar&, int x, int y, int w, int h, bool vertical, int ts, int tsz, bool over, bool)
{
    auto r = vertical ? juce::Rectangle<int> (x + w / 2 - 2, ts, 4, tsz) : juce::Rectangle<int> (ts, y + h / 2 - 2, tsz, 4);
    g.setColour (over ? col::silk : col::silkDim); g.fillRoundedRectangle (r.toFloat(), 2.0f);
}
} // namespace stochui
