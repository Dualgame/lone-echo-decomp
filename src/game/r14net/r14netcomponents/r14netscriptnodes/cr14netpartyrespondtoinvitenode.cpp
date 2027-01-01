#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyrespondtoinvitenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetPartyRespondToInviteNode::Enter(const ::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData &) {}

void NRadEngine::NRadGame::CR14NetPartyRespondToInviteNode::Exit(const ::NRadEngine::NRadGame::SR14NetPartyRespondToInviteNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetPartyRespondToInviteNode::Update(const SR14NetPartyRespondToInviteNodeData &data) {
if (data.index == 0xffffffff) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPartyRespondToInvite unassigned index ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame) {
if (data.accept)
    netgame->DeferredPartyAcceptInvite(data.index);
else
    netgame->DeferredPartyDismissInvite(data.index);
}
return 0;
}
}}
