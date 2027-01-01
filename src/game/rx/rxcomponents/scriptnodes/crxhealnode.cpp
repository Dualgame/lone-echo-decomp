#include "game/rx/rxcomponents/scriptnodes/crxhealnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
void NRadEngine::NRadGame::CRxHealNode::Enter(const ::NRadEngine::NRadGame::SRxHealNodeData &) {}

void NRadEngine::NRadGame::CRxHealNode::Exit(const ::NRadEngine::NRadGame::SRxHealNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CRxHealNode::Update(const SRxHealNodeData &data) {
    CComponentHandle<CRxHealthCS> hhealth;
    ComponentHandle(hhealth, data.actor, data.health);
    if (hhealth.Valid()) {
        CRxHealthCS::MT *healthcs = hhealth.ComponentSystem<CRxHealthCS>();
        healthcs->DeferredHeal(hhealth.Component(), data.amount);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "RxHealNode couldn't find actor %s, health %s", data.actor.String(), data.health.String()); } while (0);
    }
    return 0;
}
}}
