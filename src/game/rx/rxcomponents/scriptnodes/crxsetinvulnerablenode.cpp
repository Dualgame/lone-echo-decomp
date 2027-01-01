#include "game/rx/rxcomponents/scriptnodes/crxsetinvulnerablenode.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
void NRadEngine::NRadGame::CRxSetInvulnerableNode::Enter(const ::NRadEngine::NRadGame::SRxSetInvulnerableNodeData &) {}

void NRadEngine::NRadGame::CRxSetInvulnerableNode::Exit(const ::NRadEngine::NRadGame::SRxSetInvulnerableNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CRxSetInvulnerableNode::Update(const SRxSetInvulnerableNodeData &data) {
    CComponentHandle<CRxHealthCS> h;
    ComponentHandle(h, data.actor, data.health);
    if (h.Valid()) {
        CRxHealthCS::MT *cs = h.ComponentSystem<CRxHealthCS>();
        cs->DeferredSetInvulnerable(h.Component(), data.invulnerable);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "RxSetInvulnerableNode couldn't find actor %s, health %s", data.actor.String(), data.health.String()); } while (0);
    }
    return 0;
}
}}
