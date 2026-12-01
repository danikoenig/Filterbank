#pragma once
#include "PluginProcessor.h"
#include "Look.h"

// Feste Zeichenflaeche (1366 x 622), wird vom Editor skaliert
class FilterbankPanel : public juce::Component, private juce::Timer
{
public:
    static constexpr int baseW = 1366, baseH = 622;
    explicit FilterbankPanel (FilterbankProcessor&);
    ~FilterbankPanel() override;
    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider s { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow };
        juce::Label name;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att;
    };
    struct Section { juce::String title; juce::Rectangle<int> r; };

    Knob& addKnob (const char* id, const juce::String& label, std::function<juce::String (double)> fmt);
    void layoutKnobs (juce::Rectangle<int> area, std::initializer_list<Knob*> ks);

    FilterbankProcessor& proc;
    FilterbankLookAndFeel look;
    std::vector<std::unique_ptr<Knob>> knobs;
    std::vector<Section> sections;
    Knob *drive, *f1, *r1, *s1, *f2, *r2, *s2, *route, *spread, *satAmt, *mix, *out, *noiseK, *fbK,
         *lfoRate, *lfoTo1, *lfoTo2, *envAtk, *envRel, *envTo1, *envTo2,
         *adsrAtk, *adsrDec, *adsrSus, *adsrRel, *adsrThr, *adsrTo1, *adsrTo2;

    juce::ComboBox satType, lfoDiv, lfoShape, noiseMode;
    juce::ComboBox adsrTrig;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> trigAtt;
    juce::ComboBox srcBox[ParamID::numSlots], dstBox[ParamID::numSlots];
    Knob* amtKnob[ParamID::numSlots] {};
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> slotAtt;
    juce::Rectangle<int> adsrMeter;
    juce::TextButton lfoSync { "SYNC" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> satAtt, divAtt, shapeAtt, noiseAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> syncAtt;

    juce::Rectangle<int> flowRow;
    void timerCallback() override { repaint (lfoMeter); repaint (envMeter); repaint (adsrMeter); }
    juce::Rectangle<int> lfoMeter, envMeter;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilterbankPanel)
};

// Fenster: nur groesser ziehbar (nie kleiner als die Grundgroesse), alles waechst proportional mit
class FilterbankEditor : public juce::AudioProcessorEditor
{
public:
    explicit FilterbankEditor (FilterbankProcessor&);
    void resized() override;

private:
    FilterbankProcessor& proc;
    FilterbankPanel panel;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilterbankEditor)
};
