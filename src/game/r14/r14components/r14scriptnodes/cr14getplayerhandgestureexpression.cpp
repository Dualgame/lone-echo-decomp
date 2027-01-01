#include "game/r14/r14components/r14scriptnodes/cr14getplayerhandgestureexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine { namespace NRadGame {
void CR14GetPlayerHandGestureExpression::operator()(SOutput& output, SScriptThread& context) const {
    output.output = false;
    CComponentHandle<CR14HandGestureOverrideCS> hgesture;
    SComponentNodeUtils::ComponentHandle(context, hgesture, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hgesture.Valid()) {
        CR14HandGestureOverrideCS::MT* cs = hgesture.ComponentSystem<CR14HandGestureOverrideCS>();
        EArm arm = armselection == 0 ? (EArm)0 : (armselection == 1 ? (EArm)1 : (EArm)-1);
        switch (gestureselection) {
        case 1:
            if (cs->RockGesture(arm))
                output.output = true;
            break;
        case 2:
            if (cs->PaperGesture(arm))
                output.output = true;
            break;
        case 3:
            if (cs->ScissorsGesture(arm))
                output.output = true;
            break;
        case 4:
            if (cs->ThumbsUpGesture(arm))
                output.output = true;
            break;
        case 5:
            if (cs->PointingGesture(arm))
                output.output = true;
            break;
        case 6:
            if (cs->FistGesture(arm))
                output.output = true;
            break;
        case 7:
            if (cs->FingerGunGesture(arm))
                output.output = true;
            break;
        case 8:
            if (cs->WaveGesture(arm))
                output.output = true;
            break;
        case 9:
            if (cs->BirdGesture(arm))
                output.output = true;
            break;
        case 10:
            if (cs->PeaceGesture(arm))
                output.output = true;
            break;
        case 0:
            if (!cs->IsAnyHandGesturingInput(arm))
                output.output = true;
            break;
        default:
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14GetPlayerHandGestureExpression couldn't find valid gesture."); } while (0);
            break;
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14GetPlayerHandGestureExpression couldn't find valid component on player actor."); } while (0);
    }
}
}}
