#include "game/r14net/r14netcomponents/cr14playerbroadcastercs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/halfvectors.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "game/r14/r14prencasystems/cr14handcontroller.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include <float.h>
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netvoipbroadcastercs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine { namespace NRadGame { namespace R14MP { SR14MPSettings &Settings(); } } }
namespace NRadEngine {
extern const unsigned __int64 kMaxBoxCycleSize;
extern const unsigned __int64 kEnableMailboxCycling;
extern const unsigned __int64 kEnableRemoteMirrorBot;
extern const unsigned __int64 kR14NetRayCastForPlayerCollision;
extern const float kNetPlayerMaxPredictTime;
}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerBroadcasterCS::InitPlayerBroadcasterCI(SR14PlayerBroadcasterCI &ci, const SR14PlayerBroadcasterCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = uint16_(dataidx);
    ci.collisiontime = 0;
    ci.userid = SR14NetUserId::kInvalid;
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerBroadcasterCS::DetachHoldingRemotePlayer()
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    CR14PlayerNavCS::MT *navcs = playernav.ComponentSystem<CR14PlayerNavCS>();
    CThreadData<CStackAllocator, 0> stkalloc;
    CStack<SCompactPoolHandle, CTable> rpstack(CMemParmsT<unsigned __int64>(net.NumRemoteUsers(), 0, stkalloc));
    CSet<SCompactPoolHandle, CTable> rpvisited(CMemParmsT<unsigned __int64>(net.NumRemoteUsers(), 0, stkalloc));
    for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
        const EArm arm = (EArm)armidx;
        SCompactPoolHandle hcomp = rpcs->HeldRemotePlayer(arm);
        if (!rpcs->IsComponentValid(hcomp))
            continue;
        rpstack.Push(hcomp);
        SCompactPoolHandle rpchndl;
        while (rpstack.Pop(rpchndl)) {
            if (rpvisited.Contains(rpchndl))
                continue;
            rpvisited.Add(rpchndl);
            for (unsigned __int64 remotearmidx = 0; remotearmidx < 2; ++remotearmidx) {
                SR14NetUserId helduserid = rpcs->HoldingOnto(rpchndl, (EArm)remotearmidx);
                if (helduserid == SR14NetUserId::kInvalid)
                    continue;
                if (helduserid == net.UserId()) {
                    if (rpchndl == hcomp)
                        navcs->DeferredForceReleaseHeldObject(playernav.Component(), arm, 0);
                    SR14ForcePushPlayer msg;
                    const C3Vector detachforce(R14MP::Settings().detachforce);
                    C3Vector handvel = navcs->HandVelWorld(playernav.Component(), arm, 0.02f, 0);
                    msg.velocity = handvel.Normalized() * detachforce;
                    msg.userid = rpcs->UserId(rpchndl);
                    net.Broadcast(msg, SPeer::kSelfAndAllPeers, CBroadcaster::kReliable);
                } else if (net.IsRemoteUser(helduserid)) {
                    SCompactPoolHandle pushme = rpcs->HandleFromUserId(helduserid);
                    RAD_ASSERT(rpcs->IsComponentValid(pushme));
                    rpstack.Push(pushme);
                }
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerBroadcasterCS::ForcePushPlayerListener(const SMsg<SR14ForcePushPlayer> &msg)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (msg->userid == net.UserId()) {
        CR14PlayerNavCS::MT *navcs = playernav.ComponentSystem<CR14PlayerNavCS>();
        for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
            EArm arm = (EArm)armidx;
            SCompactPoolHandle held = rpcs->HeldRemotePlayer(arm);
            if (rpcs->IsComponentValid(held))
                navcs->DeferredForceReleaseHeldObject(playernav.Component(), arm, 0);
        }
        navcs->DeferredSetVelocity(playernav.Component(), msg->velocity);
    } else if (net.IsServer()) {
        net.Broadcast(*msg, SPeer::kAllPeers, CBroadcaster::kReliable);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerBroadcasterCS::OnEnabledAfterComponents() {
    CR14NetGame *net = gamespace->GameMT<CR14Game>()->NetGame();
    net->Listen(this, &CR14PlayerBroadcasterCS::ForcePushPlayerListener);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerBroadcasterCS::OnDisabledBeforeComponents() {
    gamespace->GameMT<CR14Game>()->GetST()->NetGame()->UnlistenAll(this);
}
}}

namespace NRadEngine { namespace NRadGame {

CR14PlayerBroadcasterCS::CR14PlayerBroadcasterCS(const ::NRadEngine::CComponentSystemInit & init)
    : ::NRadEngine::CComponentSystem(init),
      datatable(0),
      components(),
      plrmailboxid(~0ull),
      playernav(),
      punch(),
      punchable(),
      touchanimblenders(),
      handgestureoverride(),
      rpcs(0) {}

}}

namespace NRadEngine { namespace NRadGame {
CR14PlayerBroadcasterCS::~CR14PlayerBroadcasterCS() {}
}}
namespace NRadEngine { namespace NRadGame {
void CR14PlayerBroadcasterCS::Connect(SActor actor, SR14NetUserId userid) {
    components.Get(Component(actor, kEmptySymbol)).userid = userid;
    CncaGameSpace *gs = gamespace->GetST();
    CR14NetPhysicsCS *netphysics = gs->FindComponentSystem<CR14NetPhysicsCS>();
    SCompactPoolHandle physics = netphysics->Component(actor, kEmptySymbol);
    netphysics->SetOwner(physics, userid, 0);
    gs->FindComponentSystem<CR14NetVoipBroadcasterCS>()->Connect(actor, userid);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14PlayerBroadcasterCS::Disconnect(SActor actor) {
    CncaGameSpace *gs = gamespace->GetST();
    gs->FindComponentSystem<CR14NetVoipBroadcasterCS>()->Disconnect(actor);
    CR14NetPhysicsCS *netphysics = gs->FindComponentSystem<CR14NetPhysicsCS>();
    SCompactPoolHandle physics = netphysics->Component(actor, kEmptySymbol);
    netphysics->SetOwner(physics, SR14NetUserId::kInvalid);
    components.Get(Component(actor, kEmptySymbol)).userid = SR14NetUserId::kInvalid;
}
}}
namespace NRadEngine {
extern const float kR14NetPlayerSendRateHigh;
extern const float kR14NetPlayerSendRateLow;
}
namespace NRadEngine { namespace NRadGame {
int CR14PlayerBroadcasterCS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN((InitializeComponentsFromData<CR14PlayerBroadcasterCS, SR14PlayerBroadcasterCD::SProperties, SR14PlayerBroadcasterCI>(datatable, components, &CR14PlayerBroadcasterCS::InitPlayerBroadcasterCI, 0)));
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playernav.Valid()) return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14playerbroadcastercs.cpp", 0xd9, RAD_SYM("RAD:DATA ERROR"), "Could not find player nav component on player!");
    touchanimblenders.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    handgestureoverride.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    punch.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    punchable.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    rpcs = gamespace->FindComponentSystemMT<CR14RemotePlayerCS>();
    plrmailboxid = ~0ull;
    lastsendtime = 0;
    lastsendoverflow = 0;
    sendintervalhigh = static_cast<unsigned __int64>(1000000.0f / kR14NetPlayerSendRateHigh);
    sendintervallow = static_cast<unsigned __int64>(1000000.0f / kR14NetPlayerSendRateLow);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14PlayerBroadcasterCS::Finalize()
{
    RAD_CHECK_RETURN(CComponentSystem::Finalize());
    if (plrmailboxid == ~0ull) {
        CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
        plrmailboxid = net.AllocMailboxRange(kMaxBoxCycleSize * 15);
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14PlayerBroadcasterCS::Shutdown()
{
    if (plrmailboxid != ~0ull) {
        CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
        net.FreeMailboxRange(plrmailboxid, kMaxBoxCycleSize * 15);
        plrmailboxid = ~0ull;
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerBroadcasterCS::UpdateCollisionPrediction()
{
    CR14Game::MT *gamemt = (CR14Game::MT *)gamespace->GameMT();
    CR14NetGameMT &net = *gamemt->NetGameMT();
    CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle playernavcomp = playernav.Component();
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14PlayerBroadcasterCI &ci = components.entries[entryidx];
        ci.collisiontime = 0xff;
        if (kR14NetRayCastForPlayerCollision && !net.IsBot(ci.userid)) {
            CTransfQ finalxf(playercs->FinalTransform(playernavcomp));
            C3Vector velocity = playercs->Velocity(playernavcomp);
            if (velocity.SquaredMag() > 4.76837158e-07f) {
                const float speed = velocity.Mag();
                const C3Vector veldir = velocity / speed;
                CRay r;
                r.origin = finalxf.T();
                r.dir = veldir;
                SDynRayQueryResults dynhit;
                const float maxdist = speed * kNetPlayerMaxPredictTime;
                float dynlen = maxdist;
                SPhQueryCollisionRequest req(r.origin, r.origin + r.dir * dynlen);
                req.bsettype = CFlagsT<unsigned int, 1>(0);
                req.bodymask = CFlagsT<unsigned int, 1>(7);
                req.opts.dynamics = 1;
                req.opts.statics = 1;
                req.opts.statcomp = 0;
                req.opts.effects = 0;
                gamespace->QueryCollision(req, CPhId());
                const unsigned int dynintersected = req.hit != 0xffffffff;
                float hitdist = FLT_MAX;
                if (dynintersected)
                    hitdist = CMath::Min(req.toc * dynlen, hitdist);
                const float mindist = 0.2f;
                if (!dynintersected) {
                    ci.collisiontime = 0xff;
                } else if (hitdist > mindist) {
                    float collisiontime = (hitdist - mindist) / speed;
                    collisiontime = CMath::Min(collisiontime, kNetPlayerMaxPredictTime);
                    const float distpercent = collisiontime / kNetPlayerMaxPredictTime;
                    const unsigned char quantizedtime = (unsigned char)(255.0f * distpercent);
                    ci.collisiontime = quantizedtime;
                } else {
                    ci.collisiontime = 0;
                }
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerBroadcasterCS::UpdateAfterPhysics()
{
    CR14Game::MT *gamemt = (CR14Game::MT *)gamespace->GameMT();
    CR14NetGameMT &net = *gamemt->NetGameMT();
    CR14PlayerNavCS::MT *playercs = playernav.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle playernavcomp = playernav.Component();
    if (!net.NumRemoteUsers())
        return;
    SR14NetPlayerStateMsg playerstatemsg;
    playerstatemsg.sendtime = net.FrameTimeStampMicroSeconds();
    SR14NetPlayerState &state = playerstatemsg.playerstate;
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14PlayerBroadcasterCI &ci = components.entries[entryidx];
        RAD_ASSERT(net.IsGhost(ci.userid) == false);
        playerstatemsg.userid = ci.userid;
        unsigned int sendstate = 1;
        if (!net.IsBot(ci.userid)) {
            CTransfQ finalxf(playercs->FinalTransform(playernavcomp));
            CTransfQ xf(playercs->Transform(playernavcomp));
            state.ori = xf.R();
            state.usingtouch = CGlobal<CR14Game>(0)->UseTouchControls() != 0;
            CTransfQ lhandtrans(C3Vector(0.0f), CQuaternion());
            CTransfQ rhandtrans(C3Vector(0.0f), CQuaternion());
            if (CGlobal<CR14Game>(0)->UseTouchControls()) {
                CTransfQ handxf(playercs->FinalLeftHandTransform(playernavcomp, 1));
                lhandtrans = handxf;
                lhandtrans.T() = lhandtrans.T() - finalxf.T();
                handxf = CTransfQ(playercs->FinalRightHandTransform(playernavcomp, 1));
                rhandtrans = handxf;
                rhandtrans.T() = rhandtrans.T() - finalxf.T();
            } else {
                lhandtrans.T() = playercs->HandController(playernavcomp).AttachedPosition(eLeftArm);
                rhandtrans.T() = playercs->HandController(playernavcomp).AttachedPosition(eRightArm);
                lhandtrans.T() -= finalxf.T();
                rhandtrans.T() -= finalxf.T();
            }
            state.lefthandoffset = lhandtrans.T();
            state.lefthandori = lhandtrans.R();
            state.righthandoffset = rhandtrans.T();
            state.righthandori = rhandtrans.R();
            state.lattached = playercs->AttachedToStaticCollision(playernavcomp, eLeftArm) != 0;
            state.rattached = playercs->AttachedToStaticCollision(playernavcomp, eRightArm) != 0;
            CR14GameplayConstraintSolver::MT *solver = gamemt->GameplayConstraintSolverMT();
            state.grabbing = solver && (solver->AnchorBodyPart() == SR14ConstraintUtils::eLeftArm || solver->AnchorBodyPart() == SR14ConstraintUtils::eRightArm);
            CR14TouchAnimBlendersCS::MT *touchblenders = touchanimblenders.ComponentSystem<CR14TouchAnimBlendersCS>();
            CR14HandGestureOverrideCS::MT *gesturecs = handgestureoverride.ComponentSystem<CR14HandGestureOverrideCS>();
            state.lefthandtriggerblend = touchblenders->LeftTriggerBlend(touchanimblenders.Component());
            state.leftthumbup = gesturecs->ThumbUpState(eLeftArm) != 0;
            state.leftindexfingerpoint = gesturecs->IndexPointingState(eLeftArm) != 0;
            state.righthandtriggerblend = touchblenders->RightTriggerBlend(touchanimblenders.Component());
            state.rightthumbup = gesturecs->ThumbUpState(eRightArm) != 0;
            state.rightindexfingerpoint = gesturecs->IndexPointingState(eRightArm) != 0;
            const CR14NetPunchCS::MT *punchcs = punch.ComponentSystem<CR14NetPunchCS>();
            state.ltriggerdown = punchcs->PunchHeld(punch.Component(), eLeftArm) != 0;
            state.rtriggerdown = punchcs->PunchHeld(punch.Component(), eRightArm) != 0;
            state.headblocking = punchcs->HeadBlocking(punch.Component()) != 0;
            state.righthandblocking = punchcs->RightHandBlocking(punch.Component()) != 0;
            state.lefthandblocking = punchcs->LeftHandBlocking(punch.Component()) != 0;
            const CR14NetPunchableCS::MT *punchablecs = punchable.ComponentSystem<CR14NetPunchableCS>();
            state.stunned = punchablecs->Stunned(punchable.Component()) != 0;
            state.invulnerable = punchablecs->Invulnerable(punchable.Component()) != 0;
            SCompactPoolHandle hlrp = rpcs->HeldRemotePlayer(eLeftArm);
            SCompactPoolHandle hrrp = rpcs->HeldRemotePlayer(eRightArm);
            state.holdingontouserid[0] = rpcs->IsComponentValid(hlrp) ? rpcs->UserId(hlrp) : SR14NetUserId::kInvalid;
            state.holdingontouserid[1] = rpcs->IsComponentValid(hrrp) ? rpcs->UserId(hrrp) : SR14NetUserId::kInvalid;
            state.boosting = playercs->Boosting(playernavcomp) != 0;
            state.braking = playercs->Braking(playernavcomp) != 0;
            state.lthrusting = playercs->LeftThrusting(playernavcomp) != 0;
            state.rthrusting = playercs->RightThrusting(playernavcomp) != 0;
            state.collisiontime = ci.collisiontime;
        } else if (kEnableRemoteMirrorBot) {
            sendstate = 0;
            SR14NetUserId mirroruserid = net.UserId((unsigned short)2);
            if (net.HasUser(mirroruserid)) {
                CTable<CR14RemotePlayerCS::MT *> remoteplayers(CMemParmsT<unsigned __int64>(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
                gamespace->GlobalFindComponentSystemMT<CR14RemotePlayerCS>(&remoteplayers);
                for (unsigned __int64 i = 0; i < remoteplayers.Used(); ++i) {
                    CR14RemotePlayerCS::MT *remotecs = remoteplayers[i];
                    SCompactPoolHandle hmirror = remotecs->HandleFromUserId(mirroruserid);
                    if (remotecs->IsComponentValid(hmirror) && remotecs->NewStateThisFrame(hmirror)) {
                        const SR14NetPlayerState mirrorstate = remotecs->CurrentState(hmirror);
                        state = mirrorstate;
                        unsigned __int64 mailbox = plrmailboxid;
                        if (kEnableMailboxCycling)
                            mailbox += (gamemt->FrameCount() % kMaxBoxCycleSize) * 15;
                        playerstatemsg.Send(net, mailbox + net.UserSlot(ci.userid));
                        sendstate = 1;
                        playerstatemsg.sendtime = remotecs->CurrentStateSendTime(hmirror);
                        break;
                    }
                }
            }
        } else {
            SComponentID compid = components.owners[entryidx];
            CLocalComponentHandle<CTransformCS> hxf(gamespace, compid.actor, kEmptySymbol);
            CLocalComponentHandle<CR14NetPunchableCS> hpunchable(gamespace, compid.actor, kEmptySymbol);
            RAD_ASSERT(hxf.Valid());
            RAD_ASSERT(hpunchable.Valid());
            const CR14NetPunchableCS::MT *punchablecs = hpunchable.ComponentSystem<CR14NetPunchableCS>();
            state.usingtouch = 0;
            state.lattached = 0;
            state.rattached = 0;
            state.grabbing = 0;
            state.lefthandoffset = C3Vector::zero;
            state.lefthandori = CQuaternion();
            state.righthandoffset = C3Vector::zero;
            state.righthandori = CQuaternion();
            state.lefthandtriggerblend = 0.0f;
            state.righthandtriggerblend = 0.0f;
            state.ltriggerdown = 0;
            state.rtriggerdown = 0;
            state.headblocking = 0;
            state.lefthandblocking = 0;
            state.righthandblocking = 0;
            state.leftthumbup = 0;
            state.leftindexfingerpoint = 0;
            state.rightthumbup = 0;
            state.rightindexfingerpoint = 0;
            state.stunned = punchablecs->Stunned(hpunchable.Component()) != 0;
            state.invulnerable = punchablecs->Invulnerable(hpunchable.Component()) != 0;
            state.collisiontime = ci.collisiontime;
            state.holdingontouserid[0] = SR14NetUserId::kInvalid;
            state.holdingontouserid[1] = SR14NetUserId::kInvalid;
        }
        DetachHoldingRemotePlayer();
        const unsigned __int64 currsendinterval = net.NumRemoteUsers() > 5 ? sendintervallow : sendintervalhigh;
        const unsigned __int64 senddelta = playerstatemsg.sendtime - lastsendtime + lastsendoverflow;
        if (senddelta + 1000 < currsendinterval)
            sendstate = 0;
        if (sendstate) {
            unsigned __int64 mailbox = plrmailboxid;
            if (kEnableMailboxCycling)
                mailbox += (gamemt->FrameCount() % kMaxBoxCycleSize) * 15;
            playerstatemsg.Send(net, mailbox + net.UserSlot(ci.userid));
            if (senddelta > currsendinterval)
                lastsendoverflow = senddelta - currsendinterval;
            else
                lastsendoverflow = 0;
            lastsendoverflow = CMath::Clamp<unsigned __int64>(lastsendoverflow, 0, currsendinterval / 2);
            lastsendtime = net.FrameTimeStampMicroSeconds();
        }
    }
}
}
}
