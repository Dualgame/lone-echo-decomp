#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActorEnabledExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::CActorEnabledExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CActorEnabledExpression) == 8, "sizeof NRadEngine::CActorEnabledExpression");
static_assert(offsetof(::NRadEngine::CActorEnabledExpression, actor) == 0, "offsetof NRadEngine::CActorEnabledExpression::actor");
static_assert(sizeof(::NRadEngine::CActorEnabledExpression::SOutput) == 1, "sizeof NRadEngine::CActorEnabledExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActorEnabledExpression::SOutput, output) == 0, "offsetof NRadEngine::CActorEnabledExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActorEnabledExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CActorEnabledExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
