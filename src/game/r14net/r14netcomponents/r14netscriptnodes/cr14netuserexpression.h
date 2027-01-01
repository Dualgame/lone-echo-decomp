#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netcommon/sr14netexpressionutils.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetUserExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::NRadGame::SR14NetUserInfo userinfo;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 userid;
    CR14NetUserExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetUserExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetUserExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserExpression, userid) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserExpression::userid");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetUserExpression::SOutput) == 112, "sizeof NRadEngine::NRadGame::CR14NetUserExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetUserExpression::SOutput, userinfo) == 0, "offsetof NRadEngine::NRadGame::CR14NetUserExpression::SOutput::userinfo");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(userid);
    return 0;
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetUserExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_AS(userinfo.username, "username");
    RAD_INSPECT_AS(userinfo.loadout, "loadout");
    RAD_INSPECT_AS(userinfo.loadoutnumber, "loadoutnumber");
    RAD_INSPECT_AS(userinfo.userslot, "userslot");
    RAD_INSPECT_AS(userinfo.teamslot, "teamslot");
    RAD_INSPECT_AS(userinfo.teamid, "teamid");
    RAD_INSPECT_AS(userinfo.ping, "ping");
    RAD_INSPECT_AS(userinfo.level, "level");
    RAD_INSPECT_AS(userinfo.valid, "valid");
    RAD_INSPECT_AS(userinfo.iscaptain, "iscaptain");
    RAD_INSPECT_AS(userinfo.isghost, "isghost");
    RAD_INSPECT_AS(userinfo.isplayer, "isplayer");
    RAD_INSPECT_AS(userinfo.islocal, "islocal");
    RAD_INSPECT_AS(userinfo.isremote, "isremote");
    RAD_INSPECT_AS(userinfo.isbot, "isbot");
    RAD_INSPECT_AS(userinfo.voipenabled, "voipenabled");
    RAD_INSPECT_AS(userinfo.isdev, "isdev");
    RAD_INSPECT_AS(userinfo.dirty, "dirty");
    RAD_INSPECT_AS(userinfo.headpos, "headpos");
    return 0;
}
}}
