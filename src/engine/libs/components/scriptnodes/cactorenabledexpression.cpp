#include "engine/libs/components/scriptnodes/cactorenabledexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine {
void CActorEnabledExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = false;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    SActor actorid;
    SComponentNodeUtils::Actor(context, actor, gs, actorid);
    if (actorid.Valid()) {
        if (gs->ActorEnabled(actorid))
            output.output = true;
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CActorEnabledExpression couldn't find valid actor with name %s in gamespace %s.", actor.String(), gs->LevelNameStr()); } while (0);
}
}
