#pragma once

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CRotationFromAngleAxisExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CQuaternion rotation;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector axis;
    float angle;
    CRotationFromAngleAxisExpression();
    void operator()(::NRadEngine::CRotationFromAngleAxisExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CRotationFromAngleAxisExpression) == 16, "sizeof NRadEngine::CRotationFromAngleAxisExpression");
static_assert(offsetof(::NRadEngine::CRotationFromAngleAxisExpression, axis) == 0, "offsetof NRadEngine::CRotationFromAngleAxisExpression::axis");
static_assert(offsetof(::NRadEngine::CRotationFromAngleAxisExpression, angle) == 12, "offsetof NRadEngine::CRotationFromAngleAxisExpression::angle");
static_assert(sizeof(::NRadEngine::CRotationFromAngleAxisExpression::SOutput) == 16, "sizeof NRadEngine::CRotationFromAngleAxisExpression::SOutput");
static_assert(offsetof(::NRadEngine::CRotationFromAngleAxisExpression::SOutput, rotation) == 0, "offsetof NRadEngine::CRotationFromAngleAxisExpression::SOutput::rotation");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CRotationFromAngleAxisExpression::CRotationFromAngleAxisExpression() {}
}
namespace NRadEngine {
template <class I> int CRotationFromAngleAxisExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(axis);
    RAD_INSPECT(angle);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CRotationFromAngleAxisExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(rotation);
    return 0;
}
}
