#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CExternalScriptIntegerExpression {
public:
    struct SOutput;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 variablename;
    void operator()(::NRadEngine::CExternalScriptIntegerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CExternalScriptIntegerExpression) == 24, "sizeof NRadEngine::CExternalScriptIntegerExpression");
static_assert(offsetof(::NRadEngine::CExternalScriptIntegerExpression, actor) == 0, "offsetof NRadEngine::CExternalScriptIntegerExpression::actor");
static_assert(offsetof(::NRadEngine::CExternalScriptIntegerExpression, component) == 8, "offsetof NRadEngine::CExternalScriptIntegerExpression::component");
static_assert(offsetof(::NRadEngine::CExternalScriptIntegerExpression, variablename) == 16, "offsetof NRadEngine::CExternalScriptIntegerExpression::variablename");
struct NRadEngine::CExternalScriptIntegerExpression::SOutput {
public:
    int output;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::CExternalScriptIntegerExpression::SOutput) == 4, "sizeof NRadEngine::CExternalScriptIntegerExpression::SOutput");
static_assert(offsetof(::NRadEngine::CExternalScriptIntegerExpression::SOutput, output) == 0, "offsetof NRadEngine::CExternalScriptIntegerExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CExternalScriptIntegerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(variablename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CExternalScriptIntegerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
