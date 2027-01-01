#include "engine/libs/components/scriptnodes/cactorineventexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ceventcs.h"
namespace NRadEngine {
void CActorInEventExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CPhysicsCS> actorphysics;
    SComponentNodeUtils::ComponentHandle(context, actorphysics, actor, kEmptySymbol);
    if (!actorphysics.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "ActorInEventExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("ncaPhysics").String());
            } while (0);
        } while (0);
        output.output = false;
        return;
    }
    CComponentHandle<CEventCS> event;
    SComponentNodeUtils::ComponentHandle(context, event, eventactor, eventcomponent);
    if (!event.Valid()) {
        do {
            CFixedStringT<256> actorname_(eventactor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "ActorInEventExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), eventcomponent.String());
            } while (0);
        } while (0);
        output.output = false;
        return;
    }
    output.output = event.ComponentSystem<CEventCS>()->PhysicsInside(event.Component(), actorphysics) != 0;
}
}
