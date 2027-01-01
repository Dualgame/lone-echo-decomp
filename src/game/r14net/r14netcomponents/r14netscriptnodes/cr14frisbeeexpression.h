#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14FrisbeeExpression {
public:
    struct SOutput {
    public:
        float speed;
        ::NRadEngine::C3Vector positionscored;
        ::NRadEngine::C3Vector spawnposition;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actorname;
    void operator()(::NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FrisbeeExpression) == 8, "sizeof NRadEngine::NRadGame::CR14FrisbeeExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeExpression, actorname) == 0, "offsetof NRadEngine::NRadGame::CR14FrisbeeExpression::actorname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput) == 28, "sizeof NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput, speed) == 0, "offsetof NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput::speed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput, positionscored) == 4, "offsetof NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput::positionscored");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput, spawnposition) == 16, "offsetof NRadEngine::NRadGame::CR14FrisbeeExpression::SOutput::spawnposition");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FrisbeeExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actorname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14FrisbeeExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(speed);
    RAD_INSPECT(positionscored);
    RAD_INSPECT(spawnposition);
    return 0;
}
}}
