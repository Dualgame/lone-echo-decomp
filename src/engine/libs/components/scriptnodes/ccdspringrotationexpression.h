#pragma once

#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCDSpringRotationExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CQuaternion out_current;
        ::NRadEngine::CQuaternion out_velocity;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CQuaternion current;
    ::NRadEngine::CQuaternion velocity;
    float smoothtime;
    ::NRadEngine::CQuaternion target;
    float deltatime;
    CCDSpringRotationExpression();
    void operator()(::NRadEngine::CCDSpringRotationExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCDSpringRotationExpression) == 56, "sizeof NRadEngine::CCDSpringRotationExpression");
static_assert(offsetof(::NRadEngine::CCDSpringRotationExpression, current) == 0, "offsetof NRadEngine::CCDSpringRotationExpression::current");
static_assert(offsetof(::NRadEngine::CCDSpringRotationExpression, velocity) == 16, "offsetof NRadEngine::CCDSpringRotationExpression::velocity");
static_assert(offsetof(::NRadEngine::CCDSpringRotationExpression, smoothtime) == 32, "offsetof NRadEngine::CCDSpringRotationExpression::smoothtime");
static_assert(offsetof(::NRadEngine::CCDSpringRotationExpression, target) == 36, "offsetof NRadEngine::CCDSpringRotationExpression::target");
static_assert(offsetof(::NRadEngine::CCDSpringRotationExpression, deltatime) == 52, "offsetof NRadEngine::CCDSpringRotationExpression::deltatime");
static_assert(sizeof(::NRadEngine::CCDSpringRotationExpression::SOutput) == 32, "sizeof NRadEngine::CCDSpringRotationExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCDSpringRotationExpression::SOutput, out_current) == 0, "offsetof NRadEngine::CCDSpringRotationExpression::SOutput::out_current");
static_assert(offsetof(::NRadEngine::CCDSpringRotationExpression::SOutput, out_velocity) == 16, "offsetof NRadEngine::CCDSpringRotationExpression::SOutput::out_velocity");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CCDSpringRotationExpression::CCDSpringRotationExpression() {}
}
namespace NRadEngine {
template <class I> int CCDSpringRotationExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(current);
    RAD_INSPECT(velocity);
    RAD_INSPECT(smoothtime);
    RAD_INSPECT(target);
    RAD_INSPECT(deltatime);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CCDSpringRotationExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(out_current);
    RAD_INSPECT(out_velocity);
    return 0;
}
}
