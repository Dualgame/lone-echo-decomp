#include "game/r14/r14components/r14scriptnodes/cr14setobjectivemarkernode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveMarkerNode::CR14SetObjectiveMarkerNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveMarkerNode::Enter(const SR14SetObjectiveMarkerNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveMarkerNode couldn't find objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    const CR14ObjectiveTrackerCS::EMarkerType type = (CR14ObjectiveTrackerCS::EMarkerType)data.markertarget;
    CComponentHandle<CTransformCS> htarget;
    if (type == CR14ObjectiveTrackerCS::eMarkerActorTransform)
        htarget.Find(GameSpaceMT(kEmptySymbol), data.actor, data.component);
    trackercs->DeferredSetMarker(data.objectivename, (unsigned __int64)-1, type, htarget);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveMarkerNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveMarkerNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerNodeData &) { return 0; }
