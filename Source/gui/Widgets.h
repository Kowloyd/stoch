// Parameter-bound controls and live displays. Every control is attached to a real
// APVTS parameter; every display reads real DSP telemetry or parameter values.
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "StochLookAndFeel.h"

class StochProcessor;

namespace stochui
{
using APVTS = juce::AudioProcessorValueTreeState;

// ----------------------------------------------------------------------------- knob
class StochKnob : public juce::Component, private juce::Timer, private juce::Slider::Listener
{
public:
    StochKnob (StochProcessor&, const juce::String& paramId, KnobStyle, int knobSize, const juce::String& caption = {});
    ~StochKnob() override;
    void bind (const juce::String& paramId, const juce::String& caption = {});
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseEnter (const juce::MouseEvent&) override { hover = true; repaint(); }
    void mouseExit (const juce::MouseEvent&) override { hover = false; repaint(); }
    juce::Slider& getSlider() { return slider; }

private:
    class KnobSlider : public juce::Slider
    {
    public:
        explicit KnobSlider (StochKnob& o) : owner (o) {}
        void mouseDown (const juce::MouseEvent&) override;
        void mouseEnter (const juce::MouseEvent& e) override { juce::Slider::mouseEnter (e); owner.hover = true; owner.repaint(); }
        void mouseExit (const juce::MouseEvent& e) override { juce::Slider::mouseExit (e); owner.hover = false; owner.repaint(); }
    private:
        StochKnob& owner;
    };
    void timerCallback() override;
    void sliderValueChanged (juce::Slider*) override { if (slider.isMouseOverOrDragging()) { showValueUntil = juce::Time::getMillisecondCounter() + 1200; repaint(); } }

    StochProcessor& proc;
    KnobSlider slider { *this };
    std::unique_ptr<APVTS::SliderAttachment> att;
    juce::String id, caption;
    int knobSize;
    bool hover = false;
    juce::uint32 showValueUntil = 0;
    int paramIndex = -1;
    bool learning = false;
};

// ----------------------------------------------------------------------------- switches
class StochSwitch : public juce::Component
{
public:
    enum class Kind { Lever, Led };
    StochSwitch (StochProcessor&, const juce::String& paramId, Kind, const juce::String& caption = {});
    void bind (const juce::String& paramId);
    void resized() override;
    void paint (juce::Graphics&) override;
    juce::ToggleButton& button() { return btn; }
private:
    StochProcessor& proc;
    juce::ToggleButton btn;
    std::unique_ptr<APVTS::ButtonAttachment> att;
    Kind kind; juce::String caption;
};

class StochChoice : public juce::Component
{
public:
    StochChoice (StochProcessor&, const juce::String& paramId, const juce::String& caption = {});
    void bind (const juce::String& paramId);
    void resized() override;
    void paint (juce::Graphics&) override;
    juce::ComboBox& box() { return combo; }
private:
    StochProcessor& proc;
    juce::ComboBox combo;
    std::unique_ptr<APVTS::ComboBoxAttachment> att;
    juce::String caption;
};

// ----------------------------------------------------------------------------- displays
class TimedDisplay : public juce::Component, protected juce::Timer
{
public:
    TimedDisplay() { startTimerHz (30); }
protected:
    void timerCallback() override { if (isShowing()) repaint(); }
    void paintFrame (juce::Graphics&, juce::Rectangle<float>&);
};

// ADSR curve drawn from the current parameter values (+ optional amount knob ignored)
class EnvDisplay : public TimedDisplay
{
public:
    EnvDisplay (APVTS& s) : state (s) {}
    void setParams (juce::StringArray adsrIds, juce::String title) { ids = std::move (adsrIds); label = std::move (title); repaint(); }
    void paint (juce::Graphics&) override;
private:
    APVTS& state; juce::StringArray ids; juce::String label;
};

class LfoDisplay : public TimedDisplay
{
public:
    LfoDisplay (APVTS& s) : state (s) {}
    void setPrefix (const juce::String& p, juce::String title) { prefix = p; label = std::move (title); repaint(); }
    void paint (juce::Graphics&) override;
    // With wave = User the display becomes an editor for the 16 points
    void mouseDown (const juce::MouseEvent& e) override { edit (e, true); }
    void mouseDrag (const juce::MouseEvent& e) override { edit (e, false); }
    void mouseUp (const juce::MouseEvent&) override;
private:
    void edit (const juce::MouseEvent&, bool start);
    APVTS& state; juce::String prefix, label;
    int lastPoint = -1;
};

// Parametric EQ response curve for one EQ block (prefix e.g. "rpe_")
class EqResponse : public TimedDisplay
{
public:
    EqResponse (StochProcessor& p) : proc (p) {}
    void setPrefix (const juce::String& p, juce::String t) { prefix = p; title = std::move (t); repaint(); }
    void paint (juce::Graphics&) override;
private:
    StochProcessor& proc; juce::String prefix, title;
};

class FilterResponse : public TimedDisplay
{
public:
    FilterResponse (APVTS& s) : state (s) {}
    void paint (juce::Graphics&) override;
private:
    float magnitude (const juce::String& prefix, float hz) const;
    APVTS& state;
};

class SpectrumView : public TimedDisplay
{
public:
    explicit SpectrumView (StochProcessor& p) : proc (p) {}
    void paint (juce::Graphics&) override;
private:
    StochProcessor& proc;
    std::vector<float> bins, smooth;
};

class LevelMeter : public TimedDisplay
{
public:
    explicit LevelMeter (StochProcessor& p) : proc (p) {}
    void paint (juce::Graphics&) override;
private:
    void timerCallback() override;
    StochProcessor& proc;
    float l = 0, r = 0, holdL = 0, holdR = 0; int holdT = 0;
};

class StatusDisplay : public TimedDisplay
{
public:
    explicit StatusDisplay (StochProcessor& p) : proc (p) {}
    void paint (juce::Graphics&) override;
private:
    void timerCallback() override;
    StochProcessor& proc;
    int lastMidi = 0; int midiFlash = 0;
};

// Vertical step bar bound to one parameter (sequencer lanes)
class StepBar : public juce::Component, public juce::SettableTooltipClient, private juce::Timer
{
public:
    StepBar (StochProcessor& p, int stepIndex);  // stepIndex < 0: no playhead highlight
    void setStep (int s) { step = s; repaint(); }
    void bind (const juce::String& paramId, bool bipolar);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
private:
    void timerCallback() override { if (isShowing()) repaint(); }
    void setFromY (float y);
    StochProcessor& proc;
    int step;
    juce::RangedAudioParameter* param = nullptr;
    bool bip = false;
};
} // namespace stochui
