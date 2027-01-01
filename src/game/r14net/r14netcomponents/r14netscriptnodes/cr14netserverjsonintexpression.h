#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetServerJsonIntExpression {
public:
    struct SOutput {
    public:
        unsigned __int64 value;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    void operator()(::NRadEngine::NRadGame::CR14NetServerJsonIntExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServerJsonIntExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetServerJsonIntExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetServerJsonIntExpression, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetServerJsonIntExpression::name");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServerJsonIntExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetServerJsonIntExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetServerJsonIntExpression::SOutput, value) == 0, "offsetof NRadEngine::NRadGame::CR14NetServerJsonIntExpression::SOutput::value");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServerJsonIntExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServerJsonIntExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value);
    return 0;
}
}}
