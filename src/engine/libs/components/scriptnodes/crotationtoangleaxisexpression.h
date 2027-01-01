#pragma once

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CRotationToAngleAxisExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector axis;
        float angle;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CQuaternion rotation;
    CRotationToAngleAxisExpression();
    void operator()(::NRadEngine::CRotationToAngleAxisExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CRotationToAngleAxisExpression) == 16, "sizeof NRadEngine::CRotationToAngleAxisExpression");
static_assert(offsetof(::NRadEngine::CRotationToAngleAxisExpression, rotation) == 0, "offsetof NRadEngine::CRotationToAngleAxisExpression::rotation");
static_assert(sizeof(::NRadEngine::CRotationToAngleAxisExpression::SOutput) == 16, "sizeof NRadEngine::CRotationToAngleAxisExpression::SOutput");
static_assert(offsetof(::NRadEngine::CRotationToAngleAxisExpression::SOutput, axis) == 0, "offsetof NRadEngine::CRotationToAngleAxisExpression::SOutput::axis");
static_assert(offsetof(::NRadEngine::CRotationToAngleAxisExpression::SOutput, angle) == 12, "offsetof NRadEngine::CRotationToAngleAxisExpression::SOutput::angle");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CRotationToAngleAxisExpression::CRotationToAngleAxisExpression() {}
}
namespace NRadEngine {
template <class I> int CRotationToAngleAxisExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(rotation);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CRotationToAngleAxisExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(axis);
    RAD_INSPECT(angle);
    return 0;
}
}
