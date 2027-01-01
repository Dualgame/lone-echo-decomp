#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocklobbynode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetLockLobbyNode::Enter(const ::NRadEngine::NRadGame::SR14NetLockLobbyNodeData &) {}

void NRadEngine::NRadGame::CR14NetLockLobbyNode::Exit(const ::NRadEngine::NRadGame::SR14NetLockLobbyNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetLockLobbyNode::Update(const SR14NetLockLobbyNodeData &data) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (!netgame->IsServer()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetLockLobbyNode attempted to execute on a client ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 1;
}
netgame->DeferredLockLobby(data.lock);
return 0;
}
}}
