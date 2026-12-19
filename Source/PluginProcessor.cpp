#include "PluginProcessor.h"
#include "Safety.h"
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
    v.push_back (std::make_unique<P> (ParameterID { ParamID::f1, 1 }, "Filter 1 Freq", hz, 20000.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::r1, 1 }, "Filter 1 Res", unit, 0.3f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::s1, 1 }, "Filter 1 Shape", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::f2, 1 }, "Filter 2 Freq", hz, 20.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::r2, 1 }, "Filter 2 Res", unit, 0.3f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::s2, 1 }, "Filter 2 Shape", unit, 1.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::route, 1 }, "Serial/Parallel", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::spread, 1 }, "Stereo Spread", NormalisableRange<float> (-2.0f, 2.0f), 0.0f));
    v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::satType, 1 }, "Saturation Type", StringArray { "Soft", "Tube", "Fold", "Hard" }, 0));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::satAmt, 1 }, "Saturation", unit, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::out, 1 }, "Output", NormalisableRange<float> (-24.0f, 12.0f), 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::mix, 1 }, "Mix", unit, 1.0f));
    v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::noiseMode, 1 }, "No-Input Noise", StringArray { "Off", "Auto", "On" }, 0));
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
    v.push_back (std::make_unique<P> (ParameterID { ParamID::adsrAtk, 1 }, "ADSR Attack", NormalisableRange<float> (1.0f, 2000.0f, 0.0f, 0.4f), 20.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::adsrDec, 1 }, "ADSR Decay", NormalisableRange<float> (5.0f, 4000.0f, 0.0f, 0.4f), 300.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::adsrSus, 1 }, "ADSR Sustain", unit, 0.4f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::adsrRel, 1 }, "ADSR Release", NormalisableRange<float> (5.0f, 5000.0f, 0.0f, 0.4f), 400.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::adsrThr, 1 }, "ADSR Threshold", unit, 0.15f));
    v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::adsrTrig, 1 }, "ADSR Trigger", StringArray { "Input", "LFO" }, 0));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::adsrTo1, 1 }, "ADSR > F1", bip, 0.0f));
    v.push_back (std::make_unique<P> (ParameterID { ParamID::adsrTo2, 1 }, "ADSR > F2", bip, 0.0f));
    for (int i = 0; i < ParamID::numSlots; ++i)
    {
        v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::slotSrc (i), 1 }, "Matrix " + String (i + 1) + " Source", StringArray { "LFO", "Envelope", "ADSR" }, i % 3));
        v.push_back (std::make_unique<AudioParameterChoice> (ParameterID { ParamID::slotDst (i), 1 }, "Matrix " + String (i + 1) + " Dest", StringArray { "Off", "F1 Freq", "F2 Freq", "F1 Res", "F2 Res", "F1 Shape", "F2 Shape", "Drive", "Saturation", "Route", "Spread", "Output", "Mix" }, 0));
        v.push_back (std::make_unique<P> (ParameterID { ParamID::slotAmt (i), 1 }, "Matrix " + String (i + 1) + " Amount", bip, 0.0f));
    }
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

void FilterbankProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    maxBlock = juce::jmax (64, samplesPerBlock);
    oversampling.initProcessing ((size_t) maxBlock);
    peaks.reserve ((size_t) (maxBlock / 32 + 2));
    oversampling.reset();
    setLatencySamples (juce::roundToInt (oversampling.getLatencyInSamples()));
    engine.prepare (sampleRate * 2.0);   // der Kern laeuft mit doppelter Abtastrate (weniger Aliasing bei Drive und Saturation)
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
    quietSec = 0.0f; envState = 0.0f; lfoPhase = 0.0; adsrStage = 0; adsrLevel = 0.0f; adsrGate = false;
}

void FilterbankProcessor::processBlock (juce::AudioBuffer<float>& buf, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buf.getNumSamples();
    const int numCh = juce::jmin (2, buf.getNumChannels());
    if (n == 0 || numCh == 0) return;

    // Host-Tempo fuer den LFO-Sync
    double bpm = 120.0, ppq = 0.0; bool havePpq = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) bpm = *b;
            if (auto q = pos->getPpqPosition()) { ppq = *q; havePpq = pos->getIsPlaying(); }
        }

    // No-Input-Rauschen: Off / Auto (nur wenn der Eingang still ist) / On
    float peakAll = 0.0f;
    for (int c = 0; c < numCh; ++c) peakAll = juce::jmax (peakAll, buf.getMagnitude (c, 0, n));
    const int nMode = (int) get (ParamID::noiseMode);
    quietSec = peakAll < 0.0003f ? quietSec + (float) ((double) n / sr) : 0.0f;
    const bool noiseOn = nMode == 2 || (nMode == 1 && quietSec > 0.05f);
    smNoise.setTargetValue (noiseOn ? get (ParamID::noise) : 0.0f);
    smFb.setTargetValue (get (ParamID::feedback));
    smDrive.setTargetValue (get (ParamID::drive));
    smF1.setTargetValue (get (ParamID::f1));  smF2.setTargetValue (get (ParamID::f2));
    smR1.setTargetValue (get (ParamID::r1));  smR2.setTargetValue (get (ParamID::r2));
    smS1.setTargetValue (get (ParamID::s1));  smS2.setTargetValue (get (ParamID::s2));
    smRoute.setTargetValue (get (ParamID::route));
    smSat.setTargetValue (get (ParamID::satAmt));
    smOut.setTargetValue (get (ParamID::out));
    smMix.setTargetValue (get (ParamID::mix));
    smSpread.setTargetValue (get (ParamID::spread));

    const bool sync = get (ParamID::lfoSync) > 0.5f;
    const double divBeats = kDivBeats[juce::jlimit (0, 8, (int) get (ParamID::lfoDiv))];
    const double cyclesPerSec = sync ? (bpm / 60.0) / divBeats : (double) get (ParamID::lfoRate);
    const int lfoShapeI = (int) get (ParamID::lfoShape);
    const float envAtkMs = get (ParamID::envAtk), envRelMs = get (ParamID::envRel);
    const float aA = juce::jmax (1.0f, get (ParamID::adsrAtk)), aD = juce::jmax (5.0f, get (ParamID::adsrDec)),
                aS = get (ParamID::adsrSus), aR = juce::jmax (5.0f, get (ParamID::adsrRel)), aThr = get (ParamID::adsrThr);
    const bool trigLfo = (int) get (ParamID::adsrTrig) == 1;
    const float lfoTo1 = get (ParamID::lfoTo1), lfoTo2 = get (ParamID::lfoTo2), envTo1 = get (ParamID::envTo1), envTo2 = get (ParamID::envTo2),
                adsrTo1 = get (ParamID::adsrTo1), adsrTo2 = get (ParamID::adsrTo2);
    int slotSrcI[ParamID::numSlots], slotDstI[ParamID::numSlots]; float slotAmtF[ParamID::numSlots];
    for (int i = 0; i < ParamID::numSlots; ++i)
    { slotSrcI[i] = (int) get (ParamID::slotSrc (i)); slotDstI[i] = (int) get (ParamID::slotDst (i)); slotAmtF[i] = get (ParamID::slotAmt (i)); }

    fb::Params p;
    p.satType = (int) get (ParamID::satType);
    constexpr int sub = 32;

    for (int c0 = 0; c0 < n; c0 += maxBlock)
    {
        const int len = juce::jmin (maxBlock, n - c0);
        // Eingangspegel je Teilblock vor dem Oversampling (fuer Envelope Follower und ADSR-Trigger)
        juce::dsp::AudioBlock<float> blk (buf.getArrayOfWritePointers(), (size_t) numCh, (size_t) c0, (size_t) len);
        peaks.assign ((size_t) ((len + sub - 1) / sub), 0.0f);   // Kapazitaet ist in prepareToPlay reserviert: keine Allokation im Audio-Thread
        for (int s = 0; s < (int) peaks.size(); ++s)
            for (int ch = 0; ch < numCh; ++ch)
                peaks[(size_t) s] = juce::jmax (peaks[(size_t) s], buf.getMagnitude (ch, c0 + s * sub, juce::jmin (sub, len - s * sub)));

        auto up = oversampling.processSamplesUp (blk);

        for (int s = 0; s < (int) peaks.size(); ++s)
        {
            const int pos = s * sub, slen = juce::jmin (sub, len - pos);
            const double dt = (double) slen / sr;

            // Envelope Follower
            const float target = juce::jlimit (0.0f, 1.0f, peaks[(size_t) s] * 2.0f);
            const float cA = 1.0f - std::exp (-(float) dt / (envAtkMs * 0.001f)), cR = 1.0f - std::exp (-(float) dt / (envRelMs * 0.001f));
            envState += (target > envState ? cA : cR) * (target - envState);

            // LFO
            double phase;
            if (sync && havePpq) phase = std::fmod ((ppq + (double) (c0 + pos) / sr * bpm / 60.0) / divBeats, 1.0);
            else { lfoPhase = std::fmod (lfoPhase + cyclesPerSec * dt, 1.0); phase = lfoPhase; }
            float lfo = 0.0f;
            switch (lfoShapeI)
            {
                case 0: lfo = std::sin ((float) (phase * juce::MathConstants<double>::twoPi)); break;
                case 1: lfo = (float) (phase < 0.5 ? 4.0 * phase - 1.0 : 3.0 - 4.0 * phase); break;
                case 2: lfo = (float) (2.0 * phase - 1.0); break;
                case 3: lfo = phase < 0.5 ? 1.0f : -1.0f; break;
                default: if (phase < lastPhase) shValue = rng.nextFloat() * 2.0f - 1.0f; lfo = shValue; break;
            }
            lastPhase = phase;

            // ADSR (Gate: Eingangspegel ueber Schwelle oder positive LFO-Haelfte)
            const bool wantGate = trigLfo ? lfo > 0.0f : (adsrGate ? envState > aThr * 0.6f : envState > aThr);
            if (wantGate && ! adsrGate) adsrStage = 1;
            if (! wantGate && adsrGate) adsrStage = 4;
            adsrGate = wantGate;
            const float dtms = (float) dt * 1000.0f;
            switch (adsrStage)
            {
                case 1: adsrLevel += dtms / aA; if (adsrLevel >= 1.0f) { adsrLevel = 1.0f; adsrStage = 2; } break;
                case 2: adsrLevel -= dtms / aD * (1.0f - aS); if (adsrLevel <= aS) { adsrLevel = aS; adsrStage = 3; } break;
                case 3: adsrLevel = aS; break;
                case 4: adsrLevel *= std::exp (-dtms * 5.0f / aR); if (adsrLevel < 0.001f) { adsrLevel = 0.0f; adsrStage = 0; } break;
                default: break;
            }
            const float src[3] = { lfo, envState, adsrLevel };

            // Modulation summieren
            float mF1 = lfo * lfoTo1 + envState * envTo1 + adsrLevel * adsrTo1;
            float mF2 = lfo * lfoTo2 + envState * envTo2 + adsrLevel * adsrTo2;
            float mR1 = 0, mR2 = 0, mS1 = 0, mS2 = 0, mDrive = 0, mSat = 0, mRoute = 0, mSpread = 0, mOut = 0, mMix = 0;
            for (int i = 0; i < ParamID::numSlots; ++i)
            {
                const float v = src[juce::jlimit (0, 2, slotSrcI[i])] * slotAmtF[i];
                switch (slotDstI[i])
                {
                    case 1: mF1 += v; break;     case 2: mF2 += v; break;
                    case 3: mR1 += v; break;     case 4: mR2 += v; break;
                    case 5: mS1 += v; break;     case 6: mS2 += v; break;
                    case 7: mDrive += v; break;  case 8: mSat += v; break;
                    case 9: mRoute += v; break;  case 10: mSpread += v; break;
                    case 11: mOut += v; break;   case 12: mMix += v; break;
                    default: break;
                }
            }
            auto cl = [] (float x, float lo, float hi) { return juce::jlimit (lo, hi, x); };
            p.driveDb = cl (smDrive.skip (slen) + 18.0f * mDrive, 0.0f, 36.0f);
            p.f1 = smF1.skip (slen); p.f2 = smF2.skip (slen);
            p.r1 = cl (smR1.skip (slen) + mR1, 0.0f, 1.0f); p.r2 = cl (smR2.skip (slen) + mR2, 0.0f, 1.0f);
            p.s1 = cl (smS1.skip (slen) + mS1, 0.0f, 1.0f); p.s2 = cl (smS2.skip (slen) + mS2, 0.0f, 1.0f);
            p.route = cl (smRoute.skip (slen) + mRoute, 0.0f, 1.0f);
            p.satAmt = cl (smSat.skip (slen) + mSat, 0.0f, 1.0f);
            p.outDb = smOut.skip (slen) + 12.0f * mOut;
            p.mix = cl (smMix.skip (slen) + mMix, 0.0f, 1.0f);
            p.spreadOct = cl (smSpread.skip (slen) + 2.0f * mSpread, -2.0f, 2.0f);
            p.noise = smNoise.skip (slen); p.feedback = smFb.skip (slen);
            p.mod1 = cl (mF1, -1.0f, 1.0f); p.mod2 = cl (mF2, -1.0f, 1.0f);

            float* ptrs[2] = { up.getChannelPointer (0) + 2 * pos, numCh > 1 ? up.getChannelPointer (1) + 2 * pos : nullptr };
            engine.process (ptrs, numCh, 2 * slen, p);

            lfoDisplay.store (lfo); envDisplay.store (envState); adsrDisplay.store (adsrLevel);
        }
        oversampling.processSamplesDown (blk);
        for (int ch = 0; ch < numCh; ++ch)   // Sicherung: nichts ueber 0 dBFS am Ausgang
            for (int i = 0; i < len; ++i)
                blk.getChannelPointer ((size_t) ch)[i] = safety::process (blk.getChannelPointer ((size_t) ch)[i]);
    }
}

juce::AudioProcessorEditor* FilterbankProcessor::createEditor() { return new FilterbankEditor (*this); }

void FilterbankProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    apvts.state.setProperty ("editorWidth", editorWidth, nullptr);
    if (auto xml = apvts.copyState().createXml()) copyXmlToBinary (*xml, dest);
}

void FilterbankProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType())) { apvts.replaceState (juce::ValueTree::fromXml (*xml)); editorWidth = juce::jlimit (1366, 2732, (int) apvts.state.getProperty ("editorWidth", 1366)); }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new FilterbankProcessor(); }
