#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14DetectedThrownNearObjectActorNameExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14DetectedThrownNearObjectActorNameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DetectedThrownNearObjectActorNameExpression) == 1, "sizeof NRadEngine::NRadGame::CR14DetectedThrownNearObjectActorNameExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14DetectedThrownNearObjectActorNameExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14DetectedThrownNearObjectActorNameExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DetectedThrownNearObjectActorNameExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14DetectedThrownNearObjectActorNameExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DetectedThrownNearObjectActorNameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DetectedThrownNearObjectActorNameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
