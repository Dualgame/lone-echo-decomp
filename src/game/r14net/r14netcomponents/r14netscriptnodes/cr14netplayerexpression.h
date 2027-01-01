#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netcommon/sr14netexpressionutils.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetPlayerExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::NRadGame::SR14NetPlayerInfo netplayerinfo;
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 actor;
    CR14NetPlayerExpression();
    void operator()(::NRadEngine::NRadGame::CR14NetPlayerExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPlayerExpression) == 8, "sizeof NRadEngine::NRadGame::CR14NetPlayerExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerExpression, actor) == 0, "offsetof NRadEngine::NRadGame::CR14NetPlayerExpression::actor");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPlayerExpression::SOutput) == 56, "sizeof NRadEngine::NRadGame::CR14NetPlayerExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPlayerExpression::SOutput, netplayerinfo) == 0, "offsetof NRadEngine::NRadGame::CR14NetPlayerExpression::SOutput::netplayerinfo");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPlayerExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    return 0;
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/inspectutils.h"
#include "game/r14net/r14netcommon/sr14netexpressionutils.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetPlayerExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_AS(netplayerinfo.userid, "userid");
    RAD_INSPECT_AS(netplayerinfo.distancetoplayer, "distancetoplayer");
    RAD_INSPECT_AS(netplayerinfo.headori, "headori");
    RAD_INSPECT_AS(netplayerinfo.hit, "hit");
    RAD_INSPECT_AS(netplayerinfo.stunned, "stunned");
    RAD_INSPECT_AS(netplayerinfo.invulnerable, "invulnerable");
    RAD_INSPECT_AS(netplayerinfo.punchedfromlefthand, "punchedfromlefthand");
    RAD_INSPECT_AS(netplayerinfo.punchedfromrighthand, "punchedfromrighthand");
    RAD_INSPECT_AS(netplayerinfo.occluded, "occluded");
    RAD_INSPECT_AS(netplayerinfo.leftpunchheld, "leftpunchheld");
    RAD_INSPECT_AS(netplayerinfo.rightpunchheld, "rightpunchheld");
    RAD_INSPECT_AS(netplayerinfo.boosting, "boosting");
    RAD_INSPECT_AS(netplayerinfo.blocking, "blocking");
    RAD_INSPECT_AS(netplayerinfo.braking, "braking");
    RAD_INSPECT_AS(netplayerinfo.blockcooldownactive, "blockcooldownactive");
    RAD_INSPECT_AS(netplayerinfo.blockattemptfailed, "blockattemptfailed");
    RAD_INSPECT_AS(netplayerinfo.handattachedstaticleft, "handattachedstaticleft");
    RAD_INSPECT_AS(netplayerinfo.handattachedstaticright, "handattachedstaticright");
    RAD_INSPECT_AS(netplayerinfo.handattachedplayerleft, "handattachedplayerleft");
    RAD_INSPECT_AS(netplayerinfo.handattachedplayerright, "handattachedplayerright");
    RAD_INSPECT_AS(netplayerinfo.leftthrusting, "leftthrusting");
    RAD_INSPECT_AS(netplayerinfo.rightthrusting, "rightthrusting");
    RAD_INSPECT_AS(netplayerinfo.blockprogresspercent, "blockprogresspercent");
    RAD_INSPECT_AS(netplayerinfo.blockcooldownpercent, "blockcooldownpercent");
    RAD_INSPECT_AS(netplayerinfo.timesincelastblockedpunch, "timesincelastblockedpunch");
    return 0;
}
}}
