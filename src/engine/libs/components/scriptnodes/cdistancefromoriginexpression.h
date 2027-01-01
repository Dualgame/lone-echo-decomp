#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CDistanceFromOriginExpression {
public:
    struct SOutput {
    public:
        float output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    CDistanceFromOriginExpression();
    void operator()(::NRadEngine::CDistanceFromOriginExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CDistanceFromOriginExpression) == 8, "sizeof NRadEngine::CDistanceFromOriginExpression");
static_assert(offsetof(::NRadEngine::CDistanceFromOriginExpression, actor) == 0, "offsetof NRadEngine::CDistanceFromOriginExpression::actor");
static_assert(sizeof(::NRadEngine::CDistanceFromOriginExpression::SOutput) == 4, "sizeof NRadEngine::CDistanceFromOriginExpression::SOutput");
static_assert(offsetof(::NRadEngine::CDistanceFromOriginExpression::SOutput, output) == 0, "offsetof NRadEngine::CDistanceFromOriginExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CDistanceFromOriginExpression::CDistanceFromOriginExpression() {}
}
namespace NRadEngine {
template <class I> int CDistanceFromOriginExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CDistanceFromOriginExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}
