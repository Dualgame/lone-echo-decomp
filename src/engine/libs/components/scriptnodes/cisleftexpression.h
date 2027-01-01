#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIsLeftExpression {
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
    CIsLeftExpression();
    void operator()(::NRadEngine::CIsLeftExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIsLeftExpression) == 56, "sizeof NRadEngine::CIsLeftExpression");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, actor) == 0, "offsetof NRadEngine::CIsLeftExpression::actor");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, component) == 8, "offsetof NRadEngine::CIsLeftExpression::component");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, jointname) == 16, "offsetof NRadEngine::CIsLeftExpression::jointname");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, targetactor) == 24, "offsetof NRadEngine::CIsLeftExpression::targetactor");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, targetcomponent) == 32, "offsetof NRadEngine::CIsLeftExpression::targetcomponent");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, targetjointname) == 40, "offsetof NRadEngine::CIsLeftExpression::targetjointname");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, angle) == 48, "offsetof NRadEngine::CIsLeftExpression::angle");
static_assert(offsetof(::NRadEngine::CIsLeftExpression, pad_) == 52, "offsetof NRadEngine::CIsLeftExpression::pad_");
static_assert(sizeof(::NRadEngine::CIsLeftExpression::SOutput) == 4, "sizeof NRadEngine::CIsLeftExpression::SOutput");
static_assert(offsetof(::NRadEngine::CIsLeftExpression::SOutput, output) == 0, "offsetof NRadEngine::CIsLeftExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CIsLeftExpression::CIsLeftExpression() : actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol), jointname(::NRadEngine::kEmptySymbol), targetactor(::NRadEngine::kEmptySymbol), targetcomponent(::NRadEngine::kEmptySymbol), targetjointname(::NRadEngine::kEmptySymbol), angle(0.0f) {}
}
namespace NRadEngine {
template <class I> int CIsLeftExpression::Inspect(I &inspector) {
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
template <class I> int CIsLeftExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
