#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TrackerLeveledPositionExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index;
    CR14TrackerLeveledPositionExpression();
    void operator()(::NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression) == 4, "sizeof NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression::SOutput) == 12, "sizeof NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerLeveledPositionExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14TrackerLeveledPositionExpression::CR14TrackerLeveledPositionExpression() : index(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerLeveledPositionExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerLeveledPositionExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
