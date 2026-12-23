// Minimal VST3 host: loads the built STOCH.vst3 exactly like a DAW would and checks it.
#include <juce_audio_processors/juce_audio_processors.h>
static int fails = 0;
#define CHECK(c, m) do { bool ok_ = (c); std::printf ("  [%s] %s\n", ok_ ? "ok" : "FAIL", juce::String (m).toRawUTF8()); if (! ok_) ++fails; } while (0)

static float render (juce::AudioPluginInstance& p, double sr, int bs, double seconds, bool notes, float* peakOut, bool& finite)
{
    p.setPlayConfigDetails (0, 2, sr, bs); p.prepareToPlay (sr, bs);
    juce::AudioBuffer<float> b (2, bs); double e = 0; float pk = 0; finite = true; long n = 0;
    const int blocks = (int) (seconds * sr / bs);
    for (int i = 0; i < blocks; ++i)
    {
        juce::MidiBuffer m;
        if (notes && i == 0) for (int nn : { 48, 55, 60, 64 }) m.addEvent (juce::MidiMessage::noteOn (1, nn, (juce::uint8) 100), 0);
        if (notes && i == blocks / 2) for (int nn : { 48, 55, 60, 64 }) m.addEvent (juce::MidiMessage::noteOff (1, nn), 0);
        b.clear(); p.processBlock (b, m);
        for (int c = 0; c < 2; ++c) for (int s = 0; s < bs; ++s) { const float v = b.getSample (c, s); if (! std::isfinite (v)) finite = false; e += v * v; pk = std::max (pk, std::abs (v)); ++n; }
    }
    p.releaseResources();
    if (peakOut) *peakOut = pk;
    return (float) std::sqrt (e / std::max (1L, n));
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    juce::AudioPluginFormatManager fm; fm.addFormat (new juce::VST3PluginFormat());
    juce::OwnedArray<juce::PluginDescription> descs;
    juce::VST3PluginFormat vst3;
    vst3.findAllTypesForFile (descs, argv[1]);
    CHECK (descs.size() == 1, "VST3 bundle scanned: " + juce::String (descs.size()) + " plugin(s)");
    if (descs.isEmpty()) return 1;
    auto& d = *descs[0];
    std::printf ("  name=%s vendor=%s category=%s instrument=%d version=%s\n", d.name.toRawUTF8(), d.manufacturerName.toRawUTF8(), d.category.toRawUTF8(), (int) d.isInstrument, d.version.toRawUTF8());
    CHECK (d.isInstrument && d.name == "STOCH", "reported as an instrument named STOCH");
    juce::String err;
    auto inst = fm.createPluginInstance (d, 48000, 512, err);
    CHECK (inst != nullptr, "instance created " + err);
    if (! inst) return 1;
    CHECK (inst->acceptsMidi() && inst->producesMidi(), "MIDI in + MIDI out");
    int own = 0, ccEmu = 0, other = 0;
    for (auto* p : inst->getParameters()) { const auto n = p->getName (64); if (n.startsWith ("MIDI CC")) ++ccEmu; else ++own; }
    std::printf ("  host sees %d parameters: %d STOCH + %d VST3 MIDI-CC helper parameters (added by the JUCE VST3 wrapper)\n", inst->getParameters().size(), own, ccEmu);
    juce::ignoreUnused (other);
    CHECK (own >= 1367, "all 1367 STOCH parameters exposed to the host");
    CHECK (inst->getNumPrograms() == 500, "factory programs: " + juce::String (inst->getNumPrograms()));

    bool fin; float pk;
    float rms = render (*inst, 48000, 512, 3.0, true, &pk, fin);
    CHECK (fin && rms > 0.003f && pk <= 1.0f, "Init patch plays a chord: rms " + juce::String (rms, 4) + ", peak " + juce::String (pk, 3));
    float sil = render (*inst, 48000, 512, 1.0, false, &pk, fin);
    // tail may ring; just check finiteness
    CHECK (fin, "no notes: finite output");

    // every factory program
    int ok = 0;
    for (int i = 0; i < inst->getNumPrograms(); ++i)
    {
        inst->setCurrentProgram (i);
        float r = render (*inst, 48000, 512, 1.5, true, &pk, fin);
        if (fin && pk <= 1.0f && r > 0.001f) ++ok;
        else std::printf ("     program %d %s rms %.4f peak %.3f\n", i, inst->getProgramName (i).toRawUTF8(), r, pk);
    }
    CHECK (ok == inst->getNumPrograms(), "all programs load and play through the host: " + juce::String (ok) + "/" + juce::String (inst->getNumPrograms()));

    // sample rates / block sizes
    bool allFin = true;
    for (double sr : { 44100.0, 88200.0, 96000.0, 192000.0 }) for (int bs : { 32, 64, 441, 1024, 2048 }) { render (*inst, sr, bs, 0.3, true, &pk, fin); allFin &= fin; }
    CHECK (allFin, "44.1/88.2/96/192 kHz x block sizes 32/64/441/1024/2048");

    // mono output layout
    {
        juce::AudioProcessor::BusesLayout mono; mono.outputBuses.add (juce::AudioChannelSet::mono());
        const bool ok = inst->setBusesLayout (mono);
        bool mf = true; float mpk = 0; double me = 0;
        if (ok)
        {
            inst->prepareToPlay (48000, 4096);
            juce::AudioBuffer<float> mb (1, 4096);
            for (int i = 0; i < 24; ++i)
            {
                juce::MidiBuffer m; if (i == 0) m.addEvent (juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100), 100);
                mb.clear(); inst->processBlock (mb, m);
                for (int s2 = 0; s2 < 4096; ++s2) { const float v = mb.getSample (0, s2); mf &= std::isfinite (v); mpk = std::max (mpk, std::abs (v)); me += v * v; }
            }
            inst->releaseResources();
            juce::AudioProcessor::BusesLayout st; st.outputBuses.add (juce::AudioChannelSet::stereo()); inst->setBusesLayout (st);
        }
        CHECK (ok && mf && me > 0.01, "mono output bus (4096-sample host blocks): peak " + juce::String (mpk, 3));
    }

    // automation via host parameter API
    auto* cutoff = inst->getParameters()[0];
    for (auto* p : inst->getParameters()) if (p->getName (64) == "Cutoff") cutoff = p;
    cutoff->setValueNotifyingHost (0.1f);
    CHECK (std::abs (cutoff->getValue() - 0.1f) < 1e-3f, "host automation sets '" + cutoff->getName (32) + "' -> " + cutoff->getCurrentValueAsText());

    // state round trip
    inst->setCurrentProgram (5);
    cutoff->setValueNotifyingHost (0.33f);
    juce::MemoryBlock st; inst->getStateInformation (st);
    std::vector<float> before; for (auto* p : inst->getParameters()) before.push_back (p->getValue());
    inst->setCurrentProgram (0);
    inst->setStateInformation (st.getData(), (int) st.getSize());
    int diff = 0; int k = 0;
    for (auto* p : inst->getParameters()) { if (std::abs (p->getValue() - before[(size_t) k]) > 1e-4f) { ++diff; std::printf ("     differs: '%s' %.4f -> %.4f\n", p->getName (64).toRawUTF8(), before[(size_t) k], p->getValue()); } ++k; }
    CHECK (diff == 0, "state save -> load restores all parameters (" + juce::String ((int) st.getSize()) + " bytes, " + juce::String (diff) + " differ)");

    // editor
    std::unique_ptr<juce::AudioProcessorEditor> ed (inst->createEditorIfNeeded());
    CHECK (ed != nullptr && ed->getWidth() == 1500 && ed->getHeight() == 950, "editor opens at " + (ed ? juce::String (ed->getWidth()) + "x" + juce::String (ed->getHeight()) : juce::String ("-")));
    if (ed)
    {
        auto img = ed->createComponentSnapshot (ed->getLocalBounds());
        juce::FileOutputStream os (juce::File::getCurrentWorkingDirectory().getChildFile ("hosted_editor.png")); os.setPosition (0); os.truncate();
        juce::PNGImageFormat().writeImageToStream (img, os);
        ed.reset();
    }
    // stress: rapid program changes while processing
    inst->setPlayConfigDetails (0, 2, 48000, 256); inst->prepareToPlay (48000, 256);
    juce::AudioBuffer<float> b (2, 256); bool sf = true;
    for (int i = 0; i < 400; ++i)
    {
        if (i % 10 == 0) inst->setCurrentProgram ((i / 10) % inst->getNumPrograms());
        juce::MidiBuffer m; m.addEvent (juce::MidiMessage::noteOn (1, 40 + (i % 30), (juce::uint8) 90), i % 256);
        if (i > 5) m.addEvent (juce::MidiMessage::noteOff (1, 40 + ((i - 5) % 30)), 0);
        inst->processBlock (b, m);
        for (int c = 0; c < 2; ++c) for (int s = 0; s < 256; ++s) sf &= std::isfinite (b.getSample (c, s));
    }
    CHECK (sf, "rapid program changes while playing (400 blocks)");
    inst->releaseResources();
    inst.reset();
    std::printf ("\n%s (%d failures)\n", fails ? "FAILED" : "ALL PASSED", fails);
    return fails ? 1 : 0;
}
