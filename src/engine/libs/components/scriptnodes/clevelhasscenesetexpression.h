#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CLevelHasSceneSetExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 levelname;
    ::NRadEngine::CSymbol64 setname;
    CLevelHasSceneSetExpression();
    void operator()(::NRadEngine::CLevelHasSceneSetExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CLevelHasSceneSetExpression) == 16, "sizeof NRadEngine::CLevelHasSceneSetExpression");
static_assert(offsetof(::NRadEngine::CLevelHasSceneSetExpression, levelname) == 0, "offsetof NRadEngine::CLevelHasSceneSetExpression::levelname");
static_assert(offsetof(::NRadEngine::CLevelHasSceneSetExpression, setname) == 8, "offsetof NRadEngine::CLevelHasSceneSetExpression::setname");
static_assert(sizeof(::NRadEngine::CLevelHasSceneSetExpression::SOutput) == 4, "sizeof NRadEngine::CLevelHasSceneSetExpression::SOutput");
static_assert(offsetof(::NRadEngine::CLevelHasSceneSetExpression::SOutput, output) == 0, "offsetof NRadEngine::CLevelHasSceneSetExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CLevelHasSceneSetExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(levelname);
    RAD_INSPECT(setname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CLevelHasSceneSetExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
