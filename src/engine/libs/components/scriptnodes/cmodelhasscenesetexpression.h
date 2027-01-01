#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CModelHasSceneSetExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 setname;
    CModelHasSceneSetExpression();
    void operator()(::NRadEngine::CModelHasSceneSetExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CModelHasSceneSetExpression) == 24, "sizeof NRadEngine::CModelHasSceneSetExpression");
static_assert(offsetof(::NRadEngine::CModelHasSceneSetExpression, actor) == 0, "offsetof NRadEngine::CModelHasSceneSetExpression::actor");
static_assert(offsetof(::NRadEngine::CModelHasSceneSetExpression, component) == 8, "offsetof NRadEngine::CModelHasSceneSetExpression::component");
static_assert(offsetof(::NRadEngine::CModelHasSceneSetExpression, setname) == 16, "offsetof NRadEngine::CModelHasSceneSetExpression::setname");
static_assert(sizeof(::NRadEngine::CModelHasSceneSetExpression::SOutput) == 4, "sizeof NRadEngine::CModelHasSceneSetExpression::SOutput");
static_assert(offsetof(::NRadEngine::CModelHasSceneSetExpression::SOutput, output) == 0, "offsetof NRadEngine::CModelHasSceneSetExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CModelHasSceneSetExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(setname);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CModelHasSceneSetExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
