#include "game/r14/r14components/r14scriptnodes/cr14setobjectiveuiviewednode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveUIViewedNode::CR14SetObjectiveUIViewedNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveUIViewedNode::Enter(const SR14SetObjectiveUIViewedNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveUIViewedNode couldn't find objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredSetUIViewed(data.objectivename, data.viewed);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveUIViewedNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveUIViewedNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveUIViewedNodeData &) { return 0; }
