#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsActorTargetOfGestureExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression) == 8, "sizeof NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsActorTargetOfGestureExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsActorTargetOfGestureExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsActorTargetOfGestureExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
