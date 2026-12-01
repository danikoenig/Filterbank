#include "PluginEditor.h"
using namespace FbColours;

static juce::String hzText (double v) { return v >= 1000.0 ? juce::String (v / 1000.0, 2) + " kHz" : juce::String (juce::roundToInt (v)) + " Hz"; }
static juce::String pctText (double v) { return juce::String (juce::roundToInt (v * 100.0)) + " %"; }
static juce::String dbText (double v) { return juce::String (v, 1) + " dB"; }
static juce::String amtText (double v) { return (v > 0 ? "+" : "") + juce::String (juce::roundToInt (v * 100.0)) + " %"; }
static juce::String msText (double v) { return v >= 1000.0 ? juce::String (v / 1000.0, 2) + " s" : juce::String (juce::roundToInt (v)) + " ms"; }
static juce::String shapeText (double v) { return v < 0.17 ? "LP" : v < 0.42 ? "LP>BP" : v < 0.58 ? "BP" : v < 0.83 ? "BP>HP" : "HP"; }
static juce::String routeText (double v) { return v < 0.02 ? "Serial" : v > 0.98 ? "Parallel" : pctText (v) + " par."; }
static juce::String spreadText (double v) { return (v > 0 ? "+" : "") + juce::String (v, 2) + " oct"; }
static juce::String rateText (double v) { return juce::String (v, 2) + " Hz"; }

FilterbankPanel::FilterbankPanel (FilterbankProcessor& p) : proc (p)
{
    setLookAndFeel (&look);

    drive  = &addKnob (ParamID::drive, "DRIVE", [] (double v) { return dbText (v); });
    noiseK = &addKnob (ParamID::noise, "NOISE", pctText);
    fbK    = &addKnob (ParamID::feedback, "FEEDBACK", pctText);
    f1     = &addKnob (ParamID::f1, "FREQ", hzText);
    r1     = &addKnob (ParamID::r1, "RES", pctText);
    s1     = &addKnob (ParamID::s1, "SHAPE", shapeText);
    route  = &addKnob (ParamID::route, "SER / PAR", routeText);
    spread = &addKnob (ParamID::spread, "SPREAD", spreadText);
    f2     = &addKnob (ParamID::f2, "FREQ", hzText);
    r2     = &addKnob (ParamID::r2, "RES", pctText);
    s2     = &addKnob (ParamID::s2, "SHAPE", shapeText);
    satAmt = &addKnob (ParamID::satAmt, "AMOUNT", pctText);
    mix    = &addKnob (ParamID::mix, "MIX", pctText);
    out    = &addKnob (ParamID::out, "OUTPUT", dbText);
    lfoRate = &addKnob (ParamID::lfoRate, "RATE", rateText);
    lfoTo1 = &addKnob (ParamID::lfoTo1, "> FILTER 1", amtText);
    lfoTo2 = &addKnob (ParamID::lfoTo2, "> FILTER 2", amtText);
    envAtk = &addKnob (ParamID::envAtk, "ATTACK", msText);
    envRel = &addKnob (ParamID::envRel, "RELEASE", msText);
    envTo1 = &addKnob (ParamID::envTo1, "> FILTER 1", amtText);
    envTo2 = &addKnob (ParamID::envTo2, "> FILTER 2", amtText);

    adsrAtk = &addKnob (ParamID::adsrAtk, "ATTACK", msText);
    adsrDec = &addKnob (ParamID::adsrDec, "DECAY", msText);
    adsrSus = &addKnob (ParamID::adsrSus, "SUSTAIN", pctText);
    adsrRel = &addKnob (ParamID::adsrRel, "RELEASE", msText);
    adsrThr = &addKnob (ParamID::adsrThr, "THRESHOLD", pctText);
    adsrTo1 = &addKnob (ParamID::adsrTo1, "> FILTER 1", amtText);
    adsrTo2 = &addKnob (ParamID::adsrTo2, "> FILTER 2", amtText);
    for (int i = 0; i < ParamID::numSlots; ++i)
    {
        amtKnob[i] = &addKnob (ParamID::slotAmt (i).toRawUTF8(), "", amtText);
        srcBox[i].addItemList ({ "LFO", "Envelope", "ADSR" }, 1);
        dstBox[i].addItemList ({ "Off", "F1 Freq", "F2 Freq", "F1 Res", "F2 Res", "F1 Shape", "F2 Shape", "Drive", "Saturation", "Route", "Spread", "Output", "Mix" }, 1);
        addAndMakeVisible (srcBox[i]); addAndMakeVisible (dstBox[i]);
        slotAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ParamID::slotSrc (i), srcBox[i]));
        slotAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ParamID::slotDst (i), dstBox[i]));
    }
    adsrTrig.addItemList ({ "Trigger: Input", "Trigger: LFO" }, 1);
    addAndMakeVisible (adsrTrig);
    trigAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ParamID::adsrTrig, adsrTrig);
    satType.addItemList ({ "Soft", "Tube", "Fold", "Hard" }, 1);
    noiseMode.addItemList ({ "No Input: Off", "No Input: Auto", "No Input: On" }, 1);
    lfoShape.addItemList ({ "Sine", "Tri", "Saw", "Square", "S&H" }, 1);
    lfoDiv.addItemList ({ "1/1", "1/2", "1/4", "1/8", "1/16", "1/4 T", "1/8 T", "1/4 .", "1/8 ." }, 1);
    for (auto* c : { &satType, &lfoDiv, &lfoShape, &noiseMode }) addAndMakeVisible (c);
    lfoSync.setClickingTogglesState (true);
    addAndMakeVisible (lfoSync);
    satAtt   = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ParamID::satType, satType);
    noiseAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ParamID::noiseMode, noiseMode);
    divAtt   = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ParamID::lfoDiv, lfoDiv);
    shapeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ParamID::lfoShape, lfoShape);
    syncAtt  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, ParamID::lfoSync, lfoSync);

    setSize (baseW, baseH);
    startTimerHz (30);
}

FilterbankPanel::~FilterbankPanel() { setLookAndFeel (nullptr); }

FilterbankPanel::Knob& FilterbankPanel::addKnob (const char* id, const juce::String& label, std::function<juce::String (double)> fmt)
{
    auto k = std::make_unique<Knob>();
    k->s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 18);
    k->att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, id, k->s);
    k->s.textFromValueFunction = std::move (fmt);
    k->s.setDoubleClickReturnValue (true, proc.apvts.getParameter (id)->convertFrom0to1 (proc.apvts.getParameter (id)->getDefaultValue()));
    k->name.setText (label, juce::dontSendNotification);
    k->name.setJustificationType (juce::Justification::centred);
    k->name.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    k->name.setColour (juce::Label::textColourId, textDim);
    k->name.setInterceptsMouseClicks (false, false);
    addAndMakeVisible (k->s); addAndMakeVisible (k->name);
    k->s.updateText();
    knobs.push_back (std::move (k));
    return *knobs.back();
}

void FilterbankPanel::layoutKnobs (juce::Rectangle<int> a, std::initializer_list<Knob*> ks)
{
    const int n = (int) ks.size(); int i = 0;
    for (auto* k : ks)
    {
        auto cell = a.withWidth (a.getWidth() / n).withX (a.getX() + i++ * (a.getWidth() / n));
        k->name.setBounds (cell.removeFromTop (16));
        k->s.setBounds (cell.reduced (2, 0));
    }
}

void FilterbankPanel::resized()
{
    sections.clear();
    constexpr int top = 62, h = 214, gap = 20;
    int x = 16;
    auto sec = [&] (const juce::String& t, int w) { sections.push_back ({ t, { x, top, w, h } }); x += w + gap; return sections.back().r; };

    auto inR = sec ("INPUT", 236);   layoutKnobs (inR.withTrimmedTop (36).withTrimmedBottom (46), { drive, noiseK, fbK });
    noiseMode.setBounds (inR.withTrimmedTop (h - 42).reduced (14, 8).withHeight (26));
    auto f1R = sec ("FILTER 1", 236); layoutKnobs (f1R.withTrimmedTop (36).withTrimmedBottom (28), { f1, r1, s1 });
    auto roR = sec ("ROUTING", 176);  layoutKnobs (roR.withTrimmedTop (36).withTrimmedBottom (28), { route, spread });
    auto f2R = sec ("FILTER 2", 236); layoutKnobs (f2R.withTrimmedTop (36).withTrimmedBottom (28), { f2, r2, s2 });
    auto saR = sec ("SATURATION", 178);
    layoutKnobs (saR.withTrimmedTop (36).withTrimmedBottom (46), { satAmt });
    satType.setBounds (saR.withTrimmedTop (h - 42).reduced (14, 8).withHeight (26));
    auto ouR = sec ("OUTPUT", 168);   layoutKnobs (ouR.withTrimmedTop (36).withTrimmedBottom (28), { mix, out });
    flowRow = { 0, top + h / 2, getWidth(), 0 };

    // untere Reihe: LFO und Envelope Follower
    const int by = top + h + 14, bh = 118;
    juce::Rectangle<int> lfoR (16, by, 760, bh), envR (16 + 760 + gap, by, getWidth() - 32 - 760 - gap, bh);
    sections.push_back ({ "LFO", lfoR }); sections.push_back ({ "ENVELOPE FOLLOWER", envR });
    auto la = lfoR.withTrimmedTop (22);
    auto ctrl = la.removeFromLeft (132).reduced (8, 6);
    lfoSync.setBounds (ctrl.removeFromTop (24)); ctrl.removeFromTop (6);
    lfoDiv.setBounds (ctrl.removeFromTop (24));
    auto ctrl2 = la.removeFromLeft (100).reduced (8, 6);
    lfoShape.setBounds (ctrl2.removeFromTop (24));
    layoutKnobs (la, { lfoRate, lfoTo1, lfoTo2 });
    lfoMeter = { lfoR.getRight() - 14, lfoR.getY() + 8, 6, bh - 16 };
    layoutKnobs (envR.withTrimmedTop (22), { envAtk, envRel, envTo1, envTo2 });
    envMeter = { envR.getRight() - 14, envR.getY() + 8, 6, bh - 16 };

    // dritte Reihe: ADSR und Mod-Matrix
    const int by3 = by + bh + 14, bh3 = 172;
    juce::Rectangle<int> adsrR (16, by3, 640, bh3), matR (16 + 640 + gap, by3, getWidth() - 32 - 640 - gap, bh3);
    sections.push_back ({ "ADSR", adsrR }); sections.push_back ({ "MOD MATRIX", matR });
    auto aa = adsrR.withTrimmedTop (22);
    adsrTrig.setBounds (aa.removeFromLeft (130).reduced (8, 8).withHeight (26));
    layoutKnobs (aa.withTrimmedBottom (4), { adsrAtk, adsrDec, adsrSus, adsrRel, adsrThr, adsrTo1, adsrTo2 });
    adsrMeter = { adsrR.getRight() - 14, adsrR.getY() + 8, 6, bh3 - 16 };
    auto ma = matR.withTrimmedTop (26).reduced (8, 0);
    const int cw = ma.getWidth() / 3, rh = ma.getHeight() / 2;
    for (int i = 0; i < ParamID::numSlots; ++i)
    {
        auto cell = juce::Rectangle<int> (ma.getX() + (i % 3) * cw, ma.getY() + (i / 3) * rh, cw, rh).reduced (4, 2);
        auto boxes = cell.removeFromLeft (cw - 100);
        srcBox[i].setBounds (boxes.removeFromTop (28).reduced (0, 1));
        dstBox[i].setBounds (boxes.removeFromTop (28).reduced (0, 1));
        amtKnob[i]->s.setBounds (cell);
        amtKnob[i]->name.setBounds (0, 0, 0, 0);
    }
}

void FilterbankPanel::paint (juce::Graphics& g)
{
    g.setGradientFill (juce::ColourGradient (bgTop, 0.0f, 0.0f, bgBottom, 0.0f, (float) getHeight(), false));
    g.fillAll();

    // Kopfzeile: Titel gross, klein daneben "by Dani Koenig . Version" auf der Grundlinie
    g.setColour (text);
    g.setFont (juce::FontOptions (30.0f, juce::Font::bold));
    const juce::String title = "FILTERBANK";
    g.drawText (title, 24, 8, 260, 40, juce::Justification::centredLeft);
    const int tw = (int) juce::GlyphArrangement::getStringWidth (juce::Font (juce::FontOptions (30.0f, juce::Font::bold)), title);
    g.setColour (textDim);
    g.setFont (juce::FontOptions (12.0f));
    g.drawText (juce::String::fromUTF8 ("by Dani Koenig  \xc2\xb7  v") + JucePlugin_VersionString, 24 + tw + 12, 24, 260, 20, juce::Justification::centredLeft);

    // Signalfluss: Linie durch die Karten von links nach rechts, Pfeile in den Luecken
    const float ly = (float) flowRow.getY();
    g.setColour (orange.withAlpha (0.55f));
    g.drawLine (8.0f, ly, (float) getWidth() - 8.0f, ly, 2.0f);
    for (auto& s : sections)
    {
        g.setColour (card); g.fillRoundedRectangle (s.r.toFloat(), 8.0f);
        g.setColour (cardBorder); g.drawRoundedRectangle (s.r.toFloat().reduced (0.5f), 8.0f, 1.0f);
        g.setColour (textDim); g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
        g.drawText (s.title, s.r.withHeight (28).withTrimmedLeft (14), juce::Justification::centredLeft);
    }
    // Pfeilspitzen vor jeder Karte der oberen Reihe
    g.setColour (orange);
    for (auto& s : sections)
    {
        if (s.r.getY() > flowRow.getY()) continue;
        juce::Path a; const float ax = (float) s.r.getX() - 3.0f;
        a.addTriangle (ax - 8.0f, ly - 5.0f, ax - 8.0f, ly + 5.0f, ax, ly);
        g.fillPath (a);
    }
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText ("IN", 8, (int) ly - 22, 18, 12, juce::Justification::centred);
    g.drawText ("OUT", getWidth() - 30, (int) ly - 22, 24, 12, juce::Justification::centred);

    // Modulationsanzeige
    auto bar = [&] (juce::Rectangle<int> r, float v, bool bip)
    {
        g.setColour (inset); g.fillRoundedRectangle (r.toFloat(), 3.0f);
        g.setColour (orange);
        const float mid = r.getCentreY() + 0.0f, hgt = (float) r.getHeight();
        if (bip) { const float y = mid - v * hgt * 0.5f; g.fillRect (juce::Rectangle<float> ((float) r.getX(), juce::jmin (mid, y), (float) r.getWidth(), std::abs (y - mid))); }
        else     { const float y = (float) r.getBottom() - v * hgt; g.fillRect (juce::Rectangle<float> ((float) r.getX(), y, (float) r.getWidth(), (float) r.getBottom() - y)); }
    };
    bar (lfoMeter, proc.lfoDisplay.load(), true);
    bar (envMeter, proc.envDisplay.load(), false);
    bar (adsrMeter, proc.adsrDisplay.load(), false);
}

// Oranger Fensterrahmen wie bei den anderen Plugins (folgt der Rundung der Fensterecken)
void FilterbankPanel::paintOverChildren (juce::Graphics& g)
{
    g.setColour (orange);
    g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (2.5f), 10.0f, 5.0f);
}

//==============================================================================
FilterbankEditor::FilterbankEditor (FilterbankProcessor& p) : juce::AudioProcessorEditor (&p), proc (p), panel (p)
{
    addAndMakeVisible (panel);
    constexpr int baseW = FilterbankPanel::baseW, baseH = FilterbankPanel::baseH;
    setResizable (true, true);
    setResizeLimits (baseW, baseH, baseW * 2, baseH * 2);
    getConstrainer()->setFixedAspectRatio ((double) baseW / (double) baseH);
    setSize (juce::jlimit (baseW, baseW * 2, proc.editorWidth), juce::jlimit (baseH, baseH * 2, (int) std::round (proc.editorWidth * (double) baseH / baseW)));
}

void FilterbankEditor::resized()
{
    const float s = (float) getWidth() / (float) FilterbankPanel::baseW;
    panel.setTransform (juce::AffineTransform::scale (s));
    panel.setBounds (0, 0, FilterbankPanel::baseW, FilterbankPanel::baseH);
    proc.editorWidth = getWidth();
}
