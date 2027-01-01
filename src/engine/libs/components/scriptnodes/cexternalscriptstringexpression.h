#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CExternalScriptStringExpression {
public:
    struct SOutput;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 name;
    void operator()(::NRadEngine::CExternalScriptStringExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CExternalScriptStringExpression) == 24, "sizeof NRadEngine::CExternalScriptStringExpression");
static_assert(offsetof(::NRadEngine::CExternalScriptStringExpression, actor) == 0, "offsetof NRadEngine::CExternalScriptStringExpression::actor");
static_assert(offsetof(::NRadEngine::CExternalScriptStringExpression, component) == 8, "offsetof NRadEngine::CExternalScriptStringExpression::component");
static_assert(offsetof(::NRadEngine::CExternalScriptStringExpression, name) == 16, "offsetof NRadEngine::CExternalScriptStringExpression::name");
struct NRadEngine::CExternalScriptStringExpression::SOutput {
public:
    ::NRadEngine::CFixedStringT<64> output;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::CExternalScriptStringExpression::SOutput) == 64, "sizeof NRadEngine::CExternalScriptStringExpression::SOutput");
static_assert(offsetof(::NRadEngine::CExternalScriptStringExpression::SOutput, output) == 0, "offsetof NRadEngine::CExternalScriptStringExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CExternalScriptStringExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(name);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CExternalScriptStringExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
