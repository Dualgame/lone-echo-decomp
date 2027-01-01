#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14ToolActiveExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    CR14ToolActiveExpression();
    void operator()(::NRadEngine::NRadGame::CR14ToolActiveExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolActiveExpression) == 16, "sizeof NRadEngine::NRadGame::CR14ToolActiveExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolActiveExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14ToolActiveExpression::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolActiveExpression, component) == 8, "offsetof NRadEngine::NRadGame::CR14ToolActiveExpression::component");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolActiveExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14ToolActiveExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolActiveExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14ToolActiveExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14ToolActiveExpression::CR14ToolActiveExpression() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ToolActiveExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14ToolActiveExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
