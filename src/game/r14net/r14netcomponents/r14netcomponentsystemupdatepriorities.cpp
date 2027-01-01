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
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "game/r14net/r14netcomponents/cr14netleaderboarduics.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/cmodelcs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "engine/libs/components/canimationcs.h"
#include "game/r14/r14components/cr14handanimatorcs.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "game/r14net/r14netcomponents/cr14netvoipbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14playerbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
namespace NRadEngine {
namespace NRadGame {
void R14NetRegisterComponentSystemUpdates(CncaGameSpace &gs)
{
    gs.RegisterUpdate<CR14NetVoipReceiverCS>(&CR14NetVoipReceiverCS::UpdateDecode, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14NetLeaderboardUICS>(&CR14NetLeaderboardUICS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14NetPhysicsCS>(&CR14NetPhysicsCS::UpdateBeforePhysics, 0x0, 0x1, 0, 0);
    gs.RegisterUpdate<CR14RemotePlayerCS>(&CR14RemotePlayerCS::UpdateBeforeScripts, 0x0, 0x2, 0, 0);
    gs.RegisterUpdate<CR14NetPunchableCS>(&CR14NetPunchableCS::UpdateBeforeScripts, 0x0, 0x2, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CPhysicsCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14RemotePlayerCS>(&CR14RemotePlayerCS::UpdateLODPhysics, 0x3, 0xfff, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CR14NetPhysicsCS::Identity_(), CModelCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14NetTouchInteractCS>(&CR14NetTouchInteractCS::UpdateAfterPlayer, 0x1002, 0x1002, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14NetPunchableCS>(&CR14NetPunchableCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14NetPunchCS>(&CR14NetPunchCS::Update, 0x2000, 0x3ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14NetPhysicsCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14FrisbeeCS>(&CR14FrisbeeCS::PreUpdatePhysics, 0x2000, 0x2002, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CR14BodyCS::Identity_(), CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14RemotePlayerCS>(&CR14RemotePlayerCS::UpdatePoseForPhysics, 0x2004, 0x2004, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CR14BodyCS::Identity_(), CAnimationCS::Identity_(), CR14HandAnimatorCS::Identity_(), CModelCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14NetBotCS>(&CR14NetBotCS::UpdateBody, 0x2006, 0x2006, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CPhysicsCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14FrisbeeCS>(&CR14FrisbeeCS::PostUpdatePhysics, 0x8001, 0x8001, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14NetVoipBroadcasterCS>(&CR14NetVoipBroadcasterCS::UpdateEncode, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14NetVoipReceiverCS>(&CR14NetVoipReceiverCS::UpdateCleanup, 0x8001, 0x9ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14BodyCS::Identity_(), CAnimationCS::Identity_(), CR14HandAnimatorCS::Identity_(), CModelCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14RemotePlayerCS>(&CR14RemotePlayerCS::UpdateBody, 0x8002, 0x8002, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14PlayerBroadcasterCS>(&CR14PlayerBroadcasterCS::UpdateCollisionPrediction, 0x8002, 0x8004, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CModelCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14NetPhysicsCS>(&CR14NetPhysicsCS::UpdateAfterPhysics, 0x8003, 0x8003, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14NetSpectatorCameraCS>(&CR14NetSpectatorCameraCS::Update, 0x8004, 0x8004, 0, 0);
    gs.RegisterUpdate<CR14PlayerBroadcasterCS>(&CR14PlayerBroadcasterCS::UpdateAfterPhysics, 0x800a, 0x9ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14BodyCS::Identity_(), CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14RemotePlayerCS>(&CR14RemotePlayerCS::UpdateCachePoseForPhysics, 0x800a, 0x9ffe, 0, compsysaccess);
    }
}
}
}
