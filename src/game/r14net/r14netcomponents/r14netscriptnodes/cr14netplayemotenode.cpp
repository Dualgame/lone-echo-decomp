#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netplayemotenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetPlayEmoteNode::Enter(const ::NRadEngine::NRadGame::SR14NetPlayEmoteNodeData &) {}

void NRadEngine::NRadGame::CR14NetPlayEmoteNode::Exit(const ::NRadEngine::NRadGame::SR14NetPlayEmoteNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetPlayEmoteNode::Update(const SR14NetPlayEmoteNodeData &data) {
if (data.emoteslot == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPlayEmoteNode has an invalid emote slot ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetPlayEmoteNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
netgame->DeferredPlayEmote(netgame->UserId(), data.emoteslot);
return 0;
}
}}
