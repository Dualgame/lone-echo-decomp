#include "game/r14/r14components/r14scriptnodes/cr14flagexpression.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/c3vector.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14FlagExpression::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    if (!gamespace)
        return;
    CComponentHandle<CR14FlagCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actorname, kEmptySymbol);
    if (!comphandle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FlagExpression couldn't find R14Flag component on actor '%s'", actorname.String()); } while (0);
        return;
    }
    const CR14FlagCS::MT *cs = static_cast<const CR14FlagCS *>(static_cast<const CncaGameSpace *>(gamespace)->FindComponentSystem(CR14FlagCS::Identity_()))->GetMT();
    output.pointzonebarrierintersectionpoint = cs->PointZoneBarrierIntersectionPt(comphandle.Component());
    CQuaternion rotation = cs->PointZoneBarrierIntersectionRotation(comphandle.Component());
    C3Vector angles(0.0f);
    rotation.ToEulerAngles(angles.x, angles.y, angles.z);
    output.pointzonebarrierintersectionrotation = angles;
    output.pointzonebarrierintersectionteamid = cs->PointZoneBarrierIntersectionTeamId(comphandle.Component());
}
}}
