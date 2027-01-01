#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14IsFiringScannerAtActorExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression) == 8, "sizeof NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14IsFiringScannerAtActorExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsFiringScannerAtActorExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14IsFiringScannerAtActorExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
