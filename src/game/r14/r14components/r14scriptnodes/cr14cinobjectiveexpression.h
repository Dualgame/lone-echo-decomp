#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14CinObjectiveExpression {
public:
    struct SOutput {
    public:
        bool playing;
        bool complete;
        bool everplayed;
        bool interrupting;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 objectivename;
    void operator()(::NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CinObjectiveExpression) == 8, "sizeof NRadEngine::NRadGame::CR14CinObjectiveExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CinObjectiveExpression, objectivename) == 0, "offsetof NRadEngine::NRadGame::CR14CinObjectiveExpression::objectivename");
static_assert(sizeof(::NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput, playing) == 0, "offsetof NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput::playing");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput, complete) == 1, "offsetof NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput::complete");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput, everplayed) == 2, "offsetof NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput::everplayed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput, interrupting) == 3, "offsetof NRadEngine::NRadGame::CR14CinObjectiveExpression::SOutput::interrupting");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CinObjectiveExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(objectivename);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14CinObjectiveExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(playing);
    RAD_INSPECT(complete);
    RAD_INSPECT(everplayed);
    RAD_INSPECT(interrupting);
    return 0;
}
}}
