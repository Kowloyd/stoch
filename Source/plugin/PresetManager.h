// Preset management: factory + user presets, favourites, A/B, randomiser, import/export.
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include "FactoryPresets.h"

struct PresetInfo
{
    juce::String name, category;
    bool factory = false, favorite = false;
    int factoryIndex = -1;
    juce::File file;
};

class PresetManager
{
public:
    static constexpr int kMaxUserPresets = 500; // capacity of user slots (import/export are not limited)
    static constexpr int kFormatVersion = 1;

    PresetManager (juce::AudioProcessorValueTreeState&, juce::UndoManager&);

    static const juce::StringArray& categories();
    juce::File userDirectory() const;

    void refresh();
    const std::vector<PresetInfo>& all() const { return list; }

    int numFactory() const { return (int) factoryPresets().size(); }
    juce::String factoryName (int i) const;
    void loadFactory (int i);
    int currentFactoryIndex() const { return currentFactory; }
    void setCurrentFactoryIndex (int i) { currentFactory = i; if (i >= 0 && i < numFactory()) { current = factoryName (i); currentCat = factoryPresets()[(size_t) i].category; } }

    void load (const PresetInfo&);
    bool saveOverwrite();                                   // false if current preset is factory/unsaved
    juce::Result saveAs (const juce::String& name, const juce::String& category);
    juce::Result rename (const PresetInfo&, const juce::String& newName);
    juce::Result remove (const PresetInfo&);
    juce::Result importFile (const juce::File&);
    juce::Result exportCurrent (const juce::File&);
    void setFavorite (const PresetInfo&, bool);

    void initPatch();
    void randomize (float amount);
    void step (int delta);                                   // previous / next in the full list

    // A/B comparison
    void toggleAB();
    void copyToOther();
    int  activeAB() const { return abActive; }

    juce::String currentName() const { return current; }
    juce::String currentCategory() const { return currentCat; }
    void setCurrentName (const juce::String& n) { current = n; }
    bool currentIsUser() const { return currentFile.existsAsFile(); }

    // Sequencer pattern bank (64 slots, saved with the host state and with presets)
    static constexpr int kPatterns = 64;
    void storePattern (int slot);
    bool loadPattern (int slot);
    bool patternStored (int slot) const;
    int  currentPattern() const { return patternSlot; }
    void setCurrentPattern (int slot) { patternSlot = juce::jlimit (0, kPatterns - 1, slot); }
    juce::ValueTree patternsTree() const { return patterns.createCopy(); }
    void setPatternsTree (const juce::ValueTree& t) { if (t.hasType ("PATTERNS")) patterns = t.createCopy(); }

    std::function<void()> onChange; // GUI refresh hook (message thread)

private:
    void applyTree (const juce::ValueTree& params);
    void setAllDefault();
    juce::ValueTree paramsOnly() const;
    juce::File favouritesFile() const { return userDirectory().getParentDirectory().getChildFile ("favorites.xml"); }
    void loadFavourites(); void saveFavourites();
    juce::String keyOf (const PresetInfo& p) const { return (p.factory ? "F:" : "U:") + p.category + "/" + p.name; }
    void changed() { if (onChange) onChange(); }

    juce::AudioProcessorValueTreeState& apvts;
    juce::UndoManager& undo;
    std::vector<PresetInfo> list;
    juce::StringArray favourites;
    juce::String current { "Init" }, currentCat { "Analog" };
    juce::File currentFile;
    int currentFactory = -1;
    juce::ValueTree ab[2];
    int abActive = 0;
    juce::Random rnd;
    juce::ValueTree patterns { "PATTERNS" };
    int patternSlot = 0;
};
