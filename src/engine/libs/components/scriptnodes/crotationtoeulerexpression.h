#pragma once

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CRotationToEulerExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector euler;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C4Vector rotation;
    void operator()(::NRadEngine::CRotationToEulerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CRotationToEulerExpression) == 16, "sizeof NRadEngine::CRotationToEulerExpression");
static_assert(offsetof(::NRadEngine::CRotationToEulerExpression, rotation) == 0, "offsetof NRadEngine::CRotationToEulerExpression::rotation");
static_assert(sizeof(::NRadEngine::CRotationToEulerExpression::SOutput) == 12, "sizeof NRadEngine::CRotationToEulerExpression::SOutput");
static_assert(offsetof(::NRadEngine::CRotationToEulerExpression::SOutput, euler) == 0, "offsetof NRadEngine::CRotationToEulerExpression::SOutput::euler");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CRotationToEulerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(rotation);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CRotationToEulerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(euler);
    return 0;
}
}
