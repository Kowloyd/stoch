#include "PresetManager.h"
#include "core/Params.h"

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& s, juce::UndoManager& u) : apvts (s), undo (u)
{
    userDirectory().createDirectory();
    loadFavourites();
    refresh();
}

const juce::StringArray& PresetManager::categories()
{
    static const juce::StringArray c { "Cinematic", "Ambient", "Organic", "Metallic", "Digital", "Bass", "Experimental", "Percussion",
                                       "Sequences", "FX", "Drones", "Textures", "Sci-Fi", "Lush Pads", "Analog", "Evolving" };
    return c;
}

juce::File PresetManager::userDirectory() const
{
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
        .getChildFile ("STOCH").getChildFile ("Presets");
}

void PresetManager::refresh()
{
    list.clear();
    const auto& f = factoryPresets();
    for (int i = 0; i < (int) f.size(); ++i)
    {
        PresetInfo p; p.name = f[(size_t) i].name; p.category = f[(size_t) i].category; p.factory = true; p.factoryIndex = i;
        p.favorite = favourites.contains (keyOf (p));
        list.push_back (p);
    }
    for (const auto& file : userDirectory().findChildFiles (juce::File::findFiles, true, "*.stochpreset"))
    {
        auto xml = juce::XmlDocument::parse (file);
        if (! xml || ! xml->hasTagName ("STOCHPRESET")) continue;
        PresetInfo p; p.name = xml->getStringAttribute ("name", file.getFileNameWithoutExtension());
        p.category = xml->getStringAttribute ("category", "Experimental"); p.file = file;
        p.favorite = favourites.contains (keyOf (p));
        list.push_back (p);
    }
    std::stable_sort (list.begin(), list.end(), [] (const PresetInfo& a, const PresetInfo& b)
    {
        if (a.factory != b.factory) return a.factory;
        if (a.category != b.category) return a.category < b.category;
        return a.name.compareNatural (b.name) < 0;
    });
}

juce::String PresetManager::factoryName (int i) const
{
    const auto& f = factoryPresets();
    return juce::isPositiveAndBelow (i, (int) f.size()) ? juce::String (f[(size_t) i].name) : juce::String ("Init");
}

void PresetManager::setAllDefault()
{
    for (auto* p : apvts.processor.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
            rp->setValueNotifyingHost (rp->getDefaultValue());
}

void PresetManager::loadFactory (int i)
{
    const auto& f = factoryPresets();
    if (! juce::isPositiveAndBelow (i, (int) f.size())) return;
    undo.beginNewTransaction();
    setAllDefault();
    for (auto& [id, value] : f[(size_t) i].values)
        if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (value));
        else jassertfalse; // unknown id in factory table
    current = f[(size_t) i].name; currentCat = f[(size_t) i].category; currentFile = juce::File(); currentFactory = i;
    changed();
}

void PresetManager::applyTree (const juce::ValueTree& params)
{
    undo.beginNewTransaction();
    setAllDefault();
    for (auto child : params)
    {
        const auto id = child.getProperty ("id").toString();
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 ((float) (double) child.getProperty ("value")));
    }
}

juce::ValueTree PresetManager::paramsOnly() const
{
    juce::ValueTree t ("PARAMS");
    for (auto* p : apvts.processor.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
        {
            juce::ValueTree c ("P");
            c.setProperty ("id", rp->paramID, nullptr);
            c.setProperty ("value", rp->convertFrom0to1 (rp->getValue()), nullptr);
            t.appendChild (c, nullptr);
        }
    return t;
}

void PresetManager::load (const PresetInfo& p)
{
    if (p.factory) { loadFactory (p.factoryIndex); return; }
    auto xml = juce::XmlDocument::parse (p.file);
    if (! xml) return;
    if (auto* params = xml->getChildByName ("PARAMS"))
        applyTree (juce::ValueTree::fromXml (*params));
    if (auto* pt = xml->getChildByName ("PATTERNS"))
        setPatternsTree (juce::ValueTree::fromXml (*pt));
    current = p.name; currentCat = p.category; currentFile = p.file; currentFactory = -1;
    changed();
}

static juce::Result writePreset (const juce::File& f, const juce::String& name, const juce::String& cat, const juce::ValueTree& params,
                                 const juce::ValueTree& patterns = {})
{
    juce::XmlElement root ("STOCHPRESET");
    root.setAttribute ("version", PresetManager::kFormatVersion);
    root.setAttribute ("name", name);
    root.setAttribute ("category", cat);
    root.setAttribute ("plugin", "STOCH");
    if (auto px = params.createXml()) root.addChildElement (px.release());
    if (patterns.isValid() && patterns.getNumChildren() > 0)
        if (auto pt = patterns.createXml()) root.addChildElement (pt.release());
    f.getParentDirectory().createDirectory();
    return root.writeTo (f) ? juce::Result::ok() : juce::Result::fail ("Could not write " + f.getFullPathName());
}

bool PresetManager::saveOverwrite()
{
    if (! currentIsUser()) return false;
    return writePreset (currentFile, current, currentCat, paramsOnly(), patterns).wasOk();
}

juce::Result PresetManager::saveAs (const juce::String& name, const juce::String& category)
{
    const auto clean = juce::File::createLegalFileName (name.trim());
    if (clean.isEmpty()) return juce::Result::fail ("Please enter a preset name.");
    int users = 0; for (auto& p : list) users += p.factory ? 0 : 1;
    const auto file = userDirectory().getChildFile (category).getChildFile (clean + ".stochpreset");
    if (! file.existsAsFile() && users >= kMaxUserPresets) return juce::Result::fail ("All 500 user preset slots are in use.");
    auto r = writePreset (file, name.trim(), category, paramsOnly(), patterns);
    if (r.wasOk()) { current = name.trim(); currentCat = category; currentFile = file; currentFactory = -1; refresh(); changed(); }
    return r;
}

juce::Result PresetManager::rename (const PresetInfo& p, const juce::String& newName)
{
    if (p.factory) return juce::Result::fail ("Factory presets cannot be renamed.");
    auto xml = juce::XmlDocument::parse (p.file);
    if (! xml) return juce::Result::fail ("Preset file unreadable.");
    xml->setAttribute ("name", newName.trim());
    const auto dest = p.file.getSiblingFile (juce::File::createLegalFileName (newName.trim()) + ".stochpreset");
    if (dest != p.file && dest.existsAsFile()) return juce::Result::fail ("A preset with that name already exists.");
    if (! xml->writeTo (dest)) return juce::Result::fail ("Could not write file.");
    if (dest != p.file) p.file.deleteFile();
    if (currentFile == p.file) { currentFile = dest; current = newName.trim(); }
    refresh(); changed();
    return juce::Result::ok();
}

juce::Result PresetManager::remove (const PresetInfo& p)
{
    if (p.factory) return juce::Result::fail ("Factory presets cannot be deleted.");
    if (! p.file.moveToTrash() && ! p.file.deleteFile()) return juce::Result::fail ("Could not delete file.");
    if (currentFile == p.file) currentFile = juce::File();
    refresh(); changed();
    return juce::Result::ok();
}

juce::Result PresetManager::importFile (const juce::File& f)
{
    auto xml = juce::XmlDocument::parse (f);
    if (! xml || ! xml->hasTagName ("STOCHPRESET")) return juce::Result::fail ("Not a STOCH preset file.");
    if (xml->getIntAttribute ("version", 0) > kFormatVersion) return juce::Result::fail ("Preset was made with a newer STOCH version.");
    const auto cat = xml->getStringAttribute ("category", "Experimental");
    const auto dest = userDirectory().getChildFile (cat).getChildFile (f.getFileName());
    dest.getParentDirectory().createDirectory();
    if (! f.copyFileTo (dest)) return juce::Result::fail ("Could not copy file.");
    refresh(); changed();
    return juce::Result::ok();
}

juce::Result PresetManager::exportCurrent (const juce::File& f)
{
    return writePreset (f.withFileExtension ("stochpreset"), current, currentCat, paramsOnly(), patterns);
}

void PresetManager::setFavorite (const PresetInfo& p, bool fav)
{
    const auto k = keyOf (p);
    if (fav) favourites.addIfNotAlreadyThere (k); else favourites.removeString (k);
    saveFavourites(); refresh(); changed();
}

void PresetManager::loadFavourites()
{
    favourites.clear();
    if (auto xml = juce::XmlDocument::parse (favouritesFile()))
        for (auto* e : xml->getChildIterator()) favourites.add (e->getStringAttribute ("key"));
}

void PresetManager::saveFavourites()
{
    juce::XmlElement root ("FAVORITES");
    for (auto& k : favourites) root.createNewChildElement ("F")->setAttribute ("key", k);
    root.writeTo (favouritesFile());
}

void PresetManager::initPatch()
{
    undo.beginNewTransaction();
    setAllDefault();
    current = "Init"; currentCat = "Analog"; currentFile = juce::File(); currentFactory = -1;
    changed();
}

void PresetManager::randomize (float amount)
{
    undo.beginNewTransaction();
    const auto& defs = stoch::paramDefs();
    static const juce::StringArray skipGroups { "Master", "Arpeggiator", "Sequencer", "Sequencer Steps", "Synth Mod", "Global Mod", "Macros" };
    for (const auto& d : defs)
    {
        if (skipGroups.contains (d.group)) continue;
        if (d.type == stoch::PType::Bool) continue;                 // never toggles engines / effects on or off
        if (juce::String (d.id).endsWith ("seed")) continue;
        auto* p = apvts.getParameter (d.id);
        if (! p) continue;
        if (d.type == stoch::PType::Choice)
        {
            if (rnd.nextFloat() < amount * 0.3f) p->setValueNotifyingHost (rnd.nextFloat());
            continue;
        }
        float v = p->getValue() + (rnd.nextFloat() - 0.5f) * amount;
        if (juce::String (d.id).endsWith ("level")) v = juce::jlimit (0.15f, 0.85f, v);
        if (juce::String (d.id).endsWith ("_fb")) v = juce::jmin (v, 0.8f);
        p->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, v));
    }
    current = current.upToFirstOccurrenceOf (" *", false, false) + " *";
    currentFile = juce::File(); currentFactory = -1;
    changed();
}

void PresetManager::step (int delta)
{
    if (list.empty()) return;
    int idx = -1;
    for (int i = 0; i < (int) list.size(); ++i)
        if ((list[(size_t) i].factory && list[(size_t) i].factoryIndex == currentFactory && currentFactory >= 0)
            || (! list[(size_t) i].factory && list[(size_t) i].file == currentFile && currentFile != juce::File()))
            idx = i;
    idx = (idx + delta + (int) list.size()) % (int) list.size();
    load (list[(size_t) idx]);
}

void PresetManager::toggleAB()
{
    ab[abActive] = paramsOnly();
    abActive ^= 1;
    if (ab[abActive].isValid()) applyTree (ab[abActive]);
    else ab[abActive] = ab[abActive ^ 1].createCopy();
    changed();
}

void PresetManager::copyToOther()
{
    ab[abActive ^ 1] = paramsOnly();
    changed();
}

// ---------------------------------------------------------------------------- pattern bank
static bool isSeqStepParam (const juce::String& id)
{
    return id == "sq_len" || (id.startsWith ("sq") && id.containsChar ('_') && id.substring (2, 3).containsOnly ("0123456789"));
}

void PresetManager::storePattern (int slot)
{
    slot = juce::jlimit (0, kPatterns - 1, slot);
    juce::ValueTree pat ("PAT");
    pat.setProperty ("slot", slot, nullptr);
    for (auto* p : apvts.processor.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p); rp && isSeqStepParam (rp->paramID))
        {
            juce::ValueTree c ("P");
            c.setProperty ("id", rp->paramID, nullptr);
            c.setProperty ("value", rp->convertFrom0to1 (rp->getValue()), nullptr);
            pat.appendChild (c, nullptr);
        }
    for (auto old : patterns) if ((int) old.getProperty ("slot") == slot) { patterns.removeChild (old, nullptr); break; }
    patterns.appendChild (pat, nullptr);
    patternSlot = slot;
    changed();
}

bool PresetManager::patternStored (int slot) const
{
    for (auto pat : patterns) if ((int) pat.getProperty ("slot") == slot) return true;
    return false;
}

bool PresetManager::loadPattern (int slot)
{
    for (auto pat : patterns)
        if ((int) pat.getProperty ("slot") == slot)
        {
            undo.beginNewTransaction();
            for (auto c : pat)
                if (auto* p = apvts.getParameter (c.getProperty ("id").toString()))
                    p->setValueNotifyingHost (p->convertTo0to1 ((float) (double) c.getProperty ("value")));
            patternSlot = slot;
            changed();
            return true;
        }
    patternSlot = slot;
    return false;
}
