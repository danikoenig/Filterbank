#include "PluginProcessor.h"
#include "PluginEditor.h"

static const char* kDivNames[] = { "1/1", "1/2", "1/4", "1/8", "1/16", "1/4 T", "1/8 T", "1/4 .", "1/8 ." };
static const double kDivBeats[] = { 4.0, 2.0, 1.0, 0.5, 0.25, 2.0 / 3.0, 1.0 / 3.0, 1.5, 0.75 };   // Laenge in Vierteln

juce::AudioProcessorValueTreeState::ParameterLayout FilterbankProcessor::createLayout()
{
    using namespace juce;
    using P = AudioParameterFloat;
    std::vector<std::unique_ptr<RangedAudioParameter>> v;
    auto hz = NormalisableRange<float> (20.0f, 20000.0f, 0.0f, 0.3f);
    auto unit = NormalisableRange<float> (0.0f, 1.0f);
    auto bip = NormalisableRange<float> (-1.0f, 1.0f);

    v.push_back (std::make_unique<P> (ParameterID { ParamID::drive, 1 }, "Drive", NormalisableRange<float> (0.0f, 36.0f), 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::f1, 1 }, "Filter 1 Freq", hz, 800.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::r1, 1 }, "Filter 1 Res", unit, 0.3f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::s1, 1 }, "Filter 1 Shape", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::f2, 1 }, "Filter 2 Freq", hz, 2000.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::r2, 1 }, "Filter 2 Res", unit, 0.3f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::s2, 1 }, "Filter 2 Shape", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::route, 1 }, "Serial/Parallel", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::spread, 1 }, "Stereo Spread", NormalisableRange<float> (-2.0f, 2.0f), 0.0f));
    v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::satType, 1 }, "Saturation Type", StringArray { "Soft", "Tube", "Fold", "Hard" }, 0));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::satAmt, 1 }, "Saturation", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::out, 1 }, "Output", NormalisableRange<float> (-24.0f, 12.0f), 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::mix, 1 }, "Mix", unit, 1.0f));
    v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::noiseMode, 1 }, "No-Input Noise", StringArray { "Off", "Auto", "On" }, 1));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::noise, 1 }, "Noise Level", unit, 0.3f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::feedback, 1 }, "Feedback", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::lfoRate, 1 }, "LFO Rate", NormalisableRange<float> (0.02f, 40.0f, 0.0f, 0.35f), 1.0f));
    v.push_back (std::make_unique<AudioParameterBool> (ParameterID { ParamID::lfoSync, 1 }, "LFO Sync", false));
    StringArray divs; for (auto* d : kDivNames) divs.add (d);
    v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::lfoDiv, 1 }, "LFO Division", divs, 2));
    v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::lfoShape, 1 }, "LFO Shape", StringArray { "Sine", "Tri", "Saw", "Square", "S&H" }, 0));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::lfoTo1, 1 }, "LFO > F1", bip, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::lfoTo2, 1 }, "LFO > F2", bip, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::envAtk, 1 }, "Env Attack", NormalisableRange<float> (0.5f, 500.0f, 0.0f, 0.4f), 5.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::envRel, 1 }, "Env Release", NormalisableRange<float> (5.0f, 2000.0f, 0.0f, 0.4f), 150.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::envTo1, 1 }, "Env > F1", bip, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::envTo2, 1 }, "Env > F2", bip, 0.0f));
    return { v.begin(), v.end() };
}

FilterbankProcessor::FilterbankProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

bool FilterbankProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto o = l.getMainOutputChannelSet();
    return (o == juce::AudioChannelSet::mono() || o == juce::AudioChannelSet::stereo()) && o == l.getMainInputChannelSet();
}

void FilterbankProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    engine.prepare (sampleRate);
    for (auto* s : { &smNoise, &smFb, &smDrive, &smF1, &smF2, &smR1, &smR2, &smS1, &smS2, &smRoute, &smSat, &smOut, &smMix, &smSpread })
        s->reset (sampleRate, 0.03);
    smDrive.setCurrentAndTargetValue (get (ParamID::drive));
    smF1.setCurrentAndTargetValue (get (ParamID::f1));   smF2.setCurrentAndTargetValue (get (ParamID::f2));
    smR1.setCurrentAndTargetValue (get (ParamID::r1));   smR2.setCurrentAndTargetValue (get (ParamID::r2));
    smS1.setCurrentAndTargetValue (get (ParamID::s1));   smS2.setCurrentAndTargetValue (get (ParamID::s2));
    smRoute.setCurrentAndTargetValue (get (ParamID::route));
    smSat.setCurrentAndTargetValue (get (ParamID::satAmt));
    smOut.setCurrentAndTargetValue (get (ParamID::out));
    smMix.setCurrentAndTargetValue (get (ParamID::mix));
    smSpread.setCurrentAndTargetValue (get (ParamID::spread));
    smNoise.setCurrentAndTargetValue (0.0f); smFb.setCurrentAndTargetValue (get (ParamID::feedback));
    quietSec = 0.0f; envState = 0.0f; lfoPhase = 0.0;
}

void FilterbankProcessor::processBlock (juce::AudioBuffer<float>& buf, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buf.getNumSamples();
    const int numCh = juce::jmin (2, buf.getNumChannels());
    if (n == 0 || numCh == 0) return;

    float peak0 = 0.0f;
    for (int c = 0; c < numCh; ++c) peak0 = juce::jmax (peak0, buf.getMagnitude (c, 0, n));

    // Host-Tempo fuer den LFO-Sync
    double bpm = 120.0, ppq = 0.0; bool havePpq = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) bpm = *b;
            if (auto q = pos->getPpqPosition()) { ppq = *q; havePpq = pos->getIsPlaying(); }
        }

    // No-Input-Rauschen: Off / Auto (nur wenn der Eingang still ist) / On
    const int nMode = (int) get (ParamID::noiseMode);
    quietSec = peak0 < 0.0003f ? quietSec + (float) ((double) n / sr) : 0.0f;
    const bool noiseOn = nMode == 2 || (nMode == 1 && quietSec > 0.05f);
    smNoise.setTargetValue (noiseOn ? get (ParamID::noise) : 0.0f);
    smFb.setTargetValue (get (ParamID::feedback));

    // Hüllkurvenfolger (Block-Mittel, Attack/Release in ms)
    float peak = 0.0f;
    for (int c = 0; c < numCh; ++c) peak = juce::jmax (peak, buf.getMagnitude (c, 0, n));
    const float atk = 1.0f - std::exp (-(float) n / (get (ParamID::envAtk) * 0.001f * (float) sr));
    const float rel = 1.0f - std::exp (-(float) n / (get (ParamID::envRel) * 0.001f * (float) sr));
    const float target = juce::jlimit (0.0f, 1.0f, peak * 2.0f);
    envState += (target > envState ? atk : rel) * (target - envState);

    // LFO: ein Wert pro Block (Block ist kurz genug, Filterfrequenzen werden zusaetzlich geglaettet)
    const bool sync = get (ParamID::lfoSync) > 0.5f;
    const double blockSec = (double) n / sr;
    const double cyclesPerSec = sync ? (bpm / 60.0) / kDivBeats[(int) get (ParamID::lfoDiv)] : (double) get (ParamID::lfoRate);
    double phase;
    if (sync && havePpq) phase = std::fmod (ppq / kDivBeats[(int) get (ParamID::lfoDiv)], 1.0);
    else { lfoPhase = std::fmod (lfoPhase + cyclesPerSec * blockSec, 1.0); phase = lfoPhase; }

    float lfo = 0.0f;
    switch ((int) get (ParamID::lfoShape))
    {
        case 0: lfo = std::sin ((float) (phase * juce::MathConstants<double>::twoPi)); break;
        case 1: lfo = (float) (phase < 0.5 ? 4.0 * phase - 1.0 : 3.0 - 4.0 * phase); break;
        case 2: lfo = (float) (2.0 * phase - 1.0); break;
        case 3: lfo = phase < 0.5 ? 1.0f : -1.0f; break;
        default:
        {
            if (phase < lastPhase) shValue = rng.nextFloat() * 2.0f - 1.0f;
            lastPhase = phase; lfo = shValue; break;
        }
    }
    lfoDisplay.store (lfo); envDisplay.store (envState);

    smDrive.setTargetValue (get (ParamID::drive));
    smF1.setTargetValue (get (ParamID::f1));  smF2.setTargetValue (get (ParamID::f2));
    smR1.setTargetValue (get (ParamID::r1));  smR2.setTargetValue (get (ParamID::r2));
    smS1.setTargetValue (get (ParamID::s1));  smS2.setTargetValue (get (ParamID::s2));
    smRoute.setTargetValue (get (ParamID::route));
    smSat.setTargetValue (get (ParamID::satAmt));
    smOut.setTargetValue (get (ParamID::out));
    smMix.setTargetValue (get (ParamID::mix));
    smSpread.setTargetValue (get (ParamID::spread));

    fb::Params p;
    p.satType = (int) get (ParamID::satType);
    p.lfo = lfo; p.env = envState;
    p.lfoTo1 = get (ParamID::lfoTo1); p.lfoTo2 = get (ParamID::lfoTo2);
    p.envTo1 = get (ParamID::envTo1); p.envTo2 = get (ParamID::envTo2);

    // Geglaettete Werte in kurzen Teilbloecken (32 Samples) an den Kern geben
    constexpr int sub = 32;
    float* chans[2] = { buf.getWritePointer (0), numCh > 1 ? buf.getWritePointer (1) : nullptr };
    for (int pos = 0; pos < n; pos += sub)
    {
        const int len = juce::jmin (sub, n - pos);
        p.driveDb = smDrive.skip (len); p.f1 = smF1.skip (len); p.f2 = smF2.skip (len);
        p.r1 = smR1.skip (len); p.r2 = smR2.skip (len); p.s1 = smS1.skip (len); p.s2 = smS2.skip (len);
        p.route = smRoute.skip (len); p.satAmt = smSat.skip (len); p.outDb = smOut.skip (len);
        p.mix = smMix.skip (len); p.spreadOct = smSpread.skip (len);
        p.noise = smNoise.skip (len); p.feedback = smFb.skip (len);
        float* ptrs[2] = { chans[0] + pos, chans[1] ? chans[1] + pos : nullptr };
        engine.process (ptrs, numCh, len, p);
    }
}

juce::AudioProcessorEditor* FilterbankProcessor::createEditor() { return new FilterbankEditor (*this); }

void FilterbankProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml()) copyXmlToBinary (*xml, dest);
}

void FilterbankProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType())) apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new FilterbankProcessor(); }
