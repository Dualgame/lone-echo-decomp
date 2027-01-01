#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CComponentEnabledExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 type;
    CComponentEnabledExpression();
    void operator()(::NRadEngine::CComponentEnabledExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CComponentEnabledExpression) == 24, "sizeof NRadEngine::CComponentEnabledExpression");
static_assert(offsetof(::NRadEngine::CComponentEnabledExpression, actor) == 0, "offsetof NRadEngine::CComponentEnabledExpression::actor");
static_assert(offsetof(::NRadEngine::CComponentEnabledExpression, component) == 8, "offsetof NRadEngine::CComponentEnabledExpression::component");
static_assert(offsetof(::NRadEngine::CComponentEnabledExpression, type) == 16, "offsetof NRadEngine::CComponentEnabledExpression::type");
static_assert(sizeof(::NRadEngine::CComponentEnabledExpression::SOutput) == 4, "sizeof NRadEngine::CComponentEnabledExpression::SOutput");
static_assert(offsetof(::NRadEngine::CComponentEnabledExpression::SOutput, output) == 0, "offsetof NRadEngine::CComponentEnabledExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CComponentEnabledExpression::CComponentEnabledExpression() {}
}
namespace NRadEngine {
template <class I> int CComponentEnabledExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(type);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CComponentEnabledExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
