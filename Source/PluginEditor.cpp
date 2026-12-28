#include "PluginEditor.h"

void Tweed5E3LookAndFeel::drawRotarySlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPosProportional,
                                           float rotaryStartAngle,
                                           float rotaryEndAngle,
                                           juce::Slider& slider)
{
    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.33f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    const bool isAmp12 = slider.getProperties().getWithDefault ("isAmp12", false);
    const int numTicks = isAmp12 ? 11 : 10;
    const float tickInner = radius + 5.5f;
    const float tickOuter = radius + 10.5f;

    for (int i = 0; i <= numTicks; ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (numTicks);
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == numTicks || i == numTicks / 2);
        g.setColour (major ? juce::Colour (0xff15171a) : juce::Colour (0xff5c6066));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 2.0f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 2.0f : tickOuter),
                    major ? 1.9f : 1.1f);
    }

    // Classic Vintage Fender Black Chicken-Head pointer knob on Chrome Faceplate
    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float cosA = std::cos (ptrAngle);
    const float sinA = std::sin (ptrAngle);
    const float perpX = -sinA;
    const float perpY =  cosA;

    g.setColour (juce::Colours::black.withAlpha (0.38f));
    g.fillEllipse (cx - radius * 0.88f + 2.0f, cy - radius * 0.88f + 3.5f, radius * 1.76f, radius * 1.76f);

    juce::ColourGradient baseGrad (juce::Colour (0xff3a3d42), cx - radius * 0.4f, cy - radius * 0.6f,
                                   juce::Colour (0xff111214), cx + radius * 0.5f, cy + radius * 0.7f, false);
    g.setGradientFill (baseGrad);
    g.fillEllipse (cx - radius * 0.85f, cy - radius * 0.85f, radius * 1.70f, radius * 1.70f);
    g.setColour (juce::Colour (0xff5c6068));
    g.drawEllipse (cx - radius * 0.85f, cy - radius * 0.85f, radius * 1.70f, radius * 1.70f, 1.0f);

    juce::Path beak;
    const float tipLen  = radius * 1.18f;
    const float tailLen = radius * 0.78f;
    const float halfW   = radius * 0.34f;
    const float tipW    = radius * 0.11f;

    beak.startNewSubPath (cx + cosA * tipLen + perpX * tipW,  cy + sinA * tipLen + perpY * tipW);
    beak.lineTo          (cx + cosA * tipLen - perpX * tipW,  cy + sinA * tipLen - perpY * tipW);
    beak.lineTo          (cx - cosA * tailLen - perpX * halfW, cy - sinA * tailLen - perpY * halfW);
    beak.lineTo          (cx - cosA * tailLen + perpX * halfW, cy - sinA * tailLen + perpY * halfW);
    beak.closeSubPath();

    g.setColour (juce::Colours::black.withAlpha (0.42f));
    g.fillPath (beak, juce::AffineTransform::translation (1.8f, 2.8f));

    juce::ColourGradient beakGrad (juce::Colour (0xff3e4249), cx - perpX * halfW, cy - perpY * halfW,
                                   juce::Colour (0xff121417), cx + perpX * halfW, cy + perpY * halfW, false);
    g.setGradientFill (beakGrad);
    g.fillPath (beak);
    g.setColour (juce::Colour (0xff666b75));
    g.strokePath (beak, juce::PathStrokeType (1.0f));

    // Crisp white pointer line
    g.setColour (juce::Colour (0xfff6f3e8));
    g.drawLine (cx + cosA * (radius * 0.25f), cy + sinA * (radius * 0.25f),
                cx + cosA * (tipLen - 1.5f),  cy + sinA * (tipLen - 1.5f),
                2.4f);

    // Chrome center screw
    g.setColour (juce::Colour (0xffc2c7cf));
    g.fillEllipse (cx - 3.6f, cy - 3.6f, 7.2f, 7.2f);
}

void Tweed5E3LookAndFeel::drawLinearSlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPos,
                                           float minSliderPos,
                                           float maxSliderPos,
                                           const juce::Slider::SliderStyle style,
                                           juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.35f : 1.0f;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 3.0f;
    const float trackBottom = static_cast<float> (y + height) + 3.0f;

    g.setColour (juce::Colour (0xff0b0c0e).withAlpha (alpha));
    g.fillRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f);

    g.setColour (juce::Colour (0xff2e3238).withAlpha (alpha));
    g.drawRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f, 1.0f);

    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffb8bec7).withAlpha (alpha));
    g.drawLine (cx - 12.0f, midY, cx - 5.0f, midY, 1.2f);
    g.drawLine (cx + 5.0f, midY, cx + 12.0f, midY, 1.2f);

    const float capW = 24.0f;
    const float capH = 16.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f * alpha));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.5f, capW, capH, 2.5f);

    juce::ColourGradient capGrad (juce::Colour (0xff3c4046).withAlpha (alpha), capX, capY,
                                  juce::Colour (0xff17191c).withAlpha (alpha), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.5f);

    g.setColour (juce::Colour (0xff5a6069).withAlpha (alpha));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.5f, 1.0f);

    const auto accentHex = slider.getProperties().getWithDefault ("capLineColour", juce::String ("fff4f1e6")).toString();
    g.setColour (juce::Colour::fromString (accentHex).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 1.1f, capW - 4.0f, 2.2f);
}

Barlo5E3CustomAudioProcessorEditor::Barlo5E3CustomAudioProcessorEditor (Barlo5E3CustomAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (700, 716);

    auto& apvts = audioProcessor.getAPVTS();

    configureChickenHead (brightVolKnob, 7.0, "");
    brightVolKnob.getProperties().set ("isAmp12", true);
    configureChickenHead (instVolKnob, 6.0, "");
    instVolKnob.getProperties().set ("isAmp12", true);
    configureChickenHead (toneKnob, 8.0, "");
    toneKnob.getProperties().set ("isAmp12", true);
    configureChickenHead (outKnob, 0.0, " dB");
    outKnob.getProperties().set ("isAmp12", false);

    for (auto* k : { &brightVolKnob, &instVolKnob, &toneKnob, &outKnob })
        addAndMakeVisible (*k);

    brightVolAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "brightVol", brightVolKnob);
    instVolAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "instVol",   instVolKnob);
    toneAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "tone",      toneKnob);
    outAttach       = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "outDb",     outKnob);

    const juce::Colour amberOn (0xffc97a16);
    const juce::Colour blueOn  (0xff1b5e91);
    const juce::Colour redOn   (0xffa62626);
    const juce::Colour greenOn (0xff237a43);

    stylePillButton (chBrightBtn, amberOn, juce::Colours::white);
    stylePillButton (chInstBtn,   amberOn, juce::Colours::white);
    stylePillButton (chJumpedBtn, redOn,   juce::Colours::white);

    auto setChannel = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("channelMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    chBrightBtn.onClick = [setChannel]() { setChannel (0); };
    chInstBtn.onClick   = [setChannel]() { setChannel (1); };
    chJumpedBtn.onClick = [setChannel]() { setChannel (2); };

    stylePillButton (rect5Y3Btn,  amberOn, juce::Colours::white);
    stylePillButton (rectGZ34Btn, amberOn, juce::Colours::white);
    stylePillButton (rectSSBtn,   blueOn,  juce::Colours::white);

    auto setRect = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("rectMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    rect5Y3Btn.onClick  = [setRect]() { setRect (0); };
    rectGZ34Btn.onClick = [setRect]() { setRect (1); };
    rectSSBtn.onClick   = [setRect]() { setRect (2); };

    stylePillButton (os2xBtn, amberOn);
    stylePillButton (os4xBtn, amberOn);
    stylePillButton (os8xBtn, amberOn);
    stylePillButton (autoHqBtn, greenOn);
    stylePillButton (powerBtn, redOn);

    auto setOsMode = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("osMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    os2xBtn.onClick = [setOsMode]() { setOsMode (0); };
    os4xBtn.onClick = [setOsMode]() { setOsMode (1); };
    os8xBtn.onClick = [setOsMode]() { setOsMode (2); };

    autoHqBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("autoHqRender"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("autoHqRender")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    powerBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("active"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("active")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    for (auto* b : { &chBrightBtn, &chInstBtn, &chJumpedBtn, &rect5Y3Btn, &rectGZ34Btn, &rectSSBtn,
                     &os2xBtn, &os4xBtn, &os8xBtn, &autoHqBtn, &powerBtn })
        addAndMakeVisible (*b);

    stylePillButton (ge7PreBtn, greenOn);
    stylePillButton (ge7PostBtn, blueOn);
    stylePillButton (ge7OffBtn, juce::Colour (0xff565b63));
    stylePillButton (ge7FlatBtn, juce::Colour (0xff494e57));

    stylePillButton (shelfPreBtn, greenOn);
    stylePillButton (shelfPostBtn, blueOn);
    stylePillButton (shelfOffBtn, juce::Colour (0xff565b63));
    stylePillButton (shelfFlatBtn, juce::Colour (0xff494e57));

    auto setGe7Route = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("ge7Route"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    ge7PreBtn.onClick  = [setGe7Route]() { setGe7Route (Barlo5E3CustomAudioProcessor::kRoutePre); };
    ge7PostBtn.onClick = [setGe7Route]() { setGe7Route (Barlo5E3CustomAudioProcessor::kRoutePost); };
    ge7OffBtn.onClick  = [setGe7Route]() { setGe7Route (Barlo5E3CustomAudioProcessor::kRouteOff); };
    ge7FlatBtn.onClick = [this]() { resetGe7Flat(); };

    auto setShelfRoute = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("shelfRoute"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    shelfPreBtn.onClick  = [setShelfRoute]() { setShelfRoute (Barlo5E3CustomAudioProcessor::kRoutePre); };
    shelfPostBtn.onClick = [setShelfRoute]() { setShelfRoute (Barlo5E3CustomAudioProcessor::kRoutePost); };
    shelfOffBtn.onClick  = [setShelfRoute]() { setShelfRoute (Barlo5E3CustomAudioProcessor::kRouteOff); };
    shelfFlatBtn.onClick = [this]() { resetShelfFlat(); };

    for (auto* b : { &ge7PreBtn, &ge7PostBtn, &ge7OffBtn, &ge7FlatBtn,
                     &shelfPreBtn, &shelfPostBtn, &shelfOffBtn, &shelfFlatBtn })
        addAndMakeVisible (*b);

    const juce::Colour bandCapCol  (0xfff4f1e6);
    const juce::Colour levelCapCol (0xff56ccff);
    const juce::Colour shelfCapCol (0xffffb84d);

    for (int i = 0; i < Barlo5E3CustomAudioProcessor::kNumBands; ++i)
    {
        auto& s = bandSliders[static_cast<size_t> (i)];
        configureFader (s, bandCapCol);
        addAndMakeVisible (s);
        bandAttachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
                apvts, Barlo5E3CustomAudioProcessor::kBandParamIDs[static_cast<size_t> (i)], s);
    }

    configureFader (ge7LevelSlider, levelCapCol);
    addAndMakeVisible (ge7LevelSlider);
    ge7LevelAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "ge7Level", ge7LevelSlider);

    configureFader (shelfLowSlider, shelfCapCol);
    addAndMakeVisible (shelfLowSlider);
    shelfLowAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666", shelfLowSlider);

    configureFader (shelfHighSlider, shelfCapCol);
    addAndMakeVisible (shelfHighSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    syncButtonsFromParams();
    startTimerHz (30);
}

Barlo5E3CustomAudioProcessorEditor::~Barlo5E3CustomAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void Barlo5E3CustomAudioProcessorEditor::configureChickenHead (juce::Slider& knob, double defaultVal, const juce::String& suffix)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void Barlo5E3CustomAudioProcessorEditor::configureFader (juce::Slider& fader, juce::Colour capColour)
{
    fader.setSliderStyle (juce::Slider::LinearVertical);
    fader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue (true, 0.0);
    fader.setPopupDisplayEnabled (true, true, this);
    fader.setTextValueSuffix (" dB");
    fader.setVelocityBasedMode (false);
    fader.getProperties().set ("capLineColour", capColour.toString());
}

void Barlo5E3CustomAudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff23262c));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffc0c4cc));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void Barlo5E3CustomAudioProcessorEditor::resetGe7Flat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (int i = 0; i < Barlo5E3CustomAudioProcessor::kNumBands; ++i)
    {
        if (auto* p = apvts.getParameter (Barlo5E3CustomAudioProcessor::kBandParamIDs[static_cast<size_t> (i)]))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    }
    if (auto* lvl = apvts.getParameter ("ge7Level"))
        lvl->setValueNotifyingHost (lvl->convertTo0to1 (0.0f));
}

void Barlo5E3CustomAudioProcessorEditor::resetShelfFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    if (auto* lo = apvts.getParameter ("shelfLow666"))
        lo->setValueNotifyingHost (lo->convertTo0to1 (0.0f));
    if (auto* hi = apvts.getParameter ("shelfHigh666"))
        hi->setValueNotifyingHost (hi->convertTo0to1 (0.0f));
}

void Barlo5E3CustomAudioProcessorEditor::syncButtonsFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    isHiInput    = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    channelMode  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("channelMode")->load())));
    isV1_12AX7   = (apvts.getRawParameterValue ("v1_12AX7")->load() > 0.5f);
    is5881Big    = (apvts.getRawParameterValue ("tube5881")->load() > 0.5f);
    rectMode     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("rectMode")->load())));
    isActive     = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    isToneNoLoad = (apvts.getRawParameterValue ("tone")->load() >= 11.75f);
    osMode       = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    autoHq       = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    ge7Route     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    shelfRoute   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    chBrightBtn.setToggleState (channelMode == 0, juce::dontSendNotification);
    chInstBtn.setToggleState   (channelMode == 1, juce::dontSendNotification);
    chJumpedBtn.setToggleState (channelMode == 2, juce::dontSendNotification);

    rect5Y3Btn.setToggleState  (rectMode == 0, juce::dontSendNotification);
    rectGZ34Btn.setToggleState (rectMode == 1, juce::dontSendNotification);
    rectSSBtn.setToggleState   (rectMode == 2, juce::dontSendNotification);

    os2xBtn.setToggleState (osMode == 0, juce::dontSendNotification);
    os4xBtn.setToggleState (osMode == 1, juce::dontSendNotification);
    os8xBtn.setToggleState (osMode == 2, juce::dontSendNotification);
    autoHqBtn.setToggleState (autoHq, juce::dontSendNotification);

    powerBtn.setToggleState (isActive, juce::dontSendNotification);
    powerBtn.setButtonText (isActive ? "ACTIVE" : "BYPASS");

    ge7PreBtn.setToggleState  (ge7Route == Barlo5E3CustomAudioProcessor::kRoutePre, juce::dontSendNotification);
    ge7PostBtn.setToggleState (ge7Route == Barlo5E3CustomAudioProcessor::kRoutePost, juce::dontSendNotification);
    ge7OffBtn.setToggleState  (ge7Route == Barlo5E3CustomAudioProcessor::kRouteOff, juce::dontSendNotification);

    shelfPreBtn.setToggleState  (shelfRoute == Barlo5E3CustomAudioProcessor::kRoutePre, juce::dontSendNotification);
    shelfPostBtn.setToggleState (shelfRoute == Barlo5E3CustomAudioProcessor::kRoutePost, juce::dontSendNotification);
    shelfOffBtn.setToggleState  (shelfRoute == Barlo5E3CustomAudioProcessor::kRouteOff, juce::dontSendNotification);

    const bool ge7Enabled = (ge7Route != Barlo5E3CustomAudioProcessor::kRouteOff);
    for (auto& s : bandSliders)
        s.setEnabled (ge7Enabled);
    ge7LevelSlider.setEnabled (ge7Enabled);

    const bool shelfEnabled = (shelfRoute != Barlo5E3CustomAudioProcessor::kRouteOff);
    shelfLowSlider.setEnabled (shelfEnabled);
    shelfHighSlider.setEnabled (shelfEnabled);

    repaint();
}

void Barlo5E3CustomAudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const bool pHi     = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    const int  pCh     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("channelMode")->load())));
    const bool pV1     = (apvts.getRawParameterValue ("v1_12AX7")->load() > 0.5f);
    const bool p58     = (apvts.getRawParameterValue ("tube5881")->load() > 0.5f);
    const int  pRect   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("rectMode")->load())));
    const bool pAct    = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    const bool pNoLoad = (apvts.getRawParameterValue ("tone")->load() >= 11.75f);
    const int  pOs     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    const bool pHq     = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    const int  pG7     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    const int  pSh     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    bool needsRepaint = false;
    if (pHi != isHiInput || pCh != channelMode || pV1 != isV1_12AX7 || p58 != is5881Big ||
        pRect != rectMode || pAct != isActive || pNoLoad != isToneNoLoad ||
        pOs != osMode || pHq != autoHq || pG7 != ge7Route || pSh != shelfRoute)
    {
        syncButtonsFromParams();
        needsRepaint = true;
    }

    const float rawSag = audioProcessor.getCurrentSagLevel();
    const float nextSag = (rawSag > displaySag) ? (displaySag + 0.45f * (rawSag - displaySag))
                                                : (displaySag * 0.86f);
    if (std::abs (nextSag - displaySag) > 0.004f)
    {
        displaySag = nextSag;
        needsRepaint = true;
    }

    if (needsRepaint)
        repaint();
}

void Barlo5E3CustomAudioProcessorEditor::mouseDown (const juce::MouseEvent& e)
{
    auto& apvts = audioProcessor.getAPVTS();
    const auto pos = e.getPosition();

    auto flipBoolParam = [&] (const char* paramId)
    {
        if (auto* p = apvts.getParameter (paramId))
        {
            const bool next = ! (apvts.getRawParameterValue (paramId)->load() > 0.5f);
            p->setValueNotifyingHost (next ? 1.0f : 0.0f);
            syncButtonsFromParams();
        }
    };

    if (inputToggleBounds.contains (pos))          flipBoolParam ("inputHi");
    else if (v1ToggleBounds.contains (pos))        flipBoolParam ("v1_12AX7");
    else if (powerTubeToggleBounds.contains (pos)) flipBoolParam ("tube5881");
}

void Barlo5E3CustomAudioProcessorEditor::drawMiniToggle (juce::Graphics& g,
                                                         juce::Rectangle<int> area,
                                                         const juce::String& topLabel,
                                                         const juce::String& bottomLabel,
                                                         bool isBottomSelected,
                                                         juce::Colour activeCol)
{
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.setColour (! isBottomSelected ? activeCol : juce::Colour (0xff6c7078));
    g.drawText (topLabel, area.getX(), area.getY() + 1, area.getWidth(), 15, juce::Justification::centred);

    g.setColour (isBottomSelected ? activeCol : juce::Colour (0xff6c7078));
    g.drawText (bottomLabel, area.getX(), area.getBottom() - 16, area.getWidth(), 15, juce::Justification::centred);

    g.setColour (juce::Colours::black.withAlpha (0.40f));
    g.fillEllipse (cx - 11.0f, cy - 9.5f, 22.0f, 22.0f);

    juce::ColourGradient nutGrad (juce::Colour (0xfff0f2f5), cx - 8.5f, cy - 8.5f,
                                  juce::Colour (0xff6f757d), cx + 8.5f, cy + 8.5f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 10.5f, cy - 10.5f, 21.0f, 21.0f);

    g.setColour (juce::Colour (0xff1a1d22));
    g.fillEllipse (cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);

    const float tipY = isBottomSelected ? (cy + 10.5f) : (cy - 10.5f);
    juce::ColourGradient batGrad (juce::Colour (0xfffafbfd), cx - 3.2f, cy,
                                  juce::Colour (0xff788088), cx + 3.2f, tipY, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, cx, tipY, 4.8f);
    g.fillEllipse (cx - 3.6f, tipY - 3.6f, 7.2f, 7.2f);
}

void Barlo5E3CustomAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());

    // 1. Vintage Lacquered Amber Tweed Cabinet Background
    juce::ColourGradient tweedGrad (juce::Colour (0xffc49345), 0.0f, 0.0f,
                                    juce::Colour (0xff8a5d22), 0.0f, h, false);
    g.setGradientFill (tweedGrad);
    g.fillAll();

    // Subtle diagonal tweed weave
    g.setColour (juce::Colour (0xff5c3a12).withAlpha (0.14f));
    for (int d = -static_cast<int> (h); d < static_cast<int> (w + h); d += 8)
        g.drawLine (static_cast<float> (d), 0.0f, static_cast<float> (d + h), h, 1.0f);

    g.setColour (juce::Colour (0xff2b1b0a));
    g.drawRoundedRectangle (5.0f, 5.0f, w - 10.0f, h - 10.0f, 12.0f, 4.0f);

    // 2. Top Utility Header Bar
    const auto topBar = juce::Rectangle<float> (18.0f, 16.0f, w - 36.0f, 40.0f);
    g.setColour (juce::Colour (0xff1c150e).withAlpha (0.95f));
    g.fillRoundedRectangle (topBar, 7.0f);
    g.setColour (juce::Colour (0xffa87c3b));
    g.drawRoundedRectangle (topBar, 7.0f, 1.2f);

    g.setColour (juce::Colour (0xfff6e2b8));
    g.setFont (juce::Font (juce::FontOptions (16.5f, juce::Font::bold)));
    g.drawText ("DR. BARLO  5E3 DELUXE CUSTOM", 30, 16, 290, 40, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xffc2ab84));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("OS:", 326, 16, 28, 40, juce::Justification::centredRight);

    // 3. Classic Brushed Chrome 5E3 Top-Panel Faceplate (y = 66..314)
    const auto plate = juce::Rectangle<float> (18.0f, 66.0f, w - 36.0f, 248.0f);
    juce::ColourGradient chromeGrad (juce::Colour (0xffe8ecf0), 0.0f, plate.getY(),
                                     juce::Colour (0xffb8c0c8), 0.0f, plate.getBottom(), false);
    g.setGradientFill (chromeGrad);
    g.fillRoundedRectangle (plate, 8.0f);

    g.setColour (juce::Colour (0xff586068));
    g.drawRoundedRectangle (plate, 8.0f, 1.8f);

    // Dark Info Strip inside Chrome Faceplate
    g.setColour (juce::Colour (0xff191c20));
    g.fillRoundedRectangle (plate.getX() + 10.0f, plate.getY() + 10.0f, plate.getWidth() - 20.0f, 24.0f, 4.0f);

    const juce::String chStr   = (channelMode == 0) ? "BRIGHT" : ((channelMode == 1) ? "INST" : "JUMPED");
    const juce::String rectStr = (rectMode == 0) ? "5Y3GT" : ((rectMode == 1) ? "GZ34" : "SS RECT");
    const juce::String circuitBadge = juce::String ("5E3 ") + chStr
                                    + "   |   V1: " + (isV1_12AX7 ? "12AX7" : "12AY7")
                                    + "   |   " + (is5881Big ? "5881 + 5E7 OT" : "RCA 6V6GT + 5E3 OT")
                                    + "   |   " + rectStr
                                    + "   |   NO CAB";
    g.setColour (juce::Colour (0xfff6dca2));
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.drawText (circuitBadge, plate.getX() + 14.0f, plate.getY() + 10.0f,
                plate.getWidth() - 28.0f, 24.0f, juce::Justification::centred);

    // Left Indicator Column: Classic Red Fender Pilot Jewel + 5-seg B+ SAG Meter
    const float jewelX = 56.0f;
    const float jewelY = 148.0f;
    if (isActive)
    {
        juce::ColourGradient glow (juce::Colour (0xffff2e1a).withAlpha (0.72f), jewelX, jewelY,
                                   juce::Colour (0xffff2e1a).withAlpha (0.0f), jewelX + 24.0f, jewelY, true);
        g.setGradientFill (glow);
        g.fillEllipse (jewelX - 24.0f, jewelY - 24.0f, 48.0f, 48.0f);
    }
    g.setColour (juce::Colour (0xff7a8088));
    g.fillEllipse (jewelX - 12.0f, jewelY - 12.0f, 24.0f, 24.0f);
    g.setColour (juce::Colour (0xff1a1212));
    g.fillEllipse (jewelX - 9.5f, jewelY - 9.5f, 19.0f, 19.0f);
    g.setColour (isActive ? juce::Colour (0xffff3320) : juce::Colour (0xff521814));
    g.fillEllipse (jewelX - 8.0f, jewelY - 8.0f, 16.0f, 16.0f);
    if (isActive)
    {
        g.setColour (juce::Colours::white.withAlpha (0.88f));
        g.fillEllipse (jewelX - 3.2f, jewelY - 4.0f, 5.0f, 5.0f);
    }
    g.setColour (juce::Colour (0xff1b1e23));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("PILOT", 28, 166, 56, 14, juce::Justification::centred);

    // 5-segment B+ SAG Meter
    const auto sagBox = juce::Rectangle<float> (31.0f, 224.0f, 50.0f, 58.0f);
    g.setColour (juce::Colour (0xff181b20));
    g.fillRoundedRectangle (sagBox, 5.0f);
    g.setColour (juce::Colour (0xff5c626e));
    g.drawRoundedRectangle (sagBox, 5.0f, 1.0f);
    g.setColour (juce::Colour (0xfff6e2b8));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("B+ SAG", sagBox.getX(), sagBox.getY() + 4.0f, sagBox.getWidth(), 13.0f, juce::Justification::centred);

    const int numSegs = 5;
    for (int s = 0; s < numSegs; ++s)
    {
        const float sx = sagBox.getX() + 6.5f + static_cast<float> (s) * 7.8f;
        const float sy = sagBox.getY() + 22.0f;
        const float thresh = (static_cast<float> (s) + 0.5f) / static_cast<float> (numSegs);
        const bool lit = (displaySag >= thresh);
        const juce::Colour litCol = (s >= 3) ? juce::Colour (0xffff5e24) : juce::Colour (0xffffc642);
        g.setColour (lit ? litCol : juce::Colour (0xff2c3138));
        g.fillRoundedRectangle (sx, sy, 6.2f, 26.0f, 1.5f);
    }

    // Subtle divider lines
    g.setColour (juce::Colour (0xff8a929a));
    g.drawVerticalLine (96, plate.getY() + 44.0f, plate.getBottom() - 12.0f);
    g.drawHorizontalLine (218, 108.0f, plate.getRight() - 14.0f);

    // Knob labels
    g.setColour (juce::Colour (0xff181b20));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.drawText ("BRIGHT VOL", brightVolKnob.getX() - 8, brightVolKnob.getBottom() + 2, brightVolKnob.getWidth() + 16, 16, juce::Justification::centred);
    g.drawText ("INST VOL",   instVolKnob.getX() - 8,   instVolKnob.getBottom() + 2,   instVolKnob.getWidth() + 16,   16, juce::Justification::centred);
    g.drawText (isToneNoLoad ? "TONE (NO-LOAD)" : "TONE",
                toneKnob.getX() - 14, toneKnob.getBottom() + 2, toneKnob.getWidth() + 28, 16, juce::Justification::centred);
    g.drawText ("OUT LVL",    outKnob.getX() - 4,       outKnob.getBottom() + 2,       outKnob.getWidth() + 8,        16, juce::Justification::centred);

    // Bottom Strip Section Headers
    g.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
    g.drawText ("4-INPUT PATCH", 108, 224, 152, 14, juce::Justification::centred);
    g.drawText ("RECTIFIER",     564, 224, 106, 14, juce::Justification::centred);

    // 3 Hardware Chrome Mini-Toggles
    const juce::Colour darkInk (0xff15181c);
    drawMiniToggle (g, inputToggleBounds,     "HI IN",     "LO -6dB",   ! isHiInput, darkInk);
    drawMiniToggle (g, v1ToggleBounds,        "12AY7",     "12AX7",     isV1_12AX7,  darkInk);
    drawMiniToggle (g, powerTubeToggleBounds, "6V6+5E3",   "5881+5E7",  is5881Big,   is5881Big ? juce::Colour (0xff9c4a0e) : darkInk);

    // 4. Recessed Charcoal Split-Routed EQ Bay (7-Band GE-7 + 666 Hz Split Shelf, y = 326..668)
    const auto eqPanel = juce::Rectangle<float> (18.0f, 326.0f, w - 36.0f, 342.0f);
    g.setColour (juce::Colour (0xff1a1c20));
    g.fillRoundedRectangle (eqPanel, 8.0f);
    g.setColour (juce::Colour (0xff484c54));
    g.drawRoundedRectangle (eqPanel, 8.0f, 1.5f);

    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.setColour (ge7Route == Barlo5E3CustomAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xfff4f1e6));
    g.drawText ("7-BAND GYRATOR GE-7", 30, 338, 175, 22, juce::Justification::centredLeft);

    const int eqDivX = 500;
    g.setColour (juce::Colour (0xff4c515c));
    g.drawVerticalLine (eqDivX, eqPanel.getY() + 12.0f, eqPanel.getBottom() - 12.0f);

    g.setColour (shelfRoute == Barlo5E3CustomAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xffffb84d));
    g.drawText ("666 Hz SHELF", eqDivX + 12, 338, 108, 22, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff2e3239));
    g.drawHorizontalLine (396, eqPanel.getX() + 12.0f, eqPanel.getRight() - 12.0f);

    const float gridTop    = static_cast<float> (bandSliders[0].getY() + Tweed5E3LookAndFeel::kThumbRadius);
    const float gridBottom = static_cast<float> (bandSliders[0].getBottom() - Tweed5E3LookAndFeel::kThumbRadius);
    const float scaleLeft  = 58.0f;
    const float scaleRight = eqPanel.getRight() - 14.0f;

    const std::array<int, 7> dbMarks = { 15, 10, 5, 0, -5, -10, -15 };
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));

    for (size_t i = 0; i < dbMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (dbMarks.size() - 1);
        const float yPos = gridTop + frac * (gridBottom - gridTop);
        const bool isZero = (dbMarks[i] == 0);

        g.setColour (isZero ? juce::Colour (0xff838995) : juce::Colour (0xff2f333b));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), scaleLeft, scaleRight);

        g.setColour (isZero ? juce::Colour (0xfff4f1e6) : juce::Colour (0xff9da3ae));
        const juce::String txt = (dbMarks[i] > 0 ? "+" : "") + juce::String (dbMarks[i]);
        g.drawText (txt, 22, static_cast<int> (std::round (yPos)) - 7, 30, 14, juce::Justification::centredRight);
    }

    const int ge7LvlDivX = bandSliders[6].getRight() + 9;
    g.setColour (juce::Colour (0xff3a3e47));
    g.drawVerticalLine (ge7LvlDivX, 408.0f, 646.0f);

    const int labelY = bandSliders[0].getBottom() + 10;
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));

    const float ge7LblAlpha = (ge7Route == Barlo5E3CustomAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xfff4f1e6).withAlpha (ge7LblAlpha));
    for (int i = 0; i < Barlo5E3CustomAudioProcessor::kNumBands; ++i)
    {
        const auto& s = bandSliders[static_cast<size_t> (i)];
        g.drawText (Barlo5E3CustomAudioProcessor::kBandLabels[static_cast<size_t> (i)],
                    s.getX() - 4, labelY, s.getWidth() + 8, 20, juce::Justification::centred);
    }
    g.setColour (juce::Colour (0xff56ccff).withAlpha (ge7LblAlpha));
    g.drawText ("LVL", ge7LevelSlider.getX() - 4, labelY, ge7LevelSlider.getWidth() + 8, 20, juce::Justification::centred);

    const float shLblAlpha = (shelfRoute == Barlo5E3CustomAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xffffb84d).withAlpha (shLblAlpha));
    g.drawText ("<666", shelfLowSlider.getX() - 4, labelY, shelfLowSlider.getWidth() + 8, 20, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 4, labelY, shelfHighSlider.getWidth() + 8, 20, juce::Justification::centred);

    // 5. Dynamic Live Signal Flow Footer Bar
    const auto flowBar = juce::Rectangle<float> (18.0f, 678.0f, w - 36.0f, 26.0f);
    g.setColour (juce::Colour (0xff1c150e).withAlpha (0.95f));
    g.fillRoundedRectangle (flowBar, 6.0f);
    g.setColour (juce::Colour (0xffa87c3b));
    g.drawRoundedRectangle (flowBar, 6.0f, 1.0f);

    juce::String flowStr = "SIGNAL FLOW:   IN";
    if (ge7Route == Barlo5E3CustomAudioProcessor::kRoutePre)    flowStr += "  ->  [GE-7 PRE]";
    if (shelfRoute == Barlo5E3CustomAudioProcessor::kRoutePre)  flowStr += "  ->  [666 PRE]";
    flowStr += "  ->  [5E3 " + chStr + (is5881Big ? " -> 5881 + 5E7 OT]" : " -> 6V6GT + 5E3 OT]");
    if (ge7Route == Barlo5E3CustomAudioProcessor::kRoutePost)   flowStr += "  ->  [GE-7 POST]";
    if (shelfRoute == Barlo5E3CustomAudioProcessor::kRoutePost) flowStr += "  ->  [666 POST]";
    flowStr += "  ->  OUT (TO CAB / IR)";

    g.setColour (isActive ? juce::Colour (0xfff6e2b8) : juce::Colour (0xff8a7d6c));
    g.setFont (juce::Font (juce::FontOptions (10.6f, juce::Font::bold)));
    g.drawText (isActive ? flowStr : "TRUE BYPASS  (CLICK ACTIVE TO ENGAGE)",
                flowBar.toNearestInt(), juce::Justification::centred);
}

void Barlo5E3CustomAudioProcessorEditor::resized()
{
    os2xBtn.setBounds   (358, 24, 34, 24);
    os4xBtn.setBounds   (394, 24, 34, 24);
    os8xBtn.setBounds   (430, 24, 34, 24);
    autoHqBtn.setBounds (472, 24, 128, 24);
    powerBtn.setBounds  (608, 24, 62, 24);

    // 4 Main Knobs evenly spaced across x = 110..666
    const int knobSize = 86;
    const int knobY = 112;
    brightVolKnob.setBounds (128, knobY, knobSize, knobSize);
    instVolKnob.setBounds   (270, knobY, knobSize, knobSize);
    toneKnob.setBounds      (412, knobY, knobSize, knobSize);
    outKnob.setBounds       (554, knobY, knobSize, knobSize);

    // Left Bottom: 3-Way 4-Input Patch Buttons (BRIGHT / INST / JUMPED)
    chBrightBtn.setBounds (112, 240, 144, 19);
    chInstBtn.setBounds   (112, 262, 144, 19);
    chJumpedBtn.setBounds (112, 284, 144, 19);

    // Center Bottom: 3 Hardware Mini-Toggles (HI/LO, 12AY7/12AX7, 6V6+5E3/5881+5E7)
    const int togY = 228;
    const int togH = 76;
    inputToggleBounds     = juce::Rectangle<int> (272, togY, 84, togH);
    v1ToggleBounds        = juce::Rectangle<int> (364, togY, 84, togH);
    powerTubeToggleBounds = juce::Rectangle<int> (456, togY, 96, togH);

    // Right Bottom: 3-Way Rectifier Buttons (5Y3GT / GZ34 / SS)
    rect5Y3Btn.setBounds  (568, 240, 98, 19);
    rectGZ34Btn.setBounds (568, 262, 98, 19);
    rectSSBtn.setBounds   (568, 284, 98, 19);

    // EQ Header & Routing Bars
    ge7FlatBtn.setBounds   (434, 338, 52, 22);
    ge7PreBtn.setBounds    (62,  364, 56, 22);
    ge7PostBtn.setBounds   (122, 364, 60, 22);
    ge7OffBtn.setBounds    (186, 364, 52, 22);

    shelfFlatBtn.setBounds (622, 338, 48, 22);
    shelfPreBtn.setBounds  (512, 364, 48, 22);
    shelfPostBtn.setBounds (564, 364, 54, 22);
    shelfOffBtn.setBounds  (622, 364, 48, 22);

    // EQ Faders (204 px height, 12 px thumb radius = exact 180 px travel)
    const int faderY = 416;
    const int faderH = 204;
    const int bandW  = 50;
    const int startX = 62;

    for (int i = 0; i < Barlo5E3CustomAudioProcessor::kNumBands; ++i)
        bandSliders[static_cast<size_t> (i)].setBounds (startX + i * bandW, faderY, bandW, faderH);

    ge7LevelSlider.setBounds (startX + Barlo5E3CustomAudioProcessor::kNumBands * bandW + 20, faderY, 52, faderH);

    shelfLowSlider.setBounds  (526, faderY, 58, faderH);
    shelfHighSlider.setBounds (598, faderY, 58, faderH);
}
