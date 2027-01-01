#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCurrentScriptNameExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CCurrentScriptNameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCurrentScriptNameExpression) == 1, "sizeof NRadEngine::CCurrentScriptNameExpression");
static_assert(sizeof(::NRadEngine::CCurrentScriptNameExpression::SOutput) == 8, "sizeof NRadEngine::CCurrentScriptNameExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCurrentScriptNameExpression::SOutput, output) == 0, "offsetof NRadEngine::CCurrentScriptNameExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCurrentScriptNameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
namespace NRadEngine {
template <class I> int CCurrentScriptNameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
