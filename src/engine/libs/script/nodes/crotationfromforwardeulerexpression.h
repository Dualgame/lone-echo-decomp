#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CRotationFromForwardEulerExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector dirvec;
    CRotationFromForwardEulerExpression();
    void operator()(::NRadEngine::CRotationFromForwardEulerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CRotationFromForwardEulerExpression) == 12, "sizeof NRadEngine::CRotationFromForwardEulerExpression");
static_assert(offsetof(::NRadEngine::CRotationFromForwardEulerExpression, dirvec) == 0, "offsetof NRadEngine::CRotationFromForwardEulerExpression::dirvec");
static_assert(sizeof(::NRadEngine::CRotationFromForwardEulerExpression::SOutput) == 12, "sizeof NRadEngine::CRotationFromForwardEulerExpression::SOutput");
static_assert(offsetof(::NRadEngine::CRotationFromForwardEulerExpression::SOutput, value_out) == 0, "offsetof NRadEngine::CRotationFromForwardEulerExpression::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CRotationFromForwardEulerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(dirvec);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CRotationFromForwardEulerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
