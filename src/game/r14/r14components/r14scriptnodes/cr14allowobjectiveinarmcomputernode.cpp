#include "game/r14/r14components/r14scriptnodes/cr14allowobjectiveinarmcomputernode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14AllowObjectiveInArmComputerNode::CR14AllowObjectiveInArmComputerNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14AllowObjectiveInArmComputerNode::Enter(const SR14AllowObjectiveInArmComputerNodeData &data) {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!htracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14AllowObjectiveInArmComputerNode couldn't find objective tracker on the player!"); } while (0);
    } else {
        CR14ObjectiveTrackerCS::MT *trackercs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
        trackercs->DeferredAllowInArmComputerNode(data.objectivename, data.allow);
    }
}
}}

void NRadEngine::NRadGame::CR14AllowObjectiveInArmComputerNode::Exit(const ::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14AllowObjectiveInArmComputerNode::Update(const ::NRadEngine::NRadGame::SR14AllowObjectiveInArmComputerNodeData &) { return 0; }
