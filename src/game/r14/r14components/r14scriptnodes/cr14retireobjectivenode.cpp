#include "game/r14/r14components/r14scriptnodes/cr14retireobjectivenode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RetireObjectiveNode::CR14RetireObjectiveNode() {}

namespace NRadEngine {
void NRadGame::CR14RetireObjectiveNode::Enter(const SR14RetireObjectiveNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RetireObjectiveNode couldn't find objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredRetireNode(data.objectivename, data.forcecomplete);
}
}

void NRadEngine::NRadGame::CR14RetireObjectiveNode::Exit(const ::NRadEngine::NRadGame::SR14RetireObjectiveNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14RetireObjectiveNode::Update(const ::NRadEngine::NRadGame::SR14RetireObjectiveNodeData &) { return 0; }
