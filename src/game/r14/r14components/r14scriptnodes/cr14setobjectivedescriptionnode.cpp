#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectivedescriptionnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetObjectiveDescriptionNode::CR14SetObjectiveDescriptionNode() {}

namespace NRadEngine {
void NRadGame::CR14SetObjectiveDescriptionNode::Enter(const SR14SetObjectiveDescriptionNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveDescriptionNode couldn't find objective tracker on player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredSetDescriptionNode(data.objectivename, data.newdescription);
}
}

void NRadEngine::NRadGame::CR14SetObjectiveDescriptionNode::Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetObjectiveDescriptionNode::Update(const ::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData &) { return 0; }
