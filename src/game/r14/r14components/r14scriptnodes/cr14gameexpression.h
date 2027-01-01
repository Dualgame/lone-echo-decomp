#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14GameExpression {
public:
    struct SOutput {
    public:
        bool vrenabled;
        bool demo;
        bool ismultiplayerapp;
        bool newplayerexperience;
        bool branding;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14GameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameExpression) == 1, "sizeof NRadEngine::NRadGame::CR14GameExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14GameExpression::SOutput) == 5, "sizeof NRadEngine::NRadGame::CR14GameExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameExpression::SOutput, vrenabled) == 0, "offsetof NRadEngine::NRadGame::CR14GameExpression::SOutput::vrenabled");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameExpression::SOutput, demo) == 1, "offsetof NRadEngine::NRadGame::CR14GameExpression::SOutput::demo");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameExpression::SOutput, ismultiplayerapp) == 2, "offsetof NRadEngine::NRadGame::CR14GameExpression::SOutput::ismultiplayerapp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameExpression::SOutput, newplayerexperience) == 3, "offsetof NRadEngine::NRadGame::CR14GameExpression::SOutput::newplayerexperience");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GameExpression::SOutput, branding) == 4, "offsetof NRadEngine::NRadGame::CR14GameExpression::SOutput::branding");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14GameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
template <class I> int CR14GameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(vrenabled);
    RAD_INSPECT(demo);
    RAD_INSPECT(ismultiplayerapp);
    RAD_INSPECT(newplayerexperience);
    RAD_INSPECT(branding);
    return 0;
}
}}
