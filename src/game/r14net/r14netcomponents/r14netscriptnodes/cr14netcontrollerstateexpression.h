#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetControllerStateExpression {
public:
    struct SOutput {
    public:
        int output;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 userid;
    void operator()(::NRadEngine::NRadGame::CR14NetControllerStateExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetControllerStateExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetControllerStateExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetControllerStateExpression, userid) == 0, "offsetof NRadEngine::NRadGame::CR14NetControllerStateExpression::userid");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetControllerStateExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetControllerStateExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetControllerStateExpression::SOutput, output) == 0, "offsetof NRadEngine::NRadGame::CR14NetControllerStateExpression::SOutput::output");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetControllerStateExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userid);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetControllerStateExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(output);
    return 0;
}
}}
