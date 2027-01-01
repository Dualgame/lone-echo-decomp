#include "game/r14/r14components/r14scriptnodes/cr14refreshsaveslotsnode.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14RefreshSaveSlotsNode::CR14RefreshSaveSlotsNode() { executed = 0; }
void NRadEngine::NRadGame::CR14RefreshSaveSlotsNode::Enter(const ::NRadEngine::NRadGame::SR14RefreshSaveSlotsNodeData &) {}

void NRadEngine::NRadGame::CR14RefreshSaveSlotsNode::Exit(const ::NRadEngine::NRadGame::SR14RefreshSaveSlotsNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14RefreshSaveSlotsNode::Update(const SR14RefreshSaveSlotsNodeData &) {
    if (!executed) {
        RegisterExclusiveUpdate(&CR14RefreshSaveSlotsNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
        return -1;
    }
    return 0;
}
}

namespace NRadEngine {
void NRadGame::CR14RefreshSaveSlotsNode::UpdateExclusive() {
    CR14Game *game = static_cast<CR14Game *>(GameSpaceMT(kEmptySymbol)->GetST()->Game());
    game->RefreshSaveSlots();
    executed = 1;
}
}
