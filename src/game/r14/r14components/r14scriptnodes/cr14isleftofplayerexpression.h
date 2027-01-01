#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsLeftOfPlayerExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    float angle;
    ::NRadEngine::SPad<4> pad_;
    void operator()(::NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression) == 16, "sizeof NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression, angle) == 8, "offsetof NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::angle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsLeftOfPlayerExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsLeftOfPlayerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(angle);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsLeftOfPlayerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
