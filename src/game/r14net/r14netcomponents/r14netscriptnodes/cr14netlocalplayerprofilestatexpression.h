#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLocalPlayerProfileStatExpression {
public:
    struct SOutput {
    public:
        int intval;
        float realval;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 statname;
    CR14NetLocalPlayerProfileStatExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression, statname) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::statname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::SOutput, intval) == 0, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::SOutput::intval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::SOutput, realval) == 4, "offsetof NRadEngine::NRadGame::CR14NetLocalPlayerProfileStatExpression::SOutput::realval");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetLocalPlayerProfileStatExpression::CR14NetLocalPlayerProfileStatExpression() : statname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerProfileStatExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(statname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetLocalPlayerProfileStatExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(intval);
    RAD_INSPECT(realval);
    return 0;
}
}}
