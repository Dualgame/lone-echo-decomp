#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CLevelLoadedExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 levelname;
    CLevelLoadedExpression();
    void operator()(::NRadEngine::CLevelLoadedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CLevelLoadedExpression) == 8, "sizeof NRadEngine::CLevelLoadedExpression");
static_assert(offsetof(::NRadEngine::CLevelLoadedExpression, levelname) == 0, "offsetof NRadEngine::CLevelLoadedExpression::levelname");
static_assert(sizeof(::NRadEngine::CLevelLoadedExpression::SOutput) == 4, "sizeof NRadEngine::CLevelLoadedExpression::SOutput");
static_assert(offsetof(::NRadEngine::CLevelLoadedExpression::SOutput, output) == 0, "offsetof NRadEngine::CLevelLoadedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CLevelLoadedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(levelname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CLevelLoadedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
