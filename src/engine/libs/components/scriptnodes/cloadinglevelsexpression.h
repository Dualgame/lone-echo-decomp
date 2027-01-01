#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CLoadingLevelsExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CLoadingLevelsExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CLoadingLevelsExpression) == 1, "sizeof NRadEngine::CLoadingLevelsExpression");
static_assert(sizeof(::NRadEngine::CLoadingLevelsExpression::SOutput) == 1, "sizeof NRadEngine::CLoadingLevelsExpression::SOutput");
static_assert(offsetof(::NRadEngine::CLoadingLevelsExpression::SOutput, output) == 0, "offsetof NRadEngine::CLoadingLevelsExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CLoadingLevelsExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CLoadingLevelsExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
