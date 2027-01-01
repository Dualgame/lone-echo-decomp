#pragma once

#include "game/r14net/r14netcommon/sr14netexpressionutils.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetGameExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::NRadGame::SR14NetGameInfo gameinfo;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::NRadGame::CR14NetGameExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetGameExpression) == 1, "sizeof NRadEngine::NRadGame::CR14NetGameExpression");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetGameExpression::SOutput) == 328, "sizeof NRadEngine::NRadGame::CR14NetGameExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameExpression::SOutput, gameinfo) == 0, "offsetof NRadEngine::NRadGame::CR14NetGameExpression::SOutput::gameinfo");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetGameExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/inspectutils.h"
#include "game/r14net/r14netcommon/sr14netexpressionutils.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetGameExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_AS(gameinfo.initialized, "initialized");
    RAD_INSPECT_AS(gameinfo.isserver, "isserver");
    RAD_INSPECT_AS(gameinfo.isdedicatedserver, "isdedicatedserver");
    RAD_INSPECT_AS(gameinfo.ingame, "ingame");
    RAD_INSPECT_AS(gameinfo.loggedin, "loggedin");
    RAD_INSPECT_AS(gameinfo.nonetwork, "nonetwork");
    RAD_INSPECT_AS(gameinfo.porterror, "porterror");
    RAD_INSPECT_AS(gameinfo.serviceunavailable, "serviceunavailable");
    RAD_INSPECT_AS(gameinfo.loginfailed, "loginfailed");
    RAD_INSPECT_AS(gameinfo.haslobby, "haslobby");
    RAD_INSPECT_AS(gameinfo.lastscoreteam, "lastscoreteam");
    RAD_INSPECT_AS(gameinfo.lastscorepoints, "lastscorepoints");
    RAD_INSPECT_AS(gameinfo.lastgoaltype, "lastgoaltype");
    RAD_INSPECT_AS(gameinfo.blueteamcount, "blueteamcount");
    RAD_INSPECT_AS(gameinfo.orangeteamcount, "orangeteamcount");
    RAD_INSPECT_AS(gameinfo.maxteamsize, "maxteamsize");
    RAD_INSPECT_AS(gameinfo.maxspectators, "maxspectators");
    RAD_INSPECT_AS(gameinfo.numberofusers, "numberofusers");
    RAD_INSPECT_AS(gameinfo.matchisprivate, "matchisprivate");
    RAD_INSPECT_AS(gameinfo.matchgametype, "matchgametype");
    RAD_INSPECT_AS(gameinfo.matchlevel, "matchlevel");
    RAD_INSPECT_AS(gameinfo.serveravailable, "serveravailable");
    RAD_INSPECT_AS(gameinfo.uierrmsg, "uierrmsg");
    RAD_INSPECT_AS(gameinfo.servermsg, "servermsg");
    RAD_INSPECT_AS(gameinfo.lastpersontoscore, "lastpersontoscore");
    RAD_INSPECT_AS(gameinfo.assistplayername, "assistplayername");
    RAD_INSPECT_AS(gameinfo.discspeed, "discspeed");
    RAD_INSPECT_AS(gameinfo.distancethrown, "distancethrown");
    RAD_INSPECT_AS(gameinfo.goaltime, "goaltime");
    return 0;
}
}}
