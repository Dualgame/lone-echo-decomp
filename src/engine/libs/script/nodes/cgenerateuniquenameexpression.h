#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CGenerateUniqueNameExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 prefix;
    void operator()(::NRadEngine::CGenerateUniqueNameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CGenerateUniqueNameExpression) == 8, "sizeof NRadEngine::CGenerateUniqueNameExpression");
static_assert(offsetof(::NRadEngine::CGenerateUniqueNameExpression, prefix) == 0, "offsetof NRadEngine::CGenerateUniqueNameExpression::prefix");
static_assert(sizeof(::NRadEngine::CGenerateUniqueNameExpression::SOutput) == 8, "sizeof NRadEngine::CGenerateUniqueNameExpression::SOutput");
static_assert(offsetof(::NRadEngine::CGenerateUniqueNameExpression::SOutput, output) == 0, "offsetof NRadEngine::CGenerateUniqueNameExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CGenerateUniqueNameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(prefix);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGenerateUniqueNameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
