#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14PlayerExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C4Vector finalrotation;
        ::NRadEngine::C3Vector finalposition;
        ::NRadEngine::C3Vector velocity;
        ::NRadEngine::C3Vector lefthandposition;
        ::NRadEngine::C3Vector righthandposition;
        bool invulnerable;
        bool lefthandholdingstatic;
        bool righthandholdingstatic;
        ::NRadEngine::SPad<1> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerExpression) == 8, "sizeof NRadEngine::NRadGame::CR14PlayerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput) == 68, "sizeof NRadEngine::NRadGame::CR14PlayerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, finalrotation) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::finalrotation");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, finalposition) == 16, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::finalposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, velocity) == 28, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::velocity");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, lefthandposition) == 40, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::lefthandposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, righthandposition) == 52, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::righthandposition");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, invulnerable) == 64, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::invulnerable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, lefthandholdingstatic) == 65, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::lefthandholdingstatic");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, righthandholdingstatic) == 66, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::righthandholdingstatic");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerExpression::SOutput, pad_) == 67, "offsetof NRadEngine::NRadGame::CR14PlayerExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(finalrotation);
    RAD_INSPECT(finalposition);
    RAD_INSPECT(velocity);
    RAD_INSPECT(lefthandposition);
    RAD_INSPECT(righthandposition);
    RAD_INSPECT(invulnerable);
    RAD_INSPECT(lefthandholdingstatic);
    RAD_INSPECT(righthandholdingstatic);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
