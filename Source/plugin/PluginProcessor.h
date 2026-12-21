// STOCH — JUCE AudioProcessor wrapper around the framework-free stoch::StochEngine.
#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "core/StochEngine.h"
#include "PresetManager.h"

class StochProcessor : public juce::AudioProcessor, private juce::Timer
{
public:
    static constexpr int kStateVersion = 1;

    StochProcessor();
    ~StochProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "STOCH"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 10.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int) override;
    const juce::String getProgramName (int) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // ---- shared with the editor
    juce::AudioProcessorValueTreeState& state() { return apvts; }
    juce::UndoManager& undo() { return undoManager; }
    PresetManager& presets() { return *presetManager; }
    stoch::StochEngine& engine() { return dsp; }

    std::atomic<float> cpuLoad { 0.0f };
    void requestPanic() { panicRequest.store (true); }
    float uiScale = 1.0f;

    // MIDI learn (message thread arms; audio thread captures the CC; timer applies)
    void armMidiLearn (int paramIndex) { learnArmed.store (paramIndex); }
    void clearMidiLearn (int paramIndex);
    int  ccForParam (int paramIndex) const;
    int  learnTarget() const { return learnArmed.load(); }

    juce::RangedAudioParameter* paramAt (int index) const { return params[(size_t) index]; }

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void timerCallback() override;

    juce::UndoManager undoManager;
    juce::AudioProcessorValueTreeState apvts;
    std::unique_ptr<PresetManager> presetManager;
    stoch::StochEngine dsp;

    std::vector<std::atomic<float>*> raw;           // native-value pointers, indexed like stoch::paramDefs()
    std::vector<juce::RangedAudioParameter*> params;
    std::vector<stoch::MidiMsg> midiScratch;
    std::vector<float> monoScratch;

    // MIDI learn state
    std::atomic<int> learnArmed { -1 };
    std::atomic<bool> panicRequest { false };
    std::array<std::atomic<int>, 128> ccMap;         // CC -> param index (-1 none)
    struct CcEvent { int param; float value01; };
    juce::AbstractFifo ccFifo { 512 };
    std::array<CcEvent, 512> ccEvents {};
    std::atomic<int> learnedCc { -1 };

    double lastSampleRate = 48000.0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StochProcessor)
};
