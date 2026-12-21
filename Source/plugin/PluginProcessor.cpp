#include "PluginProcessor.h"
#include "gui/PluginEditor.h"

namespace
{
juce::String formatValue (const stoch::ParamDef& d, float v)
{
    if (d.unit == "Hz")  return v >= 1000.0f ? juce::String (v / 1000.0f, 2) + " kHz" : juce::String (v, v < 100.0f ? 1 : 0) + " Hz";
    if (d.unit == "s")   return v < 1.0f ? juce::String (v * 1000.0f, 0) + " ms" : juce::String (v, 2) + " s";
    if (d.unit == "ms")  return v >= 1000.0f ? juce::String (v / 1000.0f, 2) + " s" : juce::String (v, 1) + " ms";
    if (d.unit == "dB")  return juce::String (v, 1) + " dB";
    if (d.unit == "st")  return (v > 0 ? "+" : "") + juce::String (v, 1) + " st";
    if (d.unit == "ct")  return (v > 0 ? "+" : "") + juce::String (v, 0) + " ct";
    if (d.unit == "/s")  return juce::String (v, 1) + " /s";
    if (d.min == 0.0f && d.max == 1.0f) return juce::String (juce::roundToInt (v * 100.0f)) + " %";
    if (d.min == -1.0f && d.max == 1.0f) return (v > 0 ? "+" : "") + juce::String (juce::roundToInt (v * 100.0f)) + " %";
    return juce::String (v, 2);
}
} // namespace

juce::AudioProcessorValueTreeState::ParameterLayout StochProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    std::vector<std::unique_ptr<juce::AudioProcessorParameterGroup>> groups;
    std::map<std::string, juce::AudioProcessorParameterGroup*> byName;

    for (const auto& d : stoch::paramDefs())
    {
        auto it = byName.find (d.group);
        if (it == byName.end())
        {
            const auto gid = juce::String (d.group).removeCharacters (" /-").toLowerCase();
            groups.push_back (std::make_unique<juce::AudioProcessorParameterGroup> (gid, d.group, " | "));
            it = byName.emplace (d.group, groups.back().get()).first;
        }
        const juce::ParameterID pid { d.id, 1 };
        std::unique_ptr<juce::RangedAudioParameter> p;
        switch (d.type)
        {
            case stoch::PType::Bool:
                p = std::make_unique<juce::AudioParameterBool> (pid, d.name, d.def > 0.5f);
                break;
            case stoch::PType::Choice:
            {
                juce::StringArray ch; for (auto& c : d.choices) ch.add (c);
                p = std::make_unique<juce::AudioParameterChoice> (pid, d.name, ch, (int) d.def);
                break;
            }
            case stoch::PType::Int:
                p = std::make_unique<juce::AudioParameterInt> (pid, d.name, (int) d.min, (int) d.max, (int) d.def);
                break;
            default:
            {
                juce::NormalisableRange<float> r (d.min, d.max);
                if (d.centre > d.min && d.centre < d.max) r.setSkewForCentre (d.centre);
                const auto def = d; // copy for lambda
                auto attrs = juce::AudioParameterFloatAttributes()
                                 .withLabel (d.unit)
                                 .withStringFromValueFunction ([def] (float v, int) { return formatValue (def, v); });
                p = std::make_unique<juce::AudioParameterFloat> (pid, d.name, r, d.def, attrs);
                break;
            }
        }
        it->second->addChild (std::move (p));
    }
    for (auto& g : groups) layout.add (std::move (g));
    return layout;
}

StochProcessor::StochProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, &undoManager, "STOCH", createLayout())
{
    const auto& defs = stoch::paramDefs();
    raw.resize (defs.size()); params.resize (defs.size());
    for (size_t i = 0; i < defs.size(); ++i)
    {
        raw[i] = apvts.getRawParameterValue (defs[i].id);
        params[i] = apvts.getParameter (defs[i].id);
        jassert (raw[i] != nullptr && params[i] != nullptr);
    }
    for (auto& c : ccMap) c.store (-1);
    midiScratch.resize (4096);
    presetManager = std::make_unique<PresetManager> (apvts, undoManager);
    startTimerHz (30);
}

StochProcessor::~StochProcessor() { stopTimer(); }

bool StochProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void StochProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    lastSampleRate = sampleRate;
    // engine.prepare() allocates — called here, never on the audio callback
    float* p = dsp.params();
    for (size_t i = 0; i < raw.size(); ++i) p[i] = raw[i]->load (std::memory_order_relaxed);
    dsp.prepare (sampleRate, samplesPerBlock);
    monoScratch.assign ((size_t) std::max (samplesPerBlock, 512), 0.0f);
    setLatencySamples (0); // spectral paths are parallel sends: no PDC on the dry path
}

void StochProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const auto t0 = juce::Time::getHighResolutionTicks();
    const int n = buffer.getNumSamples();

    if (panicRequest.exchange (false)) dsp.panic();
    float* p = dsp.params();
    for (size_t i = 0; i < raw.size(); ++i) p[i] = raw[i]->load (std::memory_order_relaxed);

    // ---- MIDI in (+ MIDI learn / CC mapping)
    int count = 0;
    const int armed = learnArmed.load (std::memory_order_relaxed);
    for (const auto md : midi)
    {
        const auto* d = md.data;
        if (md.numBytes < 1 || md.numBytes > 3) continue;
        stoch::MidiMsg m; m.offset = juce::jlimit (0, n - 1, md.samplePosition);
        m.status = d[0]; m.d1 = md.numBytes > 1 ? d[1] : 0; m.d2 = md.numBytes > 2 ? d[2] : 0;
        if ((m.status & 0xF0) == 0xB0)
        {
            if (armed >= 0 && m.d1 != 64 && m.d1 < 120)
            {
                for (auto& c : ccMap) if (c.load() == armed) c.store (-1);
                ccMap[(size_t) m.d1].store (armed);
                learnedCc.store (m.d1);
                learnArmed.store (-1);
            }
            const int target = ccMap[(size_t) (m.d1 & 0x7F)].load (std::memory_order_relaxed);
            if (target >= 0)
            {
                const float v01 = (float) m.d2 / 127.0f;
                p[target] = params[(size_t) target]->convertFrom0to1 (v01);
                int s1, z1, s2, z2;
                ccFifo.prepareToWrite (1, s1, z1, s2, z2);
                if (z1 > 0) { ccEvents[(size_t) s1] = { target, v01 }; ccFifo.finishedWrite (1); }
            }
        }
        if (count < (int) midiScratch.size()) midiScratch[(size_t) count++] = m;
    }

    // ---- host transport
    stoch::Transport tr;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            tr.bpm = pos->getBpm().orFallback (120.0);
            tr.playing = pos->getIsPlaying();
            if (auto ppq = pos->getPpqPosition()) { tr.ppq = *ppq; tr.hostHasPpq = true; }
            if (auto ts = pos->getTimeSignature()) { tr.timeSigNum = ts->numerator; tr.timeSigDen = ts->denominator; }
        }
    tr.bpm = juce::jlimit (20.0, 999.0, tr.bpm);

    // ---- render
    buffer.clear();
    stoch::NoteSink out;
    if (buffer.getNumChannels() > 1)
        dsp.process (buffer.getWritePointer (0), buffer.getWritePointer (1), n, midiScratch.data(), count, tr, &out);
    else
    {
        // mono output: render stereo, fold to mono (-3 dB). Large host blocks are split so the
        // scratch buffer (sized in prepareToPlay) is never reallocated on the audio thread.
        float* M = buffer.getWritePointer (0);
        const int cap = (int) monoScratch.size();
        for (int pos = 0; pos < n; pos += cap)
        {
            const int len = std::min (cap, n - pos);
            int first = 0, num = 0;
            for (int k = 0; k < count; ++k) if (midiScratch[(size_t) k].offset < pos) ++first; else if (midiScratch[(size_t) k].offset < pos + len) ++num;
            for (int k = first; k < first + num; ++k) midiScratch[(size_t) k].offset -= pos;
            std::fill (monoScratch.begin(), monoScratch.begin() + len, 0.0f);
            stoch::NoteSink part;
            dsp.process (M + pos, monoScratch.data(), len, midiScratch.data() + first, num, tr, &part);
            for (int i = 0; i < len; ++i) M[pos + i] = (M[pos + i] + monoScratch[(size_t) i]) * 0.7071f;
            for (int k = 0; k < part.count; ++k) { auto e = part.ev[k]; e.offset += pos; out.push (e); }
            tr.ppq += (double) len * tr.bpm / 60.0 / std::max (1.0, lastSampleRate);
        }
    }

    midi.clear();
    for (int k = 0; k < out.count; ++k)
    {
        const auto& e = out.ev[k];
        const int off = juce::jlimit (0, n - 1, e.offset);
        if (e.on) midi.addEvent (juce::MidiMessage::noteOn (1, e.note, juce::jlimit (0.0f, 1.0f, e.vel)), off);
        else      midi.addEvent (juce::MidiMessage::noteOff (1, e.note), off);
    }

    const double secs = juce::Time::highResolutionTicksToSeconds (juce::Time::getHighResolutionTicks() - t0);
    const double budget = (double) n / std::max (1.0, lastSampleRate);
    const float load = (float) (secs / budget);
    cpuLoad.store (cpuLoad.load (std::memory_order_relaxed) * 0.9f + load * 0.1f, std::memory_order_relaxed);
}

void StochProcessor::timerCallback()
{
    int s1, z1, s2, z2;
    const int ready = ccFifo.getNumReady();
    if (ready > 0)
    {
        ccFifo.prepareToRead (ready, s1, z1, s2, z2);
        for (int i = 0; i < z1; ++i) { auto& e = ccEvents[(size_t) (s1 + i)]; params[(size_t) e.param]->setValueNotifyingHost (e.value01); }
        for (int i = 0; i < z2; ++i) { auto& e = ccEvents[(size_t) (s2 + i)]; params[(size_t) e.param]->setValueNotifyingHost (e.value01); }
        ccFifo.finishedRead (z1 + z2);
    }
    if (! juce::ModifierKeys::currentModifiers.isAnyMouseButtonDown())
        undoManager.beginNewTransaction();
}

void StochProcessor::clearMidiLearn (int paramIndex)
{
    for (auto& c : ccMap) if (c.load() == paramIndex) c.store (-1);
}

int StochProcessor::ccForParam (int paramIndex) const
{
    for (size_t c = 0; c < ccMap.size(); ++c) if (ccMap[c].load() == paramIndex) return (int) c;
    return -1;
}

// ---------------------------------------------------------------------------- programs = factory presets
int StochProcessor::getNumPrograms() { return std::max (1, presetManager->numFactory()); }
int StochProcessor::getCurrentProgram() { return std::max (0, presetManager->currentFactoryIndex()); }
void StochProcessor::setCurrentProgram (int i) { presetManager->loadFactory (i); }
const juce::String StochProcessor::getProgramName (int i) { return presetManager->factoryName (i); }

// ---------------------------------------------------------------------------- state
void StochProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto st = apvts.copyState();
    st.setProperty ("stateVersion", kStateVersion, nullptr);
    st.setProperty ("uiScale", uiScale, nullptr);
    st.setProperty ("presetName", presetManager->currentName(), nullptr);
    st.setProperty ("presetCategory", presetManager->currentCategory(), nullptr);
    st.setProperty ("factoryIndex", presetManager->currentFactoryIndex(), nullptr);
    auto map = st.getOrCreateChildWithName ("MIDIMAP", nullptr);
    map.removeAllChildren (nullptr);
    const auto& defs = stoch::paramDefs();
    for (size_t c = 0; c < ccMap.size(); ++c)
        if (const int pi = ccMap[c].load(); pi >= 0)
        {
            juce::ValueTree m ("MAP"); m.setProperty ("cc", (int) c, nullptr); m.setProperty ("param", juce::String (defs[(size_t) pi].id), nullptr);
            map.appendChild (m, nullptr);
        }
    if (auto old = st.getChildWithName ("PATTERNS"); old.isValid()) st.removeChild (old, nullptr);
    st.appendChild (presetManager->patternsTree(), nullptr);
    st.setProperty ("patternSlot", presetManager->currentPattern(), nullptr);
    if (auto xml = st.createXml()) copyXmlToBinary (*xml, dest);
}

void StochProcessor::setStateInformation (const void* data, int size)
{
    auto xml = getXmlFromBinary (data, size);
    if (! xml) return;
    auto st = juce::ValueTree::fromXml (*xml);
    if (! st.hasType (apvts.state.getType())) return;
    const int version = st.getProperty ("stateVersion", 0);
    juce::ignoreUnused (version); // v1 is the first format; future migrations go here
    uiScale = (float) (double) st.getProperty ("uiScale", 1.0);
    presetManager->setCurrentName (st.getProperty ("presetName", "Init").toString());
    for (auto& c : ccMap) c.store (-1);
    if (auto map = st.getChildWithName ("MIDIMAP"); map.isValid())
        for (auto m : map)
        {
            const int cc = m.getProperty ("cc", -1);
            const int pi = stoch::findParam (m.getProperty ("param").toString().toStdString());
            if (cc >= 0 && cc < 128 && pi >= 0) ccMap[(size_t) cc].store (pi);
        }
    presetManager->setPatternsTree (st.getChildWithName ("PATTERNS"));
    presetManager->setCurrentPattern (st.getProperty ("patternSlot", 0));
    apvts.replaceState (st);
    const int fi = st.getProperty ("factoryIndex", -1);
    presetManager->setCurrentFactoryIndex (fi);
    if (fi < 0) presetManager->setCurrentName (st.getProperty ("presetName", "Init").toString());
    updateHostDisplay (juce::AudioProcessorListener::ChangeDetails().withProgramChanged (true));
}

juce::AudioProcessorEditor* StochProcessor::createEditor() { return new StochEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new StochProcessor(); }
