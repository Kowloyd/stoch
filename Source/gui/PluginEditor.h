// STOCH editor: 1500 x 950 logical pixels, scalable 75 % … 150 %.
#pragma once
#include "Pages.h"
#include "PresetBrowser.h"

class StochProcessor;

class StochEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    static constexpr int kW = 1500, kH = 950;
    explicit StochEditor (StochProcessor&);
    ~StochEditor() override;
    void paint (juce::Graphics&) override {}
    void resized() override;
    void setScale (float s);
    void showPage (int idx);
    juce::Component& getContent() { return content; }
    void showBrowser (bool show) { if (browser) { browser->refresh(); browser->setVisible (show); } }

private:
    void timerCallback() override;

    class Content : public juce::Component
    {
    public:
        explicit Content (StochEditor&);
        void paint (juce::Graphics&) override;
    private:
        juce::Image backdrop;
        juce::Image logo;
    };

    StochProcessor& proc;
    stochui::StochLookAndFeel lnf;
    Content content { *this };
    juce::TooltipWindow tooltips { this, 700 };

    std::unique_ptr<juce::Component> pages[5];
    std::unique_ptr<stochui::BottomBar> bottom;
    std::unique_ptr<stochui::PresetBrowser> browser;
    juce::TextButton tabs[5];
    juce::TextButton prevB { "<" }, nextB { ">" }, presetB, saveB { "SAVE" }, abB { "A" }, rndB { "RND" }, undoB { "UNDO" }, redoB { "REDO" };
    juce::ComboBox zoom;
    int currentPage = 0;
};
