#pragma once
#include <JuceHeader.h>
#include "ChampetaEngine.h"
#include "SampleEngine.h"

class ChampetaStudioProAudioProcessor : public juce::AudioProcessor
{
public:
    ChampetaStudioProAudioProcessor();
    ~ChampetaStudioProAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override { return "Champeta Studio Pro"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    void regenerateTrack();
    bool exportMidiToFile(const juce::File& file);
    void loadSamplePack(const juce::File& folder);

    ChampetaSettings settings;
    juce::MidiFile currentMidi;
    SampleEngine sampleEngine;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChampetaStudioProAudioProcessor)
};
