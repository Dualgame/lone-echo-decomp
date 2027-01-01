#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CPrintFlagExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    bool input;
    ::NRadEngine::SPad<7> pad_;
    ::NRadEngine::CSymbol64 message;
    void operator()(::NRadEngine::CPrintFlagExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CPrintFlagExpression) == 16, "sizeof NRadEngine::CPrintFlagExpression");
static_assert(offsetof(::NRadEngine::CPrintFlagExpression, input) == 0, "offsetof NRadEngine::CPrintFlagExpression::input");
static_assert(offsetof(::NRadEngine::CPrintFlagExpression, pad_) == 1, "offsetof NRadEngine::CPrintFlagExpression::pad_");
static_assert(offsetof(::NRadEngine::CPrintFlagExpression, message) == 8, "offsetof NRadEngine::CPrintFlagExpression::message");
static_assert(sizeof(::NRadEngine::CPrintFlagExpression::SOutput) == 1, "sizeof NRadEngine::CPrintFlagExpression::SOutput");
static_assert(offsetof(::NRadEngine::CPrintFlagExpression::SOutput, output) == 0, "offsetof NRadEngine::CPrintFlagExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CPrintFlagExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(input);
    RAD_INSPECT(message);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CPrintFlagExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
