// Preset browser overlay: search, categories, favourites, load / save / rename / delete / import / export.
#pragma once
#include "Widgets.h"
#include "plugin/PresetManager.h"

class StochProcessor;

namespace stochui
{
class PresetBrowser : public juce::Component, private juce::ListBoxModel, private juce::TextEditor::Listener
{
public:
    explicit PresetBrowser (StochProcessor&);
    void refresh();
    void paint (juce::Graphics&) override;
    void resized() override;
    std::function<void()> onClose;
    void saveAsDialog();

private:
    // preset list model
    int getNumRows() override { return (int) filtered.size(); }
    void paintListBoxItem (int row, juce::Graphics&, int w, int h, bool selected) override;
    void listBoxItemDoubleClicked (int row, const juce::MouseEvent&) override;
    void selectedRowsChanged (int) override { updateButtons(); }
    void textEditorTextChanged (juce::TextEditor&) override { rebuild(); }

    struct CatModel : juce::ListBoxModel
    {
        PresetBrowser& o; explicit CatModel (PresetBrowser& b) : o (b) {}
        int getNumRows() override;
        void paintListBoxItem (int row, juce::Graphics&, int w, int h, bool selected) override;
        void selectedRowsChanged (int) override { o.rebuild(); }
    };

    void rebuild();
    void updateButtons();
    const ::PresetInfo* selected() const;
    juce::String categoryAt (int row) const;

    StochProcessor& proc;
    CatModel catModel { *this };
    juce::ListBox cats { "cats", nullptr }, presets { "presets", nullptr };
    juce::TextEditor search;
    juce::TextButton loadB { "LOAD" }, saveB { "SAVE" }, saveAsB { "SAVE AS" }, renameB { "RENAME" }, deleteB { "DELETE" },
                     importB { "IMPORT" }, exportB { "EXPORT" }, favB { "FAVOURITE" }, initB { "INIT" }, closeB { "CLOSE" };
    std::vector<int> filtered;
    std::unique_ptr<juce::FileChooser> chooser;
};
} // namespace stochui
