#include "game/r14/r14components/r14scriptnodes/cr14setobjectiveuncompletenode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveUncompleteNode::CR14SetObjectiveUncompleteNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveUncompleteNode::Enter(const SR14SetObjectiveUncompleteNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveUncompleteNode couldn't objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredUncompleteNode(data.objectivename, (unsigned __int64)-1);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveUncompleteNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveUncompleteNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveUncompleteNodeData &) { return 0; }
