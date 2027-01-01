#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CComponentExistsExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 type;
    CComponentExistsExpression();
    void operator()(::NRadEngine::CComponentExistsExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CComponentExistsExpression) == 24, "sizeof NRadEngine::CComponentExistsExpression");
static_assert(offsetof(::NRadEngine::CComponentExistsExpression, actor) == 0, "offsetof NRadEngine::CComponentExistsExpression::actor");
static_assert(offsetof(::NRadEngine::CComponentExistsExpression, component) == 8, "offsetof NRadEngine::CComponentExistsExpression::component");
static_assert(offsetof(::NRadEngine::CComponentExistsExpression, type) == 16, "offsetof NRadEngine::CComponentExistsExpression::type");
static_assert(sizeof(::NRadEngine::CComponentExistsExpression::SOutput) == 1, "sizeof NRadEngine::CComponentExistsExpression::SOutput");
static_assert(offsetof(::NRadEngine::CComponentExistsExpression::SOutput, output) == 0, "offsetof NRadEngine::CComponentExistsExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CComponentExistsExpression::CComponentExistsExpression() {}
}
namespace NRadEngine {
template <class I> int CComponentExistsExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(type);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CComponentExistsExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
