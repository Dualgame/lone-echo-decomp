#include "game/r14/r14components/r14scriptnodes/cr14cinobjectivereportfinalizefinishednode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14CinObjectiveReportFinalizeFinishedNode::CR14CinObjectiveReportFinalizeFinishedNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14CinObjectiveReportFinalizeFinishedNode::Enter(const SR14CinObjectiveReportFinalizeFinishedNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14CinObjectiveReportFinalizeFinishedNode couldn't find objective tracker on player!"); } while (0);
    } else {
        CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
        trackercs->DeferredReportCinFinalizeFinishedNode(data.objectivename);
    }
}
}}

void NRadEngine::NRadGame::CR14CinObjectiveReportFinalizeFinishedNode::Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14CinObjectiveReportFinalizeFinishedNode::Update(const ::NRadEngine::NRadGame::SR14CinObjectiveReportFinalizeFinishedNodeData &) { return 0; }
