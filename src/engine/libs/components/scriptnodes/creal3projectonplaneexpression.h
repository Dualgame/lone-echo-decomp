#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CReal3ProjectOnPlaneExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector vector;
    ::NRadEngine::C3Vector normal;
    void operator()(::NRadEngine::CReal3ProjectOnPlaneExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CReal3ProjectOnPlaneExpression) == 24, "sizeof NRadEngine::CReal3ProjectOnPlaneExpression");
static_assert(offsetof(::NRadEngine::CReal3ProjectOnPlaneExpression, vector) == 0, "offsetof NRadEngine::CReal3ProjectOnPlaneExpression::vector");
static_assert(offsetof(::NRadEngine::CReal3ProjectOnPlaneExpression, normal) == 12, "offsetof NRadEngine::CReal3ProjectOnPlaneExpression::normal");
static_assert(sizeof(::NRadEngine::CReal3ProjectOnPlaneExpression::SOutput) == 12, "sizeof NRadEngine::CReal3ProjectOnPlaneExpression::SOutput");
static_assert(offsetof(::NRadEngine::CReal3ProjectOnPlaneExpression::SOutput, output) == 0, "offsetof NRadEngine::CReal3ProjectOnPlaneExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CReal3ProjectOnPlaneExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(vector);
    RAD_INSPECT(normal);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CReal3ProjectOnPlaneExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
