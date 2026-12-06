#include "PbPlugin.h"
#include "ChannelMixerDsp.h"

using namespace juce;

/** FH Channel Mixer: wie viel von links und rechts auf welchem Ausgang landet, und Kanäle tauschen. */
class ChannelMixerProcessor : public pb::Processor
{
public:
    ChannelMixerProcessor() : pb::Processor (createLayout()) {}

    static pb::Layout createLayout()
    {
        pb::Layout layout;
        layout.add (pb::floatParam ("ll", "param.ll", -100.0f, 100.0f, 100.0f, "%", 0.0f, 0));
        layout.add (pb::floatParam ("lr", "param.lr", -100.0f, 100.0f, 0.0f, "%", 0.0f, 0));
        layout.add (pb::floatParam ("rl", "param.rl", -100.0f, 100.0f, 0.0f, "%", 0.0f, 0));
        layout.add (pb::floatParam ("rr", "param.rr", -100.0f, 100.0f, 100.0f, "%", 0.0f, 0));
        layout.add (pb::boolParam ("swap", "param.swap", false));
        return layout;
    }

    StringArray getEditorParameters() const override { return { "ll", "lr", "rl", "rr", "swap" }; }
    Point<int> getEditorSize() const override { return { 580, 230 }; }

    // Ausgang L = ll * L + rl * R, Ausgang R = lr * L + rr * R
    std::vector<pb::Preset> getFactoryPresets() const override
    {
        return {
            { "Mono", "Mono-Summe",               { { "ll", 50 }, { "lr", 50 }, { "rl", 50 }, { "rr", 50 } } },
            { "Mono", "Mono von links",           { { "lr", 100 }, { "rr", 0 } } },
            { "Mono", "Mono von rechts",          { { "ll", 0 }, { "rl", 100 } } },

            { "Routing", "Seiten tauschen",       { { "swap", 1 } } },

            { "Phase", "Phase links drehen",      { { "ll", -100 } } },
            { "Phase", "Phase rechts drehen",     { { "rr", -100 } } },
            { "Phase", "Phase beide drehen",      { { "ll", -100 }, { "rr", -100 } } },

            { "Mitte/Seite", "Nur Seiten",        { { "ll", 50 }, { "lr", -50 }, { "rl", -50 }, { "rr", 50 } } },
            { "Mitte/Seite", "M/S kodieren",      { { "ll", 50 }, { "lr", 50 }, { "rl", 50 }, { "rr", -50 } } },
            { "Mitte/Seite", "M/S dekodieren",    { { "ll", 100 }, { "lr", 100 }, { "rl", 100 }, { "rr", -100 } } },
        };
    }

    void prepareDsp (double newSampleRate, int maxBlockSize, int numChannels) override
    {
        dsp.prepare (newSampleRate, maxBlockSize, numChannels);
    }

    void resetDsp() override { dsp.reset(); }

    void processDsp (AudioBuffer<float>& buffer) override
    {
        ChannelMixerDsp::Settings s;
        s.leftToLeft = param ("ll") / 100.0f;
        s.leftToRight = param ("lr") / 100.0f;
        s.rightToLeft = param ("rl") / 100.0f;
        s.rightToRight = param ("rr") / 100.0f;
        s.swap = param ("swap") > 0.5f;
        dsp.process (buffer, s);
    }

private:
    ChannelMixerDsp dsp;
};

AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ChannelMixerProcessor(); }
