#include "PresetBrowser.h"
#include "plugin/PluginProcessor.h"

namespace stochui
{
PresetBrowser::PresetBrowser (StochProcessor& p) : proc (p)
{
    cats.setModel (&catModel); presets.setModel (this);
    cats.setRowHeight (24); presets.setRowHeight (24);
    cats.setColour (juce::ListBox::backgroundColourId, col::display);
    presets.setColour (juce::ListBox::backgroundColourId, col::display);
    addAndMakeVisible (cats); addAndMakeVisible (presets);
    search.setTextToShowWhenEmpty ("Search presets...", col::silkDim);
    search.setFont (silkFont (14.0f, false));
    search.addListener (this);
    addAndMakeVisible (search);
    for (auto* b : { &loadB, &saveB, &saveAsB, &renameB, &deleteB, &importB, &exportB, &favB, &initB, &closeB }) addAndMakeVisible (b);

    auto& pm = proc.presets();
    loadB.onClick = [this] { if (auto* s = selected()) proc.presets().load (*s); };
    saveB.onClick = [this] { if (! proc.presets().saveOverwrite()) saveAsDialog(); };
    saveAsB.onClick = [this] { saveAsDialog(); };
    favB.onClick = [this] { if (auto* s = selected()) proc.presets().setFavorite (*s, ! s->favorite); };
    initB.onClick = [&pm] { pm.initPatch(); };
    closeB.onClick = [this] { if (onClose) onClose(); };
    renameB.onClick = [this]
    {
        auto* s = selected(); if (! s || s->factory) return;
        const auto info = *s;
        auto* w = new juce::AlertWindow ("Rename preset", "New name:", juce::MessageBoxIconType::NoIcon);
        w->addTextEditor ("name", info.name);
        w->addButton ("RENAME", 1, juce::KeyPress (juce::KeyPress::returnKey)); w->addButton ("CANCEL", 0);
        w->enterModalState (true, juce::ModalCallbackFunction::create ([this, w, info] (int r)
        {
            if (r == 1) { auto res = proc.presets().rename (info, w->getTextEditorContents ("name"));
                          if (res.failed()) juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "STOCH", res.getErrorMessage()); }
        }), true);
    };
    deleteB.onClick = [this]
    {
        auto* s = selected(); if (! s || s->factory) return;
        const auto info = *s;
        juce::AlertWindow::showOkCancelBox (juce::MessageBoxIconType::QuestionIcon, "Delete preset",
            "Move \"" + info.name + "\" to the trash?", "DELETE", "CANCEL", this,
            juce::ModalCallbackFunction::create ([this, info] (int r) { if (r == 1) proc.presets().remove (info); }));
    };
    importB.onClick = [this]
    {
        chooser = std::make_unique<juce::FileChooser> ("Import STOCH preset", juce::File(), "*.stochpreset");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::canSelectMultipleItems,
            [this] (const juce::FileChooser& fc)
            {
                juce::StringArray errs;
                for (auto& f : fc.getResults()) if (auto r = proc.presets().importFile (f); r.failed()) errs.add (f.getFileName() + ": " + r.getErrorMessage());
                if (! errs.isEmpty()) juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "Import", errs.joinIntoString ("\n"));
            });
    };
    exportB.onClick = [this]
    {
        chooser = std::make_unique<juce::FileChooser> ("Export current preset", juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                                                           .getChildFile (proc.presets().currentName() + ".stochpreset"), "*.stochpreset");
        chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting,
            [this] (const juce::FileChooser& fc) { if (fc.getResult() != juce::File()) proc.presets().exportCurrent (fc.getResult()); });
    };
    cats.selectRow (0);
    refresh();
}

void PresetBrowser::saveAsDialog()
{
    auto* w = new juce::AlertWindow ("Save preset", "Name and category:", juce::MessageBoxIconType::NoIcon);
    w->addTextEditor ("name", proc.presets().currentName().upToFirstOccurrenceOf (" *", false, false));
    w->addComboBox ("cat", PresetManager::categories());
    if (auto* cb = w->getComboBoxComponent ("cat")) cb->setText (proc.presets().currentCategory(), juce::dontSendNotification);
    w->addButton ("SAVE", 1, juce::KeyPress (juce::KeyPress::returnKey)); w->addButton ("CANCEL", 0);
    w->enterModalState (true, juce::ModalCallbackFunction::create ([this, w] (int r)
    {
        if (r != 1) return;
        auto* cb = w->getComboBoxComponent ("cat");
        auto res = proc.presets().saveAs (w->getTextEditorContents ("name"), cb ? cb->getText() : "Experimental");
        if (res.failed()) juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "STOCH", res.getErrorMessage());
        refresh();
    }), true);
}

int PresetBrowser::CatModel::getNumRows() { return PresetManager::categories().size() + 4; }

juce::String PresetBrowser::categoryAt (int row) const
{
    if (row <= 0) return "All";
    if (row == 1) return "Favourites";
    if (row == 2) return "Factory";
    if (row == 3) return "User";
    return PresetManager::categories()[row - 4];
}

void PresetBrowser::CatModel::paintListBoxItem (int row, juce::Graphics& g, int w, int h, bool sel)
{
    if (sel) { g.setColour (col::accent.withAlpha (0.18f)); g.fillRect (0, 0, w, h); }
    g.setColour (sel ? col::led : (row < 4 ? col::accent : col::silk));
    g.setFont (silkFont (12.0f, row < 4));
    g.drawText (o.categoryAt (row).toUpperCase(), 10, 0, w - 12, h, juce::Justification::centredLeft);
}

void PresetBrowser::rebuild()
{
    filtered.clear();
    const auto cat = categoryAt (cats.getSelectedRow());
    const auto q = search.getText().trim().toLowerCase();
    const auto& all = proc.presets().all();
    for (int i = 0; i < (int) all.size(); ++i)
    {
        const auto& p = all[(size_t) i];
        if (cat == "Favourites" && ! p.favorite) continue;
        if (cat == "Factory" && ! p.factory) continue;
        if (cat == "User" && p.factory) continue;
        if (cat != "All" && cat != "Favourites" && cat != "Factory" && cat != "User" && p.category != cat) continue;
        if (q.isNotEmpty() && ! p.name.toLowerCase().contains (q) && ! p.category.toLowerCase().contains (q)) continue;
        filtered.push_back (i);
    }
    presets.updateContent(); presets.repaint();
    updateButtons();
}

void PresetBrowser::refresh() { proc.presets().refresh(); rebuild(); }

const PresetInfo* PresetBrowser::selected() const
{
    const int r = presets.getSelectedRow();
    if (r < 0 || r >= (int) filtered.size()) return nullptr;
    return &proc.presets().all()[(size_t) filtered[(size_t) r]];
}

void PresetBrowser::updateButtons()
{
    const auto* s = selected();
    loadB.setEnabled (s != nullptr);
    favB.setEnabled (s != nullptr);
    renameB.setEnabled (s && ! s->factory);
    deleteB.setEnabled (s && ! s->factory);
    favB.setButtonText (s && s->favorite ? "UNFAVOURITE" : "FAVOURITE");
}

void PresetBrowser::paintListBoxItem (int row, juce::Graphics& g, int w, int h, bool sel)
{
    if (row < 0 || row >= (int) filtered.size()) return;
    const auto& p = proc.presets().all()[(size_t) filtered[(size_t) row]];
    if (sel) { g.setColour (col::accent.withAlpha (0.18f)); g.fillRect (0, 0, w, h); }
    const bool cur = p.name == proc.presets().currentName();
    g.setColour (p.favorite ? col::led : col::line);
    g.setFont (silkFont (13.0f));
    g.drawText (p.favorite ? juce::String (juce::CharPointer_UTF8 ("\xe2\x98\x85")) : juce::String (juce::CharPointer_UTF8 ("\xe2\x98\x86")), 6, 0, 18, h, juce::Justification::centred);
    g.setColour (cur ? col::led : col::displayTxt); g.setFont (silkFont (13.0f, cur));
    g.drawText (p.name, 30, 0, w / 2, h, juce::Justification::centredLeft);
    g.setColour (col::silkDim); g.setFont (silkFont (11.0f, false));
    g.drawText (p.category.toUpperCase(), w / 2 + 20, 0, w / 3, h, juce::Justification::centredLeft);
    g.drawText (p.factory ? "FACTORY" : "USER", w - 90, 0, 80, h, juce::Justification::centredRight);
}

void PresetBrowser::listBoxItemDoubleClicked (int row, const juce::MouseEvent&)
{
    if (row >= 0 && row < (int) filtered.size()) proc.presets().load (proc.presets().all()[(size_t) filtered[(size_t) row]]);
}

void PresetBrowser::paint (juce::Graphics& g)
{
    g.fillAll (col::panel);
    auto r = getLocalBounds().reduced (6).toFloat();
    g.setColour (col::line); g.drawRoundedRectangle (r, 6.0f, 1.0f);
    g.setColour (col::silk); g.setFont (silkFont (16.0f));
    g.drawText ("PRESET BROWSER", 24, 14, 300, 24, juce::Justification::centredLeft);
    g.setColour (col::silkDim); g.setFont (silkFont (11.0f, false));
    int users = 0; for (auto& p : proc.presets().all()) users += p.factory ? 0 : 1;
    g.drawText (juce::String (proc.presets().numFactory()) + " factory  |  " + juce::String (users) + " / 500 user slots  |  " + proc.presets().userDirectory().getFullPathName(),
                24, getHeight() - 34, getWidth() - 48, 20, juce::Justification::centredLeft);
}

void PresetBrowser::resized()
{
    search.setBounds (340, 14, getWidth() - 360, 26);
    cats.setBounds (20, 52, 240, getHeight() - 140);
    presets.setBounds (270, 52, getWidth() - 290, getHeight() - 140);
    int x = 20; const int y = getHeight() - 78;
    for (auto* b : { &loadB, &saveB, &saveAsB, &renameB, &deleteB, &importB, &exportB, &favB, &initB })
    { b->setBounds (x, y, b == &favB ? 120 : 96, 30); x += (b == &favB ? 120 : 96) + 8; }
    closeB.setBounds (getWidth() - 116, y, 96, 30);
}
} // namespace stochui
