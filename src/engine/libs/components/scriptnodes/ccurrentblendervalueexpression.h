#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCurrentBlenderValueExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 blendername;
    void operator()(::NRadEngine::CCurrentBlenderValueExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCurrentBlenderValueExpression) == 24, "sizeof NRadEngine::CCurrentBlenderValueExpression");
static_assert(offsetof(::NRadEngine::CCurrentBlenderValueExpression, actor) == 0, "offsetof NRadEngine::CCurrentBlenderValueExpression::actor");
static_assert(offsetof(::NRadEngine::CCurrentBlenderValueExpression, component) == 8, "offsetof NRadEngine::CCurrentBlenderValueExpression::component");
static_assert(offsetof(::NRadEngine::CCurrentBlenderValueExpression, blendername) == 16, "offsetof NRadEngine::CCurrentBlenderValueExpression::blendername");
static_assert(sizeof(::NRadEngine::CCurrentBlenderValueExpression::SOutput) == 4, "sizeof NRadEngine::CCurrentBlenderValueExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCurrentBlenderValueExpression::SOutput, output) == 0, "offsetof NRadEngine::CCurrentBlenderValueExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCurrentBlenderValueExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(blendername);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CCurrentBlenderValueExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
