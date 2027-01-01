#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
struct SR14CurrentRadiationExpression {
public:
    struct SOutput;
    ::NRadEngine::CSymbol64 actor;
    void operator()(::NRadEngine::NRadGame::SR14CurrentRadiationExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CurrentRadiationExpression) == 8, "sizeof NRadEngine::NRadGame::SR14CurrentRadiationExpression");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CurrentRadiationExpression, actor) == 0, "offsetof NRadEngine::NRadGame::SR14CurrentRadiationExpression::actor");
struct NRadEngine::NRadGame::SR14CurrentRadiationExpression::SOutput {
public:
    float output;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CurrentRadiationExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::SR14CurrentRadiationExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CurrentRadiationExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::SR14CurrentRadiationExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CurrentRadiationExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CurrentRadiationExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
