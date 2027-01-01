#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIsBelowExpression {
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
    CIsBelowExpression();
    void operator()(::NRadEngine::CIsBelowExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIsBelowExpression) == 56, "sizeof NRadEngine::CIsBelowExpression");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, actor) == 0, "offsetof NRadEngine::CIsBelowExpression::actor");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, component) == 8, "offsetof NRadEngine::CIsBelowExpression::component");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, jointname) == 16, "offsetof NRadEngine::CIsBelowExpression::jointname");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, targetactor) == 24, "offsetof NRadEngine::CIsBelowExpression::targetactor");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, targetcomponent) == 32, "offsetof NRadEngine::CIsBelowExpression::targetcomponent");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, targetjointname) == 40, "offsetof NRadEngine::CIsBelowExpression::targetjointname");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, angle) == 48, "offsetof NRadEngine::CIsBelowExpression::angle");
static_assert(offsetof(::NRadEngine::CIsBelowExpression, pad_) == 52, "offsetof NRadEngine::CIsBelowExpression::pad_");
static_assert(sizeof(::NRadEngine::CIsBelowExpression::SOutput) == 4, "sizeof NRadEngine::CIsBelowExpression::SOutput");
static_assert(offsetof(::NRadEngine::CIsBelowExpression::SOutput, output) == 0, "offsetof NRadEngine::CIsBelowExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CIsBelowExpression::CIsBelowExpression() : actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol), jointname(::NRadEngine::kEmptySymbol), targetactor(::NRadEngine::kEmptySymbol), targetcomponent(::NRadEngine::kEmptySymbol), targetjointname(::NRadEngine::kEmptySymbol), angle(0.0f) {}
}
namespace NRadEngine {
template <class I> int CIsBelowExpression::Inspect(I &inspector) {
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
template <class I> int CIsBelowExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
