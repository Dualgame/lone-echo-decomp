#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CSinExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    float input;
    bool indegrees;
    ::NRadEngine::SPad<3> pad;
    CSinExpression();
    void operator()(::NRadEngine::CSinExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CSinExpression) == 8, "sizeof NRadEngine::CSinExpression");
static_assert(offsetof(::NRadEngine::CSinExpression, input) == 0, "offsetof NRadEngine::CSinExpression::input");
static_assert(offsetof(::NRadEngine::CSinExpression, indegrees) == 4, "offsetof NRadEngine::CSinExpression::indegrees");
static_assert(offsetof(::NRadEngine::CSinExpression, pad) == 5, "offsetof NRadEngine::CSinExpression::pad");
static_assert(sizeof(::NRadEngine::CSinExpression::SOutput) == 4, "sizeof NRadEngine::CSinExpression::SOutput");
static_assert(offsetof(::NRadEngine::CSinExpression::SOutput, output) == 0, "offsetof NRadEngine::CSinExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSinExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(input);
    RAD_INSPECT(indegrees);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CSinExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
