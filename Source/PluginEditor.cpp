#include "PluginEditor.h"

ChampetaStudioProAudioProcessorEditor::ChampetaStudioProAudioProcessorEditor(ChampetaStudioProAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(760, 440);

    auto setupKnob = [&](juce::Slider& s, juce::Label& l, const juce::String& name,
                         double min, double max, double val, std::function<void()> onChange)
    {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 20);
        s.setRange(min, max, 1.0);
        s.setValue(val);
        s.onValueChange = onChange;
        addAndMakeVisible(s);

        l.setText(name, juce::dontSendNotification);
        l.setJustificationType(juce::Justification::centred);
        l.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(l);
    };

    setupKnob(bpmSlider, bpmLabel, "BPM", 95, 120, audioProcessor.settings.bpm,
              [this] { audioProcessor.settings.bpm = bpmSlider.getValue(); });
    setupKnob(energySlider, energyLabel, "ENERGIA %", 10, 100, audioProcessor.settings.energy * 100.0,
              [this] { audioProcessor.settings.energy = (float)(energySlider.getValue() / 100.0); });
    setupKnob(guitarSlider, guitarLabel, "GUITARRA %", 10, 100, audioProcessor.settings.guitarGroove * 100.0,
              [this] { audioProcessor.settings.guitarGroove = (float)(guitarSlider.getValue() / 100.0); });
    setupKnob(guiroSlider, guiroLabel, "GUIRO %", 10, 100, audioProcessor.settings.guiroDensity * 100.0,
              [this] { audioProcessor.settings.guiroDensity = (float)(guiroSlider.getValue() / 100.0); });
    setupKnob(bassSlider, bassLabel, "BAJO %", 10, 100, audioProcessor.settings.bassPunch * 100.0,
              [this] { audioProcessor.settings.bassPunch = (float)(bassSlider.getValue() / 100.0); });

    generateButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff00b4d8));
    generateButton.onClick = [this] {
        audioProcessor.regenerateTrack();
        statusLabel.setText("Nueva instrumental de champeta generada (104 compases / ~4 min).", juce::dontSendNotification);
    };
    addAndMakeVisible(generateButton);

    exportButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xffff006e));
    exportButton.onClick = [this] {
        auto chooser = std::make_shared<juce::FileChooser>("Guardar MIDI Champeta", juce::File::getSpecialLocation(juce::File::userDesktopDirectory).getChildFile("Champeta_Instrumental.mid"), "*.mid");
        chooser->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser](const juce::FileChooser& fc) {
                auto file = fc.getResult();
                if (file != juce::File()) {
                    if (audioProcessor.exportMidiToFile(file))
                        statusLabel.setText("MIDI exportado: " + file.getFileName(), juce::dontSendNotification);
                    else
                        statusLabel.setText("Error al exportar MIDI.", juce::dontSendNotification);
                }
            });
    };
    addAndMakeVisible(exportButton);

    statusLabel.setText("Listo para generar tu instrumental de champeta urbana.", juce::dontSendNotification);
    statusLabel.setJustificationType(juce::Justification::centred);
    statusLabel.setColour(juce::Label::textColourId, juce::Colour(0xffffd166));
    addAndMakeVisible(statusLabel);
}

ChampetaStudioProAudioProcessorEditor::~ChampetaStudioProAudioProcessorEditor() {}

void ChampetaStudioProAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0f1419));
    g.setColour(juce::Colour(0xff00f5d4));
    g.setFont(24.0f);
    g.drawFittedText("CHAMPETA STUDIO PRO  |  VST3 / AU", 20, 18, getWidth() - 40, 34, juce::Justification::centred, 1);
}

void ChampetaStudioProAudioProcessorEditor::resized()
{
    int knobW = 120, knobH = 120, startX = 45, y = 100, gap = 140;
    auto place = [&](juce::Slider& s, juce::Label& l, int idx) {
        l.setBounds(startX + idx * gap, y - 24, knobW, 20);
        s.setBounds(startX + idx * gap, y, knobW, knobH);
    };
    place(bpmSlider, bpmLabel, 0);
    place(energySlider, energyLabel, 1);
    place(guitarSlider, guitarLabel, 2);
    place(guiroSlider, guiroLabel, 3);
    place(bassSlider, bassLabel, 4);

    generateButton.setBounds(60, 290, 300, 56);
    exportButton.setBounds(400, 290, 300, 56);
    statusLabel.setBounds(40, 370, getWidth() - 80, 30);
}
