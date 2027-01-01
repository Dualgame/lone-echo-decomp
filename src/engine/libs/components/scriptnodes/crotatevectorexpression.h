#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CRotateVectorExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector vector;
    ::NRadEngine::C3Vector eulerangles;
    void operator()(::NRadEngine::CRotateVectorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CRotateVectorExpression) == 24, "sizeof NRadEngine::CRotateVectorExpression");
static_assert(offsetof(::NRadEngine::CRotateVectorExpression, vector) == 0, "offsetof NRadEngine::CRotateVectorExpression::vector");
static_assert(offsetof(::NRadEngine::CRotateVectorExpression, eulerangles) == 12, "offsetof NRadEngine::CRotateVectorExpression::eulerangles");
static_assert(sizeof(::NRadEngine::CRotateVectorExpression::SOutput) == 12, "sizeof NRadEngine::CRotateVectorExpression::SOutput");
static_assert(offsetof(::NRadEngine::CRotateVectorExpression::SOutput, output) == 0, "offsetof NRadEngine::CRotateVectorExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CRotateVectorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(vector);
    RAD_INSPECT(eulerangles);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CRotateVectorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
