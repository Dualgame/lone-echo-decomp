#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netvoipmuteusernode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetVoipMuteUserNode::CR14NetVoipMuteUserNode() {}
namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredVoipMuteUser(SR14NetUserId userid, unsigned int mute) { CDeferredMethodQueue::SFunctor2<void, CR14NetGame, SR14NetUserId, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::VoipMuteUser, userid, mute); }
inline void CR14NetGame::DeferredVoipMuteAll() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::VoipMuteAll); }
inline void CR14NetGame::DeferredVoipUnmuteAll() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::VoipUnmuteAll); }
void CR14NetVoipMuteUserNode::Enter(const SR14NetVoipMuteUserNodeData &data) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
SR14NetUserId userid(data.userid);
if (data.muteall)
netgame->DeferredVoipMuteAll();
else if (data.unmuteall)
netgame->DeferredVoipUnmuteAll();
else
netgame->DeferredVoipMuteUser(userid, data.mute);
}
}}

void NRadEngine::NRadGame::CR14NetVoipMuteUserNode::Exit(const ::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14NetVoipMuteUserNode::Update(const ::NRadEngine::NRadGame::SR14NetVoipMuteUserNodeData &) { return 0; }
