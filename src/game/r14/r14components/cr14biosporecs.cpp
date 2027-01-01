#include "game/r14/r14components/cr14biosporecs.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/essentials/csymbol64.h"
#include "physics/cphsystem.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kSporeDamageEvent = RAD_SYM("SporeDamage");
}}

#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SSporeUpdateContext {
public:
    float dt;
    ::NRadEngine::C3Vector playerlevelpos;
    ::NRadEngine::NRadGame::CR14PlayerNavCS::MT * playernavcs;
    ::NRadEngine::SCompactPoolHandle hplayernavpool;
    ::NRadEngine::CTransfQ worldtolevel;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTransformCS::MT * transformcs;
    ::NRadEngine::CSimpleFullBodyCS::MT * bodycs;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SSporeUpdateContext) == 80, "sizeof NRadEngine::NRadGame::SSporeUpdateContext");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, dt) == 0, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::dt");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, playerlevelpos) == 4, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::playerlevelpos");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, playernavcs) == 16, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::playernavcs");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, hplayernavpool) == 24, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::hplayernavpool");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, worldtolevel) == 28, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::worldtolevel");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, pad_) == 60, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, transformcs) == 64, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::transformcs");
static_assert(offsetof(::NRadEngine::NRadGame::SSporeUpdateContext, bodycs) == 72, "offsetof NRadEngine::NRadGame::SSporeUpdateContext::bodycs");
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/numerics/intersections.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/phevents.h"
#include "engine/libs/scene/cparticleeffectmanager.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/game/cgamespaceselect.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine {
extern const float kSporeCollisionDampening;
extern const float kSporeMinVel;
extern const float kSporePlayerCollisionDist;
extern const float kSporeSimpleMovementDist;
extern const float kSporeAggressiveMinRange;
extern const float kSporeAggressiveMaxRange;
extern const float kR14SporeTimeoutOffset;
}

namespace NRadEngine { namespace NRadGame {
int SR14BioSporeCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle) {
    RAD_ASSERT(!condemned);
    s.Copy(timetolive);
    hspawner.SaveLoad(s, *cs.GameSpaceMT()->GetST()->Game());
    s.Copy(usesimplemovement);
    s.Copy(timetodest);
    s.Copy(velocity);
    s.Copy(angularvelocity);
    s.Copy(destpos);
    s.Copy(destvel);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeCS::InitBioSporeCI(SR14BioSporeCI &ci, const SR14BioSporeCD::SProperties &sporecd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.timetolive = 0.0f;
    ci.condemned = 0;
    ci.hspawner.Invalidate();
    ci.hbody.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.hxf.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.hinstancemodel.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.usesimplemovement = 0;
    ci.timetodest = 0.0f;
    ci.velocity = C3Vector::zero;
    ci.angularvelocity = C3Vector::zero;
    ci.destpos = C3Vector::zero;
    ci.destvel = C3Vector::zero;
    ci.radius = 0.0f;
    if (ci.hbody.Valid()) {
        CPhBody *body = ci.hbody.ComponentSystem<CSimpleFullBodyCS>()->BodyTarget(ci.hbody.Component()).ResolveBody();
        if (body)
            ci.radius = body->BoundingSphere().r;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::OnComponentEnabled(SCompactPoolHandle hcomp) {
    CComponentSystem::OnComponentEnabled(hcomp);
    SR14BioSporeCI &ci = components.Get(hcomp);
    if (!ci.usesimplemovement) {
        RAD_ASSERT(ci.hbody.Valid());
        ci.hbody.ComponentSystem<CSimpleFullBodyCS>()->DeferredSetLocalVelocity(ci.hbody.Component(), ci.velocity);
        ci.hbody.ComponentSystem<CSimpleFullBodyCS>()->DeferredSetLocalAngularVelocity(ci.hbody.Component(), ci.angularvelocity);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::OnComponentDisabled(SCompactPoolHandle hcomp) {
    CComponentSystem::OnComponentDisabled(hcomp);
    SR14BioSporeCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.hbody.Valid());
    ci.velocity = ci.hbody.ComponentSystem<CSimpleFullBodyCS>()->LocalVelocity(ci.hbody.Component());
    ci.angularvelocity = ci.hbody.ComponentSystem<CSimpleFullBodyCS>()->LocalAngularVelocity(ci.hbody.Component());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::OnComponentRecycled(SCompactPoolHandle comp) {
    SR14BioSporeCI &ci = components.Get(comp);
    ci.condemned = 0;
    ci.hbody.IncrementGeneration();
    ci.hxf.IncrementGeneration();
    ci.hinstancemodel.IncrementGeneration();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::OnEnabledBeforeComponents() {
    if (collcallback == 0xffffffffffffffff) {
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        collcallback = eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14BioSporeCS, &CR14BioSporeCS::PhysicsBodyImpactCB>(this));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::OnDisabledAfterComponents() {
    if (collcallback != 0xffffffffffffffff) {
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        eventdb.UnregisterListener<SPhCollisionEventRecord>(collcallback);
        collcallback = 0xffffffffffffffff;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14BioSporeCS::ResolveCollisionComponents(const CPhBody *body, CComponentHandle<CSimpleFullBodyCS> &hbody, CComponentHandle<CTransformCS> &hxf, SCompactPoolHandle &hsporepool) {
    hbody = CSimpleFullBodyCS::ComponentFromBody(body);
    if (!hbody.Valid() || hbody.GamespaceMT() != GameSpaceMT())
        return 0;
    SCompactPoolHandle hbodypool = hbody.Component();
    hxf.Invalidate();
    hsporepool.Invalidate();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        if (components.entries[i].hbody.Component() == hbodypool) {
            hxf = CComponentHandle<CTransformCS>(components.entries[i].hxf);
            hsporepool = components.HandleFromCompactIndex(i);
            break;
        }
    }
    return components.IsValidHandle(hsporepool);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14BioSporeCS::PhysicsBodyImpactCB(const SPhCollisionEventRecord &record) {
    unsigned __int64 sporeidx = 0;
    unsigned __int64 otheridx = 1;
    CPhContact *contact = record.contact.ResolveContact();
    if (!contact)
        return 0;
    CPhBody *sporebody = contact->Body(0).ResolveBody();
    CPhBody *otherbody = contact->Body(1).ResolveBody();
    if (!sporebody || !otherbody)
        return 0;
    if (sporebody->StaticMode() && !otherbody->StaticMode()) {
        swap(sporebody, otherbody);
        swap(sporeidx, otheridx);
    }
    CComponentHandle<CSimpleFullBodyCS> hbody;
    CComponentHandle<CTransformCS> hxf;
    SCompactPoolHandle hsporepool;
    if (!ResolveCollisionComponents(sporebody, hbody, hxf, hsporepool)) {
        swap(sporebody, otherbody);
        swap(sporeidx, otheridx);
        if (!ResolveCollisionComponents(sporebody, hbody, hxf, hsporepool))
            return 0;
    }
    SR14BioSporeCI *ci = &components.Get(hsporepool);
    if (!ci || !hxf.Valid() || !ci->hspawner.Valid())
        return 0;
    RAD_ASSERT(!ci->usesimplemovement);
    const CR14BioSporeSpawnerCS::MT *spawnercs = ci->hspawner.ComponentSystem<CR14BioSporeSpawnerCS>();
    const SR14BioSporeSpawnerCD::SProperties &spawnercd = spawnercs->SpawnerData(ci->hspawner.Component());
    C3Vector normal = contact->Normal(sporeidx);
    float angle = CMath::Abs(C3Vector::AngleBetween(sporebody->PrevVelocity(), normal * -1.0f));
    if (angle < spawnercd.splatterangle) {
        DestroyBioSpore(hsporepool, eDeathBySplat, 1);
        return 0;
    }
    C3Vector inversevel = -sporebody->PrevVelocity();
    C3Vector newvel = C3Vector::Reflect(inversevel, normal);
    float magsqd = newvel.SquaredMag();
    if (magsqd != 0.0f) {
        newvel.Normalize();
        float minspeed = CMath::Min(kSporeMinVel, spawnercd.minspeed);
        float mag = inversevel.Mag();
        float speed = CMath::Max(minspeed, mag * kSporeCollisionDampening);
        newvel *= speed;
    }
    CTransfQ worldtoparent = hxf.ComponentSystem<CTransformCS>()->ComputeWorldToParentTransfQ(hxf.Component());
    hbody.ComponentSystem<CSimpleFullBodyCS>()->DeferredSetLocalVelocity(hbody.Component(), newvel * worldtoparent.R());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::BeginSimpleMovement(SR14BioSporeCI &ci) {
    C3Vector sporepos = ((CTransformCS::MT *)context->transformcs)->LocalPosition(ci.hxf.Component());
    C3Vector vel = context->bodycs->LocalVelocity(ci.hbody.Component());
    C3Vector angularvel = context->bodycs->LocalAngularVelocity(ci.hbody.Component());
    SetupSimpleMovement(ci, sporepos, vel, angularvel);
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14BioSporeCS::EndSimpleMovement(SUpdateRecord &record, SR14BioSporeCI &ci) {
    ci.usesimplemovement = 0;
    C3Vector sporepos = ((CTransformCS::MT *)context->transformcs)->LocalPosition(ci.hxf.Component());
    record.position = sporepos;
    record.velocity = ci.velocity;
    record.angularvelocity = ci.angularvelocity;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::SetupSimpleMovement(SR14BioSporeCI &ci, const C3Vector &pos, const C3Vector &vel, const C3Vector &angularvel) {
    SCompactPoolHandle htransfpool = ci.hxf.Component();
    CTransfQ parenttoworld = ((CTransformCS::MT *)context->transformcs)->ComputeParentToWorldTransfQ(htransfpool);
    CTransfQ worldtoparent = ((CTransformCS::MT *)context->transformcs)->ComputeWorldToParentTransfQ(htransfpool);
    ci.usesimplemovement = 1;
    ci.velocity = vel;
    ci.angularvelocity = angularvel;
    if (ci.velocity.IsEqualZ(C3Vector::zero, 0.001f)) {
        ci.velocity = C3Vector::zero;
        ci.angularvelocity = C3Vector::zero;
        ci.timetodest = INFINITY;
        ci.destpos = pos;
        ci.destvel = C3Vector::zero;
    } else {
        const float maxtime = 100.0f;
        float radius = ci.radius;
        float speed = ci.velocity.Mag();
        C3Vector dir = ci.velocity / speed;
        C3Vector offset = dir * radius;
        C3Vector start = pos - offset;
        C3Vector end = start + ci.velocity * maxtime;
        CRay ray;
        ray.From(start * parenttoworld, end * parenttoworld);
        SBVHHit hit;
        CncaGameSpace::MT *hitgamespace;
        if (GameSpaceMT()->StaticRaycast(ray, hit, hitgamespace)) {
            ci.timetodest = maxtime * hit.t;
            float dist = ci.timetodest * speed - 2.0f * radius;
            ci.timetodest = dist / speed;
            hit.t = ci.timetodest / maxtime;
            ci.destpos = ray.At(hit.t) * worldtoparent;
            ci.destvel = C3Vector::Reflect(-ci.velocity, hit.n * worldtoparent.R());
        } else {
            ci.timetodest = maxtime;
            ci.destpos = ray.At(1.0f) * worldtoparent;
            ci.destvel = ci.velocity;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::UpdateSimpleMovement() {
    for (unsigned __int64 i = 0; i < simpleupdates.Used(); ++i) {
        SUpdateRecord &record = simpleupdates[i];
        SR14BioSporeCI &ci = components.Get(record.hpool);
        if (ci.usesimplemovement) {
            ci.timetodest -= context->dt;
            if (ci.timetodest <= 0.0f) {
                record.position = ci.destpos;
                SetupSimpleMovement(ci, ci.destpos, ci.destvel, ci.angularvelocity);
            }
            SCompactPoolHandle htransfpool = ci.hxf.Component();
            C3Vector sporepos = ((CTransformCS::MT *)context->transformcs)->LocalPosition(htransfpool);
            sporepos += ci.velocity * context->dt;
            record.position = sporepos;
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BioSporeCS::UpdatePlayerDamage() {
    const float maxrange = 3.0f;
    CSoundCS::MT *soundcs = hsound.ComponentSystem<CSoundCS>();
    CR14RadiationShieldsCS::MT *shieldcs = hplayershields.ComponentSystem<CR14RadiationShieldsCS>();
    SCompactPoolHandle hshieldpool = hplayershields.Component();
    C3Vector lhandpos = context->playernavcs->FinalLeftHandTransform(context->hplayernavpool, 1).T();
    C3Vector rhandpos = context->playernavcs->FinalRightHandTransform(context->hplayernavpool, 1).T();
    const float handradius = 0.04f;
    CSphere lhandbounds(lhandpos, handradius);
    CSphere rhandbounds(rhandpos, handradius);
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14BioSporeCI &ci = components.entries[i];
        float maxdistsqd = CMath::Square(ci.radius + maxrange);
        if (maxdistsqd < ci.playerdistsqd)
            continue;
        float collisiondistsqd = CMath::Square(ci.radius + kSporePlayerCollisionDist);
        CPhBody *body = context->bodycs->BodyTarget(ci.hbody.Component()).ResolveBody();
        if (collisiondistsqd > ci.playerdistsqd) goto damage;
        if (body->Hull(0xffff).Intersects(lhandbounds)) goto damage;
        if (!body->Hull(0xffff).Intersects(rhandbounds)) continue;
    damage: {
            shieldcs->DeferredIrradiateSUs(hshieldpool, ci.damage, gamespace->LevelName(), eDTSpore);
            DestroyBioSpore(components.HandleFromCompactIndex(i), eDeathByTouch, 1);
            soundcs->DeferredPlayUnmanagedSound(RAD_SOUND_SYM("Play_Collision_Spore"), "spore_emitter", CGlobal<CEngine>::Instance()->RootNode3D(), body->PosImmediate());
            gamespace->SendComponentEventGlobal(kSporeDamageEvent, SActor(), kEmptySymbol);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::UpdateMovementMode() {
    const float simpledistsqd = kSporeSimpleMovementDist * kSporeSimpleMovementDist;
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14BioSporeCI &ci = components.entries[i];
        if (ci.playerdistsqd < simpledistsqd && ci.usesimplemovement) {
            simpleupdates.Grow();
            SUpdateRecord &record = simpleupdates.GetLast();
            record.hpool = components.HandleFromCompactIndex(i);
            record.type = SUpdateRecord::eEndSimple;
            EndSimpleMovement(record, ci);
        } else if (ci.playerdistsqd >= simpledistsqd && !ci.usesimplemovement) {
            simpleupdates.Grow();
            SUpdateRecord &record = simpleupdates.GetLast();
            record.hpool = components.HandleFromCompactIndex(i);
            record.type = SUpdateRecord::eBeginSimple;
            BeginSimpleMovement(ci);
        } else if (ci.usesimplemovement && CMath::FuzzyCmpGT(ci.velocity.SquaredMag(), 0.0f, 4.76837158203125e-07f)) {
            simpleupdates.Grow();
            SUpdateRecord &record = simpleupdates.GetLast();
            record.hpool = components.HandleFromCompactIndex(i);
            record.type = SUpdateRecord::eUpdateSimple;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::ExclusiveUpdateCondemnedSpores() {
    condemnedspores = 0;
    for (__int64 i = components.numenabled - 1; i >= 0; --i) {
        if (components.entries[i].condemned)
            GameSpaceMT()->GetST()->FreePooledActor(components.owners[i].actor);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::SubmitDeferredCalls() {
    for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
        SR14BioSporeCI &ci = components.entries[i];
        ci.hinstancemodel.ComponentSystem<CInstanceModelCS>()->DeferredSetInstanceColor(ci.hinstancemodel.Component(), C4Vector(ci.blendamt));
    }
    for (unsigned __int64 i = 0; i < simpleupdates.Used(); ++i) {
        SUpdateRecord &record = simpleupdates[i];
        SR14BioSporeCI &ci = components.Get(record.hpool);
        CSimpleFullBodyCS *bodycs = context->bodycs->GetST();
        SCompactPoolHandle hbodypool = ci.hbody.Component();
        CTransformCS *transfcs = ((CTransformCS::MT *)context->transformcs)->GetST();
        SCompactPoolHandle htransfpool = ci.hxf.Component();
        switch (record.type) {
        case SUpdateRecord::eEndSimple: {
            gamespace->GetST()->LocalTeleport(components.Owner(record.hpool).actor, CTransfQ(record.position, CQuaternion(), 1.0f));
            bodycs->EnableComponent(hbodypool, eEnableComponent);
            bodycs->SetLocalVelocity(hbodypool, record.velocity);
            bodycs->SetLocalAngularVelocity(hbodypool, record.angularvelocity);
            break;
        }
        case SUpdateRecord::eBeginSimple:
            bodycs->DisableComponent(hbodypool, eEnableComponent);
        case SUpdateRecord::eUpdateSimple:
            transfcs->SetLocalPosition(htransfpool, record.position);
            break;
        }
    }
    simpleupdates.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14BioSporeCS::InitBioSporeCI, 0));
    context = RAD_NEW(SSporeUpdateContext)();
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    collcallback = eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14BioSporeCS, &CR14BioSporeCS::PhysicsBodyImpactCB>(this));
    hplayernav.Find(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14biosporecs.cpp", 0x239, RAD_SYM("RAD:DATA ERROR"), "Failed to find the player navigation");
    hplayershields.Find(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayershields.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14biosporecs.cpp", 0x23d, RAD_SYM("RAD:DATA ERROR"), "Failed to find the player shields");
    hsound.Find(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hsound.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14biosporecs.cpp", 0x241, RAD_SYM("RAD:DATA ERROR"), "Failed to find the player's sound component");
    condemnedspores = 0;
    killqueue.Destroy();
    killqueue.Reserve(components.numitems + 1);
    killqueue.SetExpansion(0);
    effects.InitConstruct(components.numitems, 0, mspace);
    effects.RemoveAll();
    simpleupdates.Setup(CMemParmsT<unsigned __int64>(components.numitems, 0, CMemoryContext::CurrentPtr()));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14BioSporeCS::Shutdown() {
    if (collcallback != 0xffffffffffffffff) {
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        eventdb.UnregisterListener<SPhCollisionEventRecord>(collcallback);
    }
    CGlobal<CParticleEffectManager> effectmanager(0);
    while (!effects.IsEmpty()) {
        const CParticleEffectNodeHandle effect(effects.GetFirst());
        if (effect.Valid())
            effectmanager->DestroyEffect(effect);
        effects.Dequeue();
    }
    components.Shutdown();
    datatable = 0;
    simpleupdates.RemoveAll();
    if (context) {
        RAD_DELETE(context);
        context = 0;
    }
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::Update() {
    context->dt = GameSpaceClock()->TimeDelta();
    context->playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    context->hplayernavpool = hplayernav.Component();
    context->transformcs = (decltype(context->transformcs))GameSpaceMT()->FindComponentSystemMT<CTransformCS>();
    context->bodycs = GameSpaceMT()->FindComponentSystemMT<CSimpleFullBodyCS>();
    context->worldtolevel = CTransfQ::identity;
    GameSpaceMT()->ComputeWorldToLevel(context->worldtolevel);
    context->playerlevelpos = context->playernavcs->FinalTransform(context->hplayernavpool).T() * context->worldtolevel;
    const float invrange = 1.0f / (kSporeAggressiveMinRange - kSporeAggressiveMaxRange);
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14BioSporeCI &ci = components.entries[i];
        SCompactPoolHandle htransfpool = ci.hxf.Component();
        float dist = (context->playerlevelpos - ((CTransformCS::MT *)context->transformcs)->LocalPosition(htransfpool)).Mag();
        ci.playerdistsqd = dist * dist;
        float blendamt = CMath::Clamp(dist, kSporeAggressiveMinRange, kSporeAggressiveMaxRange);
        blendamt = (blendamt - kSporeAggressiveMaxRange) * invrange;
        ci.blendamt = blendamt;
    }
    if (!context->playernavcs->IsDying(context->hplayernavpool))
        UpdatePlayerDamage();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14BioSporeCI &ci = components.entries[i];
        if (ci.condemned || ci.timetolive < 0.0f)
            continue;
        ci.timetolive -= context->dt;
        if (ci.timetolive <= 0.0f)
            DestroyBioSpore(components.HandleFromCompactIndex(i), eDeathByExpiration, 1);
    }
    killqueue.DiscardAll();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14BioSporeCI &ci = components.entries[i];
        if (ci.condemned)
            continue;
        killqueue.Enqueue(SKillEntry(components.HandleFromCompactIndex(i), ci.timetolive));
    }
    CGlobal<CParticleEffectManager> effectmanager(0);
    while (!effects.IsEmpty()) {
        const CParticleEffectNodeHandle effect(effects.GetFirst());
        if (effect.Valid()) {
            if (effect->HasActivity())
                break;
            effectmanager->DestroyEffect(effect);
        }
        effects.Dequeue();
    }
    RAD_ASSERT(simpleupdates.Used() == 0);
    UpdateMovementMode();
    UpdateSimpleMovement();
    DeferredSubmitDeferredCalls();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::SetSpawner(SCompactPoolHandle hcomponent, const CComponentHandle<CR14BioSporeSpawnerCS> &hspawner) {
    SR14BioSporeCI &ci = components.Get(hcomponent);
    ci.hspawner = hspawner;
    if (ci.hspawner.Valid()) {
        const CR14BioSporeSpawnerCS::MT *spawnercs = hspawner.ComponentSystem<CR14BioSporeSpawnerCS>();
        const SR14BioSporeSpawnerCD::SProperties &spawnercd = spawnercs->SpawnerData(ci.hspawner.Component());
        CThreadData<CRandom, 0> random;
        float offset = (random->real_() * 2.0f - 1.0f) * kR14SporeTimeoutOffset;
        ci.timetolive = spawnercd.timetolive >= 0.0f ? CMath::Clamp(spawnercd.timetolive + offset, 1.0f, 3.402823466e+38f) : spawnercd.timetolive;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::DestroyOldest(unsigned __int64 count) {
    while (count && killqueue.HasEntries()) {
        const SCompactPoolHandle &handle = killqueue.Dequeue().handle;
        if (IsComponentValid(handle)) {
            --count;
            gamespace->GetST()->FreePooledActor(ComponentOwner(handle));
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::DestroyBioSpore(SCompactPoolHandle hcomponent, ER14SporeDeathMethod method, unsigned int createeffect) {
    if (!components.IsValidHandle(hcomponent))
        return;
    SR14BioSporeCI &ci = components.Get(hcomponent);
    const SR14BioSporeCD::SProperties &cd = (*datatable)[ci.dataidx];
    CR14BioSporeSpawnerCS::MT *spawnercs = ci.hspawner.ComponentSystem<CR14BioSporeSpawnerCS>();
    if (ci.hspawner.Valid())
        spawnercs->OnBioSporeDestroyed(ci.hspawner.Component());
    ci.condemned = 1;
    if (!condemnedspores) {
        condemnedspores = 1;
        RegisterExclusiveUpdate(&CR14BioSporeCS::ExclusiveUpdateCondemnedSpores, eExclusiveUpdatePriorityNormal);
    }
    if (method == eDeathByCutter)
        GameSpaceMT()->SendComponentEventGlobal(cd.eventcutter, SActor(), kEmptySymbol);
    if (createeffect) {
        CGameSpaceSelect gamespaceselect(GameSpaceMT());
        CDefaultResourceTableSelect resourcetableselect;
        CTransfQ xf;
        if (ci.usesimplemovement) {
            xf.SetT(ci.destpos);
            CTransfQ leveltoworld;
            GameSpaceMT()->ComputeLevelToWorld(leveltoworld);
            xf.Append(leveltoworld);
        } else {
            xf = ci.hxf.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.hxf.Component());
        }
        CGlobal<CParticleEffectManager> effectmanager(0);
        CParticleEffectNodeHandle effect = effectmanager->CreateEffect(cd.deathpfx, CTransfQS(xf), 0, 1);
        if (effect.Valid()) {
            if (effects.Full()) {
                CParticleEffectNodeHandle oldeffect(0);
                if (effects.Dequeue(oldeffect))
                    effectmanager->DestroyEffect(oldeffect);
            }
            effects.Enqueue() = effect;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::SetLocalVelocity(SCompactPoolHandle hpool, C3Vector vel_) {
    SR14BioSporeCI &ci = components.Get(hpool);
    ci.velocity = vel_;
    if (!ci.usesimplemovement)
        ci.hbody.ComponentSystem<CSimpleFullBodyCS>()->DeferredSetLocalVelocity(ci.hbody.Component(), vel_);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::SetLocalAngularVelocity(SCompactPoolHandle hpool, C3Vector axis, float mag) {
    SR14BioSporeCI &ci = components.Get(hpool);
    ci.angularvelocity = axis * mag;
    if (!ci.usesimplemovement)
        ci.hbody.ComponentSystem<CSimpleFullBodyCS>()->DeferredSetLocalAngularVelocity(ci.hbody.Component(), ci.angularvelocity);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::GlobalEnableRegion(CncaGameSpace::MT *gs, const COBB &worldobb, unsigned int enable) {
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14BioSporeCS::MT *> ccs(mparms);
    gs->GlobalFindComponentSystemMT<CR14BioSporeCS>(&ccs);
    for (unsigned __int64 csindex = 0, count = ccs.Used(); csindex < count; ++csindex) {
        CR14BioSporeCS::MT *sporecs = ccs[csindex];
        sporecs->DeferredEnableRegion(worldobb, enable);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BioSporeCS::EnableRegion(COBB worldobb, unsigned int enable) {
    CTransfQ worldtolevel;
    GameSpaceMT()->ComputeWorldToLevel(worldtolevel);
    COBB levelobb = worldobb.Transform(worldtolevel);
    if (!enable) {
        for (unsigned short sporeidx = components.numenabled - 1; sporeidx != 0xffff; --sporeidx) {
            SCompactPoolHandle hpool = components.HandleFromCompactIndex(sporeidx);
            SR14BioSporeCI &ci = components.entries[sporeidx];
            C3Vector pos = ci.hxf.ComponentSystem<CTransformCS>()->LocalPosition(ci.hxf.Component());
            if (IntersectsOBBPoint(levelobb, pos))
                GameSpaceMT()->DeferredDisableActor(components.Owner(hpool).actor);
        }
    } else {
        for (unsigned short sporeidx = components.numenabled; sporeidx < components.numitems; ++sporeidx) {
            SCompactPoolHandle hpool = components.HandleFromCompactIndex(sporeidx);
            if (Enabled(hpool, eEnablePoolSlot) && !Enabled(hpool, eEnableActor)) {
                SR14BioSporeCI &ci = components.entries[sporeidx];
                C3Vector pos = ci.hxf.ComponentSystem<CTransformCS>()->LocalPosition(ci.hxf.Component());
                if (IntersectsOBBPoint(levelobb, pos))
                    GameSpaceMT()->DeferredEnableActor(components.Owner(hpool).actor);
            }
        }
    }
}
}}
