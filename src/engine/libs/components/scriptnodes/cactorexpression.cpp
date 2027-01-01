#include "engine/libs/components/scriptnodes/cactorexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine {
void CActorExpression::operator()(SOutput &output, SScriptThread &context) const {
    if (actor == kEmptySymbol)
        return;
    CncaGameSpace::MT *gs;
    SActor actorid;
    if (SComponentNodeUtils::Actor(context, actor, gs, actorid)) {
        output.valid = true;
        output.nodeid = gs->ActorNodeID(actorid);
        output.gamespace = gs->LevelName();
    } else
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context.script->name.String(), "Actor", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
}
}
