#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "Tweed5E3DSP.h"
#include <array>
#include <atomic>
#include <memory>

class Barlo5E3CustomAudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kNumBands = Tweed5E3GyratorGE7Block::kNumBands;
    static constexpr int kRouteOff  = 0;
    static constexpr int kRoutePre  = 1;
    static constexpr int kRoutePost = 2;

    Barlo5E3CustomAudioProcessor();
    ~Barlo5E3CustomAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.02; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    float getCurrentSagLevel() const noexcept { return sagMeterAtomic.load (std::memory_order_relaxed); }

    static const std::array<const char*, kNumBands> kBandParamIDs;
    static const std::array<const char*, kNumBands> kBandLabels;

private:
    void resetSmoothersForRate (double osRate);

    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float>* brightVolParam = nullptr;
    std::atomic<float>* instVolParam   = nullptr;
    std::atomic<float>* toneParam      = nullptr;
    std::atomic<float>* outDbParam     = nullptr;
    std::atomic<float>* inputHiParam   = nullptr; // 1 = HI, 0 = LO -6dB
    std::atomic<float>* channelParam   = nullptr; // 0 = BRIGHT, 1 = INST, 2 = JUMPED
    std::atomic<float>* v1_12AX7Param  = nullptr; // 0 = 12AY7, 1 = 12AX7
    std::atomic<float>* tube5881Param  = nullptr; // 0 = 6V6GT + 5E3 OT, 1 = 5881 + 5E7 OT
    std::atomic<float>* rectModeParam  = nullptr; // 0 = 5Y3GT, 1 = GZ34, 2 = SS
    std::atomic<float>* activeParam    = nullptr;

    std::atomic<float>* osModeParam     = nullptr;
    std::atomic<float>* autoHqParam     = nullptr;

    std::atomic<float>* ge7RouteParam   = nullptr;
    std::atomic<float>* shelfRouteParam = nullptr;
    std::array<std::atomic<float>*, kNumBands> bandParams {};
    std::atomic<float>* ge7LevelParam   = nullptr;
    std::atomic<float>* shelfLowParam   = nullptr;
    std::atomic<float>* shelfHighParam  = nullptr;

    juce::SmoothedValue<float> smoothBrightVol;
    juce::SmoothedValue<float> smoothInstVol;
    juce::SmoothedValue<float> smoothTone;
    juce::SmoothedValue<float> smoothOutGain;
    std::array<juce::SmoothedValue<float>, kNumBands> smoothBandDb;
    juce::SmoothedValue<float> smoothGe7LevelGain;
    juce::SmoothedValue<float> smoothShelfLowDb;
    juce::SmoothedValue<float> smoothShelfHighDb;
    juce::SmoothedValue<float> smoothBypassMix;

    std::array<std::unique_ptr<juce::dsp::Oversampling<float>>, 3> oversamplers;
    std::array<std::array<Tweed5E3ChannelEngine, 2>, 3> engines;
    std::array<double, 3> osRates { 88200.0, 176400.0, 352800.0 };

    int activeOsIndex  = 0;
    int lastGe7Route   = kRoutePre;
    int lastShelfRoute = kRoutePost;

    juce::AudioBuffer<float> dryBuffer;
    std::atomic<float> sagMeterAtomic { 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Barlo5E3CustomAudioProcessor)
};
