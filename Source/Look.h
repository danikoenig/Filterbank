#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

// Farben im Dani-Koenig-Design (wie Gain / Knack): dunkel, oranger Fensterrahmen
namespace FbColours
{
    inline const juce::Colour bgTop { 0xff17181c }, bgBottom { 0xff0d0e11 }, card { 0xff1d1f24 }, cardBorder { 0xff2b2e35 },
                              inset { 0xff121317 }, text { 0xffeceef2 }, textDim { 0xff7d828c }, knobTrack { 0xff2c2f36 },
                              knobBody { 0xff26282e }, orange { 0xffff7a2f }, blue { 0xff4d8dff }, green { 0xff3ddc84 };
}

class FilterbankLookAndFeel : public juce::LookAndFeel_V4
{
public:
    FilterbankLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawComboBox (juce::Graphics&, int w, int h, bool, int, int, int, int, juce::ComboBox&) override;
    juce::Label* createSliderTextBox (juce::Slider&) override;
};
