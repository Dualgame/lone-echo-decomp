#include "game/r14/r14components/r14scriptnodes/cr14synclevelloadsnode.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14SyncLevelLoadsNode::CR14SyncLevelLoadsNode() : waitoninactivegamespaces(0), ranupdateexclusive(0) {}

namespace NRadEngine {
void NRadGame::CR14SyncLevelLoadsNode::Enter(const SR14SyncLevelLoadsNodeData &data) {
    waitoninactivegamespaces = data.waitoninactivegamespaces;
    ranupdateexclusive = 0;
    RegisterExclusiveUpdate(&CR14SyncLevelLoadsNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
}
}

void NRadEngine::NRadGame::CR14SyncLevelLoadsNode::Exit(const ::NRadEngine::NRadGame::SR14SyncLevelLoadsNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14SyncLevelLoadsNode::Update(const SR14SyncLevelLoadsNodeData &data) {
    return ranupdateexclusive == 0;
}
}}

namespace NRadEngine {
void NRadGame::CR14SyncLevelLoadsNode::UpdateExclusive() {
    CR14Game *game = static_cast<CR14Game *>(GameSpaceMT(kEmptySymbol)->GetST()->Game());
    game->WaitOnLevelLoads(waitoninactivegamespaces);
    ranupdateexclusive = 1;
}
}
