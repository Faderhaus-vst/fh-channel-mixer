#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

/** DSP von FH Channel Mixer: 2x2-Matrix (L→L, L→R, R→L, R→R) und Kanäle tauschen.
    Ohne Latenz, alle Änderungen geglättet. Mono-Bus: Eingang auf beide Seiten, Ergebnis gemittelt. */
class ChannelMixerDsp
{
public:
    struct Settings
    {
        float leftToLeft = 1.0f, leftToRight = 0.0f, rightToLeft = 0.0f, rightToRight = 1.0f;   // -1..+1
        bool swap = false;
    };

    void prepare (double sampleRate, int maxBlockSize, int numChannels);
    void reset();

    void process (juce::AudioBuffer<float>&, const Settings&);

private:
    juce::SmoothedValue<float> ll { 1.0f }, lr { 0.0f }, rl { 0.0f }, rr { 1.0f }, swapAmount { 0.0f };
};
