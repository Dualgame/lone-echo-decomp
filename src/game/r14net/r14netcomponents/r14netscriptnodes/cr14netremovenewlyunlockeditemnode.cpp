#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netremovenewlyunlockeditemnode.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"

void NRadEngine::NRadGame::CR14NetRemoveNewlyUnlockedItemNode::Enter(const ::NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData &) {}
void NRadEngine::NRadGame::CR14NetRemoveNewlyUnlockedItemNode::Exit(const ::NRadEngine::NRadGame::SR14NetRemoveNewlyUnlockedItemNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetRemoveNewlyUnlockedItemNode::Update(const SR14NetRemoveNewlyUnlockedItemNodeData &data) {
    CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    netgame->DeferredRemoveNewlyUnlockedItem(data.name);
    return 0;
}
}}
