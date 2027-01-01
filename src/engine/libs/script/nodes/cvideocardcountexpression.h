#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CVideoCardCountExpression {
public:
    struct SOutput {
    public:
        unsigned __int64 output;
        template <class T0> int Inspect(T0 &);
    };
    CVideoCardCountExpression();
    void operator()(::NRadEngine::CVideoCardCountExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CVideoCardCountExpression) == 1, "sizeof NRadEngine::CVideoCardCountExpression");
static_assert(sizeof(::NRadEngine::CVideoCardCountExpression::SOutput) == 8, "sizeof NRadEngine::CVideoCardCountExpression::SOutput");
static_assert(offsetof(::NRadEngine::CVideoCardCountExpression::SOutput, output) == 0, "offsetof NRadEngine::CVideoCardCountExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CVideoCardCountExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CVideoCardCountExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
