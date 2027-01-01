#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsBelowPlayerExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    float angle;
    ::NRadEngine::SPad<4> pad_;
    void operator()(::NRadEngine::NRadGame::CR14IsBelowPlayerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsBelowPlayerExpression) == 16, "sizeof NRadEngine::NRadGame::CR14IsBelowPlayerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsBelowPlayerExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14IsBelowPlayerExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsBelowPlayerExpression, angle) == 8, "offsetof NRadEngine::NRadGame::CR14IsBelowPlayerExpression::angle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsBelowPlayerExpression, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14IsBelowPlayerExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsBelowPlayerExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsBelowPlayerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsBelowPlayerExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsBelowPlayerExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsBelowPlayerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(angle);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsBelowPlayerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
