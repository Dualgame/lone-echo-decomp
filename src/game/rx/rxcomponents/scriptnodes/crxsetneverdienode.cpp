#include "game/rx/rxcomponents/scriptnodes/crxsetneverdienode.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
void NRadEngine::NRadGame::CRxSetNeverDieNode::Enter(const ::NRadEngine::NRadGame::SRxSetNeverDieNodeData &) {}

void NRadEngine::NRadGame::CRxSetNeverDieNode::Exit(const ::NRadEngine::NRadGame::SRxSetNeverDieNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CRxSetNeverDieNode::Update(const SRxSetNeverDieNodeData &data) {
    CComponentHandle<CRxHealthCS> h;
    ComponentHandle(h, data.actor, data.health);
    if (h.Valid()) {
        CRxHealthCS::MT *cs = h.ComponentSystem<CRxHealthCS>();
        cs->DeferredSetNeverDie(h.Component(), data.neverdie);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "RxSetNeverDieNode couldn't find actor %s, health %s", data.actor.String(), data.health.String()); } while (0);
    }
    return 0;
}
}}
