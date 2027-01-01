#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPlayerProfileStatExpression {
public:
    struct SOutput {
    public:
        int intval;
        float realval;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 useridsym;
    ::NRadEngine::CSymbol64 statname;
    CR14NetPlayerProfileStatExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression, useridsym) == 0, "offsetof NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::useridsym");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression, statname) == 8, "offsetof NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::statname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::SOutput, intval) == 0, "offsetof NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::SOutput::intval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::SOutput, realval) == 4, "offsetof NRadEngine::NRadGame::CR14NetPlayerProfileStatExpression::SOutput::realval");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetPlayerProfileStatExpression::CR14NetPlayerProfileStatExpression() : useridsym(::NRadEngine::kEmptySymbol), statname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPlayerProfileStatExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(useridsym);
    RAD_INSPECT(statname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPlayerProfileStatExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(intval);
    RAD_INSPECT(realval);
    return 0;
}
}}
