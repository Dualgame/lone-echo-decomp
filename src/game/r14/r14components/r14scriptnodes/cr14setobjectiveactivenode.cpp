#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectiveactivenode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveActiveNode::CR14SetObjectiveActiveNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveActiveNode::Enter(const SR14SetObjectiveActiveNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveActiveNode couldn't find objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    CComponentHandle<CTransformCS> htarget(GameSpaceMT(kEmptySymbol), data.targetactor, kEmptySymbol);
    trackercs->DeferredSetMarker(kEmptySymbol, data.objectiveid, CR14ObjectiveTrackerCS::eMarkerActorTransform, htarget);
    if (data.showmarker)
        trackercs->DeferredSetMarkerVisible(kEmptySymbol, data.objectiveid, 1);
    trackercs->DeferredSetActiveNode(kEmptySymbol, data.objectiveid);
    trackercs->DeferredUncompleteNode(kEmptySymbol, data.objectiveid);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveActiveNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveActiveNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveActiveNodeData &) { return 0; }
