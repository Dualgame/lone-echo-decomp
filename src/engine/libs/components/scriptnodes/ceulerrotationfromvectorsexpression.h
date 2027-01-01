#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CEulerRotationFromVectorsExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector base;
    ::NRadEngine::C3Vector goal;
    void operator()(::NRadEngine::CEulerRotationFromVectorsExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CEulerRotationFromVectorsExpression) == 24, "sizeof NRadEngine::CEulerRotationFromVectorsExpression");
static_assert(offsetof(::NRadEngine::CEulerRotationFromVectorsExpression, base) == 0, "offsetof NRadEngine::CEulerRotationFromVectorsExpression::base");
static_assert(offsetof(::NRadEngine::CEulerRotationFromVectorsExpression, goal) == 12, "offsetof NRadEngine::CEulerRotationFromVectorsExpression::goal");
static_assert(sizeof(::NRadEngine::CEulerRotationFromVectorsExpression::SOutput) == 12, "sizeof NRadEngine::CEulerRotationFromVectorsExpression::SOutput");
static_assert(offsetof(::NRadEngine::CEulerRotationFromVectorsExpression::SOutput, output) == 0, "offsetof NRadEngine::CEulerRotationFromVectorsExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CEulerRotationFromVectorsExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(base);
    RAD_INSPECT(goal);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CEulerRotationFromVectorsExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
