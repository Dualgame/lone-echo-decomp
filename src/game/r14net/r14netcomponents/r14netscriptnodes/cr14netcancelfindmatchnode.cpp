#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netcancelfindmatchnode.h"

void NRadEngine::NRadGame::CR14NetCancelFindMatchNode::Enter(const ::NRadEngine::NRadGame::SR14NetCancelFindMatchNodeData &) {}
void NRadEngine::NRadGame::CR14NetCancelFindMatchNode::Exit(const ::NRadEngine::NRadGame::SR14NetCancelFindMatchNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetCancelFindMatchNode::Update(const SR14NetCancelFindMatchNodeData &data) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
netgame->DeferredCancelFindMatch();
return 0;
}
}}
