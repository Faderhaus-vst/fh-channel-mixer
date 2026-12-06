// Messprogramm für FH Channel Mixer - läuft im Release-CI, Release nur wenn alles grün ist.
#include "ChannelMixerDsp.h"
#include "PbTest.h"

using namespace pbtest;

namespace
{
    constexpr double sr = 48000.0;

    /** Links 1 kHz (0,5), rechts 3 kHz (0,25) - so ist in jedem Ausgang messbar, woher was kommt. */
    Buffer twoTones()
    {
        auto b = sine (1000.0, 1.0, sr, 0.5f);
        auto r = sine (3000.0, 1.0, sr, 0.25f);
        b.copyFrom (1, 0, r, 1, 0, b.getNumSamples());
        return b;
    }

    ChannelMixerDsp preparedWith (const ChannelMixerDsp::Settings& s, int channels = 2)
    {
        ChannelMixerDsp dsp;
        dsp.prepare (sr, 512, channels);
        auto prime = silence (0.01, sr, channels);
        dsp.process (prime, s);
        dsp.reset();
        return dsp;
    }

    float level (const Buffer& b, double hz, int ch) { return magnitudeAt (b, hz, sr, ch, 24000, 24000); }
}

int main()
{
    Report r ("FH Channel Mixer");

    // Grundstellung: unverändert, Latenz 0
    {
        auto dsp = preparedWith ({});
        auto x = noise (0.5, sr, 0.5f, 2, 9);
        const auto original = x;
        dsp.process (x, {});
        float d = 0.0f;
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < x.getNumSamples(); ++i)
                d = juce::jmax (d, std::abs (x.getSample (ch, i) - original.getSample (ch, i)));
        r.check (d < 1.0e-7f, "Grundstellung: unverändert");

        auto imp = impulse (512, 50);
        dsp.process (imp, {});
        r.check (indexOfPeak (imp, 0) == 50 && indexOfPeak (imp, 1) == 50, "Latenz 0 Samples");
    }

    // Matrix: L→R 50 %, R→L -100 %, L→L 0
    {
        ChannelMixerDsp::Settings s;
        s.leftToLeft = 0.0f;
        s.leftToRight = 0.5f;
        s.rightToLeft = -1.0f;
        s.rightToRight = 1.0f;
        auto dsp = preparedWith (s);
        auto x = twoTones();
        dsp.process (x, s);
        r.check (level (x, 1000.0, 0) < 1.0e-3f, "L→L 0 %: links kein 1 kHz mehr");
        r.check (near (level (x, 3000.0, 0), 0.25f, 0.003f), "R→L -100 %: rechter Ton links mit voller Stärke");
        r.check (near (level (x, 1000.0, 1), 0.25f, 0.003f), "L→R 50 %: linker Ton rechts mit halber Stärke");
        r.check (near (level (x, 3000.0, 1), 0.25f, 0.003f), "R→R 100 %: rechter Ton rechts unverändert");
    }

    // Tauschen
    {
        ChannelMixerDsp::Settings s;
        s.swap = true;
        auto dsp = preparedWith (s);
        auto x = twoTones();
        const auto original = x;
        dsp.process (x, s);
        float d = 0.0f;
        for (int i = 0; i < x.getNumSamples(); ++i)
            d = juce::jmax (d, juce::jmax (std::abs (x.getSample (0, i) - original.getSample (1, i)),
                                           std::abs (x.getSample (1, i) - original.getSample (0, i))));
        r.check (d < 1.0e-6f, "Tauschen: links und rechts vertauscht");
    }

    // Umschalten während der Wiedergabe: ohne Sprung
    {
        ChannelMixerDsp dsp;
        dsp.prepare (sr, 512, 2);
        auto x = twoTones();
        for (int start = 0, block = 0; start < x.getNumSamples(); start += 512, ++block)
        {
            ChannelMixerDsp::Settings s;
            s.swap = (block / 10) % 2 == 1;
            s.leftToLeft = (block / 7) % 2 == 1 ? -1.0f : 1.0f;
            s.rightToLeft = (block / 13) % 2 == 1 ? 1.0f : 0.0f;
            juce::AudioBuffer<float> view (x.getArrayOfWritePointers(), 2, start, juce::jmin (512, x.getNumSamples() - start));
            dsp.process (view, s);
        }
        // natürlicher Schritt: 1 kHz 0,5 -> 0,065; 3 kHz 0,25 -> 0,098; zusammen höchstens ~0,17
        const auto step = juce::jmax (maxStep (x, 0), maxStep (x, 1));
        r.check (step < 0.2f && allFinite (x), "Tauschen und Matrix umschalten ohne Sprung (größter Schritt " + fmt (step, 4) + ")");
    }

    // Mono-Bus: Grundstellung unverändert
    {
        auto dsp = preparedWith ({}, 1);
        auto x = sine (1000.0, 0.5, sr, 0.25f, 1);
        dsp.process (x, {});
        r.check (near (peak (x, 12000), 0.25f, 1.0e-4f), "Mono Grundstellung: unverändert");
    }

    // Extremwerte, Stille
    {
        ChannelMixerDsp::Settings s;
        s.leftToLeft = s.leftToRight = s.rightToLeft = s.rightToRight = 1.0f;
        auto dsp = preparedWith (s);
        auto x = noise (0.5, sr, 1.0f);
        dsp.process (x, s);
        r.check (allFinite (x) && peak (x) <= 2.0f, "alle 100 % auf lautes Rauschen: keine ungültigen Werte, höchstens +6 dB");
        auto quiet = silence (0.5, sr);
        dsp.process (quiet, s);
        r.check (peak (quiet) < 1.0e-7f, "Stille bleibt still");
    }

    return r.finish();
}
