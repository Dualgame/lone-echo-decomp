#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CSavingGameExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CSavingGameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CSavingGameExpression) == 1, "sizeof NRadEngine::CSavingGameExpression");
static_assert(sizeof(::NRadEngine::CSavingGameExpression::SOutput) == 1, "sizeof NRadEngine::CSavingGameExpression::SOutput");
static_assert(offsetof(::NRadEngine::CSavingGameExpression::SOutput, output) == 0, "offsetof NRadEngine::CSavingGameExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSavingGameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CSavingGameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
