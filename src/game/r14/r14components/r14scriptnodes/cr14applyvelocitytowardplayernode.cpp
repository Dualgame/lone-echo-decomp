#include "game/r14/r14components/r14scriptnodes/cr14applyvelocitytowardplayernode.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cmath.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ApplyVelocityTowardPlayerNode::CR14ApplyVelocityTowardPlayerNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14ApplyVelocityTowardPlayerNode::Enter(const SR14ApplyVelocityTowardPlayerNodeData &data) {
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actorname, gs, actor)) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ApplyVelocityTowardPlayerNode couldn't find actor %s",
                                data.actorname.String());
        } while (0);
        return;
    }
    CComponentHandle<CR14PlayerNavCS> hplayer(gs, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayer.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ApplyVelocityTowardPlayerNode couldn't find playernav.");
        } while (0);
        return;
    }
    CR14PlayerNavCS::MT *navcs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    CTransformCS::MT *xfcs = gs->FindComponentSystemMT<CTransformCS>();
    CPhysicsCS::MT *physcs = gs->FindComponentSystemMT<CPhysicsCS>();
    const SCompactPoolHandle hxf = xfcs->Component(actor, kEmptySymbol);
    const SCompactPoolHandle hphys = physcs->Component(actor, kEmptySymbol);
    if (xfcs->IsComponentValid(hxf) && physcs->IsComponentValid(hphys)) {
        const C3Vector position = xfcs->LocalPosition(hxf);
        const C3Vector target = navcs->FinalTransform(hplayer.Component()).T() * xfcs->ComputeWorldToParentTransfQ(hxf);
        const C3Vector delta = target - position;
        C3Vector velocity(0.0f);
        if (CMath::FuzzyCmpGT(data.duration, 0.0f, 1.1920929e-07f))
            velocity = delta / data.duration;
        physcs->DeferredSetLocalVelocity(hphys, velocity);
    }
}
}}

void NRadEngine::NRadGame::CR14ApplyVelocityTowardPlayerNode::Exit(const ::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14ApplyVelocityTowardPlayerNode::Update(const ::NRadEngine::NRadGame::SR14ApplyVelocityTowardPlayerNodeData &) { return 0; }
