#pragma once

#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <random>

enum class VoiceType
{
    Kick808,
    Kick909,
    KickPunch,
    KickLofi,
    KickRock,
    KickClip,
    SnareTrap,
    Snare909,
    SnareGated,
    SnareLofi,
    SnareDnB,
    SnareRock,
    SnareClip,
    Clap,
    HiHatC,
    HiHatO,
    Ride,
    Crash,
    Rim,
    Clave,
    Cowbell,
    MemphisBell,
    TomHi,
    TomLo,
    CongaHi,
    CongaLo,
    Shaker,
    SubHit
};

struct ChannelDef
{
    const char* name;
    VoiceType voice;
    juce::uint32 colorHex;
    float defaultVol;
    float defaultPitch;
    float defaultDecay;
};

struct KitDef
{
    const char* name;
    const char* subtitle;
    juce::uint32 accentHex;
    float defaultDrive;
    float defaultFilterHz;
    float defaultReverb;
    std::array<ChannelDef, 8> channels;
};

struct ActiveVoice
{
    bool active = false;
    VoiceType type = VoiceType::Kick808;
    int channelIndex = 0;
    double ageSec = 0.0;
    double maxSec = 1.0;
    double phase = 0.0;
    double phase2 = 0.0;
    float velocity = 1.0f;
    float pitchMul = 1.0f;
    float decayMul = 1.0f;
    float vol = 1.0f;
    float lpState = 0.0f;
    float hpState = 0.0f;
    float bpLow = 0.0f;
    float bpBand = 0.0f;
};

class FLDrumRackAudioProcessor : public juce::AudioProcessor
{
public:
    FLDrumRackAudioProcessor();
    ~FLDrumRackAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    static const std::array<KitDef, 8>& getKits();

    void triggerPadFromUI (int channelIndex, float velocity = 0.95f);
    void applyKitDefaults (int kitIndex);
    int getCurrentKitIndex() const;
    float consumePadFlash (int channelIndex);

    juce::AudioProcessorValueTreeState apvts;

private:
    void triggerVoiceInternal (int channelIndex, float velocity);
    float renderVoiceSample (ActiveVoice& v, double dt);
    float nextNoise();

    double currentSampleRate = 44100.0;
    std::array<ActiveVoice, 32> voices {};
    std::array<std::atomic<float>, 8> padFlash {};
    std::array<std::atomic<float>, 8> pendingUITriggers {};

    std::mt19937 rng { 0x808909u };
    std::uniform_real_distribution<float> dist { -1.0f, 1.0f };

    float masterFilterStateL = 0.0f;
    float masterFilterStateR = 0.0f;
    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters reverbParams;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FLDrumRackAudioProcessor)
};
