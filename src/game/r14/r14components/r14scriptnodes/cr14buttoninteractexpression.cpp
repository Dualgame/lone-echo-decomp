#include "game/r14/r14components/r14scriptnodes/cr14buttoninteractexpression.h"
#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14ButtonInteractExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ButtonInteractCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CR14ButtonInteractCS::MT *cs = comphandle.ComponentSystem<CR14ButtonInteractCS>();
        SCompactPoolHandle hcomp = comphandle.Component();
        output.maxpressdistancepercent = cs->MaxPressDistancePercent(hcomp);
        output.requiredpressdistancepercent = cs->RequiredPressDistancePercent(hcomp);
        output.pressvelocity = cs->PressVelocity(hcomp);
        output.pressmovement = cs->PressMovement(hcomp);
        output.pressingarm = cs->PressingArm(hcomp);
    } else {
        output.maxpressdistancepercent = 0.0f;
        output.requiredpressdistancepercent = 0.0f;
        output.pressvelocity = 0.0f;
        output.pressmovement = 0.0f;
        output.pressingarm = 0;
    }
}
}}
