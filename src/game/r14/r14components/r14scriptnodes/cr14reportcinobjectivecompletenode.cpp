#include "game/r14/r14components/r14scriptnodes/cr14reportcinobjectivecompletenode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ReportCinObjectiveCompleteNode::CR14ReportCinObjectiveCompleteNode() {}

namespace NRadEngine {
void NRadGame::CR14ReportCinObjectiveCompleteNode::Enter(const SR14ReportCinObjectiveCompleteNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ReportCinObjectiveActiveNode couldn't find objective tracker on player!"); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredReportCinObjectiveCompleteNode(data.objectivename);
}
}

void NRadEngine::NRadGame::CR14ReportCinObjectiveCompleteNode::Exit(const ::NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14ReportCinObjectiveCompleteNode::Update(const ::NRadEngine::NRadGame::SR14ReportCinObjectiveCompleteNodeData &) { return 0; }
