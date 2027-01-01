#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netreturntolobbynode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

void NRadEngine::NRadGame::CR14NetReturnToLobbyNode::Enter(const ::NRadEngine::NRadGame::SR14NetReturnToLobbyNodeData &) {}
void NRadEngine::NRadGame::CR14NetReturnToLobbyNode::Exit(const ::NRadEngine::NRadGame::SR14NetReturnToLobbyNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14NetReturnToLobbyNode::Update(const SR14NetReturnToLobbyNodeData &) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    netgame->ScheduleReturnToLobby();
    return 0;
}
}
