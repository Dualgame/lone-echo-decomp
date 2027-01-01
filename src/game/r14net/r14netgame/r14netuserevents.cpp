#include "game/r14net/r14netgame/r14netuserevents.h"
#include "engine/libs/crypt/crypt.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14net/r14netgame/cr14netgame.h"

namespace NRadEngine { namespace NRadGame {
void SR14NetUserAssignTeamRequest::Send(CR14NetGameMT &net, unsigned short teamid_)
{
    userid = net.UserId();
    teamid = teamid_;
    unused = 0;
    net.Broadcast(*this, net.Server(), CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetUserVoipEvent::Send(CR14NetGameMT &net, char *buf, unsigned __int64 sz, SPeer p, unsigned __int64 dst) { net.Broadcast(*this, buf, sz, p, dst + frame); }
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetServerFrameMsg::Send(CR14NetGameMT &net, unsigned __int64 dst) { net.Broadcast(*this, SPeer::kSelfAndAllPeers, dst); }
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetClientPingResponseMsg::Send(CR14NetGameMT &net, unsigned __int64 dst) { net.Broadcast(*this, net.Server(), dst); }
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetUserPingEstMsg::Send(CR14NetGameMT &net, unsigned __int64 dst) { net.Broadcast(*this, SPeer::kSelfAndAllPeers, dst); }
}}
