#include "PluginEditor.h"
#include "plugin/PluginProcessor.h"
#include "BinaryData.h"

using namespace stochui;

namespace
{
const char* kPageNames[5] = { "ENGINES", "SPECTRAL", "FILTER", "MODULATION", "EFFECTS" };
const float kZooms[5] = { 0.75f, 0.85f, 1.0f, 1.25f, 1.5f };

juce::Image makeBackdrop()
{
    const int W = StochEditor::kW, H = StochEditor::kH;
    juce::Image img (juce::Image::RGB, W, H, false);
    juce::Random rnd (1234);
    {
        juce::Image::BitmapData bd (img, juce::Image::BitmapData::writeOnly);
        std::vector<float> rowN ((size_t) H);
        float walk = 0;
        for (auto& v : rowN) { walk = walk * 0.7f + (rnd.nextFloat() - 0.5f); v = walk; }
        for (int y = 0; y < H; ++y)
            for (int x = 0; x < W; ++x)
            {
                juce::Colour c;
                if (x < 30 || x >= W - 30)
                {
                    // light oak cheeks with flowing grain
                    const float u = (float) (x < 30 ? x : W - 1 - x) / 30.0f;
                    const float grain = 0.5f + 0.5f * std::sin ((float) y * 0.045f + std::sin ((float) y * 0.011f + (float) x * 0.21f) * 3.0f + u * 2.0f);
                    const float fine = (rnd.nextFloat() - 0.5f) * 0.08f;
                    c = col::woodA.interpolatedWith (col::woodB, juce::jlimit (0.0f, 1.0f, grain * 0.55f + fine + u * 0.15f));
                    const float edge = std::min (u, 1.0f - u);
                    if (edge < 0.08f) c = c.darker (0.5f * (1.0f - edge / 0.08f));
                }
                else
                {
                    // brushed / bead-blasted black anodised aluminium
                    const float n = rowN[(size_t) y] * 2.2f + (rnd.nextFloat() - 0.5f) * 3.0f;
                    const int base = 28 + (int) n;
                    c = juce::Colour::fromRGB ((juce::uint8) juce::jlimit (0, 255, base), (juce::uint8) juce::jlimit (0, 255, base + 1), (juce::uint8) juce::jlimit (0, 255, base + 3));
                }
                bd.setPixelColour (x, y, c);
            }
    }
    juce::Graphics g (img);
    // panel bevel
    g.setColour (juce::Colours::black.withAlpha (0.65f)); g.drawRect (30, 0, W - 60, H, 2);
    g.setColour (juce::Colours::white.withAlpha (0.06f)); g.drawRect (32, 2, W - 64, H - 4, 1);
    // header / footer dividers (silkscreen)
    g.setColour (col::line.withAlpha (0.6f));
    g.drawHorizontalLine (71, 36.0f, (float) W - 36);
    g.drawHorizontalLine (749, 36.0f, (float) W - 36);
    for (auto p : { juce::Point<float> (40, 9), juce::Point<float> ((float) W - 40, 9), juce::Point<float> (40, (float) H - 6), juce::Point<float> ((float) W - 40, (float) H - 6) })
        StochLookAndFeel::drawScrew (g, p, 4.0f);
    return img;
}
} // namespace

StochEditor::Content::Content (StochEditor&)
{
    backdrop = makeBackdrop();
    logo = juce::ImageCache::getFromMemory (BinaryData::logo_png, BinaryData::logo_pngSize);
    setOpaque (true);
}

void StochEditor::Content::paint (juce::Graphics& g)
{
    g.drawImageAt (backdrop, 0, 0);
    if (logo.isValid())
    {
        const float h = 52.0f, w = h * (float) logo.getWidth() / (float) logo.getHeight();
        g.drawImage (logo, juce::Rectangle<float> (54.0f, 10.0f, w, h), juce::RectanglePlacement::centred);
    }
    g.setColour (col::silk);
    g.setFont (silkFont (34.0f).withExtraKerningFactor (0.28f));
    g.drawText ("STOCH", 136, 8, 260, 40, juce::Justification::centredLeft);
    g.setColour (col::silkDim);
    g.setFont (silkFont (9.5f).withExtraKerningFactor (0.18f));
    g.drawText ("HYBRID STOCHASTIC SPECTRAL SYNTHESIZER", 138, 46, 300, 14, juce::Justification::centredLeft);
    g.setFont (silkFont (8.5f, false).withExtraKerningFactor (0.2f));
    g.drawText ("SOUND FROM CHAOS", StochEditor::kW - 240, StochEditor::kH - 13, 200, 10, juce::Justification::centredRight);
}

StochEditor::StochEditor (StochProcessor& p) : AudioProcessorEditor (p), proc (p)
{
    setLookAndFeel (&lnf);
    addAndMakeVisible (content);
    content.setBounds (0, 0, kW, kH);

    pages[0] = std::make_unique<EnginesPage> (proc);
    pages[1] = std::make_unique<SpectralPage> (proc);
    pages[2] = std::make_unique<FilterPage> (proc);
    pages[3] = std::make_unique<ModulationPage> (proc);
    pages[4] = std::make_unique<EffectsPage> (proc);
    for (auto& pg : pages) { content.addChildComponent (*pg); pg->setBounds (30, 74, 1440, 674); }
    bottom = std::make_unique<BottomBar> (proc);
    content.addAndMakeVisible (*bottom);
    bottom->setBounds (30, 752, 1440, 196);

    for (int i = 0; i < 5; ++i)
    {
        tabs[i].setButtonText (kPageNames[i]);
        tabs[i].getProperties().set ("led", true);
        tabs[i].onClick = [this, i] { showPage (i); };
        content.addAndMakeVisible (tabs[i]);
        tabs[i].setBounds (420 + i * 96, 22, 92, 30);
    }

    auto& pm = proc.presets();
    prevB.onClick = [&pm] { pm.step (-1); };
    nextB.onClick = [&pm] { pm.step (1); };
    presetB.onClick = [this] { browser->refresh(); browser->setVisible (! browser->isVisible()); };
    presetB.setTooltip ("Open the preset browser");
    saveB.onClick = [this] { if (! proc.presets().saveOverwrite()) browser->saveAsDialog(); };
    saveB.setTooltip ("Save (user presets) or Save As");
    abB.onClick = [&pm] { pm.toggleAB(); };
    abB.setTooltip ("A/B comparison: switch between two parameter snapshots");
    rndB.onClick = [&pm] { pm.randomize (0.35f); };
    rndB.setTooltip ("Randomise sound parameters (engine / filter / FX on-off states are kept)");
    undoB.onClick = [this] { proc.undo().undo(); };
    redoB.onClick = [this] { proc.undo().redo(); };
    const int hx = 912, hy = 24;
    prevB.setBounds (hx, hy, 22, 28); presetB.setBounds (hx + 26, hy, 190, 28); nextB.setBounds (hx + 220, hy, 22, 28);
    saveB.setBounds (hx + 248, hy, 46, 28); abB.setBounds (hx + 298, hy, 34, 28); rndB.setBounds (hx + 336, hy, 40, 28);
    undoB.setBounds (hx + 380, hy, 46, 28); redoB.setBounds (hx + 430, hy, 46, 28);
    for (auto* b : { &prevB, &nextB, &presetB, &saveB, &abB, &rndB, &undoB, &redoB }) content.addAndMakeVisible (b);

    for (int i = 0; i < 5; ++i) zoom.addItem (juce::String (juce::roundToInt (kZooms[i] * 100)) + " %", i + 1);
    zoom.setTooltip ("Interface size");
    zoom.onChange = [this] { setScale (kZooms[juce::jlimit (0, 4, zoom.getSelectedId() - 1)]); };
    content.addAndMakeVisible (zoom);
    zoom.setBounds (hx + 482, hy + 2, 68, 24);

    browser = std::make_unique<PresetBrowser> (proc);
    content.addChildComponent (*browser);
    browser->setBounds (30, 74, 1440, 674);
    browser->onClose = [this] { browser->setVisible (false); };
    proc.presets().onChange = [this] { if (browser) browser->refresh(); if (bottom) bottom->refreshPatterns(); timerCallback(); };

    showPage (0);
    int zi = 2; for (int i = 0; i < 5; ++i) if (std::abs (kZooms[i] - proc.uiScale) < 0.01f) zi = i;
    zoom.setSelectedId (zi + 1, juce::dontSendNotification);
    setScale (kZooms[zi]);
    startTimerHz (10);
    timerCallback();
}

StochEditor::~StochEditor()
{
    proc.presets().onChange = nullptr;
    setLookAndFeel (nullptr);
}

void StochEditor::setScale (float s)
{
    proc.uiScale = s;
    content.setTransform (juce::AffineTransform::scale (s));
    setSize (juce::roundToInt ((float) kW * s), juce::roundToInt ((float) kH * s));
}

void StochEditor::resized() {}

void StochEditor::showPage (int idx)
{
    currentPage = idx;
    for (int i = 0; i < 5; ++i) { pages[i]->setVisible (i == idx); tabs[i].setToggleState (i == idx, juce::dontSendNotification); }
    if (browser) browser->setVisible (false);
}

void StochEditor::timerCallback()
{
    auto& pm = proc.presets();
    const auto txt = pm.currentCategory().toUpperCase() + "  |  " + pm.currentName();
    if (presetB.getButtonText() != txt) presetB.setButtonText (txt);
    abB.setButtonText (pm.activeAB() == 0 ? "A" : "B");
    undoB.setEnabled (proc.undo().canUndo());
    redoB.setEnabled (proc.undo().canRedo());
}
