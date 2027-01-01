#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLocalPlayerPrevProfileStatExpression {
public:
    struct SOutput {
    public:
        int intval;
        float realval;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 statname;
    CR14NetLocalPlayerPrevProfileStatExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression, statname) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::statname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::SOutput, intval) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::SOutput::intval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::SOutput, realval) == 4, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerPrevProfileStatExpression::SOutput::realval");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetLocalPlayerPrevProfileStatExpression::CR14NetLocalPlayerPrevProfileStatExpression() : statname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerPrevProfileStatExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(statname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerPrevProfileStatExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(intval);
    RAD_INSPECT(realval);
    return 0;
}
}}
