#include "game/r14/r14components/r14scriptnodes/cr14resetbiosporespawnernode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
void NRadEngine::NRadGame::CR14ResetBioSporeSpawnerNode::Enter(const ::NRadEngine::NRadGame::SR14ResetBioSporeSpawnerNodeData &) {}

void NRadEngine::NRadGame::CR14ResetBioSporeSpawnerNode::Exit(const ::NRadEngine::NRadGame::SR14ResetBioSporeSpawnerNodeData &) {}
namespace NRadEngine {
unsigned int NRadGame::CR14ResetBioSporeSpawnerNode::Update(const SR14ResetBioSporeSpawnerNodeData &data) {
    CComponentHandle<CR14BioSporeSpawnerCS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        hcomp.ComponentSystem<CR14BioSporeSpawnerCS>()->DeferredResetSpawner(hcomp.Component());
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ResetBioSporeSpawnerNode couldn't find actor %s, component %s", data.actorname.String(), data.componentname.String());
        } while (0);
    return 0;
}
}
