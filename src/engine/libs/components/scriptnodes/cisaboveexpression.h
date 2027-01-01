#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIsAboveExpression {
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
    CIsAboveExpression();
    void operator()(::NRadEngine::CIsAboveExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIsAboveExpression) == 56, "sizeof NRadEngine::CIsAboveExpression");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, actor) == 0, "offsetof NRadEngine::CIsAboveExpression::actor");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, component) == 8, "offsetof NRadEngine::CIsAboveExpression::component");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, jointname) == 16, "offsetof NRadEngine::CIsAboveExpression::jointname");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, targetactor) == 24, "offsetof NRadEngine::CIsAboveExpression::targetactor");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, targetcomponent) == 32, "offsetof NRadEngine::CIsAboveExpression::targetcomponent");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, targetjointname) == 40, "offsetof NRadEngine::CIsAboveExpression::targetjointname");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, angle) == 48, "offsetof NRadEngine::CIsAboveExpression::angle");
static_assert(offsetof(::NRadEngine::CIsAboveExpression, pad_) == 52, "offsetof NRadEngine::CIsAboveExpression::pad_");
static_assert(sizeof(::NRadEngine::CIsAboveExpression::SOutput) == 4, "sizeof NRadEngine::CIsAboveExpression::SOutput");
static_assert(offsetof(::NRadEngine::CIsAboveExpression::SOutput, output) == 0, "offsetof NRadEngine::CIsAboveExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CIsAboveExpression::CIsAboveExpression() : actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol), jointname(::NRadEngine::kEmptySymbol), targetactor(::NRadEngine::kEmptySymbol), targetcomponent(::NRadEngine::kEmptySymbol), targetjointname(::NRadEngine::kEmptySymbol), angle(0.0f) {}
}
namespace NRadEngine {
template <class I> int CIsAboveExpression::Inspect(I &inspector) {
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
template <class I> int CIsAboveExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
