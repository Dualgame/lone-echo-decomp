#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CCanvasPositionExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    void operator()(::NRadEngine::CCanvasPositionExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CCanvasPositionExpression) == 16, "sizeof NRadEngine::CCanvasPositionExpression");
static_assert(offsetof(::NRadEngine::CCanvasPositionExpression, actor) == 0, "offsetof NRadEngine::CCanvasPositionExpression::actor");
static_assert(offsetof(::NRadEngine::CCanvasPositionExpression, component) == 8, "offsetof NRadEngine::CCanvasPositionExpression::component");
static_assert(sizeof(::NRadEngine::CCanvasPositionExpression::SOutput) == 12, "sizeof NRadEngine::CCanvasPositionExpression::SOutput");
static_assert(offsetof(::NRadEngine::CCanvasPositionExpression::SOutput, output) == 0, "offsetof NRadEngine::CCanvasPositionExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CCanvasPositionExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CCanvasPositionExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
