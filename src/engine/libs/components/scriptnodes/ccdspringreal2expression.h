#pragma once

#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCDSpringReal2Expression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C2Vector out_current;
        ::NRadEngine::C2Vector out_velocity;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::C2Vector current;
    ::NRadEngine::C2Vector velocity;
    float smoothtime;
    ::NRadEngine::C2Vector target;
    float deltatime;
    CCDSpringReal2Expression();
    void operator()(::NRadEngine::CCDSpringReal2Expression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCDSpringReal2Expression) == 32, "sizeof NRadEngine::CCDSpringReal2Expression");
static_assert(offsetof(::NRadEngine::CCDSpringReal2Expression, current) == 0, "offsetof NRadEngine::CCDSpringReal2Expression::current");
static_assert(offsetof(::NRadEngine::CCDSpringReal2Expression, velocity) == 8, "offsetof NRadEngine::CCDSpringReal2Expression::velocity");
static_assert(offsetof(::NRadEngine::CCDSpringReal2Expression, smoothtime) == 16, "offsetof NRadEngine::CCDSpringReal2Expression::smoothtime");
static_assert(offsetof(::NRadEngine::CCDSpringReal2Expression, target) == 20, "offsetof NRadEngine::CCDSpringReal2Expression::target");
static_assert(offsetof(::NRadEngine::CCDSpringReal2Expression, deltatime) == 28, "offsetof NRadEngine::CCDSpringReal2Expression::deltatime");
static_assert(sizeof(::NRadEngine::CCDSpringReal2Expression::SOutput) == 16, "sizeof NRadEngine::CCDSpringReal2Expression::SOutput");
static_assert(offsetof(::NRadEngine::CCDSpringReal2Expression::SOutput, out_current) == 0, "offsetof NRadEngine::CCDSpringReal2Expression::SOutput::out_current");
static_assert(offsetof(::NRadEngine::CCDSpringReal2Expression::SOutput, out_velocity) == 8, "offsetof NRadEngine::CCDSpringReal2Expression::SOutput::out_velocity");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CCDSpringReal2Expression::CCDSpringReal2Expression() {}
}
namespace NRadEngine {
template <class I> int CCDSpringReal2Expression::Inspect(I &inspector) {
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
template <class I> int CCDSpringReal2Expression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(out_current);
    RAD_INSPECT(out_velocity);
    return 0;
}
}
