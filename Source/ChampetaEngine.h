#pragma once
#include <JuceHeader.h>
#include <vector>
#include <random>

struct ChampetaSettings
{
    double bpm = 105.0;          // 100 - 115 BPM (Champeta Urbana / Criolla)
    int rootNote = 60;           // C4 (Do)
    int totalBars = 104;         // ~3:57 min a 105 BPM
    float energy = 0.85f;        // 0.0 - 1.0
    float guitarGroove = 0.72f;  // 0.0 - 1.0
    float guiroDensity = 0.64f;  // 0.0 - 1.0
    float bassPunch = 0.78f;     // 0.0 - 1.0
    int stylePreset = 0;         // 0=Urbana, 1=Criolla, 2=Espeluque, 3=Romántica
    uint32_t seed = 42;
};

class ChampetaEngine
{
public:
    static juce::MidiFile generateFullTrack(const ChampetaSettings& s)
    {
        juce::MidiFile midi;
        const int tpq = 480;
        midi.setTicksPerQuarterNote(tpq);

        const int ticksPerBar = tpq * 4;
        std::mt19937 rng(s.seed);

        // Tempo & Meta Track
        juce::MidiMessageSequence metaTrack;
        metaTrack.addEvent(juce::MidiMessage::tempoMetaEvent(static_cast<int>(60000000.0 / s.bpm)), 0);
        metaTrack.addEvent(juce::MidiMessage::timeSignatureMetaEvent(4, 4), 0);
        metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x03, "Champeta Studio Pro - Master"), 0);
        midi.addTrack(metaTrack);

        // 6 independent DAW-editable MIDI tracks
        juce::MidiMessageSequence guitarTrack, bassTrack, guiroTrack, percTrack, synthTrack, fxTrack;
        guitarTrack.addEvent(juce::MidiMessage::textMetaEvent(0x03, "1 - Guitarra Soukous"), 0);
        bassTrack.addEvent(juce::MidiMessage::textMetaEvent(0x03, "2 - Bajo Sincopado"), 0);
        guiroTrack.addEvent(juce::MidiMessage::textMetaEvent(0x03, "3 - Guiro"), 0);
        percTrack.addEvent(juce::MidiMessage::textMetaEvent(0x03, "4 - Percusion / Campana"), 0);
        synthTrack.addEvent(juce::MidiMessage::textMetaEvent(0x03, "5 - Coros / Sinte"), 0);
        fxTrack.addEvent(juce::MidiMessage::textMetaEvent(0x03, "6 - FX / Transiciones"), 0);

        // Progressions inspired by authentic Champeta references
        const int progressions[4][4] = {
            { 0, -2, -4, -2 },  // i - VII - VI - VII (Urbana / La Rajita)
            { 0, 5, 7, 5 },     // I - IV - V - IV (Criolla / Papel Firmado)
            { 0, -4, -2, 0 },   // i - VI - VII - i (Espeluque / Afinaito)
            { 0, -3, -5, -2 }   // i - VI - iv - VII (Romantica / Mujer de Cabaret)
        };
        const int* prog = progressions[s.stylePreset % 4];

        for (int bar = 0; bar < s.totalBars; ++bar)
        {
            const int barStart = bar * ticksPerBar;
            const int chordRoot = s.rootNote + prog[bar % 4];

            const bool isIntro     = (bar < 8);
            const bool isVerse1    = (bar >= 8 && bar < 24);
            const bool isPreChorus = (bar >= 24 && bar < 32);
            const bool isChorus1   = (bar >= 32 && bar < 48);
            const bool isEspeluque = (bar >= 48 && bar < 64) || (bar >= 88 && bar < 96);
            const bool isVerse2    = (bar >= 64 && bar < 80);
            const bool isChorus2   = (bar >= 80 && bar < 88);
            const bool isOutro     = (bar >= 96);

            // Section markers on meta track
            if (bar == 0)  metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "INTRO"), barStart);
            if (bar == 8)  metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "VERSO 1"), barStart);
            if (bar == 24) metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "PRE-CORO"), barStart);
            if (bar == 32) metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "CORO"), barStart);
            if (bar == 48) metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "ESPELUQUE"), barStart);
            if (bar == 64) metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "PUENTE / VERSO 2"), barStart);
            if (bar == 80) metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "CORO FINAL"), barStart);
            if (bar == 96) metaTrack.addEvent(juce::MidiMessage::textMetaEvent(0x06, "OUTRO"), barStart);

            // 1. Güiro (16th-note groove with dynamic accents)
            if (!isOutro)
            {
                for (int step = 0; step < 16; ++step)
                {
                    const bool play = (step % 2 == 0) || (s.guiroDensity > 0.45f) || isEspeluque || isChorus1 || isChorus2;
                    if (play)
                    {
                        int vel = (step % 4 == 0) ? 112 : ((step % 2 == 0) ? 80 : 58);
                        if (isIntro) vel = static_cast<int>(vel * 0.65f);
                        const int t = barStart + step * 120;
                        guiroTrack.addEvent(juce::MidiMessage::noteOn(10, 70, (juce::uint8)juce::jlimit(20, 127, vel)), t);
                        guiroTrack.addEvent(juce::MidiMessage::noteOff(10, 70), t + 85);
                    }
                }
            }

            // 2. Bajo sincopado
            if (!isIntro && !isOutro)
            {
                const int bassSteps[4] = { 0, 6, 8, 14 };
                for (int i = 0; i < 4; ++i)
                {
                    const int t = barStart + bassSteps[i] * 120;
                    const int vel = static_cast<int>(85 + s.bassPunch * 38);
                    const int note = chordRoot - 24 + ((i == 3 && isEspeluque) ? 7 : 0);
                    bassTrack.addEvent(juce::MidiMessage::noteOn(2, note, (juce::uint8)juce::jlimit(30, 127, vel)), t);
                    bassTrack.addEvent(juce::MidiMessage::noteOff(2, note), t + 210);
                }
            }

            // 3. Guitarra Africana / Soukous en octavas
            if (!isOutro || bar < s.totalBars - 2)
            {
                const int density = isEspeluque ? 16 : 8;
                const int stepTicks = ticksPerBar / density;
                const int riff[4] = { 0, 3, 7, 12 };
                std::uniform_int_distribution<int> octDist(0, 1);

                for (int i = 0; i < density; ++i)
                {
                    if (i % 2 == 0 || s.guitarGroove > 0.5f || isEspeluque)
                    {
                        int offset = riff[i % 4];
                        if (isEspeluque && octDist(rng) == 1) offset += 12;
                        const int note = chordRoot + offset;
                        const int t = barStart + i * stepTicks;
                        int vel = isChorus1 || isChorus2 || isEspeluque ? 105 : 85;
                        if (isIntro) vel = 70;
                        guitarTrack.addEvent(juce::MidiMessage::noteOn(1, note, (juce::uint8)vel), t);
                        guitarTrack.addEvent(juce::MidiMessage::noteOff(1, note), t + stepTicks - 30);
                    }
                }
            }

            // 4. Percusión (Kick, Snare/Patacón, Campana/Cowbell)
            if (!isIntro && !isOutro)
            {
                for (int beat = 0; beat < 4; ++beat)
                {
                    const int t = barStart + beat * tpq;
                    // Kick
                    percTrack.addEvent(juce::MidiMessage::noteOn(10, 36, (juce::uint8)(108 + s.energy * 15)), t);
                    percTrack.addEvent(juce::MidiMessage::noteOff(10, 36), t + 100);
                    // Snare / Patacón on 2 and 4
                    if (beat == 1 || beat == 3)
                    {
                        percTrack.addEvent(juce::MidiMessage::noteOn(10, 38, (juce::uint8)102), t);
                        percTrack.addEvent(juce::MidiMessage::noteOff(10, 38), t + 100);
                    }
                    // Cowbell in Pre-Chorus, Chorus & Espeluque
                    if (isPreChorus || isChorus1 || isChorus2 || isEspeluque)
                    {
                        percTrack.addEvent(juce::MidiMessage::noteOn(10, 56, (juce::uint8)88), t + 240);
                        percTrack.addEvent(juce::MidiMessage::noteOff(10, 56), t + 320);
                    }
                }
            }

            // 5. Coros / Sinte (Chords & hooks)
            if (isIntro || isChorus1 || isChorus2 || isVerse2)
            {
                const int chordTones[3] = { 0, 3, 7 };
                for (int ct : chordTones)
                {
                    synthTrack.addEvent(juce::MidiMessage::noteOn(3, chordRoot + ct, (juce::uint8)(isIntro ? 72 : 90)), barStart);
                    synthTrack.addEvent(juce::MidiMessage::noteOff(3, chordRoot + ct), barStart + ticksPerBar - 40);
                }
            }

            // 6. FX / Transiciones at section boundaries
            if (bar == 7 || bar == 23 || bar == 31 || bar == 47 || bar == 79)
            {
                fxTrack.addEvent(juce::MidiMessage::noteOn(4, 60, (juce::uint8)110), barStart);
                fxTrack.addEvent(juce::MidiMessage::noteOff(4, 60), barStart + ticksPerBar - 20);
            }
        }

        guitarTrack.updateMatchedPairs();
        bassTrack.updateMatchedPairs();
        guiroTrack.updateMatchedPairs();
        percTrack.updateMatchedPairs();
        synthTrack.updateMatchedPairs();
        fxTrack.updateMatchedPairs();

        midi.addTrack(guitarTrack);
        midi.addTrack(bassTrack);
        midi.addTrack(guiroTrack);
        midi.addTrack(percTrack);
        midi.addTrack(synthTrack);
        midi.addTrack(fxTrack);
        return midi;
    }
};
