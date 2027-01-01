#include "game/r14/r14components/r14scriptnodes/cr14updatecinobjectivenode.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14UpdateCinObjectiveNode::CR14UpdateCinObjectiveNode() {}
void NRadEngine::NRadGame::CR14UpdateCinObjectiveNode::Enter(const ::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData &) {}

void NRadEngine::NRadGame::CR14UpdateCinObjectiveNode::Exit(const ::NRadEngine::NRadGame::SR14UpdateCinObjectiveNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14UpdateCinObjectiveNode::Update(const SR14UpdateCinObjectiveNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14UpdateCinObjectiveNode couldn't find objective tracker on the player!"); } while (0);
        return 0;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    if (trackercs)
        trackercs->DeferredUpdateObjectiveExpression(data.objectivename, data.playexpression);
    return 1;
}
}
