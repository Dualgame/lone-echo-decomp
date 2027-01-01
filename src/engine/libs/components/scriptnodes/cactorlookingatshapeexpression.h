#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActorLookingAtShapeExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 jointname;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 shapename;
    void operator()(::NRadEngine::CActorLookingAtShapeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CActorLookingAtShapeExpression) == 32, "sizeof NRadEngine::CActorLookingAtShapeExpression");
static_assert(offsetof(::NRadEngine::CActorLookingAtShapeExpression, actor) == 0, "offsetof NRadEngine::CActorLookingAtShapeExpression::actor");
static_assert(offsetof(::NRadEngine::CActorLookingAtShapeExpression, jointname) == 8, "offsetof NRadEngine::CActorLookingAtShapeExpression::jointname");
static_assert(offsetof(::NRadEngine::CActorLookingAtShapeExpression, component) == 16, "offsetof NRadEngine::CActorLookingAtShapeExpression::component");
static_assert(offsetof(::NRadEngine::CActorLookingAtShapeExpression, shapename) == 24, "offsetof NRadEngine::CActorLookingAtShapeExpression::shapename");
static_assert(sizeof(::NRadEngine::CActorLookingAtShapeExpression::SOutput) == 4, "sizeof NRadEngine::CActorLookingAtShapeExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActorLookingAtShapeExpression::SOutput, output) == 0, "offsetof NRadEngine::CActorLookingAtShapeExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActorLookingAtShapeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(jointname);
    RAD_INSPECT(component);
    RAD_INSPECT(shapename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CActorLookingAtShapeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
