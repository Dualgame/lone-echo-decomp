#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ButtonInteractExpression {
public:
    struct SOutput {
    public:
        float maxpressdistancepercent;
        float requiredpressdistancepercent;
        float pressvelocity;
        float pressmovement;
        unsigned __int64 pressingarm;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ButtonInteractExpression) == 16, "sizeof NRadEngine::NRadGame::CR14ButtonInteractExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ButtonInteractExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14ButtonInteractExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput) == 24, "sizeof NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput, maxpressdistancepercent) == 0, "offsetof NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput::maxpressdistancepercent");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput, requiredpressdistancepercent) == 4, "offsetof NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput::requiredpressdistancepercent");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput, pressvelocity) == 8, "offsetof NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput::pressvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput, pressmovement) == 12, "offsetof NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput::pressmovement");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput, pressingarm) == 16, "offsetof NRadEngine::NRadGame::CR14ButtonInteractExpression::SOutput::pressingarm");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ButtonInteractExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ButtonInteractExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(maxpressdistancepercent);
    RAD_INSPECT(requiredpressdistancepercent);
    RAD_INSPECT(pressvelocity);
    RAD_INSPECT(pressmovement);
    RAD_INSPECT(pressingarm);
    return 0;
}
}}
