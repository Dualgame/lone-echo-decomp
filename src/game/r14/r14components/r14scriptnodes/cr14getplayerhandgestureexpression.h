#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14GetPlayerHandGestureExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned __int64 gestureselection;
    unsigned __int64 armselection;
    CR14GetPlayerHandGestureExpression();
    void operator()(::NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression) == 16, "sizeof NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression, gestureselection) == 0, "offsetof NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression::gestureselection");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression, armselection) == 8, "offsetof NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression::armselection");
static_assert(sizeof(::NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14GetPlayerHandGestureExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14GetPlayerHandGestureExpression::CR14GetPlayerHandGestureExpression() : gestureselection(11), armselection(2) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14GetPlayerHandGestureExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(gestureselection);
    RAD_INSPECT(armselection);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14GetPlayerHandGestureExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
