#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyrefreshinvitableusersnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { namespace NRadGame {
inline CDeferredMethodMarker CR14NetGame::DeferredMethodMarker() const { return methodqueue.GetMarker(); }
inline void CR14NetGame::DeferredPartyRefreshInvitableUsers() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PartyRefreshInvitableUsers); }
void CR14NetPartyRefreshInvitableUsersNode::Enter(const SR14NetPartyRefreshInvitableUsersNodeData &) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame) {
netgame->DeferredPartyRefreshInvitableUsers();
marker = netgame->DeferredMethodMarker();
}
}
}}
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyrefreshinvitableusersnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

void NRadEngine::NRadGame::CR14NetPartyRefreshInvitableUsersNode::Exit(const ::NRadEngine::NRadGame::SR14NetPartyRefreshInvitableUsersNodeData &) {}

namespace NRadEngine { namespace NRadGame {
__int64 CR14NetPartyRefreshInvitableUsersNode::Update(const SR14NetPartyRefreshInvitableUsersNodeData &) {
if (!marker.Valid())
return 0;
if (!marker.Ready())
return -1;
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame && netgame->PartyRefreshingInvitableUsers())
return -1;
return 0;
}
}}
