#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetTeamMatchStatExpression {
public:
    struct SOutput {
    public:
        int intval;
        float realval;
        template <class T0> int Inspect(T0 &);
    };
    unsigned __int64 teamid;
    ::NRadEngine::CSymbol64 statname;
    template <class T0> int Inspect(T0 &);
    CR14NetTeamMatchStatExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeamMatchStatExpression) == 16, "sizeof NRadEngine::NRadGame::CR14NetTeamMatchStatExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamMatchStatExpression, teamid) == 0, "offsetof NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::teamid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamMatchStatExpression, statname) == 8, "offsetof NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::statname");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::SOutput) == 8, "sizeof NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::SOutput, intval) == 0, "offsetof NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::SOutput::intval");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::SOutput, realval) == 4, "offsetof NRadEngine::NRadGame::CR14NetTeamMatchStatExpression::SOutput::realval");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetTeamMatchStatExpression::CR14NetTeamMatchStatExpression() : teamid((unsigned __int64)-1), statname(kEmptySymbol) {}
template <class I> int CR14NetTeamMatchStatExpression::Inspect(I &inspector) {
    RAD_INSPECT(teamid);
    RAD_INSPECT(statname);
    return 0;
}
template <class I> int CR14NetTeamMatchStatExpression::SOutput::Inspect(I &inspector) {
    RAD_INSPECT(intval);
    RAD_INSPECT(realval);
    return 0;
}
}}
