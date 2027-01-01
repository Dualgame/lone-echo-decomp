#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SUI2TextStyle; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct SUI2TextStyle {
public:
    ::NRadEngine::CSymbol64 stylename;
    ::NRadEngine::CSymbol64 fontname;
    unsigned __int64 size;
    ::NRadEngine::C4Vector color;
    SUI2TextStyle();
    static __int64 Compare(const ::NRadEngine::SUI2TextStyle &, const ::NRadEngine::CSymbol64 &);
    static __int64 Compare(const ::NRadEngine::SUI2TextStyle &, const ::NRadEngine::SUI2TextStyle &);
    unsigned int operator==(const ::NRadEngine::SUI2TextStyle &) const;
    unsigned int operator!=(const ::NRadEngine::SUI2TextStyle &) const;
    unsigned int operator>(const ::NRadEngine::SUI2TextStyle &) const;
    unsigned int operator>=(const ::NRadEngine::SUI2TextStyle &) const;
    unsigned int operator<(const ::NRadEngine::SUI2TextStyle &) const;
    unsigned int operator<=(const ::NRadEngine::SUI2TextStyle &) const;
};
}
static_assert(sizeof(::NRadEngine::SUI2TextStyle) == 40, "sizeof NRadEngine::SUI2TextStyle");
static_assert(offsetof(::NRadEngine::SUI2TextStyle, stylename) == 0, "offsetof NRadEngine::SUI2TextStyle::stylename");
static_assert(offsetof(::NRadEngine::SUI2TextStyle, fontname) == 8, "offsetof NRadEngine::SUI2TextStyle::fontname");
static_assert(offsetof(::NRadEngine::SUI2TextStyle, size) == 16, "offsetof NRadEngine::SUI2TextStyle::size");
static_assert(offsetof(::NRadEngine::SUI2TextStyle, color) == 24, "offsetof NRadEngine::SUI2TextStyle::color");
