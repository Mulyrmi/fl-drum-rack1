#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
constexpr double kTwoPi = 6.28318530717958647692;

const std::array<KitDef, 8> kKits = {{
    {
        "808 Trap", "Hip-Hop / Drill / Rap", 0xfff97316, 22.0f, 18000.0f, 0.12f,
        {{
            { "808 Sub Kick", VoiceType::Kick808,   0xfff97316, 0.95f,  0.0f, 1.00f },
            { "Trap Snare",   VoiceType::SnareTrap, 0xfffbbf24, 0.85f,  0.0f, 0.90f },
            { "Crisp Clap",   VoiceType::Clap,      0xfff43f5e, 0.72f,  0.0f, 0.85f },
            { "Closed Hat",   VoiceType::HiHatC,    0xff38bdf8, 0.65f,  1.0f, 0.70f },
            { "Open Hat",     VoiceType::HiHatO,    0xff06b6d4, 0.55f,  0.0f, 0.85f },
            { "Rimshot",      VoiceType::Rim,       0xffa855f7, 0.65f,  0.0f, 0.80f },
            { "808 Cowbell",  VoiceType::Cowbell,   0xffeab308, 0.52f,  0.0f, 0.80f },
            { "Sub Impact",   VoiceType::SubHit,    0xffec4899, 0.65f, -2.0f, 1.10f }
        }}
    },
    {
        "909 Techno", "House / Trance / EDM", 0xff38bdf8, 28.0f, 17500.0f, 0.16f,
        {{
            { "909 Kick",   VoiceType::Kick909,  0xff38bdf8, 0.95f,  0.0f, 0.95f },
            { "909 Snare",  VoiceType::Snare909, 0xfffbbf24, 0.78f,  0.0f, 0.85f },
            { "House Clap", VoiceType::Clap,     0xfff43f5e, 0.78f,  1.0f, 0.90f },
            { "Closed Hat", VoiceType::HiHatC,   0xff22c55e, 0.65f,  0.0f, 0.70f },
            { "Open Hat",   VoiceType::HiHatO,   0xff14b8a6, 0.68f,  0.0f, 0.95f },
            { "909 Ride",   VoiceType::Ride,     0xffa855f7, 0.45f,  0.0f, 1.00f },
            { "Low Tom",    VoiceType::TomLo,    0xfff97316, 0.72f, -1.0f, 0.90f },
            { "High Tom",   VoiceType::TomHi,    0xffec4899, 0.68f,  0.0f, 0.85f }
        }}
    },
    {
        "Boom Bap / Lo-Fi", "MPC / SP-1200 / Chill", 0xffeab308, 18.0f, 6800.0f, 0.18f,
        {{
            { "Dusty Kick",    VoiceType::KickLofi,  0xffeab308, 0.95f, -1.0f, 0.95f },
            { "Crunchy Snare", VoiceType::SnareLofi, 0xfff97316, 0.88f, -1.0f, 0.95f },
            { "Warm Clap",     VoiceType::Clap,      0xfff43f5e, 0.55f, -3.0f, 0.80f },
            { "Dusty Hat",     VoiceType::HiHatC,    0xff22c55e, 0.58f, -3.0f, 0.75f },
            { "Loose OH",      VoiceType::HiHatO,    0xff14b8a6, 0.45f, -2.0f, 0.90f },
            { "Wood Rim",      VoiceType::Rim,       0xffa855f7, 0.62f, -2.0f, 0.80f },
            { "Shaker",        VoiceType::Shaker,    0xff38bdf8, 0.52f, -1.0f, 0.90f },
            { "Floor Tom",     VoiceType::TomLo,     0xffec4899, 0.60f, -2.0f, 1.00f }
        }}
    },
    {
        "Synthwave 80s", "LinnDrum / Retrowave", 0xffec4899, 14.0f, 16500.0f, 0.36f,
        {{
            { "DMX Kick",    VoiceType::KickPunch,  0xffec4899, 0.92f, -1.0f, 0.95f },
            { "Gated Snare", VoiceType::SnareGated, 0xffa855f7, 0.90f,  0.0f, 1.25f },
            { "Retro Clap",  VoiceType::Clap,       0xfff43f5e, 0.65f, -1.0f, 0.95f },
            { "Closed Hat",  VoiceType::HiHatC,     0xff38bdf8, 0.58f,  0.0f, 0.75f },
            { "Open Hat",    VoiceType::HiHatO,     0xff06b6d4, 0.52f,  0.0f, 0.95f },
            { "Simmons Hi",  VoiceType::TomHi,      0xfffbbf24, 0.72f,  2.0f, 1.00f },
            { "Simmons Lo",  VoiceType::TomLo,      0xfff97316, 0.76f, -1.0f, 1.10f },
            { "Crash Cymb",  VoiceType::Crash,      0xff22c55e, 0.48f,  0.0f, 1.20f }
        }}
    },
    {
        "DnB / Jungle", "Breakbeat / Liquid", 0xff22c55e, 26.0f, 18000.0f, 0.12f,
        {{
            { "Tight Kick",   VoiceType::KickPunch, 0xff22c55e, 0.95f, 2.0f, 0.72f },
            { "Jungle Snare", VoiceType::SnareDnB,  0xfffbbf24, 0.90f, 2.0f, 0.85f },
            { "Ghost Snare",  VoiceType::SnareDnB,  0xfff97316, 0.45f, 4.0f, 0.50f },
            { "Fast Hat",     VoiceType::HiHatC,    0xff38bdf8, 0.62f, 2.0f, 0.55f },
            { "Break Ride",   VoiceType::Ride,      0xffa855f7, 0.50f, 1.0f, 0.85f },
            { "Open Hat",     VoiceType::HiHatO,    0xff06b6d4, 0.48f, 1.0f, 0.65f },
            { "Shaker",       VoiceType::Shaker,    0xffeab308, 0.48f, 2.0f, 0.60f },
            { "Crash",        VoiceType::Crash,     0xfff43f5e, 0.48f, 1.0f, 0.90f }
        }}
    },
    {
        "Rock / Indie", "Live Kit / Alt / Punk", 0xffef4444, 20.0f, 16000.0f, 0.22f,
        {{
            { "Acoustic Kick", VoiceType::KickRock,  0xffef4444, 0.94f,  0.0f, 0.90f },
            { "Wood Snare",    VoiceType::SnareRock, 0xfffbbf24, 0.88f,  0.0f, 0.95f },
            { "Closed Hat",    VoiceType::HiHatC,    0xff38bdf8, 0.62f, -1.0f, 0.80f },
            { "Open Hat",      VoiceType::HiHatO,    0xff06b6d4, 0.56f, -1.0f, 0.95f },
            { "Rack Tom",      VoiceType::TomHi,     0xfff97316, 0.72f,  0.0f, 0.95f },
            { "Floor Tom",     VoiceType::TomLo,     0xffa855f7, 0.76f, -1.0f, 1.05f },
            { "Ride Cymb",     VoiceType::Ride,      0xff22c55e, 0.52f, -1.0f, 1.10f },
            { "Crash Cymb",    VoiceType::Crash,     0xffeab308, 0.60f, -1.0f, 1.25f }
        }}
    },
    {
        "Afrobeat / Latin", "Amapiano / Reggaeton", 0xff14b8a6, 12.0f, 16000.0f, 0.18f,
        {{
            { "Bouncy Kick", VoiceType::KickPunch, 0xff14b8a6, 0.92f, -1.0f, 0.85f },
            { "Wood Rim",    VoiceType::Rim,       0xfffbbf24, 0.82f,  1.0f, 0.80f },
            { "Clave",       VoiceType::Clave,     0xfff97316, 0.72f,  0.0f, 0.80f },
            { "Conga Hi",    VoiceType::CongaHi,   0xff22c55e, 0.78f,  1.0f, 0.95f },
            { "Conga Lo",    VoiceType::CongaLo,   0xff38bdf8, 0.80f,  0.0f, 1.00f },
            { "Shaker",      VoiceType::Shaker,    0xffa855f7, 0.65f,  0.0f, 0.80f },
            { "Cowbell",     VoiceType::Cowbell,   0xffeab308, 0.48f, -2.0f, 0.75f },
            { "Open Hat",    VoiceType::HiHatO,    0xffec4899, 0.45f,  1.0f, 0.70f }
        }}
    },
    {
        "Phonk / Industrial", "Drift / Memphis / Hard", 0xffa855f7, 55.0f, 15500.0f, 0.14f,
        {{
            { "Clipped Kick", VoiceType::KickClip,    0xffa855f7, 0.98f, -1.0f, 1.00f },
            { "Hard Snare",   VoiceType::SnareClip,   0xfff43f5e, 0.88f,  0.0f, 0.90f },
            { "Memphis Bell", VoiceType::MemphisBell, 0xfffbbf24, 0.72f,  0.0f, 0.95f },
            { "Bell High",    VoiceType::MemphisBell, 0xfff97316, 0.65f,  3.0f, 0.85f },
            { "Closed Hat",   VoiceType::HiHatC,      0xff38bdf8, 0.62f,  1.0f, 0.65f },
            { "Open Hat",     VoiceType::HiHatO,      0xff06b6d4, 0.56f,  0.0f, 0.85f },
            { "Clap",         VoiceType::Clap,        0xffec4899, 0.72f, -1.0f, 0.85f },
            { "Sub Slam",     VoiceType::SubHit,      0xff22c55e, 0.70f, -3.0f, 1.20f }
        }}
    }
}};
} // namespace

const std::array<KitDef, 8>& FLDrumRackAudioProcessor::getKits()
{
    return kKits;
}

FLDrumRackAudioProcessor::FLDrumRackAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createParameterLayout())
{
    for (int i = 0; i < 8; ++i)
    {
        padFlash[i].store (0.0f);
        pendingUITriggers[i].store (0.0f);
    }
}

juce::AudioProcessorValueTreeState::ParameterLayout FLDrumRackAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    juce::StringArray kitNames;
    for (const auto& k : kKits)
        kitNames.add (k.name);

    params.push_back (std::make_unique<juce::AudioParameterChoice> ("kit", "Kit", kitNames, 0));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("drive", "Drive", juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 22.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("filter", "Filter LP", juce::NormalisableRange<float> (300.0f, 18000.0f, 1.0f, 0.4f), 18000.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("reverb", "Reverb", juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.12f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("master", "Master", juce::NormalisableRange<float> (0.0f, 1.2f, 0.01f), 0.88f));

    for (int i = 0; i < 8; ++i)
    {
        auto idx = juce::String (i);
        params.push_back (std::make_unique<juce::AudioParameterFloat> ("vol" + idx, "Pad " + juce::String (i + 1) + " Vol", juce::NormalisableRange<float> (0.0f, 1.2f, 0.01f), kKits[0].channels[i].defaultVol));
        params.push_back (std::make_unique<juce::AudioParameterFloat> ("pitch" + idx, "Pad " + juce::String (i + 1) + " Pitch", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), kKits[0].channels[i].defaultPitch));
        params.push_back (std::make_unique<juce::AudioParameterFloat> ("decay" + idx, "Pad " + juce::String (i + 1) + " Decay", juce::NormalisableRange<float> (0.3f, 1.8f, 0.01f), kKits[0].channels[i].defaultDecay));
    }

    return { params.begin(), params.end() };
}

void FLDrumRackAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    juce::dsp::ProcessSpec spec { currentSampleRate, static_cast<juce::uint32> (samplesPerBlock), 2 };
    reverb.prepare (spec);
    reverbParams.roomSize = 0.55f;
    reverbParams.damping = 0.45f;
    reverbParams.width = 0.85f;
    reverb.setParameters (reverbParams);
    masterFilterStateL = 0.0f;
    masterFilterStateR = 0.0f;
}

void FLDrumRackAudioProcessor::releaseResources()
{
    for (auto& v : voices)
        v.active = false;
}

bool FLDrumRackAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

int FLDrumRackAudioProcessor::getCurrentKitIndex() const
{
    return juce::jlimit (0, 7, static_cast<int> (apvts.getRawParameterValue ("kit")->load()));
}

void FLDrumRackAudioProcessor::applyKitDefaults (int kitIndex)
{
    kitIndex = juce::jlimit (0, 7, kitIndex);
    const auto& kit = kKits[kitIndex];

    auto setParam = [this] (const juce::String& id, float plainValue)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (plainValue));
    };

    setParam ("kit", static_cast<float> (kitIndex));
    setParam ("drive", kit.defaultDrive);
    setParam ("filter", kit.defaultFilterHz);
    setParam ("reverb", kit.defaultReverb);

    for (int i = 0; i < 8; ++i)
    {
        setParam ("vol" + juce::String (i), kit.channels[i].defaultVol);
        setParam ("pitch" + juce::String (i), kit.channels[i].defaultPitch);
        setParam ("decay" + juce::String (i), kit.channels[i].defaultDecay);
    }
}

void FLDrumRackAudioProcessor::triggerPadFromUI (int channelIndex, float velocity)
{
    if (channelIndex >= 0 && channelIndex < 8)
        pendingUITriggers[channelIndex].store (juce::jlimit (0.05f, 1.0f, velocity));
}

float FLDrumRackAudioProcessor::consumePadFlash (int channelIndex)
{
    if (channelIndex < 0 || channelIndex >= 8)
        return 0.0f;
    return padFlash[channelIndex].exchange (0.0f);
}

float FLDrumRackAudioProcessor::nextNoise()
{
    return dist (rng);
}

void FLDrumRackAudioProcessor::triggerVoiceInternal (int channelIndex, float velocity)
{
    channelIndex = juce::jlimit (0, 7, channelIndex);
    const int kitIdx = getCurrentKitIndex();
    const auto& ch = kKits[kitIdx].channels[channelIndex];

    auto idx = juce::String (channelIndex);
    const float vol = apvts.getRawParameterValue ("vol" + idx)->load();
    const float pitchSt = apvts.getRawParameterValue ("pitch" + idx)->load();
    const float decayMul = apvts.getRawParameterValue ("decay" + idx)->load();

    // Find a free voice or steal the oldest
    ActiveVoice* slot = &voices[0];
    double oldest = -1.0;
    for (auto& v : voices)
    {
        if (! v.active)
        {
            slot = &v;
            break;
        }
        if (v.ageSec > oldest)
        {
            oldest = v.ageSec;
            slot = &v;
        }
    }

    *slot = ActiveVoice {};
    slot->active = true;
    slot->type = ch.voice;
    slot->channelIndex = channelIndex;
    slot->velocity = juce::jlimit (0.05f, 1.0f, velocity);
    slot->pitchMul = std::pow (2.0f, pitchSt / 12.0f);
    slot->decayMul = juce::jlimit (0.3f, 1.8f, decayMul);
    slot->vol = vol;

    switch (ch.voice)
    {
        case VoiceType::HiHatC:   slot->maxSec = 0.09 * slot->decayMul; break;
        case VoiceType::Rim:
        case VoiceType::Clave:    slot->maxSec = 0.08 * slot->decayMul; break;
        case VoiceType::Shaker:   slot->maxSec = 0.11 * slot->decayMul; break;
        case VoiceType::Crash:
        case VoiceType::SubHit:   slot->maxSec = 1.20 * slot->decayMul; break;
        case VoiceType::Kick808:  slot->maxSec = 0.85 * slot->decayMul; break;
        default:                  slot->maxSec = 0.45 * slot->decayMul; break;
    }

    padFlash[channelIndex].store (1.0f);
}

float FLDrumRackAudioProcessor::renderVoiceSample (ActiveVoice& v, double dt)
{
    const double t = v.ageSec;
    const float d = v.decayMul;
    const float pm = v.pitchMul;
    const float noise = nextNoise();
    float out = 0.0f;

    auto env = [t] (double dur) -> float
    {
        return static_cast<float> (std::exp (-t / std::max (0.002, dur)));
    };

    auto sineOsc = [&v, dt] (double freq) -> float
    {
        v.phase += freq * dt * kTwoPi;
        if (v.phase > kTwoPi) v.phase -= kTwoPi;
        return static_cast<float> (std::sin (v.phase));
    };

    auto sqOsc = [&v, dt] (double freq, bool second = false) -> float
    {
        double& p = second ? v.phase2 : v.phase;
        p += freq * dt * kTwoPi;
        if (p > kTwoPi) p -= kTwoPi;
        return p < 3.14159265 ? 1.0f : -1.0f;
    };

    auto hpNoise = [&v, noise] (float coeff) -> float
    {
        v.lpState += coeff * (noise - v.lpState);
        return noise - v.lpState;
    };

    switch (v.type)
    {
        case VoiceType::Kick808:
        {
            double f = (44.0 + 115.0 * std::exp (-t / 0.035)) * pm;
            out = sineOsc (f) * env (0.28 * d) * 1.15f;
            break;
        }
        case VoiceType::Kick909:
        {
            double f = (50.0 + 135.0 * std::exp (-t / 0.025)) * pm;
            out = sineOsc (f) * env (0.14 * d) * 1.1f + hpNoise (0.4f) * env (0.009) * 0.28f;
            break;
        }
        case VoiceType::KickPunch:
        {
            double f = (52.0 + 150.0 * std::exp (-t / 0.02)) * pm;
            out = sineOsc (f) * env (0.11 * d) * 1.15f + hpNoise (0.5f) * env (0.007) * 0.22f;
            break;
        }
        case VoiceType::KickLofi:
        {
            double f = (48.0 + 92.0 * std::exp (-t / 0.028)) * pm;
            v.lpState += 0.25f * (noise - v.lpState);
            out = std::tanh (sineOsc (f) * 1.4f) * env (0.13 * d) * 0.95f + v.lpState * env (0.015) * 0.25f;
            break;
        }
        case VoiceType::KickRock:
        {
            double f = (54.0 + 110.0 * std::exp (-t / 0.022)) * pm;
            out = sineOsc (f) * env (0.12 * d) * 1.05f + hpNoise (0.45f) * env (0.012) * 0.35f;
            break;
        }
        case VoiceType::KickClip:
        {
            double f = (42.0 + 145.0 * std::exp (-t / 0.026)) * pm;
            out = std::tanh (sineOsc (f) * 3.8f) * env (0.18 * d) * 0.92f + hpNoise (0.45f) * env (0.01) * 0.25f;
            break;
        }
        case VoiceType::SnareTrap:
        {
            double f = (145.0 + 85.0 * std::exp (-t / 0.018)) * pm;
            out = sineOsc (f) * env (0.045 * d) * 0.58f + hpNoise (0.35f) * env (0.065 * d) * 0.85f;
            break;
        }
        case VoiceType::Snare909:
        {
            double f = (125.0 + 80.0 * std::exp (-t / 0.02)) * pm;
            out = sineOsc (f) * env (0.055 * d) * 0.65f + hpNoise (0.3f) * env (0.075 * d) * 0.75f;
            break;
        }
        case VoiceType::SnareGated:
        {
            double f = (115.0 + 95.0 * std::exp (-t / 0.025)) * pm;
            float gate = (t < 0.24 * d) ? 1.0f : env (0.02);
            out = (sineOsc (f) * env (0.08 * d) * 0.68f + hpNoise (0.38f) * 0.85f * gate);
            break;
        }
        case VoiceType::SnareLofi:
        {
            double f = (115.0 + 70.0 * std::exp (-t / 0.022)) * pm;
            out = std::tanh ((sineOsc (f) * env (0.055 * d) * 0.6f + hpNoise (0.22f) * env (0.065 * d) * 0.72f) * 1.5f) * 0.85f;
            break;
        }
        case VoiceType::SnareDnB:
        {
            double f = (180.0 + 90.0 * std::exp (-t / 0.014)) * pm;
            out = sineOsc (f) * env (0.04 * d) * 0.72f + hpNoise (0.45f) * env (0.055 * d) * 0.9f;
            break;
        }
        case VoiceType::SnareRock:
        {
            double f = (130.0 + 70.0 * std::exp (-t / 0.018)) * pm;
            out = sineOsc (f) * env (0.06 * d) * 0.65f + hpNoise (0.32f) * env (0.08 * d) * 0.78f;
            break;
        }
        case VoiceType::SnareClip:
        {
            double f = (120.0 + 95.0 * std::exp (-t / 0.016)) * pm;
            out = std::tanh ((sineOsc (f) * env (0.05 * d) * 0.65f + hpNoise (0.36f) * env (0.075 * d) * 0.95f) * 2.6f) * 0.85f;
            break;
        }
        case VoiceType::Clap:
        {
            float burst = 0.0f;
            if (t < 0.010) burst = env (0.008);
            else if (t < 0.022) burst = static_cast<float> (std::exp (-(t - 0.010) / 0.008));
            else if (t < 0.034) burst = static_cast<float> (std::exp (-(t - 0.022) / 0.008));
            else burst = static_cast<float> (std::exp (-(t - 0.034) / (0.075 * d)));
            out = hpNoise (0.35f) * burst * 0.85f;
            break;
        }
        case VoiceType::HiHatC:
            out = hpNoise (0.78f) * env (0.022 * d) * 0.62f;
            break;
        case VoiceType::HiHatO:
            out = hpNoise (0.72f) * env (0.11 * d) * 0.58f;
            break;
        case VoiceType::Ride:
            out = (hpNoise (0.68f) * 0.42f + (sqOsc (410.0 * pm) + sqOsc (580.0 * pm, true)) * 0.05f) * env (0.22 * d);
            break;
        case VoiceType::Crash:
            out = hpNoise (0.58f) * env (0.35 * d) * 0.68f;
            break;
        case VoiceType::Rim:
            out = (sineOsc (420.0 * pm) * env (0.014 * d) * 0.72f + hpNoise (0.5f) * env (0.009) * 0.4f);
            break;
        case VoiceType::Clave:
            out = sineOsc (2380.0 * pm) * env (0.022 * d) * 0.65f;
            break;
        case VoiceType::Cowbell:
            out = (sqOsc (540.0 * pm) + sqOsc (800.0 * pm, true)) * 0.25f * env (0.095 * d);
            break;
        case VoiceType::MemphisBell:
            out = std::tanh ((sqOsc (520.0 * pm) + sqOsc (780.0 * pm, true)) * 0.45f) * env (0.12 * d) * 0.62f;
            break;
        case VoiceType::TomHi:
        {
            double f = (115.0 + 105.0 * std::exp (-t / 0.055)) * pm;
            out = sineOsc (f) * env (0.11 * d) * 0.9f;
            break;
        }
        case VoiceType::TomLo:
        {
            double f = (72.0 + 70.0 * std::exp (-t / 0.07)) * pm;
            out = sineOsc (f) * env (0.14 * d) * 0.95f;
            break;
        }
        case VoiceType::CongaHi:
        {
            double f = (240.0 + 95.0 * std::exp (-t / 0.03)) * pm;
            out = sineOsc (f) * env (0.09 * d) * 0.85f;
            break;
        }
        case VoiceType::CongaLo:
        {
            double f = (165.0 + 65.0 * std::exp (-t / 0.035)) * pm;
            out = sineOsc (f) * env (0.11 * d) * 0.88f;
            break;
        }
        case VoiceType::Shaker:
            out = hpNoise (0.65f) * env (0.03 * d) * 0.48f;
            break;
        case VoiceType::SubHit:
        {
            double f = (34.0 + 65.0 * std::exp (-t / 0.055)) * pm;
            out = sineOsc (f) * env (0.38 * d) * 1.1f;
            break;
        }
    }

    v.ageSec += dt;
    if (v.ageSec >= v.maxSec)
        v.active = false;

    return out * v.velocity * v.vol;
}

void FLDrumRackAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    // Handle UI pad triggers
    for (int i = 0; i < 8; ++i)
    {
        float vel = pendingUITriggers[i].exchange (0.0f);
        if (vel > 0.0f)
            triggerVoiceInternal (i, vel);
    }

    // Handle incoming MIDI (supports C1-G1 GM notes 36-43 and FL default C5-G5 60-67 / 72-79)
    for (const auto metadata : midiMessages)
    {
        const auto msg = metadata.getMessage();
        if (msg.isNoteOn())
        {
            const int note = msg.getNoteNumber();
            int pad = -1;
            if (note >= 36 && note <= 43)      pad = note - 36;
            else if (note >= 60 && note <= 67) pad = note - 60;
            else if (note >= 72 && note <= 79) pad = note - 72;
            else                               pad = note % 8;

            if (pad >= 0 && pad < 8)
                triggerVoiceInternal (pad, msg.getFloatVelocity());
        }
    }

    const int numSamples = buffer.getNumSamples();
    const double dt = 1.0 / currentSampleRate;

    const float driveAmt = apvts.getRawParameterValue ("drive")->load() * 0.045f;
    const float cutoffHz = apvts.getRawParameterValue ("filter")->load();
    const float revWet = apvts.getRawParameterValue ("reverb")->load();
    const float masterGain = apvts.getRawParameterValue ("master")->load();

    const float lpAlpha = static_cast<float> (1.0 - std::exp (-kTwoPi * cutoffHz / currentSampleRate));

    auto* left = buffer.getWritePointer (0);
    auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

    for (int s = 0; s < numSamples; ++s)
    {
        float sample = 0.0f;
        for (auto& v : voices)
        {
            if (v.active)
                sample += renderVoiceSample (v, dt);
        }

        // Drive / Saturation
        if (driveAmt > 0.05f)
            sample = std::tanh (sample * (1.0f + driveAmt)) / (1.0f + driveAmt * 0.25f);

        // Master Low-Pass Filter
        masterFilterStateL += lpAlpha * (sample - masterFilterStateL);
        masterFilterStateR += lpAlpha * (sample - masterFilterStateR);

        const float outL = masterFilterStateL * masterGain;
        const float outR = masterFilterStateR * masterGain;

        left[s] = std::tanh (outL);
        if (right != nullptr)
            right[s] = std::tanh (outR);
    }

    reverbParams.wetLevel = revWet * 0.55f;
    reverbParams.dryLevel = 1.0f - revWet * 0.25f;
    reverb.setParameters (reverbParams);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> ctx (block);
    reverb.process (ctx);
}

void FLDrumRackAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void FLDrumRackAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* FLDrumRackAudioProcessor::createEditor()
{
    return new FLDrumRackAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new FLDrumRackAudioProcessor();
}
