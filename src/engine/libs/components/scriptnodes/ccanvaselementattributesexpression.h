#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCanvasElementAttributesExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C2Vector position;
        ::NRadEngine::C2Vector size;
        ::NRadEngine::C2Vector prefsize;
        ::NRadEngine::C2Vector pivot;
        ::NRadEngine::C4Vector anchor;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 element;
    void operator()(::NRadEngine::CCanvasElementAttributesExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCanvasElementAttributesExpression) == 24, "sizeof NRadEngine::CCanvasElementAttributesExpression");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression, actor) == 0, "offsetof NRadEngine::CCanvasElementAttributesExpression::actor");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression, component) == 8, "offsetof NRadEngine::CCanvasElementAttributesExpression::component");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression, element) == 16, "offsetof NRadEngine::CCanvasElementAttributesExpression::element");
static_assert(sizeof(::NRadEngine::CCanvasElementAttributesExpression::SOutput) == 48, "sizeof NRadEngine::CCanvasElementAttributesExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression::SOutput, position) == 0, "offsetof NRadEngine::CCanvasElementAttributesExpression::SOutput::position");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression::SOutput, size) == 8, "offsetof NRadEngine::CCanvasElementAttributesExpression::SOutput::size");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression::SOutput, prefsize) == 16, "offsetof NRadEngine::CCanvasElementAttributesExpression::SOutput::prefsize");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression::SOutput, pivot) == 24, "offsetof NRadEngine::CCanvasElementAttributesExpression::SOutput::pivot");
static_assert(offsetof(::NRadEngine::CCanvasElementAttributesExpression::SOutput, anchor) == 32, "offsetof NRadEngine::CCanvasElementAttributesExpression::SOutput::anchor");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCanvasElementAttributesExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(element);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CCanvasElementAttributesExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(position);
    RAD_INSPECT(size);
    RAD_INSPECT(prefsize);
    RAD_INSPECT(pivot);
    RAD_INSPECT(anchor);
    return 0;
}
}
