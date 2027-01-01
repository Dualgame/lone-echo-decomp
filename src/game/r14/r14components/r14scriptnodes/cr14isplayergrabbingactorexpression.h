#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsPlayerGrabbingActorExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    int arm;
    ::NRadEngine::SPad<4> pad_;
    void operator()(::NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression) == 16, "sizeof NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression, arm) == 8, "offsetof NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::arm");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression, pad_) == 12, "offsetof NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsPlayerGrabbingActorExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsPlayerGrabbingActorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(arm);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsPlayerGrabbingActorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
