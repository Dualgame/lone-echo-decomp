#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14FutureCuttableBodyIsAttachedExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 bodyactor;
    ::NRadEngine::CSymbol64 bodycomponent;
    CR14FutureCuttableBodyIsAttachedExpression();
    void operator()(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression) == 32, "sizeof NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::component");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression, bodyactor) == 16, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::bodyactor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression, bodycomponent) == 24, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::bodycomponent");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FutureCuttableBodyIsAttachedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(bodyactor);
    RAD_INSPECT(bodycomponent);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FutureCuttableBodyIsAttachedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
