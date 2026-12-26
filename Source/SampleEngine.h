#pragma once
#include <JuceHeader.h>

class SampleEngine
{
public:
    SampleEngine()
    {
        formatManager.registerBasicFormats();
        // Pre-allocate 16 polyphonic voices so layered champeta grooves never cut off
        for (int i = 0; i < 16; ++i)
            synth.addVoice(new juce::SamplerVoice());
    }

    void prepare(double sampleRate)
    {
        synth.setCurrentPlaybackSampleRate(sampleRate);
    }

    // Loads a WAV/AIFF/MP3 sample mapped to a specific MIDI note range
    bool loadSample(const juce::File& file, int midiRootNote,
                    int lowNote = -1, int highNote = -1,
                    double maxLengthSeconds = 10.0)
    {
        if (!file.existsAsFile())
            return false;

        std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
        if (reader == nullptr)
            return false;

        juce::BigInteger range;
        if (lowNote >= 0 && highNote >= lowNote)
            range.setRange(lowNote, (highNote - lowNote) + 1, true);
        else
            range.setBit(midiRootNote);

        synth.addSound(new juce::SamplerSound(
            file.getFileNameWithoutExtension(),
            *reader,
            range,
            midiRootNote,
            0.005, // attack (s)
            0.08,  // release (s)
            maxLengthSeconds
        ));
        return true;
    }

    // Loads a default folder containing:
    // kick.wav, snare.wav, cowbell.wav, guiro.wav, guitar.wav, bass.wav, synth.wav, fx.wav
    void loadPackFromFolder(const juce::File& folder)
    {
        if (!folder.isDirectory())
            return;

        synth.clearSounds();
        loadSample(folder.getChildFile("kick.wav"),    36);
        loadSample(folder.getChildFile("snare.wav"),   38);
        loadSample(folder.getChildFile("cowbell.wav"), 56);
        loadSample(folder.getChildFile("guiro.wav"),   70);
        loadSample(folder.getChildFile("guitar.wav"),  60, 48, 84);
        loadSample(folder.getChildFile("bass.wav"),    36, 24, 52);
        loadSample(folder.getChildFile("synth.wav"),   60, 48, 84);
        loadSample(folder.getChildFile("fx.wav"),      60, 58, 62);
    }

    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
    {
        synth.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());
    }

    int getNumLoadedSounds() const { return synth.getNumSounds(); }

private:
    juce::AudioFormatManager formatManager;
    juce::Synthesiser synth;
};
