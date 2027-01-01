#include "game/r14/r14components/r14scriptnodes/cr14setobjectivemarkervisibilitynode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveMarkerVisibilityNode::CR14SetObjectiveMarkerVisibilityNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveMarkerVisibilityNode::Enter(const SR14SetObjectiveMarkerVisibilityNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveMarkerVisibilityNode couldn't find tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredSetMarkerVisible(data.objectivename, data.objectiveid, data.showmarker);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveMarkerVisibilityNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveMarkerVisibilityNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveMarkerVisibilityNodeData &) { return 0; }
