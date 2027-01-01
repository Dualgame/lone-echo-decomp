#include "game/r14/r14components/r14scriptnodes/cr14futurecuttableexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "engine/libs/components/cphysicscs.h"
namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.cancut = false;
    output.progress = 0.0f;
    CComponentHandle<CR14FutureCuttableCS> hcuttable;
    SComponentNodeUtils::ComponentHandle(context, hcuttable, actor, kEmptySymbol);
    if (!hcuttable.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "R14FutureCuttableExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    }
    CR14FutureCuttableCS::MT *cs = hcuttable.ComponentSystem<CR14FutureCuttableCS>();
    output.cancut = cs->CanCut(hcuttable.Component()) != 0;
    output.progress = cs->Progress(hcuttable.Component());
}
}}
