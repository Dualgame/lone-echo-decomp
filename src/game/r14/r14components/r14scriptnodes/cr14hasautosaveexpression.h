#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14HasAutoSaveExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    CR14HasAutoSaveExpression();
    void operator()(::NRadEngine::NRadGame::CR14HasAutoSaveExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HasAutoSaveExpression) == 1, "sizeof NRadEngine::NRadGame::CR14HasAutoSaveExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HasAutoSaveExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14HasAutoSaveExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HasAutoSaveExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14HasAutoSaveExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HasAutoSaveExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HasAutoSaveExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
