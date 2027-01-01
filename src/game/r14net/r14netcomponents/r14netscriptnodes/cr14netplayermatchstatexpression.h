#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPlayerMatchStatExpression {
public:
    struct SOutput {
    public:
        int intval;
        float realval;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 useridsym;
    ::NRadEngine::CSymbol64 statname;
    CR14NetPlayerMatchStatExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression, useridsym) == 0, "offsetof NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::useridsym");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression, statname) == 8, "offsetof NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::statname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::SOutput, intval) == 0, "offsetof NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::SOutput::intval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::SOutput, realval) == 4, "offsetof NRadEngine::NRadGame::CR14NetPlayerMatchStatExpression::SOutput::realval");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetPlayerMatchStatExpression::CR14NetPlayerMatchStatExpression() : useridsym(::NRadEngine::kEmptySymbol), statname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPlayerMatchStatExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(useridsym);
    RAD_INSPECT(statname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPlayerMatchStatExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(intval);
    RAD_INSPECT(realval);
    return 0;
}
}}
