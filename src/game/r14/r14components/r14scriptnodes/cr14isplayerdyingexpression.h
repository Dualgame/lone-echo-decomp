#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsPlayerDyingExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14IsPlayerDyingExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsPlayerDyingExpression) == 1, "sizeof NRadEngine::NRadGame::CR14IsPlayerDyingExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsPlayerDyingExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsPlayerDyingExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPlayerDyingExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsPlayerDyingExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsPlayerDyingExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsPlayerDyingExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
