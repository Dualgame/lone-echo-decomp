#include "game/r14/r14components/r14scriptnodes/cr14loadgamenode.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14LoadGameNode::CR14LoadGameNode() : executed(0) {}

namespace NRadEngine { namespace NRadGame {
void CR14LoadGameNode::Enter(const SR14LoadGameNodeData &data) {
    slot = data.slot;
    filename = data.filename;
}
}}

void NRadEngine::NRadGame::CR14LoadGameNode::Exit(const ::NRadEngine::NRadGame::SR14LoadGameNodeData &) {}
namespace NRadEngine {
__int64 NRadGame::CR14LoadGameNode::Update(const SR14LoadGameNodeData &) {
    if (!executed) {
        RegisterExclusiveUpdate(&CR14LoadGameNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
        return -1;
    }
    return 0;
}
}

namespace NRadEngine {
void NRadGame::CR14LoadGameNode::UpdateExclusive() {
    CR14Game *game = static_cast<CR14Game *>(GameSpaceMT(kEmptySymbol)->GetST()->Game());
    game->LoadGame(slot.Ascii(), filename.Ascii());
    executed = 1;
}
}
