#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CVideoCardNameExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> output;
        template <class T0> int Inspect(T0 &);
    };
    unsigned __int64 adapteridx;
    CVideoCardNameExpression();
    void operator()(::NRadEngine::CVideoCardNameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CVideoCardNameExpression) == 8, "sizeof NRadEngine::CVideoCardNameExpression");
static_assert(offsetof(::NRadEngine::CVideoCardNameExpression, adapteridx) == 0, "offsetof NRadEngine::CVideoCardNameExpression::adapteridx");
static_assert(sizeof(::NRadEngine::CVideoCardNameExpression::SOutput) == 64, "sizeof NRadEngine::CVideoCardNameExpression::SOutput");
static_assert(offsetof(::NRadEngine::CVideoCardNameExpression::SOutput, output) == 0, "offsetof NRadEngine::CVideoCardNameExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CVideoCardNameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(adapteridx);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CVideoCardNameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
