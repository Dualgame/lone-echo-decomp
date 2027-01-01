#include "game/r14/r14components/cr14dartcs.h"
#include <stddef.h>
namespace NRadEngine { class CEventDB; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14InAtmosphereCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitDartCI {
public:
    ::NRadEngine::CEventDB * eventdb;
    ::NRadEngine::CPhysicsCS * pcs;
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::NRadGame::CR14InAtmosphereCS * iacs;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitDartCI) == 40, "sizeof NRadEngine::NRadGame::SInitDartCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDartCI, eventdb) == 0, "offsetof NRadEngine::NRadGame::SInitDartCI::eventdb");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDartCI, pcs) == 8, "offsetof NRadEngine::NRadGame::SInitDartCI::pcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDartCI, tcs) == 16, "offsetof NRadEngine::NRadGame::SInitDartCI::tcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDartCI, iacs) == 24, "offsetof NRadEngine::NRadGame::SInitDartCI::iacs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDartCI, tics) == 32, "offsetof NRadEngine::NRadGame::SInitDartCI::tics");
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/phevents.h"
#include "physics/cphsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/cr14inatmospherecs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine { namespace NRadGame {
int SR14DartCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(synctime);
    s.Copy(flags);
    s.Copy(initrot);
    s.Copy(tgtrot);
    s.Copy(initangspeed);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14DartCS::PhysicsBodyImpactCB(const SPhCollisionEventRecord &rec)
{
    CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    CPhBody *b = rec.bodyidx == 0 ? contact->Body(0).ResolveBody() : contact->Body(1).ResolveBody();
    if (!b)
        return 0;
    CPhysicsCS::MT *physicscs = static_cast<CPhysicsCS::MT *>(b->Context());
    SCompactPoolHandle physhandle(uint32_(b->IntContext()));
    RAD_ASSERT(physicscs->PrimaryBody(physhandle).ResolveBody() == b);
    SActor actor = physicscs->ComponentOwner(physhandle);
    SCompactPoolHandle ch = Component(actor, kEmptySymbol);
    if (IsComponentValid(ch))
    {
        SR14DartCI &ci = components.Get(ch);
        ci.flags.Clear(2);
        ci.synctime = 0.0f;
    }
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14DartCS::InitDartCI(SR14DartCI &ci, const SR14DartCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SInitDartCI *init = static_cast<const SInitDartCI *>(context);
    ci.dataidx = dataidx;
    ci.synctime = 0.0f;
    ci.collcallback = (unsigned __int64)-1;
    ci.iah = init->iacs->Component(compid.actor, kEmptySymbol);
    ci.tih = init->tics->Component(compid.actor, kEmptySymbol);
    ci.ph = init->pcs->Component(compid.actor, kEmptySymbol);
    ci.th = init->tcs->Component(compid.actor, kEmptySymbol);
    CPhTarget bodytarget = init->pcs->PrimaryBody(ci.ph);
    CPhBody *body = bodytarget.ResolveBody();
    if (body) {
        CSymbol64 filter = SPhCollisionEventRecord::MakeFilter(SPhCollisionEventRecord::eContact, *body);
        ci.collcallback = init->eventdb->RegisterListener<SPhCollisionEventRecord>(filter, CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14DartCS, &CR14DartCS::PhysicsBodyImpactCB>(this));
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14DartCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14DartCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14DartCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0) {
        SInitDartCI init;
        init.eventdb = &CGlobal<CPhSystem>(0)->EventDB();
        init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
        init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
        init.iacs = gamespace->GetST()->FindComponentSystem<CR14InAtmosphereCS>();
        init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
        erval = InitializeComponentsFromData(datatable, components, &CR14DartCS::InitDartCI, &init);
    }
    return erval;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14DartCS::Shutdown()
{
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14DartCI &ci = components.entries[i];
        if (ci.collcallback != (unsigned __int64)-1) {
            eventdb.UnregisterListener<SPhCollisionEventRecord>(ci.collcallback);
            ci.collcallback = (unsigned __int64)-1;
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
extern const float kSyncGrabLerpSmoothOut;
extern const float kSyncGrabLerpSmoothIn;
namespace NRadGame {
void CR14DartCS::Update()
{
    CPhysicsCS::MT *pcs = gamespace->FindComponentSystemMT<CPhysicsCS>();
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CR14InAtmosphereCS::MT *iacs = gamespace->FindComponentSystemMT<CR14InAtmosphereCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    float dt = GameSpaceClock()->TimeDelta();
    for (unsigned short i = 0; i < components.numenabled; ++i)
    {
        SR14DartCI &ci = components.entries[i];
        const SR14DartCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (!iacs->InAtmosphere(ci.iah))
        {
            ci.flags.Clear(2);
            continue;
        }
        unsigned int held = tics->Held(ci.tih);
        if (!held)
        {
            if (ci.flags.True(1))
            {
                ci.flags.Clear(1);
                ci.initrot = tcs->LocalRotation(ci.th);
                C3Vector fwd = ci.initrot.LeftMultUnitZ();
                C3Vector linvel = pcs->LocalVelocity(ci.ph);
                if (linvel.IsEqualZ(C3Vector::zero, 0.001f))
                    continue;
                linvel.Normalize();
                if (linvel.Dot(fwd) < cd.maxangle)
                    continue;
                C3Vector angvel = pcs->LocalAngularVelocity(ci.ph);
                ci.initangspeed = angvel.Mag();
                if (cd.maxangularspeed < ci.initangspeed)
                    continue;
                CQuaternion tolinvel(fwd, linvel);
                ci.tgtrot = tolinvel * ci.initrot;
                ci.flags.Set(2);
            }
        }
        else
        {
            ci.flags.Set(1);
            ci.flags.Clear(2);
        }
        if (ci.flags.False(2))
            continue;
        ci.synctime = CMath::Clamp<float>(ci.synctime + dt, 0.0f, cd.synctime);
        float lerp = CMath::Clamp<float>(ci.synctime / cd.synctime, 0.0f, 1.0f);
        lerp = CMathUtil::accelstep_(lerp, 0.0f, kSyncGrabLerpSmoothIn, 1.0f - kSyncGrabLerpSmoothOut, 1.0f);
        CQuaternion quat = CQuaternion::Slerp(lerp, ci.initrot, ci.tgtrot);
        tcs->DeferredSetLocalRotation(ci.th, quat);
        float angspeed = CMath::Lerp(lerp, ci.initangspeed, 0.0f);
        C3Vector angvel = pcs->LocalAngularVelocity(ci.ph);
        pcs->DeferredSetLocalAngularVelocity(ci.ph, angvel.Normalized() * angspeed);
        if (CMath::FuzzyCmpEQ(ci.synctime, cd.synctime, 4.76837158e-07f))
            ci.flags.Clear(2);
    }
}
}
}
