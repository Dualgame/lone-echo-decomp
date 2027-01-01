#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CJointExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector position = ::NRadEngine::C3Vector::zero;
        ::NRadEngine::C3Vector rotation = ::NRadEngine::C3Vector::zero;
        ::NRadEngine::C3Vector scale = ::NRadEngine::C3Vector::one;
        ::NRadEngine::C3Vector right = ::NRadEngine::C3Vector::unitx;
        ::NRadEngine::C3Vector up = ::NRadEngine::C3Vector::unity;
        ::NRadEngine::C3Vector forward = ::NRadEngine::C3Vector::unitz;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 jointname;
    void operator()(::NRadEngine::CJointExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CJointExpression) == 24, "sizeof NRadEngine::CJointExpression");
static_assert(offsetof(::NRadEngine::CJointExpression, actor) == 0, "offsetof NRadEngine::CJointExpression::actor");
static_assert(offsetof(::NRadEngine::CJointExpression, component) == 8, "offsetof NRadEngine::CJointExpression::component");
static_assert(offsetof(::NRadEngine::CJointExpression, jointname) == 16, "offsetof NRadEngine::CJointExpression::jointname");
static_assert(sizeof(::NRadEngine::CJointExpression::SOutput) == 72, "sizeof NRadEngine::CJointExpression::SOutput");
static_assert(offsetof(::NRadEngine::CJointExpression::SOutput, position) == 0, "offsetof NRadEngine::CJointExpression::SOutput::position");
static_assert(offsetof(::NRadEngine::CJointExpression::SOutput, rotation) == 12, "offsetof NRadEngine::CJointExpression::SOutput::rotation");
static_assert(offsetof(::NRadEngine::CJointExpression::SOutput, scale) == 24, "offsetof NRadEngine::CJointExpression::SOutput::scale");
static_assert(offsetof(::NRadEngine::CJointExpression::SOutput, right) == 36, "offsetof NRadEngine::CJointExpression::SOutput::right");
static_assert(offsetof(::NRadEngine::CJointExpression::SOutput, up) == 48, "offsetof NRadEngine::CJointExpression::SOutput::up");
static_assert(offsetof(::NRadEngine::CJointExpression::SOutput, forward) == 60, "offsetof NRadEngine::CJointExpression::SOutput::forward");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CJointExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(jointname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CJointExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(position);
    RAD_INSPECT(rotation);
    RAD_INSPECT(scale);
    RAD_INSPECT(right);
    RAD_INSPECT(up);
    RAD_INSPECT(forward);
    return 0;
}
}
