#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14PlayerInputEnabledExpression {
public:
    struct SOutput {
    public:
        bool grableft;
        bool grabright;
        bool ironmanleft;
        bool ironmanright;
        bool analogleft;
        bool analogright;
        bool sync;
        bool detach;
        bool bumpers;
        bool boost;
        bool brake;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression) == 8, "sizeof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput) == 11, "sizeof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, grableft) == 0, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::grableft");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, grabright) == 1, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::grabright");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, ironmanleft) == 2, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::ironmanleft");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, ironmanright) == 3, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::ironmanright");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, analogleft) == 4, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::analogleft");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, analogright) == 5, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::analogright");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, sync) == 6, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::sync");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, detach) == 7, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::detach");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, bumpers) == 8, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::bumpers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, boost) == 9, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::boost");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput, brake) == 10, "offsetof NRadEngine::NRadGame::CR14PlayerInputEnabledExpression::SOutput::brake");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerInputEnabledExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
template <class I> int CR14PlayerInputEnabledExpression::SOutput::Inspect(I &inspector) {
    RAD_INSPECT(grableft);
    RAD_INSPECT(grabright);
    RAD_INSPECT(ironmanleft);
    RAD_INSPECT(ironmanright);
    RAD_INSPECT(analogleft);
    RAD_INSPECT(sync);
    RAD_INSPECT(detach);
    RAD_INSPECT(bumpers);
    RAD_INSPECT(boost);
    RAD_INSPECT(brake);
    return 0;
}
}}
