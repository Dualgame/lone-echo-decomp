#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/numerics/ccapsule.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/intersections.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/cr14netgameplay.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include <float.h>
namespace NRadEngine {
extern const unsigned __int64 kEnableDebugForceDummyBlocking;
}
namespace NRadEngine { namespace NRadGame { namespace R14MP { SR14MPSettings &Settings(); } } }
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kIncOrangePunchCount = RAD_SYM("nevt_increment_orange_punched_count");
static const CSymbol64 kIncBluePunchCount = RAD_SYM("nevt_increment_blue_punched_count");
}}

namespace NRadEngine {
namespace NRadGame {
int CR14NetPunchableCS::InitNetPunchableCI(SR14NetPunchableCI &ci, const SR14NetPunchableCD::SProperties &cd,
                                           SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *) {
    unsigned short idx = (unsigned short)dataidx;
    if (dataidx == (unsigned __int64)-1)
        idx = 0xffff;
    ci.dataidx = idx;
    ci.hit = false;
    ci.stunned = false;
    ci.invulnerable = false;
    ci.punchedfromleft = false;
    ci.punchedfromright = false;
    ci.headblocking = false;
    ci.lefthandblocking = false;
    ci.righthandblocking = false;
    ci.stuntimer = 0.0f;
    ci.invltimer = 0.0f;
    ci.stuncooldown = cd.stuncooldown;
    ci.blocktimer = 0.0f;
    ci.timesincelastblockedpunch = 3.402823466e+38f;
    return 0;
}
}
}
namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::StunCB(const SMsg<SR14StunMsg> &rec)
{
    if (rec->gamespace != gamespace->LevelName())
        return;
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetPunchableCI &ci = components.Get(rec->hcomp);
    if (net.IsServer() && ci.stunned && ci.invulnerable)
        return;
    ci.stunned = 1;
    ci.hit = 1;
    ci.stuntimer = 0.0f;
    ci.invulnerable = 0;
    EmitOnHit(rec->hcomp);
    EmitOnStun(rec->hcomp);
    if (net.IsServer())
        net.Broadcast(*rec, SPeer::kAllPeers, rec.sender, CBroadcaster::kReliable);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::StunPlayerCB(const SMsg<SR14StunPlayerMsg> &rec)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (!net.HasUser(rec->stunneduserid))
        return;
    SComponentID compid(net.UserActor(rec->stunneduserid).actor, Identity_());
    SR14NetPunchableCI *ci = components.EntryFromOwner(compid);
    if (!ci)
        return;
    ci->stunned = 1;
    ci->hit = 1;
    ci->stuntimer = 0.0f;
    ci->invulnerable = 0;
    SCompactPoolHandle hcomp = components.HandleFromOwner(compid);
    EmitOnHit(hcomp);
    EmitOnStun(hcomp);
    if (rec->stunnedfromblock) {
        SComponentID blockercompid(net.UserActor(rec->stunneruserid).actor, Identity_());
        SR14NetPunchableCI *blockerci = components.EntryFromOwner(blockercompid);
        if (blockerci)
            blockerci->timesincelastblockedpunch = 0.0f;
    }
    if (net.IsServer() && !net.IsGhost(rec->stunneduserid)) {
        unsigned short teamid = net.TeamId(rec->stunneduserid);
        if (teamid == 0)
            gamespace->SendComponentEventGlobal(kIncOrangePunchCount, SActor(), kEmptySymbol);
        else if (teamid == 1)
            gamespace->SendComponentEventGlobal(kIncBluePunchCount, SActor(), kEmptySymbol);
        CR14NetGameplayMT &gameplay = net.GameplayMT();
        if (rec->stunnedfromblock)
            gameplay.DeferredBlock(rec->stunneruserid);
        else
            gameplay.DeferredStun(rec->stunneruserid, rec->stunneduserid);
        net.Broadcast(*rec, SPeer::kAllPeers, rec.sender, CBroadcaster::kReliable);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::OnComponentDisabled(SCompactPoolHandle h) {
    SR14NetPunchableCI &ci = components.Get(h);
    ci.stunned = false;
    ci.invulnerable = false;
    ci.stuntimer = 0.0f;
    ci.invltimer = 0.0f;
    ci.blocktimer = 0.0f;
    ci.timesincelastblockedpunch = 3.402823466e+38f;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::OnEnabledAfterComponents()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    net.Listen<SR14StunMsg>(this, &CR14NetPunchableCS::StunCB);
    net.Listen<SR14StunPlayerMsg>(this, &CR14NetPunchableCS::StunPlayerCB);
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SCompactPoolHandle h = components.HandleFromCompactIndex(i);
        SComponentID compid = ComponentID(h);
        gamespace->SendComponentEvent(RAD_SYM("clear_stun"), compid.actor, compid.componentname);
        CLocalComponentHandle<CR14PlayerNavCS> hplayer(gamespace, compid.actor, kEmptySymbol);
        if (hplayer.Valid())
            CR14PlayerNavCS::OverrideTweaks(R14MP::Settings().move);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPunchableCS::OnDisabledBeforeComponents() { gamespace->GameMT<CR14Game>()->GetST()->NetGame()->UnlistenAll(this); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::UpdateBlocking(SR14NetPunchableCI &ci, SComponentID compid, float dt)
{
    if (R14MP::Settings().flags.False(0x100000000))
        return;
    if (ci.timesincelastblockedpunch < FLT_MAX)
        ci.timesincelastblockedpunch += dt;
    CLocalComponentHandle<CR14RemotePlayerCS> remotehandle(gamespace, compid.actor, kEmptySymbol);
    CLocalComponentHandle<CR14NetBotCS> bothandle(gamespace, compid.actor, kEmptySymbol);
    if (!remotehandle.Valid() && !bothandle.Valid())
        return;
    if (remotehandle.Valid()) {
        const CR14RemotePlayerCS::MT *remotecs = remotehandle.ComponentSystem<CR14RemotePlayerCS>();
        ci.headblocking = remotecs->HeadBlocking(remotehandle.Component());
        ci.lefthandblocking = remotecs->LeftHandBlocking(remotehandle.Component());
        ci.righthandblocking = remotecs->RightHandBlocking(remotehandle.Component());
    }
    if (kEnableDebugForceDummyBlocking) {
        ci.headblocking = 1;
        ci.lefthandblocking = 0;
        ci.righthandblocking = 0;
        ci.blocktimer += dt;
        if (ci.blocktimer > R14MP::Settings().maximumblocktime) {
            ci.headblocking = 0;
            if (ci.blocktimer > R14MP::Settings().maximumblocktime + R14MP::Settings().blockcooldowntime)
                ci.blocktimer = 0.0f;
        }
    } else {
        if (ci.stunned) {
            ci.headblocking = 0;
            ci.lefthandblocking = 0;
            ci.righthandblocking = 0;
        }
        if (ci.headblocking || ci.lefthandblocking || ci.righthandblocking)
            ci.blocktimer += dt;
        else
            ci.blocktimer = 0.0f;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::GetHeadSphere(SCompactPoolHandle hcomp, CSphere &outsphere, CTransfQ &outxf)
{
    unsigned short entryidx = components.GetEntryIndex(hcomp);
    SComponentID compid = components.owners[entryidx];
    CLocalComponentHandle<CTransformCS> hxf(gamespace, compid.actor, kEmptySymbol);
    CLocalComponentHandle<CModelCS> hheadmodel(gamespace, compid.actor, RAD_SYM("head"));
    RAD_ASSERT(hxf.Valid());
    CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    CTransfQ localtoworld = xfcs->ComputeLocalToWorldTransfQ(hxf.Component());
    CSphere sphere(C3Vector::zero, R14MP::Settings().headhitradius);
    if (hheadmodel.Valid()) {
        const CModelCS::MT *modelcs = hheadmodel.ComponentSystem<CModelCS>();
        localtoworld = modelcs->ComputeParentToWorldTransfQ(hheadmodel.Component());
        const SSphereList &mspheres = modelcs->ShapeLists(hheadmodel.Component()).spherelist;
        const unsigned __int64 nhitspheres = mspheres.Count(RAD_SYM("hitsphere"));
        if (nhitspheres > 0) {
            CThreadData<CStackAllocator, 0> stkalloc;
            CTable<CSphere> hitspheres(CMemParmsT<unsigned __int64>(nhitspheres, 0, stkalloc));
            modelcs->ShapeLists(hheadmodel.Component()).Spheres(RAD_SYM("hitsphere"), hitspheres);
            sphere = hitspheres[0];
        }
    }
    outsphere = sphere;
    outxf = localtoworld;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPunchableCS::GetHeadBlockSphere(SCompactPoolHandle hcomp, CSphere &sphere, CTransfQ &xf)
{
    GetHeadSphere(hcomp, sphere, xf);
    sphere.r = R14MP::Settings().sphereblockingradius;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetPunchableCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14NetPunchableCS::InitNetPunchableCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetPunchableCS::RemoveReferences() { return 0; }
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetPunchableCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::UpdateBeforeScripts()
{
    CComponentHandle<CR14PlayerNavCS> hplayer(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14NetPunchableCI &ci = components.entries[entryidx];
        SComponentID compid = components.owners[entryidx];
        if (hplayer.Valid()) {
            const CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
            if (playercs->ComponentOwner(hplayer.Component()) != compid.actor) {
                CLocalComponentHandle<CTransformCS> hxf(gamespace, compid.actor, kEmptySymbol);
                RAD_ASSERT(hxf.Valid());
                C3Vector botpos = hxf.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(hxf.Component()).T();
                C3Vector playerpos = playercs->FinalTransform(hplayer.Component()).T();
                ci.distancetoplayer = (botpos - playerpos).Mag();
                ci.occluded = gamespace->StaticRaycastOccluded(playerpos, botpos);
            } else {
                ci.distancetoplayer = 0.0f;
                ci.distancetoplayer = 0.0f;
            }
        } else {
            ci.distancetoplayer = FLT_MAX;
            ci.occluded = 0;
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::Update()
{
    const float dt = GameSpaceClock()->TimeDelta();
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14NetPunchableCI &ci = components.entries[entryidx];
        SComponentID compid = components.owners[entryidx];
        if (ci.invulnerable) {
            ci.invltimer += dt;
            if (ci.invltimer >= ci.stuncooldown) {
                ci.invulnerable = 0;
                ci.invltimer = 0.0f;
            }
        }
        if (ci.stunned) {
            ci.stuntimer += dt;
            CComponentHandle<CR14PlayerNavCS> hplayer(gamespace, compid.actor, kEmptySymbol);
            if (ci.stuntimer < R14MP::Settings().gun.stunlength) {
                if (hplayer.Valid()) {
                    CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
                    const SR14MPGunSettings &gun = R14MP::Settings().gun;
                    SR14MovementSettings move = R14MP::Settings().move;
                    if (gun.flags.True(0x10000)) {
                        move.ironmansinglehandmaxvel = 0.0f;
                        move.ironmantwohandsmaxvel = 0.0f;
                    }
                    if (gun.flags.True(0x20000))
                        move.boostmaxvel = 0.0f;
                    if (gun.flags.True(0x80000)) {
                        C3Vector vel = playercs->Velocity(hplayer.Component());
                        float velmag = vel.Mag();
                        if (velmag > FLT_EPSILON)
                            vel.Normalize();
                        velmag = CMath::Min(velmag, gun.stunslowdownspeed);
                        vel = vel * velmag;
                        playercs->DeferredSetVelocity(hplayer.Component(), vel);
                    }
                    CR14PlayerNavCS::OverrideTweaks(move);
                }
            } else {
                if (hplayer.Valid()) {
                    SR14MovementSettings move = R14MP::Settings().move;
                    CR14PlayerNavCS::OverrideTweaks(move);
                }
                ci.stunned = 0;
                ci.invulnerable = 1;
                ci.invltimer = 0.0f;
                ci.stuntimer = 0.0f;
                EmitOnReboot(components.HandleFromCompactIndex(entryidx));
            }
        }
        ci.hit = 0;
        UpdateBlocking(ci, compid, dt);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
float CR14NetPunchableCS::BlockProgressPercent(SCompactPoolHandle hpool) const {
    const float maxblocktime = R14MP::Settings().maximumblocktime;
    if (maxblocktime < 4.76837158e-07f)
        return 0.0f;
    else
        return CMath::Clamp(components.Get(hpool).blocktimer / maxblocktime, 0.0f, 1.0f);
}
}}

namespace NRadEngine { namespace NRadGame {
static unsigned int Intersects(const CRay &r, float radius, const CSphere *spheres, unsigned __int64 nspheres, const CTransfQ &localtoworld, float &t, C3Vector &normal)
{
    RAD_ASSERT(nspheres == 0 || spheres != 0);
    CSphere sphere(C3Vector::zero, 0.0f);
    for (unsigned __int64 i = 0; i < nspheres; ++i) {
        sphere = spheres[i].Transform(localtoworld);
        sphere.r += radius;
        if (r.dir.Mag() > FLT_EPSILON) {
            float hitt;
            if (IntersectsSphereRay(sphere, r, hitt, normal) && hitt >= 0.0f && hitt <= 1.0f) {
                t = hitt;
                return 1;
            }
        } else if (sphere.IntersectsRay(r)) {
            normal = r.origin - sphere.c;
            if (normal.SquaredMag() > FLT_EPSILON)
                normal.Normalize();
            t = 0.0f;
            return 1;
        }
    }
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {

CR14NetPunchableCS::EPunchResult CR14NetPunchableCS::PunchNearbyPlayer(EArm arm, CCapsule damagearea)
{
    CRay r(damagearea.p0, damagearea.p1 - damagearea.p0);
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    EPunchResult punchresult = ePunchResultMiss;
    CMemParmsT<unsigned __int64> mp(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14NetPunchableCS::MT *> systable(mp);
    gamespace->GlobalFindComponentSystemMT<CR14NetPunchableCS>(&systable);
    for (unsigned __int64 sysidx = 0; sysidx < systable.Used(); ++sysidx) {
        CR14NetPunchableCS *cs = systable[sysidx]->UnsafeGetST();
        CCompactPool<SR14NetPunchableCI, SComponentID> &pool = cs->components;
        CncaGameSpace::MT *gamespace = cs->GameSpaceMT();
        for (unsigned short compidx = 0; compidx < pool.numenabled; ++compidx) {
            SR14NetPunchableCI &ci = pool.entries[compidx];
            SComponentID compid = pool.owners[compidx];
            if (ci.stunned)
                continue;
            SR14NetUserId userid = net.UserId(SActorGUID(gamespace->LevelName(), compid.actor));
            if (userid == net.UserId() || net.IsGhost(userid))
                continue;
            const unsigned int candamage = R14MP::Settings().flags.True(SR14MPSettings::eFriendlyFire) || net.TeamId(userid) != net.TeamId() || net.MatchType() == RAD_SYM("social");
            if (candamage) {
                CTransfQ localtoworld(C3Vector(0.0f), CQuaternion());
                CSphere sphere(C3Vector::zero, 0.0f);
                float headt = 0.0f;
                unsigned int intersects = 0;
                unsigned int blocked = 0;
                if (!ci.headblocking) {
                    C3Vector headnormal(0.0f);
                    cs->GetHeadSphere(pool.HandleFromCompactIndex(compidx), sphere, localtoworld);
                    intersects = Intersects(r, damagearea.r, &sphere, 1, localtoworld, headt, headnormal);
                } else if (ci.headblocking) {
                    cs->GetHeadBlockSphere(pool.HandleFromCompactIndex(compidx), sphere, localtoworld);
                    intersects = sphere.Transform(localtoworld).Intersects(CSphere(damagearea.p0, damagearea.r), damagearea.p1 - damagearea.p0);
                    headt = 0.0f;
                    if (intersects) {
                        blocked = 1;
                        punchresult = ePunchResultBlocked;
                    }
                }
                if (!blocked && ci.lefthandblocking) {
                    CLocalComponentHandle<CR14RemotePlayerCS> remotehandle(gamespace, compid.actor, kEmptySymbol);
                    if (remotehandle.Valid()) {
                        float leftt;
                        CR14RemotePlayerCS::MT *remotecs = remotehandle.ComponentSystem<CR14RemotePlayerCS>();
                        const CSphere leftsphere(remotecs->LeftHandPos(remotehandle.Component()), R14MP::Settings().sphereblockingradius);
                        C3Vector handnormal(0.0f);
                        unsigned int leftintersects = Intersects(r, damagearea.r, &leftsphere, 1, CTransfQ(C3Vector(0.0f), CQuaternion()), leftt, handnormal);
                        if (R14MP::Settings().flags.True(SR14MPSettings::eHalfDomeHandBlocking)) {
                            const C3Vector headtohand = leftsphere.c - sphere.c;
                            if (leftintersects) {
                                if (headtohand.Dot(handnormal) > FLT_EPSILON)
                                    leftintersects = 0;
                            } else {
                                const C3Vector handtopunch = damagearea.p0 - leftsphere.c;
                                if (handtopunch.Mag() < leftsphere.r + damagearea.r) {
                                    if (handtopunch.Dot(headtohand) > FLT_EPSILON) {
                                        leftintersects = 1;
                                        leftt = 0.0f;
                                    }
                                }
                            }
                        }
                        if (leftintersects) {
                            if (intersects) {
                                if (leftintersects && leftt <= headt) {
                                    intersects = 1;
                                    blocked = 1;
                                    punchresult = ePunchResultBlocked;
                                }
                            } else {
                                intersects = 1;
                                blocked = 1;
                                punchresult = ePunchResultBlocked;
                            }
                        }
                    }
                }
                if (!blocked && ci.righthandblocking) {
                    CLocalComponentHandle<CR14RemotePlayerCS> remotehandle(gamespace, compid.actor, kEmptySymbol);
                    if (remotehandle.Valid()) {
                        float rightt;
                        CR14RemotePlayerCS::MT *remotecs = remotehandle.ComponentSystem<CR14RemotePlayerCS>();
                        const CSphere rightsphere(remotecs->RightHandPos(remotehandle.Component()), R14MP::Settings().sphereblockingradius);
                        C3Vector handnormal(0.0f);
                        unsigned int rightintersects = Intersects(r, damagearea.r, &rightsphere, 1, CTransfQ(C3Vector(0.0f), CQuaternion()), rightt, handnormal);
                        if (R14MP::Settings().flags.True(SR14MPSettings::eHalfDomeHandBlocking)) {
                            const C3Vector headtohand = rightsphere.c - sphere.c;
                            if (rightintersects) {
                                if (headtohand.Dot(handnormal) > FLT_EPSILON)
                                    rightintersects = 0;
                            } else {
                                const C3Vector handtopunch = damagearea.p0 - rightsphere.c;
                                if (handtopunch.Mag() < rightsphere.r + damagearea.r) {
                                    if (handtopunch.Dot(headtohand) > FLT_EPSILON) {
                                        rightintersects = 1;
                                        rightt = 0.0f;
                                    }
                                }
                            }
                        }
                        if (rightintersects) {
                            if (intersects) {
                                if (rightintersects && rightt <= headt) {
                                    intersects = 1;
                                    blocked = 1;
                                    punchresult = ePunchResultBlocked;
                                }
                            } else {
                                intersects = 1;
                                blocked = 1;
                                punchresult = ePunchResultBlocked;
                            }
                        }
                    }
                }
                if (intersects) {
                    if (blocked) {
                        if (R14MP::Settings().flags.True(SR14MPSettings::eStunOnBlocked)) {
                            CComponentHandle<CR14NetPunchableCS> playerpunchable(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
                            if (playerpunchable.Valid()) {
                                CR14NetPunchableCS::MT *playerpunchablecs = playerpunchable.ComponentSystem<CR14NetPunchableCS>();
                                const unsigned int playerstunned = playerpunchablecs->Stunned(playerpunchable.Component());
                                const unsigned int playerinvulnerable = playerpunchablecs->Invulnerable(playerpunchable.Component());
                                float playerinvulntime = playerpunchablecs->TimeInvulnerable(playerpunchable.Component());
                                if (!playerstunned && (!playerinvulnerable || playerinvulntime > 9.53674316e-07f)) {
                                    playerpunchablecs->UnsafeGetST()->Stun(playerpunchable.Component(), arm, 1, userid);
                                    ci.timesincelastblockedpunch = 0.0f;
                                }
                            }
                        }
                    } else if (!ci.invulnerable) {
                        cs->Stun(pool.HandleFromCompactIndex(compidx), arm, 0, net.UserId());
                        punchresult = ePunchResultHit;
                    }
                }
            }
        }
    }
    return punchresult;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetPunchableCS::SetHeadBlocking(SCompactPoolHandle hcomp, unsigned int blocking) { components.Get(hcomp).headblocking = blocking; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPunchableCS::SetLeftHandBlocking(SCompactPoolHandle hcomp, unsigned int blocking) { components.Get(hcomp).lefthandblocking = blocking; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPunchableCS::SetRightHandBlocking(SCompactPoolHandle hcomp, unsigned int blocking) { components.Get(hcomp).righthandblocking = blocking; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetPunchableCS::SetBlockTime(SCompactPoolHandle component, float blocktime) { components.Get(component).blocktimer = blocktime; }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetPunchableCS::Stun(SCompactPoolHandle component, EArm arm, unsigned int stunnedfromblock, SR14NetUserId stunner)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    unsigned short entryidx = components.GetEntryIndex(component);
    SR14NetPunchableCI &ci = components.entries[entryidx];
    SComponentID compid = components.owners[entryidx];
    SR14NetUserId userid = net.UserId(SActorGUID(gamespace->LevelName(), compid.actor));
    if (userid != SR14NetUserId::kInvalid) {
        SR14StunPlayerMsg msg;
        msg.stunneduserid = userid;
        msg.stunneruserid = stunner;
        msg.stunnedfromblock = stunnedfromblock;
        net.Broadcast(msg, net.IsServer() ? SPeer::kAllPeers : net.Server(), CBroadcaster::kReliable);
        if (net.IsServer() && !ci.hit && !ci.stunned) {
            unsigned short teamid = net.TeamId(userid);
            if (teamid == 0)
                gamespace->SendComponentEventGlobal(kIncOrangePunchCount, SActor(), kEmptySymbol);
            else if (teamid == 1)
                gamespace->SendComponentEventGlobal(kIncBluePunchCount, SActor(), kEmptySymbol);
            CR14NetGameplayMT &gameplay = net.GameplayMT();
            if (stunnedfromblock)
                gameplay.DeferredBlock(msg.stunneruserid);
            else
                gameplay.DeferredStun(msg.stunneruserid, msg.stunneduserid);
        }
    } else {
        SR14StunMsg msg;
        msg.gamespace = gamespace->LevelName();
        msg.hcomp = components.HandleFromCompactIndex(entryidx);
        net.Broadcast(msg, net.IsServer() ? SPeer::kAllPeers : net.Server(), CBroadcaster::kReliable);
    }
    ci.stunned = 1;
    ci.hit = 1;
    ci.stuntimer = 0.0f;
    ci.invulnerable = 0;
    ci.punchedfromleft = arm == 0;
    ci.punchedfromright = arm == 1;
    SCompactPoolHandle hcomp = components.HandleFromCompactIndex(entryidx);
    EmitOnHit(hcomp);
    EmitOnStun(hcomp);
}
}
}
