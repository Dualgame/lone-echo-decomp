#include "game/r14/r14components/r14scriptnodes/cr14setobjectivecompletenode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveCompleteNode::CR14SetObjectiveCompleteNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveCompleteNode::Enter(const SR14SetObjectiveCompleteNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveActiveNode couldn't find objective tracker on the player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredCompleteNode(data.objectivename, data.objectiveid);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveCompleteNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveCompleteNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveCompleteNodeData &) { return 0; }
