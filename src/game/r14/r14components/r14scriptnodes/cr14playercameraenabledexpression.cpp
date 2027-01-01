#include "game/r14/r14components/r14scriptnodes/cr14playercameraenabledexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14PlayerCameraEnabledExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14PlayerNavCS> hnav;
    SComponentNodeUtils::ComponentHandle(context, hnav, actor, component);
    if (hnav.Valid()) {
        CR14PlayerNavCS::MT *cs = hnav.ComponentSystem<CR14PlayerNavCS>();
        output.output = cs->CameraEnabled(hnav.Component()) ? true : false;
    } else
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CR14PlayerCameraEnabledExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
}
}}
