#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netjoinfoundmatchnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

void NRadEngine::NRadGame::CR14NetJoinFoundMatchNode::Enter(const ::NRadEngine::NRadGame::SR14NetJoinFoundMatchNodeData &) {}
void NRadEngine::NRadGame::CR14NetJoinFoundMatchNode::Exit(const ::NRadEngine::NRadGame::SR14NetJoinFoundMatchNodeData &) {}

namespace NRadEngine {
__int64 NRadGame::CR14NetJoinFoundMatchNode::Update(const SR14NetJoinFoundMatchNodeData &) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    netgame->ScheduleLeaveForMatch();
    return 0;
}
}
