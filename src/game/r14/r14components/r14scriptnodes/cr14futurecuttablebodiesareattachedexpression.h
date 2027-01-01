#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14FutureCuttableBodiesAreAttachedExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 body0actor;
    ::NRadEngine::CSymbol64 body0component;
    ::NRadEngine::CSymbol64 body1actor;
    ::NRadEngine::CSymbol64 body1component;
    CR14FutureCuttableBodiesAreAttachedExpression();
    void operator()(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression) == 48, "sizeof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::component");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression, body0actor) == 16, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::body0actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression, body0component) == 24, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::body0component");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression, body1actor) == 32, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::body1actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression, body1component) == 40, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::body1component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FutureCuttableBodiesAreAttachedExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(body0actor);
    RAD_INSPECT(body0component);
    RAD_INSPECT(body1actor);
    RAD_INSPECT(body1component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FutureCuttableBodiesAreAttachedExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
