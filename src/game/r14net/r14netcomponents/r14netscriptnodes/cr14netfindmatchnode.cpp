#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfindmatchnode.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetFindMatchNode::Enter(const ::NRadEngine::NRadGame::SR14NetFindMatchNodeData &) {}

void NRadEngine::NRadGame::CR14NetFindMatchNode::Exit(const ::NRadEngine::NRadGame::SR14NetFindMatchNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14NetFindMatchNode::Update(const SR14NetFindMatchNodeData &data) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (netgame)
        netgame->DeferredFindMatch(data.settings);
    return 0;
}
}
