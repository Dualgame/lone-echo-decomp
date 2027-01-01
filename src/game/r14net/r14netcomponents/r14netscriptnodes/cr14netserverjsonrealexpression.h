#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetServerJsonRealExpression {
public:
    struct SOutput {
    public:
        float value;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    void operator()(::NRadEngine::NRadGame::CR14NetServerJsonRealExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServerJsonRealExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetServerJsonRealExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetServerJsonRealExpression, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetServerJsonRealExpression::name");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServerJsonRealExpression::SOutput) == 4, "sizeof NRadEngine::NRadGame::CR14NetServerJsonRealExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetServerJsonRealExpression::SOutput, value) == 0, "offsetof NRadEngine::NRadGame::CR14NetServerJsonRealExpression::SOutput::value");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServerJsonRealExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServerJsonRealExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value);
    return 0;
}
}}
