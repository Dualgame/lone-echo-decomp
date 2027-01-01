#pragma once

#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ObjectCollidedWithActorExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CSymbol64 thrownactor = ::NRadEngine::kEmptySymbol;
    bool thrownonly = true;
    bool usedynamics = true;
    bool usestatics = false;
    ::NRadEngine::SPad<5> pad_;
    void operator()(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression) == 24, "sizeof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression, thrownactor) == 8, "offsetof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::thrownactor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression, thrownonly) == 16, "offsetof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::thrownonly");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression, usedynamics) == 17, "offsetof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::usedynamics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression, usestatics) == 18, "offsetof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::usestatics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression, pad_) == 19, "offsetof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ObjectCollidedWithActorExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectCollidedWithActorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(thrownactor);
    RAD_INSPECT(thrownonly);
    RAD_INSPECT(usedynamics);
    RAD_INSPECT(usestatics);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ObjectCollidedWithActorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
