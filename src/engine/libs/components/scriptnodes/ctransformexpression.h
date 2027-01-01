#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CTransformExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector position = ::NRadEngine::C3Vector::zero;
        ::NRadEngine::C4Vector rotation = ::NRadEngine::C4Vector::zero;
        ::NRadEngine::C3Vector scale = ::NRadEngine::C3Vector::one;
        ::NRadEngine::C3Vector right = ::NRadEngine::C3Vector::unitx;
        ::NRadEngine::C3Vector up = ::NRadEngine::C3Vector::unity;
        ::NRadEngine::C3Vector forward = ::NRadEngine::C3Vector::unitz;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    unsigned int space = 2;
    ::NRadEngine::SPad<4> pad;
    void operator()(::NRadEngine::CTransformExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CTransformExpression) == 24, "sizeof NRadEngine::CTransformExpression");
static_assert(offsetof(::NRadEngine::CTransformExpression, actor) == 0, "offsetof NRadEngine::CTransformExpression::actor");
static_assert(offsetof(::NRadEngine::CTransformExpression, component) == 8, "offsetof NRadEngine::CTransformExpression::component");
static_assert(offsetof(::NRadEngine::CTransformExpression, space) == 16, "offsetof NRadEngine::CTransformExpression::space");
static_assert(offsetof(::NRadEngine::CTransformExpression, pad) == 20, "offsetof NRadEngine::CTransformExpression::pad");
static_assert(sizeof(::NRadEngine::CTransformExpression::SOutput) == 76, "sizeof NRadEngine::CTransformExpression::SOutput");
static_assert(offsetof(::NRadEngine::CTransformExpression::SOutput, position) == 0, "offsetof NRadEngine::CTransformExpression::SOutput::position");
static_assert(offsetof(::NRadEngine::CTransformExpression::SOutput, rotation) == 12, "offsetof NRadEngine::CTransformExpression::SOutput::rotation");
static_assert(offsetof(::NRadEngine::CTransformExpression::SOutput, scale) == 28, "offsetof NRadEngine::CTransformExpression::SOutput::scale");
static_assert(offsetof(::NRadEngine::CTransformExpression::SOutput, right) == 40, "offsetof NRadEngine::CTransformExpression::SOutput::right");
static_assert(offsetof(::NRadEngine::CTransformExpression::SOutput, up) == 52, "offsetof NRadEngine::CTransformExpression::SOutput::up");
static_assert(offsetof(::NRadEngine::CTransformExpression::SOutput, forward) == 64, "offsetof NRadEngine::CTransformExpression::SOutput::forward");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CTransformExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(space);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CTransformExpression::SOutput::Inspect(I &inspector) {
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
