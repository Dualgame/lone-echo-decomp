#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCosExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    float input;
    bool indegrees;
    ::NRadEngine::SPad<3> pad;
    CCosExpression();
    void operator()(::NRadEngine::CCosExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCosExpression) == 8, "sizeof NRadEngine::CCosExpression");
static_assert(offsetof(::NRadEngine::CCosExpression, input) == 0, "offsetof NRadEngine::CCosExpression::input");
static_assert(offsetof(::NRadEngine::CCosExpression, indegrees) == 4, "offsetof NRadEngine::CCosExpression::indegrees");
static_assert(offsetof(::NRadEngine::CCosExpression, pad) == 5, "offsetof NRadEngine::CCosExpression::pad");
static_assert(sizeof(::NRadEngine::CCosExpression::SOutput) == 4, "sizeof NRadEngine::CCosExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCosExpression::SOutput, output) == 0, "offsetof NRadEngine::CCosExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCosExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(input);
    RAD_INSPECT(indegrees);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CCosExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
