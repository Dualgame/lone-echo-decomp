#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLocalPlayerMatchStatExpression {
public:
    struct SOutput {
    public:
        int intval;
        float realval;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 statname;
    CR14NetLocalPlayerMatchStatExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression, statname) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::statname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::SOutput, intval) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::SOutput::intval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::SOutput, realval) == 4, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerMatchStatExpression::SOutput::realval");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetLocalPlayerMatchStatExpression::CR14NetLocalPlayerMatchStatExpression() : statname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerMatchStatExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(statname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerMatchStatExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(intval);
    RAD_INSPECT(realval);
    return 0;
}
}}
