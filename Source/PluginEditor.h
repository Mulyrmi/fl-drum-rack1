#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>

class FLDrumRackAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
    explicit FLDrumRackAudioProcessorEditor (FLDrumRackAudioProcessor&);
    ~FLDrumRackAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void refreshKitSelectionUI();
    void selectPad (int padIndex);

    FLDrumRackAudioProcessor& processor;
    int selectedPad = 0;

    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::Label fxHeaderLabel;
    juce::Label padHeaderLabel;

    std::array<juce::TextButton, 8> kitButtons;
    std::array<juce::TextButton, 8> padButtons;
    std::array<float, 8> padFlashVisual {};

    // Master FX sliders
    juce::Slider driveSlider, filterSlider, reverbSlider, masterSlider;
    juce::Label driveLabel, filterLabel, reverbLabel, masterLabel;

    // Selected pad sliders
    juce::Slider padVolSlider, padPitchSlider, padDecaySlider;
    juce::Label padVolLabel, padPitchLabel, padDecayLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> driveAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> filterAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> reverbAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterAttach;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> padVolAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> padPitchAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> padDecayAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FLDrumRackAudioProcessorEditor)
};
