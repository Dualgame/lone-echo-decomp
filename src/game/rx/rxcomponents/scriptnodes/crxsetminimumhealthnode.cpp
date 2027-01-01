#include "game/rx/rxcomponents/scriptnodes/crxsetminimumhealthnode.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
void NRadEngine::NRadGame::CRxSetMinimumHealthNode::Enter(const ::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData &) {}

void NRadEngine::NRadGame::CRxSetMinimumHealthNode::Exit(const ::NRadEngine::NRadGame::SRxSetMinimumHealthNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CRxSetMinimumHealthNode::Update(const SRxSetMinimumHealthNodeData &data) {
    CComponentHandle<CRxHealthCS> h;
    ComponentHandle(h, data.actor, data.health);
    if (h.Valid()) {
        CRxHealthCS::MT *cs = h.ComponentSystem<CRxHealthCS>();
        cs->DeferredSetUseMinHealth(h.Component(), data.enable);
        cs->DeferredSetMinHealth(h.Component(), data.enable ? data.minhealth : 0.0f);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "RxSetMinimumHealthNode couldn't find actor %s, health %s", data.actor.String(), data.health.String()); } while (0);
    }
    return 0;
}
}}
