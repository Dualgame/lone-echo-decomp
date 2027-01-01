#include "game/r14/r14components/r14scriptnodes/cr14cinobjectivereportplayfinishednode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/logging/writelog.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14CinObjectiveReportPlayFinishedNode::CR14CinObjectiveReportPlayFinishedNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14CinObjectiveReportPlayFinishedNode::Enter(const SR14CinObjectiveReportPlayFinishedNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14CinObjectiveReportPlayFinished couldn't find objective tracker on player!"); } while (0);
    } else {
        CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
        trackercs->DeferredReportCinPlayFinishedNode(data.objectivename);
    }
}
}}

void NRadEngine::NRadGame::CR14CinObjectiveReportPlayFinishedNode::Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveReportPlayFinishedNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14CinObjectiveReportPlayFinishedNode::Update(const SR14CinObjectiveReportPlayFinishedNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14CinObjectiveReportPlayFinished couldn't find objective tracker on player!"); } while (0);
        return 0;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    if (trackercs->CinObjectiveAllEntriesFinishedPlay(data.objectivename))
        return 0;
    return 1;
}
}
