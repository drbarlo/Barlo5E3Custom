#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class Tweed5E3LookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 12;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class Barlo5E3CustomAudioProcessorEditor : public juce::AudioProcessorEditor,
                                           private juce::Timer
{
public:
    explicit Barlo5E3CustomAudioProcessorEditor (Barlo5E3CustomAudioProcessor&);
    ~Barlo5E3CustomAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& e) override;

private:
    void timerCallback() override;
    void configureChickenHead (juce::Slider& knob, double defaultVal, const juce::String& suffix);
    void configureFader (juce::Slider& fader, juce::Colour capColour);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText = juce::Colours::white);
    void syncButtonsFromParams();
    void resetGe7Flat();
    void resetShelfFlat();
    void drawMiniToggle (juce::Graphics& g,
                         juce::Rectangle<int> area,
                         const juce::String& topLabel,
                         const juce::String& bottomLabel,
                         bool isBottomSelected,
                         juce::Colour activeCol);

    Barlo5E3CustomAudioProcessor& audioProcessor;
    Tweed5E3LookAndFeel lnf;

    // 4 Tweed Black Chicken-Head Knobs
    juce::Slider brightVolKnob;
    juce::Slider instVolKnob;
    juce::Slider toneKnob;
    juce::Slider outKnob;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> brightVolAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> instVolAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> toneAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outAttach;

    // 3-Way Channel Patch Buttons (BRIGHT / INST / JUMPED)
    juce::TextButton chBrightBtn { "BRIGHT" };
    juce::TextButton chInstBtn   { "INST" };
    juce::TextButton chJumpedBtn { "JUMPED" };

    // 3-Way Rectifier Buttons (5Y3GT / GZ34 / SS)
    juce::TextButton rect5Y3Btn  { "5Y3GT" };
    juce::TextButton rectGZ34Btn { "GZ34" };
    juce::TextButton rectSSBtn   { "SS" };

    // Top bar controls
    juce::TextButton os2xBtn   { "2x" };
    juce::TextButton os4xBtn   { "4x" };
    juce::TextButton os8xBtn   { "8x" };
    juce::TextButton autoHqBtn { "AUTO 8x MIXDOWN" };
    juce::TextButton powerBtn  { "ACTIVE" };

    // Split-routed EQ controls
    juce::TextButton ge7PreBtn  { "PRE" };
    juce::TextButton ge7PostBtn { "POST" };
    juce::TextButton ge7OffBtn  { "OFF" };
    juce::TextButton ge7FlatBtn { "FLAT" };

    juce::TextButton shelfPreBtn  { "PRE" };
    juce::TextButton shelfPostBtn { "POST" };
    juce::TextButton shelfOffBtn  { "OFF" };
    juce::TextButton shelfFlatBtn { "FLAT" };

    std::array<juce::Slider, Barlo5E3CustomAudioProcessor::kNumBands> bandSliders;
    juce::Slider ge7LevelSlider;
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;

    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,
               Barlo5E3CustomAudioProcessor::kNumBands> bandAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ge7LevelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    // Tactile chrome mini-toggle hitboxes
    juce::Rectangle<int> inputToggleBounds;
    juce::Rectangle<int> v1ToggleBounds;
    juce::Rectangle<int> powerTubeToggleBounds;

    // Cached UI state
    bool isHiInput    = true;
    int  channelMode  = 0;
    bool isV1_12AX7   = false;
    bool is5881Big    = false;
    int  rectMode     = 0;
    bool isActive     = true;
    bool isToneNoLoad = false;
    int  ge7Route     = Barlo5E3CustomAudioProcessor::kRoutePre;
    int  shelfRoute   = Barlo5E3CustomAudioProcessor::kRoutePost;
    int  osMode       = 0;
    bool autoHq       = true;
    float displaySag  = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Barlo5E3CustomAudioProcessorEditor)
};
