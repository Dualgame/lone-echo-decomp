#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfetchprofilenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetFetchProfileNode::Enter(const SR14NetFetchProfileNodeData &data) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame)
    requestid = netgame->DeferredFetchProfile(UserAccountID(static_cast<unsigned __int64>(data.accountid)));
}
}}
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfetchprofilenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

void NRadEngine::NRadGame::CR14NetFetchProfileNode::Exit(const ::NRadEngine::NRadGame::SR14NetFetchProfileNodeData &) {}

namespace NRadEngine { namespace NRadGame {
__int64 CR14NetFetchProfileNode::Update(const SR14NetFetchProfileNodeData &data) {
if (Time() < data.timeout) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame) {
if (requestid.Ready() && netgame->ProfileReceived(requestid.Get()))
    return 0;
return -1;
}
}
return 0;
}
}}
