#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartysendinvitenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetPartySendInviteNode::Enter(const ::NRadEngine::NRadGame::SR14NetPartySendInviteNodeData &) {}

void NRadEngine::NRadGame::CR14NetPartySendInviteNode::Exit(const ::NRadEngine::NRadGame::SR14NetPartySendInviteNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetPartySendInviteNode::Update(const SR14NetPartySendInviteNodeData &data) {
if (data.index == 0xffffffff) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPartySendInvite unassigned index ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame)
    netgame->DeferredPartySendInvite(data.index);
return 0;
}
}}
