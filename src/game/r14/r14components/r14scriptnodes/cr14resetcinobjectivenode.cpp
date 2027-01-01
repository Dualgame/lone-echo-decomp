#include "game/r14/r14components/r14scriptnodes/cr14resetcinobjectivenode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ResetCinObjectiveNode::CR14ResetCinObjectiveNode() {}

namespace NRadEngine {
void NRadGame::CR14ResetCinObjectiveNode::Enter(const SR14ResetCinObjectiveNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ResetCinObjectiveNode couldn't find objective tracker on player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredResetCinObjectiveNode(data.objectivename);
}
}

void NRadEngine::NRadGame::CR14ResetCinObjectiveNode::Exit(const ::NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14ResetCinObjectiveNode::Update(const ::NRadEngine::NRadGame::SR14ResetCinObjectiveNodeData &) { return 0; }
