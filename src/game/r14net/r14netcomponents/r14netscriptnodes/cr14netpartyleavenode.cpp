#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyleavenode.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"

void NRadEngine::NRadGame::CR14NetPartyLeaveNode::Enter(const ::NRadEngine::NRadGame::SR14NetPartyLeaveNodeData &) {}
void NRadEngine::NRadGame::CR14NetPartyLeaveNode::Exit(const ::NRadEngine::NRadGame::SR14NetPartyLeaveNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetPartyLeaveNode::Update(const SR14NetPartyLeaveNodeData &data) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    if (netgame)
        netgame->DeferredPartyLeave();
    return 0;
}
}}
