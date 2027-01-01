#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TrackerCountExpression {
public:
    struct SOutput {
    public:
        unsigned __int64 total;
        unsigned __int64 connected;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14TrackerCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerCountExpression) == 1, "sizeof NRadEngine::NRadGame::CR14TrackerCountExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerCountExpression::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14TrackerCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerCountExpression::SOutput, total) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerCountExpression::SOutput::total");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerCountExpression::SOutput, connected) == 8, "offsetof NRadEngine::NRadGame::CR14TrackerCountExpression::SOutput::connected");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(total);
    RAD_INSPECT(connected);
    return 0;
}
}}
