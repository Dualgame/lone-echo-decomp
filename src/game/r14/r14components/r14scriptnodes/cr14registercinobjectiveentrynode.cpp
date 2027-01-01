#include "game/r14/r14components/r14scriptnodes/cr14registercinobjectiveentrynode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RegisterCinObjectiveEntryNode::CR14RegisterCinObjectiveEntryNode() {}

namespace NRadEngine {
void NRadGame::CR14RegisterCinObjectiveEntryNode::Enter(const SR14RegisterCinObjectiveEntryNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ReportCinObjectiveActiveNode couldn't find objective tracker on player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredAddCinObjectiveEntryNode(data.objectivename);
}
}

void NRadEngine::NRadGame::CR14RegisterCinObjectiveEntryNode::Exit(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14RegisterCinObjectiveEntryNode::Update(const ::NRadEngine::NRadGame::SR14RegisterCinObjectiveEntryNodeData &) { return 0; }
