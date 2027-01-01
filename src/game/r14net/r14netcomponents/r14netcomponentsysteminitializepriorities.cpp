#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "game/r14net/r14netcomponents/cr14netleaderboarduics.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14netvoipbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "game/r14net/r14netcomponents/cr14playerbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netteleportgroupcs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
namespace NRadEngine {
namespace NRadGame {
void R14NetRegisterComponentSystemInitMethods(CncaGameSpace &gs)
{
    gs.RegisterInit<CR14FrisbeeCS>(&CR14FrisbeeCS::Initialize, 0);
    gs.RegisterInit<CR14NetBotCS>(&CR14NetBotCS::Initialize, 0);
    gs.RegisterInit<CR14NetLeaderboardUICS>(&CR14NetLeaderboardUICS::Initialize, 0);
    gs.RegisterInit<CR14NetPhysicsCS>(&CR14NetPhysicsCS::Initialize, 0);
    gs.RegisterInit<CR14NetSpectatorCameraCS>(&CR14NetSpectatorCameraCS::Initialize, 0);
    gs.RegisterInit<CR14NetPunchCS>(&CR14NetPunchCS::Initialize, 0);
    gs.RegisterInit<CR14NetPunchableCS>(&CR14NetPunchableCS::Initialize, 0);
    gs.RegisterInit<CR14NetTouchInteractCS>(&CR14NetTouchInteractCS::Initialize, 0);
    gs.RegisterInit<CR14NetVoipBroadcasterCS>(&CR14NetVoipBroadcasterCS::Initialize, 0);
    gs.RegisterInit<CR14NetVoipReceiverCS>(&CR14NetVoipReceiverCS::Initialize, 0);
    gs.RegisterInit<CR14PlayerBroadcasterCS>(&CR14PlayerBroadcasterCS::Initialize, 0);
    gs.RegisterInit<CR14NetTeleportGroupCS>(&CR14NetTeleportGroupCS::Initialize, 0);
    gs.RegisterInit<CR14RemotePlayerCS>(&CR14RemotePlayerCS::Initialize, 0);
    gs.SetInitPriority<CR14NetVoipReceiverCS>(&CR14NetVoipReceiverCS::Initialize, 15);
    gs.SetInitPriority<CR14NetLeaderboardUICS>(&CR14NetLeaderboardUICS::Initialize, 25);
    gs.SetInitPriority<CR14NetBotCS>(&CR14NetBotCS::Initialize, 38);
    gs.SetInitPriority<CR14NetPhysicsCS>(&CR14NetPhysicsCS::Initialize, 38);
    gs.SetInitPriority<CR14NetTouchInteractCS>(&CR14NetTouchInteractCS::Initialize, 40);
    gs.SetInitPriority<CR14FrisbeeCS>(&CR14FrisbeeCS::Initialize, 42);
    gs.SetInitPriority<CR14RemotePlayerCS>(&CR14RemotePlayerCS::Initialize, 44);
    gs.SetInitPriority<CR14NetSpectatorCameraCS>(&CR14NetSpectatorCameraCS::Initialize, 45);
    gs.SetInitPriority<CR14NetPunchCS>(&CR14NetPunchCS::Initialize, 84);
    gs.SetInitPriority<CR14PlayerBroadcasterCS>(&CR14PlayerBroadcasterCS::Initialize, 85);
}
}
}
