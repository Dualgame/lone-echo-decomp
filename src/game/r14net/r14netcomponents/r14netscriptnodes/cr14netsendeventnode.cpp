#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsendeventnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/components/scomponentid.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14netgameevents.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetSendEventNode::CR14NetSendEventNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14NetSendEventNode::Enter(const SR14NetSendEventNodeData &data) {
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    CR14NetGameMT *netgame = gamespace->GameMT<CR14Game>()->NetGameMT();
    const SComponentID scriptid = ScriptComponentID();
    SR14NetComponentEvent msg;
    msg.data.name = data.name;
    msg.data.actor = gamespace->ActorName(scriptid.actor);
    msg.data.nodeid = gamespace->ActorNodeID(scriptid.actor);
    msg.data.poolidx = scriptid.actor.poolidx;
    msg.data.component = scriptid.componentname;
    msg.teamid = data.teamid;
    msg.relay = data.relay != 0;
    netgame->Broadcast(msg, SPeer(data.peer), SPeer(data.excludepeer), CBroadcaster::kReliable);
}
}}

void NRadEngine::NRadGame::CR14NetSendEventNode::Exit(const ::NRadEngine::NRadGame::SR14NetSendEventNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14NetSendEventNode::Update(const ::NRadEngine::NRadGame::SR14NetSendEventNodeData &) { return 0; }
