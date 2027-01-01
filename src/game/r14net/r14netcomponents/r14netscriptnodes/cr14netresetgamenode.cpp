#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/cr14netgameplay.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netresetgamenode.h"
#include "game/r14/r14utils/cr14damagetypes.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetResetGameNode::CR14NetResetGameNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14NetResetGameNode::Enter(const SR14NetResetGameNodeData &data) {
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(*context, kEmptySymbol);
    CR14NetGameMT *netgame = gamespace->GameMT<CR14Game>()->NetGameMT();
    CR14NetGameplayMT &gameplay = netgame->GameplayMT();
    gameplay.DeferredResetGame();
}
}}

void NRadEngine::NRadGame::CR14NetResetGameNode::Exit(const ::NRadEngine::NRadGame::SR14NetResetGameNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14NetResetGameNode::Update(const ::NRadEngine::NRadGame::SR14NetResetGameNodeData &) { return 0; }
