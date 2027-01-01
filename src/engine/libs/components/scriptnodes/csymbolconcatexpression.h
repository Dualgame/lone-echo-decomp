#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CSymbolConcatExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 value_out;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 value_l;
    ::NRadEngine::CFixedStringT<64> value_r;
    void operator()(::NRadEngine::CSymbolConcatExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CSymbolConcatExpression) == 72, "sizeof NRadEngine::CSymbolConcatExpression");
static_assert(offsetof(::NRadEngine::CSymbolConcatExpression, value_l) == 0, "offsetof NRadEngine::CSymbolConcatExpression::value_l");
static_assert(offsetof(::NRadEngine::CSymbolConcatExpression, value_r) == 8, "offsetof NRadEngine::CSymbolConcatExpression::value_r");
static_assert(sizeof(::NRadEngine::CSymbolConcatExpression::SOutput) == 8, "sizeof NRadEngine::CSymbolConcatExpression::SOutput");
static_assert(offsetof(::NRadEngine::CSymbolConcatExpression::SOutput, value_out) == 0, "offsetof NRadEngine::CSymbolConcatExpression::SOutput::value_out");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSymbolConcatExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_l);
    RAD_INSPECT(value_r);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CSymbolConcatExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value_out);
    return 0;
}
}
