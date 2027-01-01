#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveblockuntilplaynode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14CinObjectiveBlockUntilPlayNode::CR14CinObjectiveBlockUntilPlayNode() {}
void NRadEngine::NRadGame::CR14CinObjectiveBlockUntilPlayNode::Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData &) {}

void NRadEngine::NRadGame::CR14CinObjectiveBlockUntilPlayNode::Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveBlockUntilPlayNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14CinObjectiveBlockUntilPlayNode::Update(const SR14CinObjectiveBlockUntilPlayNodeData &data)
{
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14ReportCinObjectiveActiveNode couldn't find objective tracker on player!"); } while (0);
        return 0;
    }
    CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    if (trackercs->CinObjectiveShouldPlay(data.objectivename)) {
        trackercs->DeferredReportCinPlayStartedNode(data.objectivename);
        return 0;
    }
    return 1;
}
}}
