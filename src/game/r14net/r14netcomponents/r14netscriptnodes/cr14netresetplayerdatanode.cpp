#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netresetplayerdatanode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetResetPlayerDataNode::CR14NetResetPlayerDataNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14NetResetPlayerDataNode::Enter(const SR14NetResetPlayerDataNodeData &data) {
    CR14NetGameMT &netgame = *SComponentNodeUtils::GameSpaceMT(*context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    netgame.DeferredResetPlayerData();
}
}}

void NRadEngine::NRadGame::CR14NetResetPlayerDataNode::Exit(const ::NRadEngine::NRadGame::SR14NetResetPlayerDataNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14NetResetPlayerDataNode::Update(const ::NRadEngine::NRadGame::SR14NetResetPlayerDataNodeData &) { return 0; }
