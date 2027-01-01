#include "game/r14/r14components/r14scriptnodes/cr14savegamenode.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14SaveGameNode::CR14SaveGameNode() : executed(0) { keysave = 0; }

namespace NRadEngine { namespace NRadGame {
void CR14SaveGameNode::Enter(const SR14SaveGameNodeData &data) {
    title = data.title;
    keysave = data.keysave;
}
}}

void NRadEngine::NRadGame::CR14SaveGameNode::Exit(const ::NRadEngine::NRadGame::SR14SaveGameNodeData &) {}
namespace NRadEngine {
__int64 NRadGame::CR14SaveGameNode::Update(const SR14SaveGameNodeData &) {
    if (!executed) {
        RegisterExclusiveUpdate(&CR14SaveGameNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
        return -1;
    }
    return 0;
}
}

namespace NRadEngine {
void NRadGame::CR14SaveGameNode::UpdateExclusive() {
    CR14Game *game = static_cast<CR14Game *>(GameSpaceMT(kEmptySymbol)->GetST()->Game());
    game->AutosaveGame(title.Ascii(), keysave);
    executed = 1;
}
}
