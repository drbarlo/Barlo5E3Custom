#include "PluginProcessor.h"
#include "PluginEditor.h"

const std::array<const char*, Barlo5E3CustomAudioProcessor::kNumBands>
Barlo5E3CustomAudioProcessor::kBandParamIDs = {
    "band100", "band200", "band400", "band800", "band1600", "band3200", "band6400"
};

const std::array<const char*, Barlo5E3CustomAudioProcessor::kNumBands>
Barlo5E3CustomAudioProcessor::kBandLabels = {
    "100", "200", "400", "800", "1.6k", "3.2k", "6.4k"
};

Barlo5E3CustomAudioProcessor::Barlo5E3CustomAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    brightVolParam = apvts.getRawParameterValue ("brightVol");
    instVolParam   = apvts.getRawParameterValue ("instVol");
    toneParam      = apvts.getRawParameterValue ("tone");
    outDbParam     = apvts.getRawParameterValue ("outDb");
    inputHiParam   = apvts.getRawParameterValue ("inputHi");
    channelParam   = apvts.getRawParameterValue ("channelMode");
    v1_12AX7Param  = apvts.getRawParameterValue ("v1_12AX7");
    tube5881Param  = apvts.getRawParameterValue ("tube5881");
    rectModeParam  = apvts.getRawParameterValue ("rectMode");
    activeParam    = apvts.getRawParameterValue ("active");

    osModeParam     = apvts.getRawParameterValue ("osMode");
    autoHqParam     = apvts.getRawParameterValue ("autoHqRender");

    ge7RouteParam   = apvts.getRawParameterValue ("ge7Route");
    shelfRouteParam = apvts.getRawParameterValue ("shelfRoute");
    for (int i = 0; i < kNumBands; ++i)
        bandParams[static_cast<size_t> (i)] = apvts.getRawParameterValue (kBandParamIDs[static_cast<size_t> (i)]);
    ge7LevelParam   = apvts.getRawParameterValue ("ge7Level");
    shelfLowParam   = apvts.getRawParameterValue ("shelfLow666");
    shelfHighParam  = apvts.getRawParameterValue ("shelfHigh666");
}

juce::AudioProcessorValueTreeState::ParameterLayout Barlo5E3CustomAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto ampRange = juce::NormalisableRange<float> (1.0f, 12.0f, 0.05f);
    auto outRange = juce::NormalisableRange<float> (-24.0f, 12.0f, 0.1f);
    auto eqRange  = juce::NormalisableRange<float> (-15.0f, 15.0f, 0.1f);

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("brightVol", 1), "Bright Volume", ampRange, 7.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("instVol", 1), "Inst Volume", ampRange, 6.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("tone", 1), "Tone", ampRange, 8.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("outDb", 1), "Output Level", outRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("inputHi", 1), "Input HI/LO", true));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("channelMode", 1),
        "Channel Patch",
        juce::StringArray { "BRIGHT", "INST", "JUMPED" },
        0)); // Default: BRIGHT

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("v1_12AX7", 1), "V1 12AY7 / 12AX7", false)); // Default: 12AY7

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("tube5881", 1), "Power 6V6GT+5E3 / 5881+5E7", false)); // Default: 6V6GT + 5E3 OT

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("rectMode", 1),
        "Rectifier",
        juce::StringArray { "5Y3GT", "GZ34", "SS" },
        0)); // Default: 5Y3GT

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("active", 1), "Amp Active", true));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("osMode", 1),
        "Live Oversampling",
        juce::StringArray { "2x", "4x", "8x" },
        0));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("autoHqRender", 1), "Auto 8x Mixdown", true));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("ge7Route", 1),
        "GE-7 Routing",
        juce::StringArray { "OFF", "PRE", "POST" },
        1));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("shelfRoute", 1),
        "666 Hz Shelf Routing",
        juce::StringArray { "OFF", "PRE", "POST" },
        2));

    for (int i = 0; i < kNumBands; ++i)
    {
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID (kBandParamIDs[static_cast<size_t> (i)], 1),
            juce::String (kBandLabels[static_cast<size_t> (i)]) + " Hz",
            eqRange,
            0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));
    }

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("ge7Level", 1), "GE-7 Level", eqRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfLow666", 1), "Low Shelf <666 Hz", eqRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfHigh666", 1), "High Shelf >666 Hz", eqRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    return { params.begin(), params.end() };
}

bool Barlo5E3CustomAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    const auto mainIn  = layouts.getMainInputChannelSet();

    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return mainOut == mainIn;
}

void Barlo5E3CustomAudioProcessor::resetSmoothersForRate (double osRate)
{
    smoothBrightVol.reset (osRate, 0.015);
    smoothBrightVol.setCurrentAndTargetValue ((brightVolParam->load() - 1.0f) / 11.0f);

    smoothInstVol.reset (osRate, 0.015);
    smoothInstVol.setCurrentAndTargetValue ((instVolParam->load() - 1.0f) / 11.0f);

    smoothTone.reset (osRate, 0.015);
    smoothTone.setCurrentAndTargetValue ((toneParam->load() - 1.0f) / 11.0f);

    smoothOutGain.reset (osRate, 0.015);
    smoothOutGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (outDbParam->load()));

    for (int i = 0; i < kNumBands; ++i)
    {
        auto& sm = smoothBandDb[static_cast<size_t> (i)];
        sm.reset (osRate, 0.015);
        sm.setCurrentAndTargetValue (bandParams[static_cast<size_t> (i)]->load());
    }

    smoothGe7LevelGain.reset (osRate, 0.015);
    smoothGe7LevelGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (ge7LevelParam->load()));

    smoothShelfLowDb.reset (osRate, 0.015);
    smoothShelfLowDb.setCurrentAndTargetValue (shelfLowParam->load());

    smoothShelfHighDb.reset (osRate, 0.015);
    smoothShelfHighDb.setCurrentAndTargetValue (shelfHighParam->load());
}

void Barlo5E3CustomAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const int numChInt = juce::jlimit (1, 2, getTotalNumInputChannels());
    const auto numCh = static_cast<size_t> (numChInt);
    const int maxBlock = std::max (1, samplesPerBlock);

    dryBuffer.setSize (numChInt, maxBlock, false, true, true);

    for (int idx = 0; idx < 3; ++idx)
    {
        const auto stages = static_cast<size_t> (idx + 1);
        oversamplers[static_cast<size_t> (idx)] = std::make_unique<juce::dsp::Oversampling<float>> (
            numCh,
            stages,
            juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
            true);
        oversamplers[static_cast<size_t> (idx)]->initProcessing (static_cast<size_t> (maxBlock));

        const double osRate = sampleRate * static_cast<double> (oversamplers[static_cast<size_t> (idx)]->getOversamplingFactor());
        osRates[static_cast<size_t> (idx)] = osRate;

        for (auto& chEngine : engines[static_cast<size_t> (idx)])
            chEngine.prepare (osRate);
    }

    setLatencySamples (static_cast<int> (std::round (oversamplers[1]->getLatencyInSamples())));

    activeOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        activeOsIndex = 2;

    lastGe7Route   = juce::jlimit (0, 2, static_cast<int> (std::round (ge7RouteParam->load())));
    lastShelfRoute = juce::jlimit (0, 2, static_cast<int> (std::round (shelfRouteParam->load())));

    resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);

    smoothBypassMix.reset (sampleRate, 0.010);
    smoothBypassMix.setCurrentAndTargetValue (activeParam->load() > 0.5f ? 1.0f : 0.0f);
    sagMeterAtomic.store (0.0f, std::memory_order_relaxed);
}

void Barlo5E3CustomAudioProcessor::releaseResources()
{
    for (int idx = 0; idx < 3; ++idx)
    {
        for (auto& chEngine : engines[static_cast<size_t> (idx)])
            chEngine.reset();
        if (oversamplers[static_cast<size_t> (idx)] != nullptr)
            oversamplers[static_cast<size_t> (idx)]->reset();
    }
    sagMeterAtomic.store (0.0f, std::memory_order_relaxed);
}

void Barlo5E3CustomAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels  = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples == 0 || oversamplers[0] == nullptr)
        return;

    const int numChannels = juce::jlimit (1, 2, totalNumInputChannels);

    int desiredOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        desiredOsIndex = 2;

    if (desiredOsIndex != activeOsIndex)
    {
        activeOsIndex = desiredOsIndex;
        oversamplers[static_cast<size_t> (activeOsIndex)]->reset();
        for (auto& chEngine : engines[static_cast<size_t> (activeOsIndex)])
            chEngine.reset();
        resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);
    }

    const int ge7Route   = juce::jlimit (0, 2, static_cast<int> (std::round (ge7RouteParam->load())));
    const int shelfRoute = juce::jlimit (0, 2, static_cast<int> (std::round (shelfRouteParam->load())));

    if (ge7Route != lastGe7Route)
    {
        for (auto& chEngine : engines[static_cast<size_t> (activeOsIndex)])
            chEngine.ge7.reset();
        lastGe7Route = ge7Route;
    }
    if (shelfRoute != lastShelfRoute)
    {
        for (auto& chEngine : engines[static_cast<size_t> (activeOsIndex)])
            chEngine.shelf666.reset();
        lastShelfRoute = shelfRoute;
    }

    smoothBrightVol.setTargetValue (juce::jlimit (0.0f, 1.0f, (brightVolParam->load() - 1.0f) / 11.0f));
    smoothInstVol.setTargetValue   (juce::jlimit (0.0f, 1.0f, (instVolParam->load() - 1.0f) / 11.0f));
    smoothTone.setTargetValue      (juce::jlimit (0.0f, 1.0f, (toneParam->load() - 1.0f) / 11.0f));
    smoothOutGain.setTargetValue   (juce::Decibels::decibelsToGain (outDbParam->load()));

    for (int b = 0; b < kNumBands; ++b)
        smoothBandDb[static_cast<size_t> (b)].setTargetValue (bandParams[static_cast<size_t> (b)]->load());

    smoothGe7LevelGain.setTargetValue (juce::Decibels::decibelsToGain (ge7LevelParam->load()));
    smoothShelfLowDb.setTargetValue   (shelfLowParam->load());
    smoothShelfHighDb.setTargetValue  (shelfHighParam->load());

    const bool isHiInput    = (inputHiParam->load() > 0.5f);
    const int  channelMode  = juce::jlimit (0, 2, static_cast<int> (std::round (channelParam->load())));
    const bool isV1_12AX7   = (v1_12AX7Param->load() > 0.5f);
    const bool is5881Big    = (tube5881Param->load() > 0.5f);
    const int  rectMode     = juce::jlimit (0, 2, static_cast<int> (std::round (rectModeParam->load())));
    const bool isActive     = (activeParam->load() > 0.5f);

    smoothBypassMix.setTargetValue (isActive ? 1.0f : 0.0f);

    const bool needsDryMix = (! isActive) || smoothBypassMix.isSmoothing();
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);
    }

    auto& activeOs   = *oversamplers[static_cast<size_t> (activeOsIndex)];
    auto& activeBank = engines[static_cast<size_t> (activeOsIndex)];

    juce::dsp::AudioBlock<float> baseBlock (buffer.getArrayOfWritePointers(),
                                            static_cast<size_t> (numChannels),
                                            static_cast<size_t> (numSamples));
    auto osBlock = activeOs.processSamplesUp (baseBlock);
    const auto osNumSamples = static_cast<int> (osBlock.getNumSamples());

    std::array<float, kNumBands> wPos {};
    std::array<float, kNumBands> wNeg {};
    float peakSag = 0.0f;

    for (int s = 0; s < osNumSamples; ++s)
    {
        const float bVol01    = smoothBrightVol.getNextValue();
        const float iVol01    = smoothInstVol.getNextValue();
        const float tone01    = smoothTone.getNextValue();
        const float outGain   = smoothOutGain.getNextValue();
        const float ge7Lvl    = smoothGe7LevelGain.getNextValue();
        const float shelfLoDb = smoothShelfLowDb.getNextValue();
        const float shelfHiDb = smoothShelfHighDb.getNextValue();

        if (ge7Route != kRouteOff)
        {
            for (int b = 0; b < kNumBands; ++b)
            {
                const auto idx = static_cast<size_t> (b);
                const float db = smoothBandDb[idx].getNextValue();
                if (db > 0.0f)
                {
                    wPos[idx] = std::pow (10.0f, db * 0.05f) - 1.0f;
                    wNeg[idx] = 0.0f;
                }
                else if (db < 0.0f)
                {
                    wPos[idx] = 0.0f;
                    wNeg[idx] = std::pow (10.0f, -db * 0.05f) - 1.0f;
                }
                else
                {
                    wPos[idx] = 0.0f;
                    wNeg[idx] = 0.0f;
                }
            }
        }
        else
        {
            for (int b = 0; b < kNumBands; ++b)
                smoothBandDb[static_cast<size_t> (b)].getNextValue();
        }

        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto& eng = activeBank[static_cast<size_t> (ch)];
            float* ptr = osBlock.getChannelPointer (static_cast<size_t> (ch));
            float sig = ptr[s];

            if (ge7Route == kRoutePre)
                sig = eng.ge7.processSample (sig, wPos, wNeg, ge7Lvl);

            if (shelfRoute == kRoutePre)
                sig = eng.shelf666.processSample (sig, shelfLoDb, shelfHiDb);

            sig = eng.amp.processSample (sig, bVol01, iVol01, tone01,
                                         isHiInput, channelMode, isV1_12AX7, is5881Big, rectMode);
            peakSag = std::max (peakSag, eng.amp.getLastSagFraction());

            if (ge7Route == kRoutePost)
                sig = eng.ge7.processSample (sig, wPos, wNeg, ge7Lvl);

            if (shelfRoute == kRoutePost)
                sig = eng.shelf666.processSample (sig, shelfLoDb, shelfHiDb);

            ptr[s] = sig * outGain;
        }
    }

    activeOs.processSamplesDown (baseBlock);

    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int s = 0; s < numSamples; ++s)
        {
            const float wet = smoothBypassMix.getNextValue();
            const float dry = 1.0f - wet;
            for (int ch = 0; ch < numChannels; ++ch)
            {
                float* outPtr = buffer.getWritePointer (ch);
                const float* dryPtr = dryBuffer.getReadPointer (ch);
                outPtr[s] = outPtr[s] * wet + dryPtr[s] * dry;
            }
        }
    }
    else
    {
        smoothBypassMix.skip (numSamples);
    }

    const float normSag = isActive ? juce::jlimit (0.0f, 1.0f, peakSag * 3.8f) : 0.0f;
    sagMeterAtomic.store (normSag, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* Barlo5E3CustomAudioProcessor::createEditor()
{
    return new Barlo5E3CustomAudioProcessorEditor (*this);
}

void Barlo5E3CustomAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void Barlo5E3CustomAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Barlo5E3CustomAudioProcessor();
}
