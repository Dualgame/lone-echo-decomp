#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14DistanceToPlayerExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::NRadGame::CR14DistanceToPlayerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DistanceToPlayerExpression) == 8, "sizeof NRadEngine::NRadGame::CR14DistanceToPlayerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DistanceToPlayerExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14DistanceToPlayerExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14DistanceToPlayerExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14DistanceToPlayerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DistanceToPlayerExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14DistanceToPlayerExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DistanceToPlayerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DistanceToPlayerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
