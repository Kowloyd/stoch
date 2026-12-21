// STOCH visual identity: matte black anodised metal panel, light silkscreen, black / white /
// brushed-silver knobs, chrome bat-lever toggles, pale-blue caps and cool white LEDs —
// colours sampled from the reference hardware photograph.
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace stochui
{
namespace col
{
    const juce::Colour panel      { 0xff1c1d1f };   // anodised black
    const juce::Colour panelHi    { 0xff26272a };
    const juce::Colour panelLo    { 0xff121314 };
    const juce::Colour silk       { 0xffc9c9c5 };   // silkscreen print
    const juce::Colour silkDim    { 0xff8b8c8d };
    const juce::Colour line       { 0xff6f7072 };
    const juce::Colour knobBlack  { 0xff101112 };
    const juce::Colour knobWhite  { 0xffe8e8e3 };
    const juce::Colour silverHi   { 0xffe4e6e7 };
    const juce::Colour silverLo   { 0xff8a8e91 };
    const juce::Colour capBlue    { 0xffc3d2e0 };   // pale blue knob caps
    const juce::Colour led        { 0xffe9f3ff };   // cool white LED
    const juce::Colour ledGlow    { 0xff9ec4ea };
    const juce::Colour accent     { 0xffa9c6e3 };   // value arcs / highlights
    const juce::Colour display    { 0xff0b0c0d };
    const juce::Colour displayTxt { 0xffd5e3f0 };
    const juce::Colour woodA      { 0xffc29a6b };   // light oak from the desk
    const juce::Colour woodB      { 0xff9b7148 };
    const juce::Colour danger     { 0xffe07a5f };
}

enum class KnobStyle { Black = 0, White = 1, Silver = 2, Blue = 3 };

juce::Font silkFont (float height, bool bold = true);

class StochLookAndFeel : public juce::LookAndFeel_V4
{
public:
    StochLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos, float start, float end, juce::Slider&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool highlighted, bool down) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool highlighted, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool highlighted, bool down) override;
    void drawComboBox (juce::Graphics&, int w, int h, bool down, int bx, int by, int bw, int bh, juce::ComboBox&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override { return silkFont (11.5f, false); }
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    juce::Font getPopupMenuFont() override { return silkFont (13.0f, false); }
    void drawPopupMenuBackground (juce::Graphics&, int w, int h) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return silkFont (11.0f); }
    void drawTooltip (juce::Graphics&, const juce::String&, int w, int h) override;
    juce::Rectangle<int> getTooltipBounds (const juce::String&, juce::Point<int>, juce::Rectangle<int>) override;
    void drawScrollbar (juce::Graphics&, juce::ScrollBar&, int x, int y, int w, int h, bool vertical, int thumbStart, int thumbSize, bool over, bool down) override;

    static void drawKnob (juce::Graphics&, juce::Rectangle<float> r, float pos, KnobStyle style, bool enabled);
    static void drawLever (juce::Graphics&, juce::Rectangle<float> r, bool on);
    static void drawLed (juce::Graphics&, juce::Point<float> c, float radius, bool on);
    static void drawScrew (juce::Graphics&, juce::Point<float> c, float r);
};
} // namespace stochui
