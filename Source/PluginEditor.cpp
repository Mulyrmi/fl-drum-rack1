#include "PluginEditor.h"

namespace
{
void setupRotary (juce::Slider& s, juce::Label& l, const juce::String& text, juce::Component& parent)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 62, 16);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xfff59e0b));
    s.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff2f333e));
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xfffbbf24));
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    parent.addAndMakeVisible (s);

    l.setText (text, juce::dontSendNotification);
    l.setJustificationType (juce::Justification::centred);
    l.setColour (juce::Label::textColourId, juce::Colour (0xff9aa2b6));
    l.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    parent.addAndMakeVisible (l);
}
} // namespace

FLDrumRackAudioProcessorEditor::FLDrumRackAudioProcessorEditor (FLDrumRackAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (760, 470);

    titleLabel.setText ("FL Drum Rack Studio", juce::dontSendNotification);
    titleLabel.setFont (juce::FontOptions (20.0f, juce::Font::bold));
    titleLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (titleLabel);

    subtitleLabel.setText ("8 drum machines | MIDI: C1-G1 (36-43) or C3-G3 / C4-G4", juce::dontSendNotification);
    subtitleLabel.setFont (juce::FontOptions (11.5f));
    subtitleLabel.setColour (juce::Label::textColourId, juce::Colour (0xff9aa2b6));
    addAndMakeVisible (subtitleLabel);

    fxHeaderLabel.setText ("MASTER FX", juce::dontSendNotification);
    fxHeaderLabel.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    fxHeaderLabel.setColour (juce::Label::textColourId, juce::Colour (0xfff59e0b));
    addAndMakeVisible (fxHeaderLabel);

    padHeaderLabel.setText ("SELECTED PAD", juce::dontSendNotification);
    padHeaderLabel.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    padHeaderLabel.setColour (juce::Label::textColourId, juce::Colour (0xfff59e0b));
    addAndMakeVisible (padHeaderLabel);

    const auto& kits = FLDrumRackAudioProcessor::getKits();
    for (int i = 0; i < 8; ++i)
    {
        auto& btn = kitButtons[i];
        btn.setButtonText (kits[i].name);
        btn.onClick = [this, i]
        {
            processor.applyKitDefaults (i);
            refreshKitSelectionUI();
        };
        addAndMakeVisible (btn);
    }

    for (int i = 0; i < 8; ++i)
    {
        auto& pad = padButtons[i];
        pad.onClick = [this, i]
        {
            selectPad (i);
            processor.triggerPadFromUI (i, 0.95f);
            padFlashVisual[i] = 1.0f;
        };
        addAndMakeVisible (pad);
    }

    setupRotary (driveSlider,  driveLabel,  "DRIVE %",   *this);
    setupRotary (filterSlider, filterLabel, "FILTER Hz", *this);
    setupRotary (reverbSlider, reverbLabel, "REVERB",    *this);
    setupRotary (masterSlider, masterLabel, "MASTER",    *this);

    setupRotary (padVolSlider,   padVolLabel,   "VOL",   *this);
    setupRotary (padPitchSlider, padPitchLabel, "PITCH", *this);
    setupRotary (padDecaySlider, padDecayLabel, "DECAY", *this);

    driveAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "drive",  driveSlider);
    filterAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "filter", filterSlider);
    reverbAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "reverb", reverbSlider);
    masterAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "master", masterSlider);

    selectPad (0);
    refreshKitSelectionUI();
    startTimerHz (30);
}

FLDrumRackAudioProcessorEditor::~FLDrumRackAudioProcessorEditor()
{
    stopTimer();
}

void FLDrumRackAudioProcessorEditor::selectPad (int padIndex)
{
    selectedPad = juce::jlimit (0, 7, padIndex);
    auto idx = juce::String (selectedPad);

    padVolAttach.reset();
    padPitchAttach.reset();
    padDecayAttach.reset();

    padVolAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "vol" + idx,   padVolSlider);
    padPitchAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "pitch" + idx, padPitchSlider);
    padDecayAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "decay" + idx, padDecaySlider);

    const auto& kit = FLDrumRackAudioProcessor::getKits()[processor.getCurrentKitIndex()];
    padHeaderLabel.setText ("PAD " + juce::String (selectedPad + 1) + ": " + kit.channels[selectedPad].name, juce::dontSendNotification);
    repaint();
}

void FLDrumRackAudioProcessorEditor::refreshKitSelectionUI()
{
    const int kitIdx = processor.getCurrentKitIndex();
    const auto& kits = FLDrumRackAudioProcessor::getKits();

    for (int i = 0; i < 8; ++i)
    {
        bool active = (i == kitIdx);
        kitButtons[i].setColour (juce::TextButton::buttonColourId,
                                 active ? juce::Colour (kits[i].accentHex) : juce::Colour (0xff20232b));
        kitButtons[i].setColour (juce::TextButton::textColourOffId,
                                 active ? juce::Colour (0xff101114) : juce::Colour (0xffdce1ec));
    }

    const auto& kit = kits[kitIdx];
    for (int i = 0; i < 8; ++i)
    {
        const auto& ch = kit.channels[i];
        padButtons[i].setButtonText (juce::String (i + 1) + "  " + ch.name + "\nMIDI " + juce::String (36 + i));
        auto base = juce::Colour (ch.colorHex).withMultipliedBrightness (0.28f);
        padButtons[i].setColour (juce::TextButton::buttonColourId, base);
        padButtons[i].setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    }

    padHeaderLabel.setText ("PAD " + juce::String (selectedPad + 1) + ": " + kit.channels[selectedPad].name, juce::dontSendNotification);
    repaint();
}

void FLDrumRackAudioProcessorEditor::timerCallback()
{
    const auto& kit = FLDrumRackAudioProcessor::getKits()[processor.getCurrentKitIndex()];
    for (int i = 0; i < 8; ++i)
    {
        float incoming = processor.consumePadFlash (i);
        if (incoming > padFlashVisual[i])
            padFlashVisual[i] = incoming;
        else
            padFlashVisual[i] *= 0.78f;

        auto base = juce::Colour (kit.channels[i].colorHex);
        float bright = 0.28f + padFlashVisual[i] * 0.72f;
        padButtons[i].setColour (juce::TextButton::buttonColourId, base.withMultipliedBrightness (bright));
    }
}

void FLDrumRackAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff121317));

    // Top bar
    g.setColour (juce::Colour (0xff1a1c22));
    g.fillRoundedRectangle (12.0f, 12.0f, getWidth() - 24.0f, 54.0f, 10.0f);
    g.setColour (juce::Colour (0xff2f333e));
    g.drawRoundedRectangle (12.0f, 12.0f, getWidth() - 24.0f, 54.0f, 10.0f, 1.0f);

    // Orange FL badge
    g.setColour (juce::Colour (0xfff59e0b));
    g.fillRoundedRectangle (22.0f, 22.0f, 34.0f, 34.0f, 8.0f);
    g.setColour (juce::Colour (0xff141210));
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.drawText ("FL", 22, 22, 34, 34, juce::Justification::centred);

    // Bottom panels
    g.setColour (juce::Colour (0xff1a1c22));
    g.fillRoundedRectangle (12.0f, 314.0f, 396.0f, 144.0f, 10.0f);
    g.fillRoundedRectangle (420.0f, 314.0f, 328.0f, 144.0f, 10.0f);
    g.setColour (juce::Colour (0xff2f333e));
    g.drawRoundedRectangle (12.0f, 314.0f, 396.0f, 144.0f, 10.0f, 1.0f);
    g.drawRoundedRectangle (420.0f, 314.0f, 328.0f, 144.0f, 10.0f, 1.0f);
}

void FLDrumRackAudioProcessorEditor::resized()
{
    titleLabel.setBounds (66, 18, 320, 24);
    subtitleLabel.setBounds (66, 40, 420, 18);

    // 8 kit buttons (2 rows of 4)
    const int kitW = (getWidth() - 24 - 18) / 4;
    for (int i = 0; i < 8; ++i)
    {
        int col = i % 4;
        int row = i / 4;
        kitButtons[i].setBounds (12 + col * (kitW + 6), 76 + row * 34, kitW, 28);
    }

    // 8 drum pads (2 rows of 4)
    const int padW = (getWidth() - 24 - 24) / 4;
    const int padH = 74;
    for (int i = 0; i < 8; ++i)
    {
        int col = i % 4;
        int row = i / 4;
        padButtons[i].setBounds (12 + col * (padW + 8), 152 + row * (padH + 8), padW, padH);
    }

    // Master FX knobs
    fxHeaderLabel.setBounds (24, 322, 200, 18);
    const int fxY = 362;
    driveSlider.setBounds  (22,  fxY, 88, 84);
    filterSlider.setBounds (116, fxY, 88, 84);
    reverbSlider.setBounds (210, fxY, 88, 84);
    masterSlider.setBounds (304, fxY, 88, 84);

    driveLabel.setBounds  (22,  344, 88, 16);
    filterLabel.setBounds (116, 344, 88, 16);
    reverbLabel.setBounds (210, 344, 88, 16);
    masterLabel.setBounds (304, 344, 88, 16);

    // Selected Pad knobs
    padHeaderLabel.setBounds (434, 322, 290, 18);
    padVolSlider.setBounds   (432, fxY, 96, 84);
    padPitchSlider.setBounds (536, fxY, 96, 84);
    padDecaySlider.setBounds (640, fxY, 96, 84);

    padVolLabel.setBounds   (432, 344, 96, 16);
    padPitchLabel.setBounds (536, 344, 96, 16);
    padDecayLabel.setBounds (640, 344, 96, 16);
}
