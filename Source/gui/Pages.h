// The five main pages + the persistent lower control section.
#pragma once
#include "Widgets.h"

class StochProcessor;

namespace stochui
{
class Page : public juce::Component
{
public:
    explicit Page (StochProcessor& p) : proc (p) {}
    void paint (juce::Graphics&) override;

protected:
    StochKnob*   knob (const juce::String& id, int cx, int y, KnobStyle st = KnobStyle::Black, int size = 42, const juce::String& cap = {}, int cellW = 0);
    StochSwitch* lever (const juce::String& id, int cx, int y, const juce::String& cap = "ON");
    StochSwitch* led (const juce::String& id, int x, int y, int w, int h, const juce::String& cap);
    StochChoice* choice (const juce::String& id, int x, int y, int w, const juce::String& cap = {}, int h = 22);
    juce::TextButton* button (const juce::String& text, int x, int y, int w, int h, bool ledStyle = false);
    void section (const juce::String& title, juce::Rectangle<int> r) { secs.push_back ({ title, r }); }
    void note (const juce::String& text, juce::Rectangle<int> r) { notes.push_back ({ text, r }); }
    template <class T> T* own (T* c) { comps.add (c); addAndMakeVisible (c); return c; }

    StochProcessor& proc;
    juce::OwnedArray<juce::Component> comps;
    struct Sec { juce::String title; juce::Rectangle<int> r; };
    std::vector<Sec> secs, notes;
};

class EnginesPage : public Page { public: explicit EnginesPage (StochProcessor&); private: void selectEnv (int); StochKnob* envK[5] {}; EnvDisplay* envDisp = nullptr; juce::TextButton* envTab[4] {}; };
class SpectralPage : public Page { public: explicit SpectralPage (StochProcessor&); };
class FilterPage : public Page { public: explicit FilterPage (StochProcessor&); void paint (juce::Graphics&) override; };

class ModulationPage : public Page
{
public:
    explicit ModulationPage (StochProcessor&);
private:
    struct LfoPanel { juce::TextButton* tabs[6] {}; StochSwitch* on {}; StochSwitch* sync {}; StochSwitch* bip {}; StochChoice* wave {}; StochChoice* trig {}; StochChoice* div {};
                      StochKnob* k[6] {}; LfoDisplay* disp {}; int count = 6; juce::String prefixBase, title; };
    void buildLfo (LfoPanel&, int x, int y, int count, const juce::String& prefixBase, const juce::String& title);
    void selectLfo (LfoPanel&, int idx);
    void selectGenv (int);
    void showMatrix (bool synth, int bank);
    LfoPanel synthLfo, globLfo;
    juce::TextButton* genvTab[4] {}; StochKnob* genvK[4] {}; EnvDisplay* genvDisp = nullptr;
    struct Row { StochSwitch* on {}; StochChoice* src {}; StochChoice* dst {}; StochKnob* amt {}; StochChoice* pol {}; StochChoice* curve {}; };
    Row rows[8];
    juce::TextButton* matSel[2] {}; juce::TextButton* bankSel[4] {};
    bool matSynth = true; int matBank = 0;
    juce::Rectangle<int> matrixArea;
    void paint (juce::Graphics&) override;
};

class EffectsPage : public Page { public: explicit EffectsPage (StochProcessor&); };

class BottomBar : public Page
{
public:
    explicit BottomBar (StochProcessor&);
    void refreshPatterns();
private:
    void selectLane (int);
    void selectPage (int);
    StepBar* bars[16] {};
    StochSwitch* stepOn[16] {}; StochSwitch* stepSlide[16] {};
    juce::TextButton* lanes[5] {}; juce::TextButton* pages[2] {};
    juce::ComboBox* patternBox = nullptr;
    int lane = 0, page = 0;
};

// Pop-up editors (opened in a CallOutBox)
class EqPanel : public Page
{
public:
    EqPanel (StochProcessor&, juce::StringArray prefixes, juce::StringArray titles);
private:
    void select (int);
    juce::StringArray pre, ttl;
    juce::TextButton* tabs[2] {}; StochSwitch* on = nullptr; StochKnob* k[15] {}; EqResponse* resp = nullptr;
};

class PulseShapePanel : public Page
{
public:
    explicit PulseShapePanel (StochProcessor&);
};

void openCallout (juce::Component& anchor, std::unique_ptr<juce::Component> content);
} // namespace stochui
