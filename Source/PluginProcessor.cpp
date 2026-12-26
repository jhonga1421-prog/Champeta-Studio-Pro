#include "PluginProcessor.h"
#include "PluginEditor.h"

ChampetaStudioProAudioProcessor::ChampetaStudioProAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    regenerateTrack();
}

ChampetaStudioProAudioProcessor::~ChampetaStudioProAudioProcessor() {}

void ChampetaStudioProAudioProcessor::prepareToPlay(double sampleRate, int)
{
    sampleEngine.prepare(sampleRate);
}

void ChampetaStudioProAudioProcessor::releaseResources() {}

bool ChampetaStudioProAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void ChampetaStudioProAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();
    sampleEngine.processBlock(buffer, midiMessages);
}

void ChampetaStudioProAudioProcessor::regenerateTrack()
{
    settings.seed += 1;
    currentMidi = ChampetaEngine::generateFullTrack(settings);
}

bool ChampetaStudioProAudioProcessor::exportMidiToFile(const juce::File& file)
{
    juce::FileOutputStream stream(file);
    if (!stream.openedOk()) return false;
    stream.setPosition(0);
    stream.truncate();
    return currentMidi.writeTo(stream);
}

void ChampetaStudioProAudioProcessor::loadSamplePack(const juce::File& folder)
{
    sampleEngine.loadPackFromFolder(folder);
}

bool ChampetaStudioProAudioProcessor::hasEditor() const { return true; }
juce::AudioProcessorEditor* ChampetaStudioProAudioProcessor::createEditor()
{
    return new ChampetaStudioProAudioProcessorEditor(*this);
}

void ChampetaStudioProAudioProcessor::getStateInformation(juce::MemoryBlock&) {}
void ChampetaStudioProAudioProcessor::setStateInformation(const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ChampetaStudioProAudioProcessor();
}
