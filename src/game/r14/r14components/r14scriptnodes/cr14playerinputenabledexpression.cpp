#include "game/r14/r14components/r14scriptnodes/cr14playerinputenabledexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14PlayerInputEnabledExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    SComponentNodeUtils::ComponentHandle(context, hplayer, actor, kEmptySymbol);
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        const SCompactPoolHandle hpool = hplayer.Component();
        output.grableft = playercs->FeatureEnabled(hpool, eR14PCFGrabLeft) != 0;
        output.grabright = playercs->FeatureEnabled(hpool, eR14PCFGrabRight) != 0;
        output.ironmanleft = playercs->FeatureEnabled(hpool, eR14PCFIronManLeft) != 0;
        output.ironmanright = playercs->FeatureEnabled(hpool, eR14PCFIronManRight) != 0;
        output.analogleft = playercs->FeatureEnabled(hpool, eR14PCFAnalogLeft) != 0;
        output.analogright = playercs->FeatureEnabled(hpool, eR14PCFAnalogRight) != 0;
        output.sync = playercs->FeatureEnabled(hpool, eR14PCFSync) != 0;
        output.detach = playercs->FeatureEnabled(hpool, eR14PCFDetach) != 0;
        output.bumpers = playercs->FeatureEnabled(hpool, eR14PCFBumpers) != 0;
        output.boost = playercs->FeatureEnabled(hpool, eR14PCFSpeedBoost) != 0;
        output.brake = playercs->FeatureEnabled(hpool, eR14PCFBrake) != 0;
    } else {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "CR14PlayerInputEnabledExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), RAD_SYM("R14PlayerNavCS").String());
            } while (0);
        } while (0);
    }
}
}}
