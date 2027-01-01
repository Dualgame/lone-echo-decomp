#include "game/r14/r14components/r14scriptnodes/cr14isplayergrabbingactorexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14IsPlayerGrabbingActorExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    CComponentHandle<CR14PlayerNavCS> hnav(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hnav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsPlayerGrabbingActorExpression couldn't find playernav."); } while (0);
        return;
    }
    CR14PlayerNavCS::MT *cs = hnav.ComponentSystem<CR14PlayerNavCS>();
    if (!cs) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsPlayerGrabbingActorExpression couldn't find a valid CR14PlayerNavCS."); } while (0);
        return;
    }
    if (arm == 3) {
        if (cs->IsHoldingActor(hnav.Component(), (EArm)0, actor, gamespace) && cs->IsHoldingActor(hnav.Component(), (EArm)1, actor, gamespace))
            output.output = 1.0f;
    } else if (arm == 2) {
        if (cs->IsHoldingActor(hnav.Component(), (EArm)0, actor, gamespace) || cs->IsHoldingActor(hnav.Component(), (EArm)1, actor, gamespace))
            output.output = 1.0f;
    } else {
        if (cs->IsHoldingActor(hnav.Component(), (EArm)arm, actor, gamespace))
            output.output = 1.0f;
    }
}
}}
