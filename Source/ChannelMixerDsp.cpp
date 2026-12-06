#include "ChannelMixerDsp.h"

void ChannelMixerDsp::prepare (double sr, int, int)
{
    for (auto* s : { &ll, &lr, &rl, &rr })
        s->reset (sr, 0.02);
    swapAmount.reset (sr, 0.03);
    reset();
}

void ChannelMixerDsp::reset()
{
    for (auto* s : { &ll, &lr, &rl, &rr, &swapAmount })
        s->setCurrentAndTargetValue (s->getTargetValue());
}

void ChannelMixerDsp::process (juce::AudioBuffer<float>& buffer, const Settings& s)
{
    ll.setTargetValue (juce::jlimit (-1.0f, 1.0f, s.leftToLeft));
    lr.setTargetValue (juce::jlimit (-1.0f, 1.0f, s.leftToRight));
    rl.setTargetValue (juce::jlimit (-1.0f, 1.0f, s.rightToLeft));
    rr.setTargetValue (juce::jlimit (-1.0f, 1.0f, s.rightToRight));
    swapAmount.setTargetValue (s.swap ? 1.0f : 0.0f);

    const int n = buffer.getNumSamples();
    const bool mono = buffer.getNumChannels() < 2;
    auto* l = buffer.getWritePointer (0);
    auto* r = mono ? l : buffer.getWritePointer (1);

    for (int i = 0; i < n; ++i)
    {
        const float inL = l[i], inR = r[i];
        const float outL = ll.getNextValue() * inL + rl.getNextValue() * inR;
        const float outR = lr.getNextValue() * inL + rr.getNextValue() * inR;
        const float sw = swapAmount.getNextValue();

        if (mono)
        {
            l[i] = 0.5f * (outL + outR);
            continue;
        }

        l[i] = outL + sw * (outR - outL);
        r[i] = outR + sw * (outL - outR);
    }
}
