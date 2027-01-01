#include "game/r14/r14components/r14scriptnodes/cr14flagbaseexpression.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14FlagBaseExpression::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    if (!gamespace)
        return;
    CComponentHandle<CR14FlagBaseCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actorname, kEmptySymbol);
    if (!comphandle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FlagBaseExpression couldn't find R14FlagBase component on actor '%s'", actorname.String()); } while (0);
        return;
    }
    const CR14FlagBaseCS::MT *cs = static_cast<const CR14FlagBaseCS *>(static_cast<const CncaGameSpace *>(gamespace)->FindComponentSystem(CR14FlagBaseCS::Identity_()))->GetMT();
    output.lastscoreteam = cs->LastScoreTeam(comphandle.Component());
    output.lastscorepoints = cs->LastScorePointAmount(comphandle.Component());
    output.scorezoneindex = cs->ScoreZoneIndex(comphandle.Component(), flagposition);
}
}}
#include "game/r14/r14utils/cr14damagetypes.h"
