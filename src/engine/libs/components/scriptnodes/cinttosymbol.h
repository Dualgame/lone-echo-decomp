#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIntToSymbol {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 value_out;
        template <class T0> int Inspect(T0 &);
    };
    int value_in = 0;
    ::NRadEngine::SPad<4> pad;
    void operator()(::NRadEngine::CIntToSymbol::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIntToSymbol) == 8, "sizeof NRadEngine::CIntToSymbol");
static_assert(offsetof(::NRadEngine::CIntToSymbol, value_in) == 0, "offsetof NRadEngine::CIntToSymbol::value_in");
static_assert(offsetof(::NRadEngine::CIntToSymbol, pad) == 4, "offsetof NRadEngine::CIntToSymbol::pad");
static_assert(sizeof(::NRadEngine::CIntToSymbol::SOutput) == 8, "sizeof NRadEngine::CIntToSymbol::SOutput");
static_assert(offsetof(::NRadEngine::CIntToSymbol::SOutput, value_out) == 0, "offsetof NRadEngine::CIntToSymbol::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CIntToSymbol::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_in);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CIntToSymbol::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
