#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIsActiveCheckpointExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 checkpoint;
    CIsActiveCheckpointExpression();
    void operator()(::NRadEngine::CIsActiveCheckpointExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIsActiveCheckpointExpression) == 8, "sizeof NRadEngine::CIsActiveCheckpointExpression");
static_assert(offsetof(::NRadEngine::CIsActiveCheckpointExpression, checkpoint) == 0, "offsetof NRadEngine::CIsActiveCheckpointExpression::checkpoint");
static_assert(sizeof(::NRadEngine::CIsActiveCheckpointExpression::SOutput) == 4, "sizeof NRadEngine::CIsActiveCheckpointExpression::SOutput");
static_assert(offsetof(::NRadEngine::CIsActiveCheckpointExpression::SOutput, output) == 0, "offsetof NRadEngine::CIsActiveCheckpointExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CIsActiveCheckpointExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(checkpoint);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CIsActiveCheckpointExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
