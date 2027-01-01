#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14LevelVisibleExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 level;
    void operator()(::NRadEngine::NRadGame::CR14LevelVisibleExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LevelVisibleExpression) == 8, "sizeof NRadEngine::NRadGame::CR14LevelVisibleExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LevelVisibleExpression, level) == 0, "offsetof NRadEngine::NRadGame::CR14LevelVisibleExpression::level");
static_assert(sizeof(::NRadEngine::NRadGame::CR14LevelVisibleExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14LevelVisibleExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LevelVisibleExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14LevelVisibleExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14LevelVisibleExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(level);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14LevelVisibleExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
