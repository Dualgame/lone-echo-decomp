#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14DiscreteDrainPowerExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    CR14DiscreteDrainPowerExpression();
    void operator()(::NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression) == 16, "sizeof NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14DiscreteDrainPowerExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DiscreteDrainPowerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14DiscreteDrainPowerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
