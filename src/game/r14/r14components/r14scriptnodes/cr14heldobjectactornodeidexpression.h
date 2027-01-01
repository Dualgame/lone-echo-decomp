#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14HeldObjectActorNodeIdExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 actornodeid;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 playeractor;
    unsigned __int64 armidx;
    void operator()(::NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression) == 16, "sizeof NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression, playeractor) == 0, "offsetof NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression::playeractor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression, armidx) == 8, "offsetof NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression::armidx");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression::SOutput, actornodeid) == 0, "offsetof NRadEngine::NRadGame::CR14HeldObjectActorNodeIdExpression::SOutput::actornodeid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeldObjectActorNodeIdExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(playeractor);
    RAD_INSPECT(armidx);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeldObjectActorNodeIdExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actornodeid);
    return 0;
}
}}
