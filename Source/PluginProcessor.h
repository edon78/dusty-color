#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <vector>
#include <atomic>
#include "NoiseBank.h"

class DustyProcessor : public juce::AudioProcessor, private juce::AsyncUpdater
{
public:
    DustyProcessor();
    ~DustyProcessor() override { cancelPendingUpdate(); }

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override { return new juce::GenericAudioProcessorEditor (*this); }
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Dusty Color"; }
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

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    float readDelay (const std::vector<float>&, float delaySamples) const;
    void handleAsyncUpdate() override;
    void applyPreset (int);

    double sr = 44100.0;
    int delayLen = 1, wPos = 0, crushCount = 0;
    float baseDelay = 441.f;
    std::array<std::vector<float>, 2> delay;
    std::array<float, 2> toneLP {}, hold {};

    float lfoPhase = 0, drift = 0, driftTarget = 0;
    float hissLP = 0, crackleEnv = 0, popEnv = 0, popOut = 0, dustEnv = 0, humPhase = 0,
          rumble = 0, staticGate = 0, staticTarget = 0, rainEnv = 0, rainLP = 0, noiseLP = 0,
          det = 0, duckSm = 0;

    juce::Random rng;
    juce::SmoothedValue<float> mixSm, noiseGainSm, outSm;
    nb::NoiseLayer layers[2];
    std::atomic<int> lastPreset { 0 }, pendingPreset { 0 };
    std::atomic<bool> loading { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DustyProcessor)
};
