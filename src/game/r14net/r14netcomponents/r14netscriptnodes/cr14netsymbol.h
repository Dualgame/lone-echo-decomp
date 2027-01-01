#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetSymbol {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    bool instanced = false;
    ::NRadEngine::SPad<7> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetSymbol::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSymbol) == 16, "sizeof NRadEngine::NRadGame::CR14NetSymbol");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSymbol, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetSymbol::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSymbol, instanced) == 8, "offsetof NRadEngine::NRadGame::CR14NetSymbol::instanced");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSymbol, pad) == 9, "offsetof NRadEngine::NRadGame::CR14NetSymbol::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetSymbol::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetSymbol::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetSymbol::SOutput, value_out) == 0, "offsetof NRadEngine::NRadGame::CR14NetSymbol::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetSymbol::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(instanced);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetSymbol::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}}
