#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CIsBehindExpression {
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
    CIsBehindExpression();
    void operator()(::NRadEngine::CIsBehindExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CIsBehindExpression) == 56, "sizeof NRadEngine::CIsBehindExpression");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, actor) == 0, "offsetof NRadEngine::CIsBehindExpression::actor");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, component) == 8, "offsetof NRadEngine::CIsBehindExpression::component");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, jointname) == 16, "offsetof NRadEngine::CIsBehindExpression::jointname");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, targetactor) == 24, "offsetof NRadEngine::CIsBehindExpression::targetactor");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, targetcomponent) == 32, "offsetof NRadEngine::CIsBehindExpression::targetcomponent");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, targetjointname) == 40, "offsetof NRadEngine::CIsBehindExpression::targetjointname");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, angle) == 48, "offsetof NRadEngine::CIsBehindExpression::angle");
static_assert(offsetof(::NRadEngine::CIsBehindExpression, pad_) == 52, "offsetof NRadEngine::CIsBehindExpression::pad_");
static_assert(sizeof(::NRadEngine::CIsBehindExpression::SOutput) == 4, "sizeof NRadEngine::CIsBehindExpression::SOutput");
static_assert(offsetof(::NRadEngine::CIsBehindExpression::SOutput, output) == 0, "offsetof NRadEngine::CIsBehindExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CIsBehindExpression::CIsBehindExpression() : actor(::NRadEngine::kEmptySymbol), component(::NRadEngine::kEmptySymbol), jointname(::NRadEngine::kEmptySymbol), targetactor(::NRadEngine::kEmptySymbol), targetcomponent(::NRadEngine::kEmptySymbol), targetjointname(::NRadEngine::kEmptySymbol), angle(0.0f) {}
}
namespace NRadEngine {
template <class I> int CIsBehindExpression::Inspect(I &inspector) {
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
template <class I> int CIsBehindExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
