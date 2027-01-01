#include "game/rx/rxcomponents/scriptnodes/crxsetdeatheventnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
void NRadEngine::NRadGame::CRxSetDeathEventNode::Enter(const ::NRadEngine::NRadGame::SRxSetDeathEventNodeData &) {}

void NRadEngine::NRadGame::CRxSetDeathEventNode::Exit(const ::NRadEngine::NRadGame::SRxSetDeathEventNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CRxSetDeathEventNode::Update(const SRxSetDeathEventNodeData &data) {
    CComponentHandle<CRxHealthCS> hhealth;
    ComponentHandle(hhealth, data.actor, data.health);
    if (hhealth.Valid()) {
        CRxHealthCS::MT *healthcs = hhealth.ComponentSystem<CRxHealthCS>();
        healthcs->DeferredSetDeathEvent(hhealth.Component(), data.deathevent);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "RxSetDeathEventNode couldn't find actor %s, health %s", data.actor.String(), data.health.String()); } while (0);
    }
    return 0;
}
}}
