#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActiveCheckpointExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    CActiveCheckpointExpression();
    void operator()(::NRadEngine::CActiveCheckpointExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CActiveCheckpointExpression) == 1, "sizeof NRadEngine::CActiveCheckpointExpression");
static_assert(sizeof(::NRadEngine::CActiveCheckpointExpression::SOutput) == 8, "sizeof NRadEngine::CActiveCheckpointExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActiveCheckpointExpression::SOutput, output) == 0, "offsetof NRadEngine::CActiveCheckpointExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActiveCheckpointExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CActiveCheckpointExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
