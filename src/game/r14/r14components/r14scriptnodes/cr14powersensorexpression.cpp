#include "game/r14/r14components/r14scriptnodes/cr14powersensorexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine { namespace NRadGame {
void CR14PowerSensorExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14PowerFieldSensorCS::MT *sensorcs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->FindComponentSystemMT<CR14PowerFieldSensorCS>();
    SActor actor;
    CncaGameSpace::MT *gs;
    const unsigned int found = SComponentNodeUtils::Actor(context, kEmptySymbol, gs, actor);
    if (found && sensorcs) {
        const CSymbol64 actornodeid = gs->ActorNodeID(actor);
        output.creeppoweredcount = uint32_(sensorcs->CreepPoweredCount(actornodeid));
        output.creepactorpowered = output.creeppoweredcount != 0;
    } else {
        do {
            CFixedStringT<256> actorname_(RAD_SYM("self - this script should be on the actor with power sensor components").String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context.script->name.String(), "CR14PowerSensorExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
    }
}
}}
