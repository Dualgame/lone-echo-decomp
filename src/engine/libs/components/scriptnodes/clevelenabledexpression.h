#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CLevelEnabledExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 levelname;
    CLevelEnabledExpression();
    void operator()(::NRadEngine::CLevelEnabledExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CLevelEnabledExpression) == 8, "sizeof NRadEngine::CLevelEnabledExpression");
static_assert(offsetof(::NRadEngine::CLevelEnabledExpression, levelname) == 0, "offsetof NRadEngine::CLevelEnabledExpression::levelname");
static_assert(sizeof(::NRadEngine::CLevelEnabledExpression::SOutput) == 4, "sizeof NRadEngine::CLevelEnabledExpression::SOutput");
static_assert(offsetof(::NRadEngine::CLevelEnabledExpression::SOutput, output) == 0, "offsetof NRadEngine::CLevelEnabledExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CLevelEnabledExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(levelname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CLevelEnabledExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
