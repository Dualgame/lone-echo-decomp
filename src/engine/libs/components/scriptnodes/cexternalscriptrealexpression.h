#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CExternalScriptRealExpression {
public:
    struct SOutput;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 variablename;
    void operator()(::NRadEngine::CExternalScriptRealExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CExternalScriptRealExpression) == 24, "sizeof NRadEngine::CExternalScriptRealExpression");
static_assert(offsetof(::NRadEngine::CExternalScriptRealExpression, actor) == 0, "offsetof NRadEngine::CExternalScriptRealExpression::actor");
static_assert(offsetof(::NRadEngine::CExternalScriptRealExpression, component) == 8, "offsetof NRadEngine::CExternalScriptRealExpression::component");
static_assert(offsetof(::NRadEngine::CExternalScriptRealExpression, variablename) == 16, "offsetof NRadEngine::CExternalScriptRealExpression::variablename");
struct NRadEngine::CExternalScriptRealExpression::SOutput {
public:
    float output;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::CExternalScriptRealExpression::SOutput) == 4, "sizeof NRadEngine::CExternalScriptRealExpression::SOutput");
static_assert(offsetof(::NRadEngine::CExternalScriptRealExpression::SOutput, output) == 0, "offsetof NRadEngine::CExternalScriptRealExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CExternalScriptRealExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(variablename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CExternalScriptRealExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
