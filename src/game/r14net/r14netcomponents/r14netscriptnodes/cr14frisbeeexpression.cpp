#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14frisbeeexpression.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14FrisbeeExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    if (!gs)
        return;
    CComponentHandle<CR14FrisbeeCS> hfrisbee;
    SComponentNodeUtils::ComponentHandle<CR14FrisbeeCS>(context, hfrisbee, actorname, kEmptySymbol);
    CComponentHandle<CR14FlagCS> hflag;
    SComponentNodeUtils::ComponentHandle<CR14FlagCS>(context, hflag, actorname, kEmptySymbol);
    if (!hfrisbee.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FrisbeeExpression couldn't find R14Frisbee component on actor '%s'", actorname.String()); } while (0);
        return;
    }
    const CR14FrisbeeCS::MT *frisbeecs = gs->FindComponentSystemMT<CR14FrisbeeCS>();
    output.speed = frisbeecs->Speed(hfrisbee.Component());
    if (hflag.Valid()) {
        const CR14FlagCS::MT *flagcs = gs->FindComponentSystemMT<CR14FlagCS>();
        output.positionscored = flagcs->PositionScored(hflag.Component());
        output.spawnposition = flagcs->HomeBasePosition(hflag.Component());
    } else {
        output.positionscored = C3Vector::zero;
        output.spawnposition = C3Vector::zero;
    }
}
}}
#include "engine/libs/crypt/crypt.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
