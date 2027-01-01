#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CActorInEventExpression {
public:
    struct SOutput {
    public:
        bool output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 eventactor;
    ::NRadEngine::CSymbol64 eventcomponent;
    void operator()(::NRadEngine::CActorInEventExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CActorInEventExpression) == 24, "sizeof NRadEngine::CActorInEventExpression");
static_assert(offsetof(::NRadEngine::CActorInEventExpression, actor) == 0, "offsetof NRadEngine::CActorInEventExpression::actor");
static_assert(offsetof(::NRadEngine::CActorInEventExpression, eventactor) == 8, "offsetof NRadEngine::CActorInEventExpression::eventactor");
static_assert(offsetof(::NRadEngine::CActorInEventExpression, eventcomponent) == 16, "offsetof NRadEngine::CActorInEventExpression::eventcomponent");
static_assert(sizeof(::NRadEngine::CActorInEventExpression::SOutput) == 1, "sizeof NRadEngine::CActorInEventExpression::SOutput");
static_assert(offsetof(::NRadEngine::CActorInEventExpression::SOutput, output) == 0, "offsetof NRadEngine::CActorInEventExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CActorInEventExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(eventactor);
    RAD_INSPECT(eventcomponent);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CActorInEventExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
