#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14DetectedThrownObjectNearActorGamespaceExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14DetectedThrownObjectNearActorGamespaceExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DetectedThrownObjectNearActorGamespaceExpression) == 1, "sizeof NRadEngine::NRadGame::CR14DetectedThrownObjectNearActorGamespaceExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14DetectedThrownObjectNearActorGamespaceExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14DetectedThrownObjectNearActorGamespaceExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DetectedThrownObjectNearActorGamespaceExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14DetectedThrownObjectNearActorGamespaceExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DetectedThrownObjectNearActorGamespaceExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DetectedThrownObjectNearActorGamespaceExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
