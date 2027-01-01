#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CTimeSinceDialogueExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::CTimeSinceDialogueExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CTimeSinceDialogueExpression) == 16, "sizeof NRadEngine::CTimeSinceDialogueExpression");
static_assert(offsetof(::NRadEngine::CTimeSinceDialogueExpression, actor) == 0, "offsetof NRadEngine::CTimeSinceDialogueExpression::actor");
static_assert(offsetof(::NRadEngine::CTimeSinceDialogueExpression, component) == 8, "offsetof NRadEngine::CTimeSinceDialogueExpression::component");
static_assert(sizeof(::NRadEngine::CTimeSinceDialogueExpression::SOutput) == 4, "sizeof NRadEngine::CTimeSinceDialogueExpression::SOutput");
static_assert(offsetof(::NRadEngine::CTimeSinceDialogueExpression::SOutput, output) == 0, "offsetof NRadEngine::CTimeSinceDialogueExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CTimeSinceDialogueExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CTimeSinceDialogueExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
