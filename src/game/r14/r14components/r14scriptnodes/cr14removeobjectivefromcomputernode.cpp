#include "game/r14/r14components/r14scriptnodes/cr14removeobjectivefromcomputernode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RemoveObjectiveFromComputerNode::CR14RemoveObjectiveFromComputerNode() {}

namespace NRadEngine {
void NRadGame::CR14RemoveObjectiveFromComputerNode::Enter(const SR14RemoveObjectiveFromComputerNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RemoveObjectiveFromComputerNode couldn't find tracker on the player!"); } while (0);
        return;
    }
    if (data.objectivename == kEmptySymbol) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RemoveObjectiveFromComputerNode removing objective with empty name.\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), context->currentnode); } while (0);
        return;
    }
    CR14ObjectiveTrackerCS *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
    trackercs->DeferredSetInactiveNode(data.objectivename);
}
}

void NRadEngine::NRadGame::CR14RemoveObjectiveFromComputerNode::Exit(const ::NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14RemoveObjectiveFromComputerNode::Update(const ::NRadEngine::NRadGame::SR14RemoveObjectiveFromComputerNodeData &) { return 0; }
