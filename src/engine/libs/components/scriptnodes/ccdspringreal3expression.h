#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCDSpringReal3Expression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector out_current;
        ::NRadEngine::C3Vector out_velocity;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C3Vector current;
    ::NRadEngine::C3Vector velocity;
    float smoothtime;
    ::NRadEngine::C3Vector target;
    float deltatime;
    CCDSpringReal3Expression();
    void operator()(::NRadEngine::CCDSpringReal3Expression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCDSpringReal3Expression) == 44, "sizeof NRadEngine::CCDSpringReal3Expression");
static_assert(offsetof(::NRadEngine::CCDSpringReal3Expression, current) == 0, "offsetof NRadEngine::CCDSpringReal3Expression::current");
static_assert(offsetof(::NRadEngine::CCDSpringReal3Expression, velocity) == 12, "offsetof NRadEngine::CCDSpringReal3Expression::velocity");
static_assert(offsetof(::NRadEngine::CCDSpringReal3Expression, smoothtime) == 24, "offsetof NRadEngine::CCDSpringReal3Expression::smoothtime");
static_assert(offsetof(::NRadEngine::CCDSpringReal3Expression, target) == 28, "offsetof NRadEngine::CCDSpringReal3Expression::target");
static_assert(offsetof(::NRadEngine::CCDSpringReal3Expression, deltatime) == 40, "offsetof NRadEngine::CCDSpringReal3Expression::deltatime");
static_assert(sizeof(::NRadEngine::CCDSpringReal3Expression::SOutput) == 24, "sizeof NRadEngine::CCDSpringReal3Expression::SOutput");
static_assert(offsetof(::NRadEngine::CCDSpringReal3Expression::SOutput, out_current) == 0, "offsetof NRadEngine::CCDSpringReal3Expression::SOutput::out_current");
static_assert(offsetof(::NRadEngine::CCDSpringReal3Expression::SOutput, out_velocity) == 12, "offsetof NRadEngine::CCDSpringReal3Expression::SOutput::out_velocity");
namespace NRadEngine {
inline CCDSpringReal3Expression::CCDSpringReal3Expression() {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCDSpringReal3Expression::Inspect(I &inspector) {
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
template <class I> int CCDSpringReal3Expression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(out_current);
    RAD_INSPECT(out_velocity);
    return 0;
}
}
