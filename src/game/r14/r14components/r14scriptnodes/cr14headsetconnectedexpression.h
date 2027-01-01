#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14HeadsetConnectedExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    CR14HeadsetConnectedExpression();
    void operator()(::NRadEngine::NRadGame::CR14HeadsetConnectedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadsetConnectedExpression) == 1, "sizeof NRadEngine::NRadGame::CR14HeadsetConnectedExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadsetConnectedExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14HeadsetConnectedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeadsetConnectedExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14HeadsetConnectedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14HeadsetConnectedExpression::CR14HeadsetConnectedExpression() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeadsetConnectedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeadsetConnectedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
