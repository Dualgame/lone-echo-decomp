#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetFlag {
public:
    struct SOutput {
    public:
        bool value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    bool instanced = false;
    ::NRadEngine::SPad<7> pad;
    void operator()(::NRadEngine::NRadGame::CR14NetFlag::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFlag) == 16, "sizeof NRadEngine::NRadGame::CR14NetFlag");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFlag, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetFlag::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFlag, instanced) == 8, "offsetof NRadEngine::NRadGame::CR14NetFlag::instanced");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFlag, pad) == 9, "offsetof NRadEngine::NRadGame::CR14NetFlag::pad");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFlag::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14NetFlag::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFlag::SOutput, value_out) == 0, "offsetof NRadEngine::NRadGame::CR14NetFlag::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetFlag::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(instanced);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetFlag::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}}
