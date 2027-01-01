#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveinterruptpointnode.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14CinObjectiveInterruptPointNode::CR14CinObjectiveInterruptPointNode() {}
void NRadEngine::NRadGame::CR14CinObjectiveInterruptPointNode::Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData &) {}

void NRadEngine::NRadGame::CR14CinObjectiveInterruptPointNode::Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14CinObjectiveInterruptPointNode::Update(const SR14CinObjectiveInterruptPointNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14CinObjectiveInterruptPointNode can't find objective tracker on player!"); } while (0);
        return 0;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    if (trackercs->CinObjectiveShouldInterrupt(data.objectivename))
        return 1;
    return 0;
}
}
