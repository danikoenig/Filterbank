#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "Engine.h"

namespace ParamID
{
    inline constexpr const char* drive = "drive";
    inline constexpr const char* f1 = "f1";   inline constexpr const char* r1 = "r1";   inline constexpr const char* s1 = "s1";
    inline constexpr const char* f2 = "f2";   inline constexpr const char* r2 = "r2";   inline constexpr const char* s2 = "s2";
    inline constexpr const char* route = "route";
    inline constexpr const char* spread = "spread";
    inline constexpr const char* satType = "sattype";
    inline constexpr const char* satAmt = "satamt";
    inline constexpr const char* out = "out";
    inline constexpr const char* mix = "mix";
    inline constexpr const char* noiseMode = "noisemode";
    inline constexpr const char* noise = "noise";
    inline constexpr const char* feedback = "feedback";
    inline constexpr const char* lfoRate = "lforate";
    inline constexpr const char* lfoSync = "lfosync";
    inline constexpr const char* lfoDiv = "lfodiv";
    inline constexpr const char* lfoShape = "lfoshape";
    inline constexpr const char* lfoTo1 = "lfoto1";
    inline constexpr const char* lfoTo2 = "lfoto2";
    inline constexpr const char* envAtk = "envatk";
    inline constexpr const char* envRel = "envrel";
    inline constexpr const char* envTo1 = "envto1";
    inline constexpr const char* envTo2 = "envto2";
    inline constexpr const char* adsrAtk = "adsratk";
    inline constexpr const char* adsrDec = "adsrdec";
    inline constexpr const char* adsrSus = "adsrsus";
    inline constexpr const char* adsrRel = "adsrrel";
    inline constexpr const char* adsrThr = "adsrthr";
    inline constexpr const char* adsrTrig = "adsrtrig";
    inline constexpr const char* adsrTo1 = "adsrto1";
    inline constexpr const char* adsrTo2 = "adsrto2";
    constexpr int numSlots = 6;
    inline juce::String slotSrc (int i) { return "m" + juce::String (i + 1) + "src"; }
    inline juce::String slotDst (int i) { return "m" + juce::String (i + 1) + "dst"; }
    inline juce::String slotAmt (int i) { return "m" + juce::String (i + 1) + "amt"; }
}

class FilterbankProcessor : public juce::AudioProcessor
{
public:
    FilterbankProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Filterbank"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;
    int editorWidth = 1366;   // gespeicherte Fensterbreite (Hoehe folgt dem Seitenverhaeltnis)

    // Fuer die Oberflaeche (Anzeige der Modulation)
    std::atomic<float> lfoDisplay { 0.0f }, envDisplay { 0.0f }, adsrDisplay { 0.0f };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    float get (const juce::String& id) const { return apvts.getRawParameterValue (id)->load(); }

    fb::Engine engine;
    juce::dsp::Oversampling<float> oversampling { 2, 1, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, false };
    int maxBlock = 512;
    std::vector<float> peaks;   // Spitzenwerte je Teilblock (Scratch, in prepareToPlay reserviert)
    int adsrStage = 0; float adsrLevel = 0.0f; bool adsrGate = false;
    double sr = 44100.0;
    double lfoPhase = 0.0, lastPhase = 0.0;
    float envState = 0.0f, shValue = 0.0f;
    juce::Random rng;
    float quietSec = 0.0f;
    juce::SmoothedValue<float> smNoise, smFb, smDrive, smF1, smF2, smR1, smR2, smS1, smS2, smRoute, smSat, smOut, smMix, smSpread;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilterbankProcessor)
};
