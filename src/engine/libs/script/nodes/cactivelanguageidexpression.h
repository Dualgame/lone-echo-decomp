#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActiveLanguageIDExpression {
public:
    struct SOutput {
    public:
        unsigned __int64 output;
        template <class T0> int Inspect(T0 &);
    };
    template <class T0> int Inspect(T0 &);
    CActiveLanguageIDExpression();
    void operator()(::NRadEngine::CActiveLanguageIDExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
};
}
static_assert(sizeof(::NRadEngine::CActiveLanguageIDExpression) == 1, "sizeof NRadEngine::CActiveLanguageIDExpression");
static_assert(sizeof(::NRadEngine::CActiveLanguageIDExpression::SOutput) == 8, "sizeof NRadEngine::CActiveLanguageIDExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActiveLanguageIDExpression::SOutput, output) == 0, "offsetof NRadEngine::CActiveLanguageIDExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActiveLanguageIDExpression::Inspect(I &inspector) {
    return 0;
}
template <class I> int CActiveLanguageIDExpression::SOutput::Inspect(I &inspector) {
    RAD_INSPECT(output);
    return 0;
}
}
