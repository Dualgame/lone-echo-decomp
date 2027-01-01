#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CExternalScriptFlagExpression {
public:
    struct SOutput;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 variablename;
    void operator()(::NRadEngine::CExternalScriptFlagExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CExternalScriptFlagExpression) == 24, "sizeof NRadEngine::CExternalScriptFlagExpression");
static_assert(offsetof(::NRadEngine::CExternalScriptFlagExpression, actor) == 0, "offsetof NRadEngine::CExternalScriptFlagExpression::actor");
static_assert(offsetof(::NRadEngine::CExternalScriptFlagExpression, component) == 8, "offsetof NRadEngine::CExternalScriptFlagExpression::component");
static_assert(offsetof(::NRadEngine::CExternalScriptFlagExpression, variablename) == 16, "offsetof NRadEngine::CExternalScriptFlagExpression::variablename");
struct NRadEngine::CExternalScriptFlagExpression::SOutput {
public:
    bool output;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::CExternalScriptFlagExpression::SOutput) == 1, "sizeof NRadEngine::CExternalScriptFlagExpression::SOutput");
static_assert(offsetof(::NRadEngine::CExternalScriptFlagExpression::SOutput, output) == 0, "offsetof NRadEngine::CExternalScriptFlagExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CExternalScriptFlagExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(variablename);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CExternalScriptFlagExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
