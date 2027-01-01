#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netstopemotenode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetStopEmoteNode::Enter(const ::NRadEngine::NRadGame::SR14NetStopEmoteNodeData &) {}

void NRadEngine::NRadGame::CR14NetStopEmoteNode::Exit(const ::NRadEngine::NRadGame::SR14NetStopEmoteNodeData &) {}
namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredStopEmote(SR14NetUserId userid) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, SR14NetUserId>::QueueMethod(__MethodQueue(), this, &CR14NetGame::StopEmote, userid); }
__int64 CR14NetStopEmoteNode::Update(const SR14NetStopEmoteNodeData &) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetStopEmoteNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                    context->script->name.String(), context->currentnode); } while (0);
return 0;
}
netgame->DeferredStopEmote(netgame->UserId());
return 0;
}
}}
