#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetReal {
public:
    struct SOutput {
    public:
        float value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    bool instanced = false;
    ::NRadEngine::SPad<7> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetReal::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetReal) == 16, "sizeof NRadEngine::NRadGame::CR14NetReal");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetReal, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetReal::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetReal, instanced) == 8, "offsetof NRadEngine::NRadGame::CR14NetReal::instanced");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetReal, pad) == 9, "offsetof NRadEngine::NRadGame::CR14NetReal::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetReal::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetReal::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetReal::SOutput, value_out) == 0, "offsetof NRadEngine::NRadGame::CR14NetReal::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetReal::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(instanced);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetReal::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}}
