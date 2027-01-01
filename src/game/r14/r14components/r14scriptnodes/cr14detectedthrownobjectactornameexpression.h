#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14DetectedThrownObjectActorNameExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14DetectedThrownObjectActorNameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DetectedThrownObjectActorNameExpression) == 1, "sizeof NRadEngine::NRadGame::CR14DetectedThrownObjectActorNameExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14DetectedThrownObjectActorNameExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14DetectedThrownObjectActorNameExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DetectedThrownObjectActorNameExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14DetectedThrownObjectActorNameExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DetectedThrownObjectActorNameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DetectedThrownObjectActorNameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
