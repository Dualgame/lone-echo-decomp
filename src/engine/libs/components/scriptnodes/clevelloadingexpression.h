#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CLevelLoadingExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 levelname;
    CLevelLoadingExpression();
    void operator()(::NRadEngine::CLevelLoadingExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CLevelLoadingExpression) == 8, "sizeof NRadEngine::CLevelLoadingExpression");
static_assert(offsetof(::NRadEngine::CLevelLoadingExpression, levelname) == 0, "offsetof NRadEngine::CLevelLoadingExpression::levelname");
static_assert(sizeof(::NRadEngine::CLevelLoadingExpression::SOutput) == 4, "sizeof NRadEngine::CLevelLoadingExpression::SOutput");
static_assert(offsetof(::NRadEngine::CLevelLoadingExpression::SOutput, output) == 0, "offsetof NRadEngine::CLevelLoadingExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CLevelLoadingExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(levelname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CLevelLoadingExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
