#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CLoadingGameExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CLoadingGameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CLoadingGameExpression) == 1, "sizeof NRadEngine::CLoadingGameExpression");
static_assert(sizeof(::NRadEngine::CLoadingGameExpression::SOutput) == 1, "sizeof NRadEngine::CLoadingGameExpression::SOutput");
static_assert(offsetof(::NRadEngine::CLoadingGameExpression::SOutput, output) == 0, "offsetof NRadEngine::CLoadingGameExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CLoadingGameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CLoadingGameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
