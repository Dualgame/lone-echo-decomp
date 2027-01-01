#include "game/r14/r14components/r14scriptnodes/cr14addobjectivetocomputernode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14AddObjectiveToComputerNode::CR14AddObjectiveToComputerNode() {}

namespace NRadEngine {
void NRadGame::CR14AddObjectiveToComputerNode::Enter(const SR14AddObjectiveToComputerNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SetObjectiveActiveNode couldn't find tracker on the player!"); } while (0);
        return;
    }
    if (data.objectivename == kEmptySymbol) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14AddObjectiveToComputerNode adding objective with empty name.\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), context->currentnode); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredSetActiveNode(data.objectivename, (unsigned __int64)-1);
}
}

void NRadEngine::NRadGame::CR14AddObjectiveToComputerNode::Exit(const ::NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14AddObjectiveToComputerNode::Update(const ::NRadEngine::NRadGame::SR14AddObjectiveToComputerNodeData &) { return 0; }
