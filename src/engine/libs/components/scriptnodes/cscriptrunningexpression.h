#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CScriptRunningExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::CScriptRunningExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CScriptRunningExpression) == 16, "sizeof NRadEngine::CScriptRunningExpression");
static_assert(offsetof(::NRadEngine::CScriptRunningExpression, actor) == 0, "offsetof NRadEngine::CScriptRunningExpression::actor");
static_assert(offsetof(::NRadEngine::CScriptRunningExpression, component) == 8, "offsetof NRadEngine::CScriptRunningExpression::component");
static_assert(sizeof(::NRadEngine::CScriptRunningExpression::SOutput) == 4, "sizeof NRadEngine::CScriptRunningExpression::SOutput");
static_assert(offsetof(::NRadEngine::CScriptRunningExpression::SOutput, output) == 0, "offsetof NRadEngine::CScriptRunningExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CScriptRunningExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CScriptRunningExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
