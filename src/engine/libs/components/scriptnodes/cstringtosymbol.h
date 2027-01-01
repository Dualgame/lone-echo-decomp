#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CStringToSymbol {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> value_in;
    void operator()(::NRadEngine::CStringToSymbol::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CStringToSymbol) == 64, "sizeof NRadEngine::CStringToSymbol");
static_assert(offsetof(::NRadEngine::CStringToSymbol, value_in) == 0, "offsetof NRadEngine::CStringToSymbol::value_in");
static_assert(sizeof(::NRadEngine::CStringToSymbol::SOutput) == 8, "sizeof NRadEngine::CStringToSymbol::SOutput");
static_assert(offsetof(::NRadEngine::CStringToSymbol::SOutput, value_out) == 0, "offsetof NRadEngine::CStringToSymbol::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CStringToSymbol::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_in);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CStringToSymbol::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
