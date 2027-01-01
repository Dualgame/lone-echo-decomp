#include "game/r14/r14components/r14scriptnodes/cr14heldobjectactornodeidexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14HeldObjectActorNodeIdExpression::operator()(SOutput& output, SScriptThread& context) const {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    SComponentNodeUtils::ComponentHandle(context, hplayer, playeractor, kEmptySymbol);
    output.actornodeid = kEmptySymbol;
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT* cs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        SCompactPoolHandle hpool = hplayer.Component();
        EArm arm = (EArm)armidx;
        if (!cs->IsHoldingAnyObject(hpool, arm))
            return;
        CComponentHandle<CR14TouchInteractCS> ti = cs->HoldableObject(hpool, arm);
        if (!ti.Valid())
            return;
        CPhBody* body = ti.ComponentSystem<CR14TouchInteractCS>()->PhBody(ti.Component());
        if (!body)
            return;
        CComponentHandle<CPhysicsCS> phys = CPhysicsCS::ComponentFromBody(body);
        if (!phys.Valid())
            return;
        output.actornodeid = phys.ComponentSystem<CPhysicsCS>()->ActorNodeID(phys.Component());
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HeldObjectActorNodeIdExpression couldn't find valid R14PlayerNav on actor %s", playeractor.String()); } while (0);
    }
}
}}
