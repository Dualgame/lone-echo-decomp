#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CReal3WorldToLocalExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::C3Vector output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::SPad<4> pad_;
    void operator()(::NRadEngine::CReal3WorldToLocalExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CReal3WorldToLocalExpression) == 32, "sizeof NRadEngine::CReal3WorldToLocalExpression");
static_assert(offsetof(::NRadEngine::CReal3WorldToLocalExpression, actor) == 0, "offsetof NRadEngine::CReal3WorldToLocalExpression::actor");
static_assert(offsetof(::NRadEngine::CReal3WorldToLocalExpression, component) == 8, "offsetof NRadEngine::CReal3WorldToLocalExpression::component");
static_assert(offsetof(::NRadEngine::CReal3WorldToLocalExpression, offset) == 16, "offsetof NRadEngine::CReal3WorldToLocalExpression::offset");
static_assert(offsetof(::NRadEngine::CReal3WorldToLocalExpression, pad_) == 28, "offsetof NRadEngine::CReal3WorldToLocalExpression::pad_");
static_assert(sizeof(::NRadEngine::CReal3WorldToLocalExpression::SOutput) == 12, "sizeof NRadEngine::CReal3WorldToLocalExpression::SOutput");
static_assert(offsetof(::NRadEngine::CReal3WorldToLocalExpression::SOutput, output) == 0, "offsetof NRadEngine::CReal3WorldToLocalExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CReal3WorldToLocalExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(offset);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CReal3WorldToLocalExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
