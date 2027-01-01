#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CModelLocalBoundingBoxExpression {
public:
    struct SOutput {
    public:
        float width = 0.0f;
        float height = 0.0f;
        float depth = 0.0f;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::CModelLocalBoundingBoxExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CModelLocalBoundingBoxExpression) == 16, "sizeof NRadEngine::CModelLocalBoundingBoxExpression");
static_assert(offsetof(::NRadEngine::CModelLocalBoundingBoxExpression, actor) == 0, "offsetof NRadEngine::CModelLocalBoundingBoxExpression::actor");
static_assert(offsetof(::NRadEngine::CModelLocalBoundingBoxExpression, component) == 8, "offsetof NRadEngine::CModelLocalBoundingBoxExpression::component");
static_assert(sizeof(::NRadEngine::CModelLocalBoundingBoxExpression::SOutput) == 12, "sizeof NRadEngine::CModelLocalBoundingBoxExpression::SOutput");
static_assert(offsetof(::NRadEngine::CModelLocalBoundingBoxExpression::SOutput, width) == 0, "offsetof NRadEngine::CModelLocalBoundingBoxExpression::SOutput::width");
static_assert(offsetof(::NRadEngine::CModelLocalBoundingBoxExpression::SOutput, height) == 4, "offsetof NRadEngine::CModelLocalBoundingBoxExpression::SOutput::height");
static_assert(offsetof(::NRadEngine::CModelLocalBoundingBoxExpression::SOutput, depth) == 8, "offsetof NRadEngine::CModelLocalBoundingBoxExpression::SOutput::depth");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CModelLocalBoundingBoxExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CModelLocalBoundingBoxExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(width);
    RAD_INSPECT(height);
    RAD_INSPECT(depth);
    return 0;
}
}
