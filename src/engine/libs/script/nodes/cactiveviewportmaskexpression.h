#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActiveViewportMaskExpression {
public:
    struct SOutput {
    public:
        int output;
        template <class T0> int Inspect(T0 &);
    };
    CActiveViewportMaskExpression();
    void operator()(::NRadEngine::CActiveViewportMaskExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CActiveViewportMaskExpression) == 1, "sizeof NRadEngine::CActiveViewportMaskExpression");
static_assert(sizeof(::NRadEngine::CActiveViewportMaskExpression::SOutput) == 4, "sizeof NRadEngine::CActiveViewportMaskExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActiveViewportMaskExpression::SOutput, output) == 0, "offsetof NRadEngine::CActiveViewportMaskExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActiveViewportMaskExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CActiveViewportMaskExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
