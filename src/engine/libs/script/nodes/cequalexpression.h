#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CEqualExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    float inputA;
    float inputB;
    CEqualExpression();
    void operator()(::NRadEngine::CEqualExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CEqualExpression) == 8, "sizeof NRadEngine::CEqualExpression");
static_assert(offsetof(::NRadEngine::CEqualExpression, inputA) == 0, "offsetof NRadEngine::CEqualExpression::inputA");
static_assert(offsetof(::NRadEngine::CEqualExpression, inputB) == 4, "offsetof NRadEngine::CEqualExpression::inputB");
static_assert(sizeof(::NRadEngine::CEqualExpression::SOutput) == 4, "sizeof NRadEngine::CEqualExpression::SOutput");
static_assert(offsetof(::NRadEngine::CEqualExpression::SOutput, output) == 0, "offsetof NRadEngine::CEqualExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CEqualExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(inputA);
    RAD_INSPECT(inputB);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CEqualExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
