#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ActorPointOfCollisionExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 thrownactor;
    void operator()(::NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression) == 16, "sizeof NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression, thrownactor) == 8, "offsetof NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression::thrownactor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression::SOutput) == 12, "sizeof NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ActorPointOfCollisionExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ActorPointOfCollisionExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(thrownactor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ActorPointOfCollisionExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
