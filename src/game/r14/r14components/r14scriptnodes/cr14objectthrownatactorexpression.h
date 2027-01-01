#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ObjectThrownAtActorExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 thrownactor;
    void operator()(::NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression) == 16, "sizeof NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression, thrownactor) == 8, "offsetof NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression::thrownactor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectThrownAtActorExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectThrownAtActorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(thrownactor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectThrownAtActorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
