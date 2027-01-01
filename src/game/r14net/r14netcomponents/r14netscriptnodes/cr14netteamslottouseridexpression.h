#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetTeamSlotToUserIdExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 userid;
        ::NRadEngine::CSymbol64 actor;
        template <class T0> int Inspect(T0 &);
    };
    unsigned short teamidx;
    unsigned short teamslot;
    CR14NetTeamSlotToUserIdExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression) == 4, "sizeof NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression, teamidx) == 0, "offsetof NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::teamidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression, teamslot) == 2, "offsetof NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::teamslot");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::SOutput) == 16, "sizeof NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::SOutput, userid) == 0, "offsetof NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::SOutput::userid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::SOutput, actor) == 8, "offsetof NRadEngine::NRadGame::CR14NetTeamSlotToUserIdExpression::SOutput::actor");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTeamSlotToUserIdExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(teamidx);
    RAD_INSPECT(teamslot);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetTeamSlotToUserIdExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userid);
    RAD_INSPECT(actor);
    return 0;
}
}}
