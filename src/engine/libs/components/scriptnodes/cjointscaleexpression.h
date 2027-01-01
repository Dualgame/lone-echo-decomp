#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CJointScaleExpression {
public:
    struct SOutput {
    public:
        float x;
        float y;
        float z;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 jointname;
    void operator()(::NRadEngine::CJointScaleExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CJointScaleExpression) == 24, "sizeof NRadEngine::CJointScaleExpression");
static_assert(offsetof(::NRadEngine::CJointScaleExpression, actor) == 0, "offsetof NRadEngine::CJointScaleExpression::actor");
static_assert(offsetof(::NRadEngine::CJointScaleExpression, component) == 8, "offsetof NRadEngine::CJointScaleExpression::component");
static_assert(offsetof(::NRadEngine::CJointScaleExpression, jointname) == 16, "offsetof NRadEngine::CJointScaleExpression::jointname");
static_assert(sizeof(::NRadEngine::CJointScaleExpression::SOutput) == 12, "sizeof NRadEngine::CJointScaleExpression::SOutput");
static_assert(offsetof(::NRadEngine::CJointScaleExpression::SOutput, x) == 0, "offsetof NRadEngine::CJointScaleExpression::SOutput::x");
static_assert(offsetof(::NRadEngine::CJointScaleExpression::SOutput, y) == 4, "offsetof NRadEngine::CJointScaleExpression::SOutput::y");
static_assert(offsetof(::NRadEngine::CJointScaleExpression::SOutput, z) == 8, "offsetof NRadEngine::CJointScaleExpression::SOutput::z");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CJointScaleExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(jointname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CJointScaleExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(x);
    RAD_INSPECT(y);
    RAD_INSPECT(z);
    return 0;
}
}
