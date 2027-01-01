#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14HeadsetMountedExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index;
    CR14HeadsetMountedExpression();
    void operator()(::NRadEngine::NRadGame::CR14HeadsetMountedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadsetMountedExpression) == 4, "sizeof NRadEngine::NRadGame::CR14HeadsetMountedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeadsetMountedExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14HeadsetMountedExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HeadsetMountedExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14HeadsetMountedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HeadsetMountedExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14HeadsetMountedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14HeadsetMountedExpression::CR14HeadsetMountedExpression() : index(0) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeadsetMountedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14HeadsetMountedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
