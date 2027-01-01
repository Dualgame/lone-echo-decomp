#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ActorHasTagExpression {
public:
    struct SOutput {
    public:
        bool output = false;
        ::NRadEngine::SPad<7> pad;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 tag;
    void operator()(::NRadEngine::NRadGame::CR14ActorHasTagExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ActorHasTagExpression) == 24, "sizeof NRadEngine::NRadGame::CR14ActorHasTagExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorHasTagExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ActorHasTagExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorHasTagExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14ActorHasTagExpression::component");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorHasTagExpression, tag) == 16, "offsetof NRadEngine::NRadGame::CR14ActorHasTagExpression::tag");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ActorHasTagExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14ActorHasTagExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorHasTagExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ActorHasTagExpression::SOutput::output");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ActorHasTagExpression::SOutput, pad) == 1, "offsetof NRadEngine::NRadGame::CR14ActorHasTagExpression::SOutput::pad");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ActorHasTagExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(tag);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ActorHasTagExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
