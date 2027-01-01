#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CExternalScriptSymbolExpression {
public:
    struct SOutput;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 variablename;
    void operator()(::NRadEngine::CExternalScriptSymbolExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CExternalScriptSymbolExpression) == 24, "sizeof NRadEngine::CExternalScriptSymbolExpression");
static_assert(offsetof(::NRadEngine::CExternalScriptSymbolExpression, actor) == 0, "offsetof NRadEngine::CExternalScriptSymbolExpression::actor");
static_assert(offsetof(::NRadEngine::CExternalScriptSymbolExpression, component) == 8, "offsetof NRadEngine::CExternalScriptSymbolExpression::component");
static_assert(offsetof(::NRadEngine::CExternalScriptSymbolExpression, variablename) == 16, "offsetof NRadEngine::CExternalScriptSymbolExpression::variablename");
struct NRadEngine::CExternalScriptSymbolExpression::SOutput {
public:
    ::NRadEngine::CSymbol64 output;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::CExternalScriptSymbolExpression::SOutput) == 8, "sizeof NRadEngine::CExternalScriptSymbolExpression::SOutput");
static_assert(offsetof(::NRadEngine::CExternalScriptSymbolExpression::SOutput, output) == 0, "offsetof NRadEngine::CExternalScriptSymbolExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CExternalScriptSymbolExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(variablename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CExternalScriptSymbolExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
