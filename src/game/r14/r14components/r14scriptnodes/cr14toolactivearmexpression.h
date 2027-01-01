#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ToolActiveArmExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    CR14ToolActiveArmExpression();
    void operator()(::NRadEngine::NRadGame::CR14ToolActiveArmExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolActiveArmExpression) == 16, "sizeof NRadEngine::NRadGame::CR14ToolActiveArmExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolActiveArmExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ToolActiveArmExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolActiveArmExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14ToolActiveArmExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolActiveArmExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14ToolActiveArmExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolActiveArmExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ToolActiveArmExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14ToolActiveArmExpression::CR14ToolActiveArmExpression() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ToolActiveArmExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ToolActiveArmExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
