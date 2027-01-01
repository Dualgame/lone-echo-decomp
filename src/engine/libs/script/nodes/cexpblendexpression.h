#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CExpBlendExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    float input;
    bool ascending;
    ::NRadEngine::SPad<3> pad;
    float p;
    float s;
    CExpBlendExpression();
    void operator()(::NRadEngine::CExpBlendExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CExpBlendExpression) == 16, "sizeof NRadEngine::CExpBlendExpression");
static_assert(offsetof(::NRadEngine::CExpBlendExpression, input) == 0, "offsetof NRadEngine::CExpBlendExpression::input");
static_assert(offsetof(::NRadEngine::CExpBlendExpression, ascending) == 4, "offsetof NRadEngine::CExpBlendExpression::ascending");
static_assert(offsetof(::NRadEngine::CExpBlendExpression, pad) == 5, "offsetof NRadEngine::CExpBlendExpression::pad");
static_assert(offsetof(::NRadEngine::CExpBlendExpression, p) == 8, "offsetof NRadEngine::CExpBlendExpression::p");
static_assert(offsetof(::NRadEngine::CExpBlendExpression, s) == 12, "offsetof NRadEngine::CExpBlendExpression::s");
static_assert(sizeof(::NRadEngine::CExpBlendExpression::SOutput) == 4, "sizeof NRadEngine::CExpBlendExpression::SOutput");
static_assert(offsetof(::NRadEngine::CExpBlendExpression::SOutput, output) == 0, "offsetof NRadEngine::CExpBlendExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CExpBlendExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(input);
    RAD_INSPECT(ascending);
    RAD_INSPECT(p);
    RAD_INSPECT(s);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CExpBlendExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
