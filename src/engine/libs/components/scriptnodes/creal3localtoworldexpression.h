#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CReal3LocalToWorldExpression {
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
    void operator()(::NRadEngine::CReal3LocalToWorldExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CReal3LocalToWorldExpression) == 32, "sizeof NRadEngine::CReal3LocalToWorldExpression");
static_assert(offsetof(::NRadEngine::CReal3LocalToWorldExpression, actor) == 0, "offsetof NRadEngine::CReal3LocalToWorldExpression::actor");
static_assert(offsetof(::NRadEngine::CReal3LocalToWorldExpression, component) == 8, "offsetof NRadEngine::CReal3LocalToWorldExpression::component");
static_assert(offsetof(::NRadEngine::CReal3LocalToWorldExpression, offset) == 16, "offsetof NRadEngine::CReal3LocalToWorldExpression::offset");
static_assert(offsetof(::NRadEngine::CReal3LocalToWorldExpression, pad_) == 28, "offsetof NRadEngine::CReal3LocalToWorldExpression::pad_");
static_assert(sizeof(::NRadEngine::CReal3LocalToWorldExpression::SOutput) == 12, "sizeof NRadEngine::CReal3LocalToWorldExpression::SOutput");
static_assert(offsetof(::NRadEngine::CReal3LocalToWorldExpression::SOutput, output) == 0, "offsetof NRadEngine::CReal3LocalToWorldExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CReal3LocalToWorldExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(offset);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CReal3LocalToWorldExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
