#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveinterruptpointtracknode.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14CinObjectiveInterruptPointTrackNode::CR14CinObjectiveInterruptPointTrackNode() {}
void NRadEngine::NRadGame::CR14CinObjectiveInterruptPointTrackNode::Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData &) {}

void NRadEngine::NRadGame::CR14CinObjectiveInterruptPointTrackNode::Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14CinObjectiveInterruptPointTrackNode::Update(const SR14CinObjectiveInterruptPointTrackNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14CinObjectiveInterruptPointTrackNode can't find obj tracker on player!"); } while (0);
        return 0;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    if (trackercs->CinObjectiveShouldInterrupt(data.objectivename)) {
        if (data.outputname != kEmptySymbol)
            return data.outputname;
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14CinObjectiveInterruptPointTrackNode used without specifying  output name!"); } while (0);
    }
    return 0;
}
}
