#include "game/r14/r14components/r14scriptnodes/cr14touchinteractheldexpression.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractHeldExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14TouchInteractCS> htouch;
    SComponentNodeUtils::ComponentHandle(context, htouch, actor, component);
    if (!htouch.Valid())
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "TouchInteract", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    else {
        CR14TouchInteractCS::MT *cs = htouch.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle comp = htouch.Component();
        output.left = cs->GrabbedByArm(comp, (EArm)0) ? true : false;
        output.right = cs->GrabbedByArm(comp, (EArm)1) ? true : false;
        output.output = (output.left || output.right) ? 1.0f : 0.0f;
    }
}
}}
