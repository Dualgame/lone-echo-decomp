#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14FutureCuttableExpression {
public:
    struct SOutput {
    public:
        bool cancut;
        ::NRadEngine::SPad<3> pad;
        float progress;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableExpression) == 16, "sizeof NRadEngine::NRadGame::CR14FutureCuttableExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14FutureCuttableExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput, cancut) == 0, "offsetof NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput::cancut");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput, pad) == 1, "offsetof NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput, progress) == 4, "offsetof NRadEngine::NRadGame::CR14FutureCuttableExpression::SOutput::progress");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FutureCuttableExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FutureCuttableExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(cancut);
    RAD_INSPECT(progress);
    return 0;
}
}}
