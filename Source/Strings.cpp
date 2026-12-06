// FH Channel Mixer: Wörterbuch Englisch/Deutsch (Schlüssel, Englisch, Deutsch). Anleitung: FH Kit\I18N.md.
#include "PbI18n.h"

const pb::i18n::Table& pb::i18n::pluginStrings()
{
    static const Table table {
        { "param.ll",               "L → L",                 "L → L" },
        { "param.lr",               "L → R",                 "L → R" },
        { "param.rl",               "R → L",                 "R → L" },
        { "param.rr",               "R → R",                 "R → R" },
        { "param.swap",             "Swap",                  "Swap" },

        // Werks-Presets und Kategorien (Schlüssel = bisheriger deutscher Name)
        { "Mitte/Seite",            "Mid/Side",              "Mitte/Seite" },
        { "Mono-Summe",             "Mono Sum",              "Mono-Summe" },
        { "Mono von links",         "Mono from Left",        "Mono von links" },
        { "Mono von rechts",        "Mono from Right",       "Mono von rechts" },
        { "Seiten tauschen",        "Swap Sides",            "Seiten tauschen" },
        { "Phase links drehen",     "Flip Left Phase",       "Phase links drehen" },
        { "Phase rechts drehen",    "Flip Right Phase",      "Phase rechts drehen" },
        { "Phase beide drehen",     "Flip Both Phases",      "Phase beide drehen" },
        { "Nur Seiten",             "Sides Only",            "Nur Seiten" },
        { "M/S kodieren",           "M/S Encode",            "M/S kodieren" },
        { "M/S dekodieren",         "M/S Decode",            "M/S dekodieren" },
    };
    return table;
}
