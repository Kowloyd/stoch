// Headless GUI review tool: instantiates the processor + editor (no plugin wrapper, no audio device),
// feeds a few seconds of MIDI through the real DSP so the displays show live data, and writes one
// PNG per page. Used for visual review only; not part of the shipped plugin.
#include <juce_gui_basics/juce_gui_basics.h>
#include "plugin/PluginProcessor.h"
#include "gui/PluginEditor.h"

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    const juce::File outDir = argc > 1 ? juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]) : juce::File::getCurrentWorkingDirectory();
    outDir.createDirectory();
    const int preset = argc > 2 ? juce::String (argv[2]).getIntValue() : 0;

    StochProcessor proc;
    proc.presets().loadFactory (preset);
    proc.prepareToPlay (48000.0, 512);
    juce::AudioBuffer<float> buf (2, 512);
    for (int b = 0; b < 200; ++b)
    {
        juce::MidiBuffer m;
        if (b == 0) for (int n : { 48, 55, 60, 64 }) m.addEvent (juce::MidiMessage::noteOn (1, n, (juce::uint8) 100), 0);
        proc.processBlock (buf, m);
    }
    std::unique_ptr<juce::AudioProcessorEditor> ed (proc.createEditor());
    auto* se = dynamic_cast<StochEditor*> (ed.get());
    const char* names[5] = { "1_engines", "2_spectral", "3_filter", "4_modulation", "5_effects" };
    for (int i = 0; i < 5; ++i)
    {
        se->showPage (i);
        auto img = se->getContent().createComponentSnapshot ({ 0, 0, StochEditor::kW, StochEditor::kH }, true, 1.0f);
        juce::FileOutputStream os (outDir.getChildFile (juce::String (names[i]) + ".png"));
        os.setPosition (0); os.truncate();
        juce::PNGImageFormat().writeImageToStream (img, os);
        std::printf ("wrote %s.png\n", names[i]);
    }
    se->showPage (0); se->showBrowser (true);
    {
        auto img = se->getContent().createComponentSnapshot ({ 0, 0, StochEditor::kW, StochEditor::kH }, true, 1.0f);
        juce::FileOutputStream os (outDir.getChildFile ("6_browser.png")); os.setPosition (0); os.truncate();
        juce::PNGImageFormat().writeImageToStream (img, os);
    }
    se->showBrowser (false);
    {   // pop-up editors rendered standalone
        stochui::StochLookAndFeel lnf;
        std::unique_ptr<juce::Component> panels[2] { std::make_unique<stochui::EqPanel> (proc, juce::StringArray { "rpe_", "rqe_" }, juce::StringArray { "PRE-REVERB", "POST-REVERB" }),
                                                     std::make_unique<stochui::PulseShapePanel> (proc) };
        const char* pn[2] = { "8_eq_popup", "9_pulse_shape_popup" };
        for (int i = 0; i < 2; ++i)
        {
            panels[i]->setLookAndFeel (&lnf);
            juce::Image img (juce::Image::ARGB, panels[i]->getWidth(), panels[i]->getHeight(), true);
            { juce::Graphics g (img); g.fillAll (stochui::col::panel); panels[i]->paintEntireComponent (g, true); }
            juce::FileOutputStream os (outDir.getChildFile (juce::String (pn[i]) + ".png")); os.setPosition (0); os.truncate();
            juce::PNGImageFormat().writeImageToStream (img, os);
            panels[i]->setLookAndFeel (nullptr);
        }
    }
    se->setScale (0.75f);
    {
        auto img = se->createComponentSnapshot (se->getLocalBounds(), true, 1.0f);
        juce::FileOutputStream os (outDir.getChildFile ("7_zoom75.png")); os.setPosition (0); os.truncate();
        juce::PNGImageFormat().writeImageToStream (img, os);
    }
    return 0;
}
