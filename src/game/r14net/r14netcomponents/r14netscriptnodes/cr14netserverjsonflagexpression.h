#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetServerJsonFlagExpression {
public:
    struct SOutput {
    public:
        bool value;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    void operator()(::NRadEngine::NRadGame::CR14NetServerJsonFlagExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServerJsonFlagExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetServerJsonFlagExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetServerJsonFlagExpression, name) == 0, "offsetof NRadEngine::NRadGame::CR14NetServerJsonFlagExpression::name");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetServerJsonFlagExpression::SOutput) == 1, "sizeof NRadEngine::NRadGame::CR14NetServerJsonFlagExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetServerJsonFlagExpression::SOutput, value) == 0, "offsetof NRadEngine::NRadGame::CR14NetServerJsonFlagExpression::SOutput::value");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServerJsonFlagExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetServerJsonFlagExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value);
    return 0;
}
}}
