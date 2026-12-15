#include "PluginProcessor.h"
#include <cmath>
#include "Presets.h"

using APVTS = juce::AudioProcessorValueTreeState;

APVTS::ParameterLayout DustyProcessor::createLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    auto f = [&] (const char* id, const char* name, float lo, float hi, float def, float skew = 1.f)
    {
        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { id, 1 }, name, juce::NormalisableRange<float> (lo, hi, 0.f, skew), def));
    };

    juce::StringArray presetNames;
    for (const auto& pr : presets()) presetNames.add (pr.name);
    p.push_back (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "preset", 1 }, "Preset", presetNames, 0));

    // Colour
    f ("wobDepth",   "Wobble Depth",   0.f, 1.f, 0.3f);
    f ("wobRate",    "Wobble Rate Hz", 0.1f, 8.f, 0.7f, 0.5f);
    f ("wobFlutter", "Flutter",        0.f, 1.f, 0.3f);
    f ("drive",      "Drive dB",       0.f, 24.f, 6.f);
    f ("tone",       "Tone Hz",        1000.f, 20000.f, 8000.f, 0.4f);
    p.push_back (std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "bits", 1 }, "Bit Depth", 4, 16, 16));
    p.push_back (std::make_unique<juce::AudioParameterInt> (juce::ParameterID { "rateReduce", 1 }, "Sample Rate Divide", 1, 40, 1));
    f ("mix",        "Mix",            0.f, 1.f, 1.f);

    // Noises
    f ("nHiss",    "Noise: Tape Hiss",     0.f, 1.f, 0.f);
    f ("nCrackle", "Noise: Vinyl Crackle", 0.f, 1.f, 0.f);
    f ("nPops",    "Noise: Vinyl Pops",    0.f, 1.f, 0.f);
    f ("nDust",    "Noise: Dust Ticks",    0.f, 1.f, 0.f);
    f ("nHum",     "Noise: Mains Hum",     0.f, 1.f, 0.f);
    f ("nRumble",  "Noise: Rumble",        0.f, 1.f, 0.f);
    f ("nStatic",  "Noise: Radio Static",  0.f, 1.f, 0.f);
    f ("nRain",    "Noise: Rain",          0.f, 1.f, 0.f);
    f ("nDensity", "Noise Density",        0.2f, 4.f, 1.f, 0.5f);
    p.push_back (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "humMains", 1 }, "Hum Frequency", juce::StringArray { "50 Hz", "60 Hz" }, 1));
    f ("noiseTone", "Noise Lowpass Hz",    500.f, 20000.f, 12000.f, 0.3f);
    f ("noiseDb",   "Noise Level dB",      -60.f, 0.f, -24.f);

    // 100-noise bank: two layers, each can be any of the 100 noises
    juce::StringArray noiseNames;
    for (const auto& d : nb::kNoises) noiseNames.add (d.name);
    p.push_back (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "n1Type", 1 }, "Noise 1 Type", noiseNames, 52));
    f ("n1Level", "Noise 1 Level", 0.f, 1.f, 0.4f);
    p.push_back (std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "n2Type", 1 }, "Noise 2 Type", noiseNames, 63));
    f ("n2Level", "Noise 2 Level", 0.f, 1.f, 0.f);

    // Ducking
    p.push_back (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "duckOn", 1 }, "Duck On", true));
    f ("duckAmount",  "Duck Amount",    0.f, 1.f, 0.8f);
    f ("duckThresh",  "Duck Threshold dB", -70.f, 0.f, -45.f);
    f ("duckAttack",  "Duck Attack ms", 1.f, 300.f, 15.f, 0.4f);
    f ("duckRelease", "Duck Release ms", 10.f, 3000.f, 400.f, 0.4f);

    f ("outDb", "Output dB", -24.f, 12.f, 0.f);

    return { std::make_move_iterator (p.begin()), std::make_move_iterator (p.end()) };
}

DustyProcessor::DustyProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

bool DustyProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    auto out = l.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo())
           && out == l.getMainInputChannelSet();
}

void DustyProcessor::prepareToPlay (double newSr, int)
{
    sr = newSr;
    delayLen = (int) (sr * 0.05) + 4;
    for (auto& d : delay) d.assign ((size_t) delayLen, 0.f);
    wPos = 0;
    baseDelay = (float) (0.010 * sr);          // fixed 10 ms so wobble can swing both ways
    setLatencySamples ((int) baseDelay);

    toneLP.fill (0.f);
    hold.fill (0.f);
    crushCount = 0;
    det = duckSm = noiseLP = 0.f;
    layers[0] = nb::NoiseLayer();
    layers[1] = nb::NoiseLayer();

    mixSm.reset (sr, 0.05);       mixSm.setCurrentAndTargetValue (1.f);
    noiseGainSm.reset (sr, 0.05); noiseGainSm.setCurrentAndTargetValue (0.f);
    outSm.reset (sr, 0.05);       outSm.setCurrentAndTargetValue (1.f);
}

float DustyProcessor::readDelay (const std::vector<float>& buf, float delaySamples) const
{
    float rp = (float) wPos - delaySamples;
    while (rp < 0.f) rp += (float) delayLen;
    int i0 = (int) rp;
    const float fr = rp - (float) i0;
    i0 %= delayLen;
    const int i1 = (i0 + 1) % delayLen;
    return buf[(size_t) i0] + fr * (buf[(size_t) i1] - buf[(size_t) i0]);
}

void DustyProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int nCh = juce::jmin (buffer.getNumChannels(), 2);
    const int n = buffer.getNumSamples();
    if (nCh == 0) return;

    auto g = [this] (const char* id) { return apvts.getRawParameterValue (id)->load(); };
    const float fs = (float) sr;
    const float twoPi = juce::MathConstants<float>::twoPi;

    // colour params
    const float depth = g ("wobDepth"), rate = g ("wobRate"), flutter = g ("wobFlutter");
    const float driveG = juce::Decibels::decibelsToGain (g ("drive"));
    // level compensation: quiet audio stays near its own level at low drive, and more
    // drive adds saturation without a big jump in loudness
    const float driveNorm = 1.f / std::sqrt (driveG);
    const float toneA = 1.f - std::exp (-twoPi * g ("tone") / fs);
    const int bits = (int) g ("bits");
    const int rateRed = juce::jmax (1, (int) g ("rateReduce"));
    const float crushStep = std::pow (2.f, (float) bits - 1.f);
    mixSm.setTargetValue (g ("mix"));
    outSm.setTargetValue (juce::Decibels::decibelsToGain (g ("outDb")));

    // noise params
    const float lHiss = g ("nHiss"), lCrackle = g ("nCrackle"), lPops = g ("nPops"), lDust = g ("nDust"),
                lHum = g ("nHum"), lRumble = g ("nRumble"), lStatic = g ("nStatic"), lRain = g ("nRain");
    const float dens = g ("nDensity");
    const float humInc = (g ("humMains") > 0.5f ? 60.f : 50.f) / fs;
    const float noiseA = 1.f - std::exp (-twoPi * g ("noiseTone") / fs);
    const float noiseDb = g ("noiseDb");
    noiseGainSm.setTargetValue (noiseDb <= -59.9f ? 0.f : juce::Decibels::decibelsToGain (noiseDb));

    const int t1 = juce::jlimit (0, nb::kNumNoises - 1, (int) g ("n1Type"));
    const int t2 = juce::jlimit (0, nb::kNumNoises - 1, (int) g ("n2Type"));
    const float l1 = g ("n1Level"), l2 = g ("n2Level");
    if (layers[0].idx != t1) layers[0].setup (nb::kNoises[t1], t1, fs);
    if (layers[1].idx != t2) layers[1].setup (nb::kNoises[t2], t2, fs);

    const int presetNow = (int) g ("preset");
    if (! loading && presetNow != lastPreset)
    {
        lastPreset = presetNow;
        pendingPreset = presetNow;
        triggerAsyncUpdate();
    }

    // duck params
    const bool duckOn = g ("duckOn") > 0.5f;
    const float duckAmt = g ("duckAmount");
    const float duckThr = juce::Decibels::decibelsToGain (g ("duckThresh"));
    const float atkC = 1.f - std::exp (-1.f / (g ("duckAttack") * 0.001f * fs));
    const float relC = 1.f - std::exp (-1.f / (g ("duckRelease") * 0.001f * fs));

    float* ch[2] = { buffer.getWritePointer (0), nCh > 1 ? buffer.getWritePointer (1) : nullptr };

    for (int i = 0; i < n; ++i)
    {
        // --- input detector + write delay line
        float inPeak = 0.f;
        for (int c = 0; c < nCh; ++c)
        {
            const float x = ch[c][i];
            inPeak = juce::jmax (inPeak, std::abs (x));
            delay[(size_t) c][(size_t) wPos] = x;
        }

        // --- wobble modulation
        lfoPhase += rate / fs;
        if (lfoPhase >= 1.f) lfoPhase -= 1.f;
        if (rng.nextFloat() < 12.f / fs) driftTarget = rng.nextFloat() * 2.f - 1.f;
        drift += 0.0003f * (driftTarget - drift);
        const float mod = juce::jlimit (-1.f, 1.f, 0.7f * std::sin (twoPi * lfoPhase) + 0.8f * flutter * drift);
        const float wetDelay = baseDelay + mod * depth * 0.008f * fs;

        const bool grab = (crushCount == 0);
        const float m = mixSm.getNextValue();
        const float o = outSm.getNextValue();
        const float ng = noiseGainSm.getNextValue();

        // --- noise generators (mono, added to all channels)
        const float white = rng.nextFloat() * 2.f - 1.f;
        hissLP += 0.15f * (white - hissLP);
        const float hiss = white - hissLP;

        if (rng.nextFloat() < 60.f * dens / fs)
            crackleEnv = (rng.nextFloat() * 2.f - 1.f) * (0.3f + 0.7f * rng.nextFloat());
        const float crackle = crackleEnv;  crackleEnv *= 0.65f;

        if (rng.nextFloat() < 1.5f * dens / fs)
            popEnv = (rng.nextFloat() > 0.5f ? 1.f : -1.f) * (0.6f + 0.4f * rng.nextFloat());
        popOut += 0.2f * (popEnv - popOut);  popEnv *= 0.998f;

        if (rng.nextFloat() < 250.f * dens / fs)
            dustEnv = (rng.nextFloat() * 2.f - 1.f) * 0.3f;
        const float dust = dustEnv;  dustEnv *= 0.3f;

        humPhase += humInc;  if (humPhase >= 1.f) humPhase -= 1.f;
        const float hum = 0.6f * std::sin (twoPi * humPhase) + 0.25f * std::sin (2.f * twoPi * humPhase)
                        + 0.15f * std::sin (3.f * twoPi * humPhase);

        rumble = rumble * 0.998f + white * 0.04f;

        if (rng.nextFloat() < 6.f / fs) staticTarget = rng.nextFloat() > 0.5f ? 1.f : 0.f;
        staticGate += 0.0008f * (staticTarget - staticGate);
        const float stat = (rng.nextFloat() * 2.f - 1.f) * staticGate;

        if (rng.nextFloat() < 1500.f * dens / fs) rainEnv = rng.nextFloat() * 0.5f;
        rainLP += 0.5f * (rainEnv - rainLP);  rainEnv *= 0.85f;

        float noise = hiss * lHiss * 0.35f + crackle * lCrackle * 0.8f + popOut * lPops * 1.0f
                    + dust * lDust * 0.6f + hum * lHum * 0.5f + rumble * lRumble * 1.2f
                    + stat * lStatic * 0.5f + rainLP * lRain * 1.6f;
        if (l1 > 0.001f) noise += layers[0].next (nb::kNoises[t1], fs, rng) * l1 * 0.8f;
        if (l2 > 0.001f) noise += layers[1].next (nb::kNoises[t2], fs, rng) * l2 * 0.8f;
        noiseLP += noiseA * (noise - noiseLP);

        // --- ducking: noise gets quieter while the music plays
        det = juce::jmax (inPeak, det * 0.999f);
        const float target = det > duckThr ? 1.f : 0.f;
        duckSm += (target > duckSm ? atkC : relC) * (target - duckSm);
        const float duckGain = duckOn ? 1.f - duckAmt * duckSm : 1.f;
        const float noiseOut = noiseLP * ng * duckGain;

        // --- per-channel colour chain
        for (int c = 0; c < nCh; ++c)
        {
            const auto& buf = delay[(size_t) c];
            const float dry = readDelay (buf, baseDelay);
            float x = readDelay (buf, wetDelay);

            x = std::tanh (x * driveG) * driveNorm;               // saturation
            toneLP[(size_t) c] += toneA * (x - toneLP[(size_t) c]);  // tone
            x = toneLP[(size_t) c];

            if (bits < 16) x = std::round (x * crushStep) / crushStep;   // bitcrush
            if (grab) hold[(size_t) c] = x;                              // sample-rate reduce
            x = hold[(size_t) c];

            ch[c][i] = (dry * (1.f - m) + x * m + noiseOut) * o;
        }

        crushCount = (crushCount + 1) % rateRed;
        wPos = (wPos + 1) % delayLen;
    }
}

void DustyProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void DustyProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            loading = true;
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
            lastPreset = (int) apvts.getRawParameterValue ("preset")->load();
            loading = false;
        }
}

void DustyProcessor::handleAsyncUpdate() { applyPreset (pendingPreset); }

void DustyProcessor::applyPreset (int idx)
{
    const auto& all = presets();
    if (idx < 0 || idx >= (int) all.size()) return;

    for (auto* prm : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (prm))
            if (rp->paramID != "preset")
                rp->setValueNotifyingHost (rp->getDefaultValue());

    for (const auto& pv : all[(size_t) idx].vals)
        if (auto* rp = apvts.getParameter (pv.id))
            rp->setValueNotifyingHost (rp->convertTo0to1 (pv.v));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DustyProcessor(); }
