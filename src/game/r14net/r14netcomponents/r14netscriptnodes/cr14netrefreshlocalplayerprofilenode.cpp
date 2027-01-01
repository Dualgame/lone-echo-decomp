#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netrefreshlocalplayerprofilenode.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"

void NRadEngine::NRadGame::CR14NetRefreshLocalPlayerProfileNode::Enter(const ::NRadEngine::NRadGame::SR14NetRefreshLocalPlayerProfileNodeData &) {}
void NRadEngine::NRadGame::CR14NetRefreshLocalPlayerProfileNode::Exit(const ::NRadEngine::NRadGame::SR14NetRefreshLocalPlayerProfileNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetRefreshLocalPlayerProfileNode::Update(const SR14NetRefreshLocalPlayerProfileNodeData &data) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    netgame->DeferredRefreshLocalPlayerProfile();
    return 0;
}
}}
