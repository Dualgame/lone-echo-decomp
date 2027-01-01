#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ObjectThrownNearActorExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 thrownactor;
    void operator()(::NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression) == 16, "sizeof NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression, thrownactor) == 8, "offsetof NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression::thrownactor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectThrownNearActorExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectThrownNearActorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(thrownactor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectThrownNearActorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
