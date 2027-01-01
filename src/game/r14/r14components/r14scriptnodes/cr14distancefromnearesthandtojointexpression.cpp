#include "game/r14/r14components/r14scriptnodes/cr14distancefromnearesthandtojointexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14DistanceFromNearestHandToJointExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CComponentHandle<CModelCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, kEmptySymbol);
    CComponentHandle<CR14PlayerNavCS> playercomp;
    SComponentNodeUtils::ComponentHandle(context, playercomp, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14PlayerNavCS::MT *playernavcs = playercomp.ComponentSystem<CR14PlayerNavCS>();
    C3Vector lefthandpos = playernavcs->FinalLeftHandTransform(playercomp.Component(), 1).T();
    C3Vector righthandpos = playernavcs->FinalRightHandTransform(playercomp.Component(), 1).T();
    if (comphandle.Valid()) {
        CModelCS::MT *cs = comphandle.ComponentSystem<CModelCS>();
        unsigned int jointidx = cs->JointIndex(comphandle.Component(), jointname);
        C3Vector jntpos = cs->ComputeJointToWorldTransfQ(comphandle.Component(), jointidx).T();
        const C3Vector lefttojnt = jntpos - lefthandpos;
        const C3Vector righttojnt = jntpos - righthandpos;
        const float leftdist = lefttojnt.Mag();
        const float rightdist = righttojnt.Mag();
        output.output = rightdist < leftdist ? rightdist : leftdist;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14DistanceFromNearestHandToJointExpression couldn't find valid component on actor %s", actor.String()); } while (0);
    }
}
}}
