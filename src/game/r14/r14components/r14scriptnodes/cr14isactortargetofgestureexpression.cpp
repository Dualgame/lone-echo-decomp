#include "game/r14/r14components/r14scriptnodes/cr14isactortargetofgestureexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
namespace NRadEngine { namespace NRadGame {
void CR14IsActorTargetOfGestureExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14HandGestureOverrideCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, CR14Utils::kActorIDPlayer, RAD_SYM("R14HandGestureOverride"));
    if (comphandle.Valid()) {
        CR14HandGestureOverrideCS::MT *cs = comphandle.ComponentSystem<CR14HandGestureOverrideCS>();
        output.output = cs->ActorIsTargetedByGesture(actor) != 0;
    } else {
        do {
            CFixedStringT<256> actorname_(CR14Utils::kActorIDPlayer.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CR14IsActorTargetOfGestureExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("R14HandGestureOverride").String());
            } while (0);
        } while (0);
    }
}
}}
