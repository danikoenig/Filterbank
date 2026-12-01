#include "Look.h"
using namespace FbColours;

FilterbankLookAndFeel::FilterbankLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, textDim);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Label::textColourId, text);
    setColour (juce::ComboBox::textColourId, text);
    setColour (juce::PopupMenu::backgroundColourId, card);
    setColour (juce::PopupMenu::textColourId, text);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, orange);
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::black);
    setColour (juce::TextButton::textColourOffId, text);
    setColour (juce::TextButton::textColourOnId, juce::Colours::black);
}

void FilterbankLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos,
                                              float startAngle, float endAngle, juce::Slider& s)
{
    const auto b = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (4.0f);
    const float d = juce::jmin (b.getWidth(), b.getHeight());
    const auto c = b.getCentre();
    const float r = d * 0.5f, track = juce::jmax (3.0f, d * 0.08f);
    const float angle = startAngle + pos * (endAngle - startAngle);
    const bool bipolar = s.getMinimum() < 0.0 && s.getMaximum() > 0.0;
    const float zero = bipolar ? startAngle + (float) ((0.0 - s.getMinimum()) / (s.getMaximum() - s.getMinimum())) * (endAngle - startAngle)
                               : startAngle;

    juce::Path t; t.addCentredArc (c.x, c.y, r - track * 0.5f, r - track * 0.5f, 0.0f, startAngle, endAngle, true);
    g.setColour (knobTrack); g.strokePath (t, juce::PathStrokeType (track));
    juce::Path v; v.addCentredArc (c.x, c.y, r - track * 0.5f, r - track * 0.5f, 0.0f, juce::jmin (zero, angle), juce::jmax (zero, angle), true);
    const bool on = s.isEnabled();
    g.setColour (on ? orange : textDim); g.strokePath (v, juce::PathStrokeType (track, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float br = r - track * 1.8f;
    g.setColour (knobBody); g.fillEllipse (c.x - br, c.y - br, br * 2.0f, br * 2.0f);
    g.setColour (cardBorder); g.drawEllipse (c.x - br, c.y - br, br * 2.0f, br * 2.0f, 1.0f);
    juce::Path p; p.addRoundedRectangle (-1.5f, -br + 3.0f, 3.0f, br * 0.45f, 1.5f);
    g.setColour (text); g.fillPath (p, juce::AffineTransform::rotation (angle).translated (c.x, c.y));
}

void FilterbankLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool hover, bool)
{
    const auto r = b.getLocalBounds().toFloat().reduced (0.5f);
    const bool on = b.getToggleState();
    g.setColour (on ? orange : (hover ? cardBorder : inset)); g.fillRoundedRectangle (r, 5.0f);
    g.setColour (on ? orange : cardBorder); g.drawRoundedRectangle (r, 5.0f, 1.0f);
}

void FilterbankLookAndFeel::drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& cb)
{
    const auto r = juce::Rectangle<float> (0, 0, (float) w, (float) h).reduced (0.5f);
    g.setColour (cb.isMouseOver() ? cardBorder : inset); g.fillRoundedRectangle (r, 5.0f);
    g.setColour (cardBorder); g.drawRoundedRectangle (r, 5.0f, 1.0f);
    juce::Path a; a.addTriangle ((float) w - 18.0f, h * 0.42f, (float) w - 8.0f, h * 0.42f, (float) w - 13.0f, h * 0.6f);
    g.setColour (textDim); g.fillPath (a);
}

juce::Label* FilterbankLookAndFeel::createSliderTextBox (juce::Slider& s)
{
    auto* l = LookAndFeel_V4::createSliderTextBox (s);
    l->setColour (juce::Label::outlineColourId, juce::Colours::transparentBlack);
    l->setColour (juce::Label::outlineWhenEditingColourId, orange);
    l->setFont (juce::FontOptions (12.0f));
    l->setJustificationType (juce::Justification::centred);
    return l;
}
