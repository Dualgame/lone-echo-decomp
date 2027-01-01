#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct SLanguageSelection {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 english;
    ::NRadEngine::CSymbol64 englishuk;
    ::NRadEngine::CSymbol64 french;
    ::NRadEngine::CSymbol64 italian;
    ::NRadEngine::CSymbol64 german;
    ::NRadEngine::CSymbol64 spanisheu;
    ::NRadEngine::CSymbol64 dutch;
    ::NRadEngine::CSymbol64 portugueseeu;
    ::NRadEngine::CSymbol64 russian;
    ::NRadEngine::CSymbol64 polish;
    ::NRadEngine::CSymbol64 swedish;
    ::NRadEngine::CSymbol64 norweign;
    ::NRadEngine::CSymbol64 finnish;
    ::NRadEngine::CSymbol64 danish;
    ::NRadEngine::CSymbol64 czech;
    ::NRadEngine::CSymbol64 turkish;
    ::NRadEngine::CSymbol64 spanishlatam;
    ::NRadEngine::CSymbol64 portugueselatam;
    ::NRadEngine::CSymbol64 japanese;
    ::NRadEngine::CSymbol64 korean;
    ::NRadEngine::CSymbol64 chinesetranditional;
    ::NRadEngine::CSymbol64 chinesesimplified;
    SLanguageSelection();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    ::NRadEngine::CSymbol64 LanguageArchiveName(unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::SLanguageSelection) == 176, "sizeof NRadEngine::SLanguageSelection");
static_assert(offsetof(::NRadEngine::SLanguageSelection, english) == 0, "offsetof NRadEngine::SLanguageSelection::english");
static_assert(offsetof(::NRadEngine::SLanguageSelection, englishuk) == 8, "offsetof NRadEngine::SLanguageSelection::englishuk");
static_assert(offsetof(::NRadEngine::SLanguageSelection, french) == 16, "offsetof NRadEngine::SLanguageSelection::french");
static_assert(offsetof(::NRadEngine::SLanguageSelection, italian) == 24, "offsetof NRadEngine::SLanguageSelection::italian");
static_assert(offsetof(::NRadEngine::SLanguageSelection, german) == 32, "offsetof NRadEngine::SLanguageSelection::german");
static_assert(offsetof(::NRadEngine::SLanguageSelection, spanisheu) == 40, "offsetof NRadEngine::SLanguageSelection::spanisheu");
static_assert(offsetof(::NRadEngine::SLanguageSelection, dutch) == 48, "offsetof NRadEngine::SLanguageSelection::dutch");
static_assert(offsetof(::NRadEngine::SLanguageSelection, portugueseeu) == 56, "offsetof NRadEngine::SLanguageSelection::portugueseeu");
static_assert(offsetof(::NRadEngine::SLanguageSelection, russian) == 64, "offsetof NRadEngine::SLanguageSelection::russian");
static_assert(offsetof(::NRadEngine::SLanguageSelection, polish) == 72, "offsetof NRadEngine::SLanguageSelection::polish");
static_assert(offsetof(::NRadEngine::SLanguageSelection, swedish) == 80, "offsetof NRadEngine::SLanguageSelection::swedish");
static_assert(offsetof(::NRadEngine::SLanguageSelection, norweign) == 88, "offsetof NRadEngine::SLanguageSelection::norweign");
static_assert(offsetof(::NRadEngine::SLanguageSelection, finnish) == 96, "offsetof NRadEngine::SLanguageSelection::finnish");
static_assert(offsetof(::NRadEngine::SLanguageSelection, danish) == 104, "offsetof NRadEngine::SLanguageSelection::danish");
static_assert(offsetof(::NRadEngine::SLanguageSelection, czech) == 112, "offsetof NRadEngine::SLanguageSelection::czech");
static_assert(offsetof(::NRadEngine::SLanguageSelection, turkish) == 120, "offsetof NRadEngine::SLanguageSelection::turkish");
static_assert(offsetof(::NRadEngine::SLanguageSelection, spanishlatam) == 128, "offsetof NRadEngine::SLanguageSelection::spanishlatam");
static_assert(offsetof(::NRadEngine::SLanguageSelection, portugueselatam) == 136, "offsetof NRadEngine::SLanguageSelection::portugueselatam");
static_assert(offsetof(::NRadEngine::SLanguageSelection, japanese) == 144, "offsetof NRadEngine::SLanguageSelection::japanese");
static_assert(offsetof(::NRadEngine::SLanguageSelection, korean) == 152, "offsetof NRadEngine::SLanguageSelection::korean");
static_assert(offsetof(::NRadEngine::SLanguageSelection, chinesetranditional) == 160, "offsetof NRadEngine::SLanguageSelection::chinesetranditional");
static_assert(offsetof(::NRadEngine::SLanguageSelection, chinesesimplified) == 168, "offsetof NRadEngine::SLanguageSelection::chinesesimplified");
