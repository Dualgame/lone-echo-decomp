#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCDSpringRealExpression {
public:
    struct SOutput {
    public:
        float out_current;
        float out_velocity;
        template <class T0> int Inspect(T0 &);
    };
    float current;
    float velocity;
    float smoothtime;
    float target;
    float deltatime;
    CCDSpringRealExpression();
    void operator()(::NRadEngine::CCDSpringRealExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCDSpringRealExpression) == 20, "sizeof NRadEngine::CCDSpringRealExpression");
static_assert(offsetof(::NRadEngine::CCDSpringRealExpression, current) == 0, "offsetof NRadEngine::CCDSpringRealExpression::current");
static_assert(offsetof(::NRadEngine::CCDSpringRealExpression, velocity) == 4, "offsetof NRadEngine::CCDSpringRealExpression::velocity");
static_assert(offsetof(::NRadEngine::CCDSpringRealExpression, smoothtime) == 8, "offsetof NRadEngine::CCDSpringRealExpression::smoothtime");
static_assert(offsetof(::NRadEngine::CCDSpringRealExpression, target) == 12, "offsetof NRadEngine::CCDSpringRealExpression::target");
static_assert(offsetof(::NRadEngine::CCDSpringRealExpression, deltatime) == 16, "offsetof NRadEngine::CCDSpringRealExpression::deltatime");
static_assert(sizeof(::NRadEngine::CCDSpringRealExpression::SOutput) == 8, "sizeof NRadEngine::CCDSpringRealExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCDSpringRealExpression::SOutput, out_current) == 0, "offsetof NRadEngine::CCDSpringRealExpression::SOutput::out_current");
static_assert(offsetof(::NRadEngine::CCDSpringRealExpression::SOutput, out_velocity) == 4, "offsetof NRadEngine::CCDSpringRealExpression::SOutput::out_velocity");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CCDSpringRealExpression::CCDSpringRealExpression() {}
}
namespace NRadEngine {
template <class I> int CCDSpringRealExpression::Inspect(I &inspector) {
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
template <class I> int CCDSpringRealExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(out_current);
    RAD_INSPECT(out_velocity);
    return 0;
}
}
