#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class ChampetaStudioProAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit ChampetaStudioProAudioProcessorEditor(ChampetaStudioProAudioProcessor&);
    ~ChampetaStudioProAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    ChampetaStudioProAudioProcessor& audioProcessor;

    juce::Slider bpmSlider, energySlider, guitarSlider, guiroSlider, bassSlider;
    juce::Label bpmLabel, energyLabel, guitarLabel, guiroLabel, bassLabel, statusLabel;
    juce::TextButton generateButton { "GENERAR INSTRUMENTAL" };
    juce::TextButton exportButton   { "EXPORTAR MIDI" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChampetaStudioProAudioProcessorEditor)
};
