#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CPrintRealExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    float input;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 message;
    CPrintRealExpression();
    void operator()(::NRadEngine::CPrintRealExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CPrintRealExpression) == 16, "sizeof NRadEngine::CPrintRealExpression");
static_assert(offsetof(::NRadEngine::CPrintRealExpression, input) == 0, "offsetof NRadEngine::CPrintRealExpression::input");
static_assert(offsetof(::NRadEngine::CPrintRealExpression, pad_) == 4, "offsetof NRadEngine::CPrintRealExpression::pad_");
static_assert(offsetof(::NRadEngine::CPrintRealExpression, message) == 8, "offsetof NRadEngine::CPrintRealExpression::message");
static_assert(sizeof(::NRadEngine::CPrintRealExpression::SOutput) == 4, "sizeof NRadEngine::CPrintRealExpression::SOutput");
static_assert(offsetof(::NRadEngine::CPrintRealExpression::SOutput, output) == 0, "offsetof NRadEngine::CPrintRealExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CPrintRealExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(input);
    RAD_INSPECT(message);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CPrintRealExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
