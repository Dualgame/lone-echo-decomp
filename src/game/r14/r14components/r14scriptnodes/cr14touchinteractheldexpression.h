#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14TouchInteractHeldExpression {
public:
    struct SOutput {
    public:
        float output;
        bool left;
        bool right;
        ::NRadEngine::SPad<2> pad_;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression) == 16, "sizeof NRadEngine::NRadGame::CR14TouchInteractHeldExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14TouchInteractHeldExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14TouchInteractHeldExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput::output");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput, left) == 4, "offsetof NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput::left");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput, right) == 5, "offsetof NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput::right");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput, pad_) == 6, "offsetof NRadEngine::NRadGame::CR14TouchInteractHeldExpression::SOutput::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TouchInteractHeldExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14TouchInteractHeldExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    RAD_INSPECT(left);
    RAD_INSPECT(right);
    return 0;
}
}}
