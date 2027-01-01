#include "game/r14/r14components/r14scriptnodes/cr14playerhandvelocityexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14PlayerHandVelocityExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = C3Vector::zero;
    CComponentHandle<CR14PlayerNavCS> hnav;
    SComponentNodeUtils::ComponentHandle(context, hnav, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hnav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14PlayerHandVelocityExpression couldn't find valid CR14PlayerNavCS component on player actor."); } while (0);
        return;
    }
    CR14PlayerNavCS::MT *cs = hnav.ComponentSystem<CR14PlayerNavCS>();
    EArm arm = (EArm)-1;
    if (armselection == 0)
        arm = (EArm)0;
    else if (armselection == 1)
        arm = (EArm)1;
    else
        arm = (EArm)-1;
    float averagetime = useaveraging ? 0.25f : 0.0f;
    if (worldspace)
        output.output = cs->HandVelWorld(hnav.Component(), arm, averagetime, 1);
    else
        output.output = cs->HandVel(hnav.Component(), arm, averagetime, 1);
}
}}
