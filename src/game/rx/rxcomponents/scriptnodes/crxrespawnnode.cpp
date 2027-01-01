#include "game/rx/rxcomponents/scriptnodes/crxrespawnnode.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
void NRadEngine::NRadGame::CRxRespawnNode::Enter(const ::NRadEngine::NRadGame::SRxRespawnNodeData &) {}

void NRadEngine::NRadGame::CRxRespawnNode::Exit(const ::NRadEngine::NRadGame::SRxRespawnNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CRxRespawnNode::Update(const SRxRespawnNodeData &data) {
    CComponentHandle<CRxRespawnCS> h;
    ComponentHandle(h, data.actor, data.component);
    if (h.Valid()) {
        CRxRespawnCS::MT *cs = h.ComponentSystem<CRxRespawnCS>();
        cs->Respawn(h.Component(), 1);
        return 0;
    }
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "RxRespawnNode couldn't find actor '%s', RxRespawn '%s'", data.actor.String(), data.component.String()); } while (0);
    return 0;
}
}}
