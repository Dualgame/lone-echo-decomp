#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TrackerConnectedExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned __int64 index;
    CR14TrackerConnectedExpression();
    void operator()(::NRadEngine::NRadGame::CR14TrackerConnectedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerConnectedExpression) == 8, "sizeof NRadEngine::NRadGame::CR14TrackerConnectedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerConnectedExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerConnectedExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TrackerConnectedExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14TrackerConnectedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TrackerConnectedExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14TrackerConnectedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14TrackerConnectedExpression::CR14TrackerConnectedExpression() : index(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerConnectedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TrackerConnectedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
