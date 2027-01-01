#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIsRightExpression {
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
    CIsRightExpression();
    void operator()(::NRadEngine::CIsRightExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIsRightExpression) == 56, "sizeof NRadEngine::CIsRightExpression");
static_assert(offsetof(::NRadEngine::CIsRightExpression, actor) == 0, "offsetof NRadEngine::CIsRightExpression::actor");
static_assert(offsetof(::NRadEngine::CIsRightExpression, component) == 8, "offsetof NRadEngine::CIsRightExpression::component");
static_assert(offsetof(::NRadEngine::CIsRightExpression, jointname) == 16, "offsetof NRadEngine::CIsRightExpression::jointname");
static_assert(offsetof(::NRadEngine::CIsRightExpression, targetactor) == 24, "offsetof NRadEngine::CIsRightExpression::targetactor");
static_assert(offsetof(::NRadEngine::CIsRightExpression, targetcomponent) == 32, "offsetof NRadEngine::CIsRightExpression::targetcomponent");
static_assert(offsetof(::NRadEngine::CIsRightExpression, targetjointname) == 40, "offsetof NRadEngine::CIsRightExpression::targetjointname");
static_assert(offsetof(::NRadEngine::CIsRightExpression, angle) == 48, "offsetof NRadEngine::CIsRightExpression::angle");
static_assert(offsetof(::NRadEngine::CIsRightExpression, pad_) == 52, "offsetof NRadEngine::CIsRightExpression::pad_");
static_assert(sizeof(::NRadEngine::CIsRightExpression::SOutput) == 4, "sizeof NRadEngine::CIsRightExpression::SOutput");
static_assert(offsetof(::NRadEngine::CIsRightExpression::SOutput, output) == 0, "offsetof NRadEngine::CIsRightExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CIsRightExpression::CIsRightExpression() : actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol), jointname(::NRadEngine::kEmptySymbol), targetactor(::NRadEngine::kEmptySymbol), targetcomponent(::NRadEngine::kEmptySymbol), targetjointname(::NRadEngine::kEmptySymbol), angle(0.0f) {}
}
namespace NRadEngine {
template <class I> int CIsRightExpression::Inspect(I &inspector) {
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
template <class I> int CIsRightExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
