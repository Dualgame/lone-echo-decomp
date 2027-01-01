#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14SaveSlotCountExpression {
public:
    struct SOutput {
    public:
        int numslots;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14SaveSlotCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveSlotCountExpression) == 1, "sizeof NRadEngine::NRadGame::CR14SaveSlotCountExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveSlotCountExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14SaveSlotCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveSlotCountExpression::SOutput, numslots) == 0, "offsetof NRadEngine::NRadGame::CR14SaveSlotCountExpression::SOutput::numslots");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SaveSlotCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14SaveSlotCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(numslots);
    return 0;
}
}}
