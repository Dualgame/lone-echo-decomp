#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TrackerPositionExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned __int64 index;
    CR14TrackerPositionExpression();
    void operator()(::NRadEngine::NRadGame::CR14TrackerPositionExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerPositionExpression) == 8, "sizeof NRadEngine::NRadGame::CR14TrackerPositionExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerPositionExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerPositionExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerPositionExpression::SOutput) == 12, "sizeof NRadEngine::NRadGame::CR14TrackerPositionExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerPositionExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerPositionExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14TrackerPositionExpression::CR14TrackerPositionExpression() : index(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerPositionExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerPositionExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
