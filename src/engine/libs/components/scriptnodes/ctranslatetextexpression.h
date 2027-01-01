#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CTranslateTextExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CFixedStringT<64> original;
    template <class T0> int Inspect(T0 &);
    void operator()(::NRadEngine::CTranslateTextExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
};
}
static_assert(sizeof(::NRadEngine::CTranslateTextExpression) == 64, "sizeof NRadEngine::CTranslateTextExpression");
static_assert(offsetof(::NRadEngine::CTranslateTextExpression, original) == 0, "offsetof NRadEngine::CTranslateTextExpression::original");
static_assert(sizeof(::NRadEngine::CTranslateTextExpression::SOutput) == 64, "sizeof NRadEngine::CTranslateTextExpression::SOutput");
static_assert(offsetof(::NRadEngine::CTranslateTextExpression::SOutput, output) == 0, "offsetof NRadEngine::CTranslateTextExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CTranslateTextExpression::Inspect(I &inspector) {
    RAD_INSPECT(original);
    return 0;
}
template <class I> int CTranslateTextExpression::SOutput::Inspect(I &inspector) {
    RAD_INSPECT(output);
    return 0;
}
}
