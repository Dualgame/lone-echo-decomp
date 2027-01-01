#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIsForwardExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 jointname;
    ::NRadEngine::CSymbol64 targetactor;
    ::NRadEngine::CSymbol64 targetcomponent;
    ::NRadEngine::CSymbol64 targetjointname;
    float angle;
    ::NRadEngine::SPad<4> pad_;
    CIsForwardExpression();
    void operator()(::NRadEngine::CIsForwardExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIsForwardExpression) == 56, "sizeof NRadEngine::CIsForwardExpression");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, actor) == 0, "offsetof NRadEngine::CIsForwardExpression::actor");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, component) == 8, "offsetof NRadEngine::CIsForwardExpression::component");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, jointname) == 16, "offsetof NRadEngine::CIsForwardExpression::jointname");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, targetactor) == 24, "offsetof NRadEngine::CIsForwardExpression::targetactor");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, targetcomponent) == 32, "offsetof NRadEngine::CIsForwardExpression::targetcomponent");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, targetjointname) == 40, "offsetof NRadEngine::CIsForwardExpression::targetjointname");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, angle) == 48, "offsetof NRadEngine::CIsForwardExpression::angle");
static_assert(offsetof(::NRadEngine::CIsForwardExpression, pad_) == 52, "offsetof NRadEngine::CIsForwardExpression::pad_");
static_assert(sizeof(::NRadEngine::CIsForwardExpression::SOutput) == 4, "sizeof NRadEngine::CIsForwardExpression::SOutput");
static_assert(offsetof(::NRadEngine::CIsForwardExpression::SOutput, output) == 0, "offsetof NRadEngine::CIsForwardExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CIsForwardExpression::CIsForwardExpression() : actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol), jointname(::NRadEngine::kEmptySymbol), targetactor(::NRadEngine::kEmptySymbol), targetcomponent(::NRadEngine::kEmptySymbol), targetjointname(::NRadEngine::kEmptySymbol), angle(0.0f) {}
}
namespace NRadEngine {
template <class I> int CIsForwardExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(jointname);
    RAD_INSPECT(targetactor);
    RAD_INSPECT(targetcomponent);
    RAD_INSPECT(targetjointname);
    RAD_INSPECT(angle);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CIsForwardExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
