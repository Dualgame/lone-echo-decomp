#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprocesspostmatchstatsnode.h"

void NRadEngine::NRadGame::CR14NetProcessPostMatchStatsNode::Enter(const ::NRadEngine::NRadGame::SR14NetProcessPostMatchStatsNodeData &) {}
void NRadEngine::NRadGame::CR14NetProcessPostMatchStatsNode::Exit(const ::NRadEngine::NRadGame::SR14NetProcessPostMatchStatsNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetProcessPostMatchStatsNode::Update(const SR14NetProcessPostMatchStatsNodeData &data) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
netgame->DeferredProcessPostMatchStats();
return 0;
}
}}
