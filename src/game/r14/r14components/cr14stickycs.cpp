#include "game/r14/r14components/cr14stickycs.h"
#include "numerics/c3vector.h"
#include "game/cgamesavestream.h"
#include "containers/ccompactpool.h"
#include "engine/libs/game/cgamesavestream.h"
#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/numerics/ccylinder.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/phevents.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "game/r14/r14components/cr14stickysurfacecs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include <math.h>
#include <stddef.h>
namespace NRadEngine { class CEventDB; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14RigidAttachConstraintCS; }}
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitStickyCI {
public:
    ::NRadEngine::CEventDB * eventdb;
    ::NRadEngine::CModelCS * mcs;
    ::NRadEngine::CPhysicsCS * pcs;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS * constraintcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitStickyCI) == 48, "sizeof NRadEngine::NRadGame::SInitStickyCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitStickyCI, eventdb) == 0, "offsetof NRadEngine::NRadGame::SInitStickyCI::eventdb");
static_assert(offsetof(::NRadEngine::NRadGame::SInitStickyCI, mcs) == 8, "offsetof NRadEngine::NRadGame::SInitStickyCI::mcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitStickyCI, pcs) == 16, "offsetof NRadEngine::NRadGame::SInitStickyCI::pcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitStickyCI, tics) == 24, "offsetof NRadEngine::NRadGame::SInitStickyCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitStickyCI, tcs) == 32, "offsetof NRadEngine::NRadGame::SInitStickyCI::tcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitStickyCI, constraintcs) == 40, "offsetof NRadEngine::NRadGame::SInitStickyCI::constraintcs");

#include "game/r14/r14components/cr14stickycs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/events/ceventdb.h"
#include "engine/libs/physics/cphsystem.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14prencasystems/cr14handcontroller.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include <float.h>
namespace NRadEngine { namespace NRadGame {

static const CSymbol64 kSandyName = RAD_SYM("sandy");
}}
namespace NRadEngine {
namespace NRadGame {
int SR14StickyCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    return static_cast<CR14StickyCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14StickyCS::InitStickyCI(SR14StickyCI &ci, const SR14StickyCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.flags = 0;
    ci.collnormal = C3Vector::zero;
    ci.timer = 0.0f;
    const SInitStickyCI *init = static_cast<const SInitStickyCI *>(context);
    ci.tih.Set(init->tics->GetMT(), init->tics->Component(compid.actor, kEmptySymbol));
    ci.th.Set(init->tcs->GetMT(), init->tcs->Component(compid.actor, kEmptySymbol));
    ci.ph.Set(init->pcs->GetMT(), init->pcs->Component(compid.actor, kEmptySymbol));
    CPhTarget bodytarget = init->pcs->PrimaryBody(ci.ph.Component());
    CPhBody *body = bodytarget.ResolveBody();
    if (!body)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14stickycs.cpp", 82, RAD_SYM("RAD:DATA ERROR"), "Actor %s requires a primary physics body for the sticky comp to work", gamespace->ActorDisplayName(compid.actor));
    CSymbol64 filter = SPhCollisionEventRecord::MakeFilter(SPhCollisionEventRecord::eContact, *body);
    ci.collcallback = init->eventdb->RegisterListener<SPhCollisionEventRecord>(filter, CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14StickyCS, &CR14StickyCS::PhysicsBodyImpactCB>(this));
    ci.initpriority = body->Priority();
    if (cd.flags.True(8)) {
        ci.constraint.Set(init->constraintcs->GetMT(), init->constraintcs->Component(compid.actor, compid.componentname));
        do { } while (0);
    }
    if (cd.flags.True(0x80)) {
        ci.stucksurfacebody = gamespace->LevelMT()->Body().Id();
        ci.flags.Set(9);
        CPhysicsCS *pcs = ci.ph.ComponentSystem<CPhysicsCS>()->GetST();
        SCompactPoolHandle pcomp = ci.ph.Component();
        pcs->SetPriority(pcomp, FLT_MAX);
        pcs->EnableIntegration(pcomp, 0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14StickyCS::Detach(SCompactPoolHandle hcomp, const C3Vector impulse, const C3Vector point) { Detach(components.Get(hcomp), impulse, point); }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14StickyCS::Detach(SR14StickyCI &ci, const C3Vector &impulse, const C3Vector &pos)
{
    if (ci.flags.True(4)) {
        if (ci.flags.True(2))
            ci.constraint.ComponentSystem<CR14RigidAttachConstraintCS>()->DeferredDetachFromParent(ci.constraint.Component());
        else
            ci.th.ComponentSystem<CTransformCS>()->DeferredDetachFromParent(ci.tih.Component(), 0);
    }
    CPhysicsCS::MT *physcs = ci.ph.ComponentSystem<CPhysicsCS>();
    CPhBody *body = physcs->PrimaryBody(ci.ph.Component()).ResolveBody();
    if (body) {
        body->SetPriority(ci.initpriority);
        body->SetDynamicMode();
    }
    if (!impulse.IsEqualZ(C3Vector::zero, 0.001f))
        physcs->DeferredApplyRigidImpulse(ci.ph.Component(), pos, impulse);
    if (ci.flags.False(2))
        physcs->DeferredEnableIntegration(ci.ph.Component(), 1);
    ci.flags = 0;
    ci.stucksurfacebody.Invalidate();
    ci.timer = 0.1f;
}
}
}

namespace NRadEngine { namespace NRadGame {

unsigned int CR14StickyCS::PhysicsBodyImpactCB(const SPhCollisionEventRecord &rec)
{
    CPhContact *contact = rec.contact.ResolveContact();
    if (contact == nullptr)
        return 0;

    CPhBody *b = nullptr;
    CPhBody *otherb = nullptr;
    C3Vector normal(0.0f);
    if (rec.bodyidx == 0) {
        b = contact->Body(0).ResolveBody();
        otherb = contact->Body(1).ResolveBody();
        normal = contact->Normal(0);
    } else {
        b = contact->Body(1).ResolveBody();
        otherb = contact->Body(0).ResolveBody();
        normal = contact->Normal(1);
    }
    if (b == nullptr || otherb == nullptr)
        return 0;

    CR14PlayerNavCS::MT *pncs = playernav.ComponentSystem<CR14PlayerNavCS>();
    if (pncs->DriverBodyTarget(playernav.Component()) == otherb->Target())
        return 0;

    CPhysicsCS::MT *pcs = static_cast<CPhysicsCS::MT *>(b->Context());
    SCompactPoolHandle ph(uint32_(b->IntContext()));
    RAD_ASSERT(pcs->PrimaryBody(ph).ResolveBody() == b);

    SActor actor = pcs->ComponentOwner(ph);
    SCompactPoolHandle ch = Component(actor, kEmptySymbol);
    if (IsComponentValid(ch)) {
        SR14StickyCI &ci = components.Get(ch);
        const SR14StickyCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (ci.timer > 1.1920929e-07f)
            return 0;

        C3Vector contactpos = b->SamplePointToGeoLoc(contact->SamplePoint(rec.bodyidx));

        if (ci.flags.True(1)) {
            if (cd.DetachOnImpact()) {
                C3Vector vel = contact->ClosingVelocity(rec.bodyidx == 0 ? 1 : 0);
                C3Vector impactdir = ci.collnormal;
                if (cd.refpoint != CTransfQ::identity) {
                    CTransfQ toworld = ci.th.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.th.Component());
                    CTransfQ refworld = CTransfQ::Combine(cd.refpoint, toworld);
                    impactdir = refworld.R().LeftMultUnitZ();
                }
                C3Vector tangentvel(false);
                tangentvel = vel - vel.Dot(impactdir) * impactdir;
                float momentum = tangentvel.Mag() * (otherb->Mass() < INFINITY ? otherb->Mass() : 0.0f);
                if (momentum * momentum >= cd.detachmomentum * cd.detachmomentum)
                    DeferredDetach(ch, vel * b->Mass(), contactpos);
            }
            return 0;
        }

        if (pncs->CanMoveBody(playernav.Component(), *otherb) && !ci.constraint.Valid())
            return 0;
        if (!InVolume(ch, contactpos))
            return 0;

        ci.collnormal = rec.bodyidx == 0 ? contact->Normal(0) : -contact->Normal(0);
        C3Vector impactdir = ci.collnormal;
        if (cd.refpoint != CTransfQ::identity) {
            CTransfQ toworld = ci.th.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.th.Component());
            CTransfQ refworld = CTransfQ::Combine(cd.refpoint, toworld);
            impactdir = refworld.R().LeftMultUnitZ();
            if (impactdir.Dot(ci.collnormal) < cd.refangle)
                return 0;
        }

        C3Vector vel = contact->ClosingVelocity(rec.bodyidx);
        C3Vector impactvel = vel.Dot(impactdir) * impactdir;
        float impactspdsqr = impactvel.SquaredMag();
        if ((cd.ImpactSpeedIsMax() && impactspdsqr > cd.impactspeed * cd.impactspeed) ||
            (!cd.ImpactSpeedIsMax() && impactspdsqr < cd.impactspeed * cd.impactspeed))
            return 0;

        if (otherb->Context()) {
            if (otherb->Context()->IsType<CPhysicsCS::MT>()) {
                CPhysicsCS::MT *otherpcs = static_cast<CPhysicsCS::MT *>(otherb->Context());
                SCompactPoolHandle otherph(uint32_(otherb->IntContext()));
                if (otherpcs->ActorName(otherph) == kSandyName)
                    return 0;

                SActor otheractor = otherpcs->ComponentOwner(otherph);
                CComponentHandle<CPhysicsCS> surfacephysics;
                surfacephysics.Set(otherpcs, otherph);

                contactpos = otherb->SamplePointToGeoLoc(contact->SamplePoint(rec.bodyidx == 0 ? 1 : 0));
                if (cd.category != kEmptySymbol) {
                    CR14StickySurfaceCS::MT *otherscs = otherpcs->GameSpaceMT()->FindComponentSystemMT<CR14StickySurfaceCS>();
                    if (otherscs == nullptr)
                        return 0;
                    SCompactPoolHandle otherch = otherscs->Component(otheractor, kEmptySymbol);
                    if (!otherscs->IsComponentValid(otherch))
                        return 0;
                    CSymbol64 cat = otherscs->StickyCategory(otherch);
                    if (cat != kEmptySymbol && cat != cd.category)
                        return 0;
                    if (!otherscs->InVolume(otherch, contactpos, 0))
                        return 0;
                }

                b->MoveImmediate(0.01f * normal, 1, 0, 0);

                CTransformCS::MT *othertcs = otherpcs->GameSpaceMT()->FindComponentSystemMT<CTransformCS>();
                SCompactPoolHandle otherth = othertcs->Component(otheractor, kEmptySymbol);
                CComponentHandle<CTransformCS> surfacetrans;
                surfacetrans.Set(othertcs, otherth);
                if (ci.constraint.Valid()) {
                    ci.constraint.ComponentSystem<CR14RigidAttachConstraintCS>()->DeferredAttachToParent(ci.constraint.Component(), surfacetrans, surfacephysics);
                    ci.flags.Set(2);
                } else {
                    ci.th.ComponentSystem<CTransformCS>()->DeferredAttachToTransform(ci.th.Component(), surfacetrans, eAttachOffsetAuto, C3Vector::zero, 0);
                }
                ci.stucksurfacebody = surfacephysics.ComponentSystem<CPhysicsCS>()->PrimaryBody(surfacephysics.Component()).Id();
                ci.flags.Set(5);
            } else if (otherb->Context()->IsType<CLevel>()) {
                CLevel *level = static_cast<CLevel *>(otherb->Context());
                if (cd.category != kEmptySymbol)
                    return 0;
                ci.stucksurfacebody = level->Body().Id();
                ci.flags.Set(9);
            }
        }

        if (ci.flags.False(1)) {
            if (cd.category != kEmptySymbol)
                return 0;
            else
                ci.flags.Set(1);
        }

        b->ClearVelocity();
        if (otherb->StaticMode())
            b->SetPriority(3.402823466e+38f);
        else
            b->SetPriority(otherb->Priority());
        if (ci.flags.False(2))
            pcs->DeferredEnableIntegration(ph, 0);

        if (!cd.Static()) {
            CR14TouchInteractCS::MT *tics = ci.tih.ComponentSystem<CR14TouchInteractCS>();
            if (tics->Held(ci.tih.Component())) {
                EArm arm = tics->GrabbedByArm(ci.tih.Component(), eLeftArm) ? eLeftArm : eRightArm;
                pncs->UnsafeGetST()->ForceReleaseHeldObject(playernav.Component(), arm, 0);
            }
        }
    }
    return 0;
}

}}

namespace NRadEngine { namespace NRadGame {
int CR14StickyCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14StickyCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14StickyCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SInitStickyCI init;
    init.eventdb = &CGlobal<CPhSystem>(0)->EventDB();
    init.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    init.constraintcs = gamespace->GetST()->FindComponentSystem<CR14RigidAttachConstraintCS>();
    return InitializeComponentsFromData(datatable, components, &CR14StickyCS::InitStickyCI, &init);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StickyCS::Shutdown() {
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14StickyCI &ci = components.entries[i];
        if (ci.collcallback != (unsigned __int64)-1) {
            eventdb.UnregisterListener<SPhCollisionEventRecord>(ci.collcallback);
            ci.collcallback = (unsigned __int64)-1;
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StickyCS::SaveLoadCI(::NRadEngine::CGameSaveStream &s, ::NRadEngine::SCompactPoolHandle hcomp) {
    ::NRadEngine::NRadGame::SR14StickyCI &ci = components.Get(hcomp);

    s.Copy(ci.collnormal);
    s.Copy(ci.flags);
    s.Copy(ci.timer);

    if (s.Loading()) {
        if (ci.flags.True(4)) {
            ci.flags.Clear(4);
            Detach(ci, ::NRadEngine::C3Vector::zero, ::NRadEngine::C3Vector::zero);
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14StickyCS::Update() {
    CR14TouchInteractCS::MT* touchcs = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    const float dt = GameSpaceClock()->TimeDelta();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14StickyCI& ci = components.entries[i];
        if (ci.timer > 1.1920929e-07f)
            ci.timer -= dt;
        if (ci.flags.False(1))
            continue;
        const SR14StickyCD::SProperties& data = (*datatable)[ci.dataidx];
        if (data.Static())
            continue;
        if (!touchcs->Held(ci.tih.Component()))
            continue;
        if (data.DetachOnGrab()) {
            Detach(ci, C3Vector::zero, C3Vector::zero);
        }
        if (data.DetachWhenPulled()) {
            unsigned int pulled = 0;
            if (ci.flags.True(8)) {
                const EArm arm = CR14HandController::OtherArm(touchcs->GrabbedByArm(ci.tih.Component(), (EArm)0) ? (EArm)0 : (EArm)1);
                pulled = playernav.ComponentSystem<CR14PlayerNavCS>()->AttachedToStaticCollision(playernav.Component(), arm);
            } else {
                pulled = playernav.ComponentSystem<CR14PlayerNavCS>()->IsHoldingBody(playernav.Component(), ci.stucksurfacebody) != -1;
            }
            if (pulled)
                Detach(ci, C3Vector::zero, C3Vector::zero);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {

unsigned int CR14StickyCS::InVolume(SCompactPoolHandle component, C3Vector pos)
{
    const SR14StickyCI &ci = components.Get(component);
    const SR14StickyCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (!cd.Cylinder())
        return cd.volume.Intersects(pos);

    const CQuaternion &ori = cd.volume.Orientation();
    C3Vector axis(0.0f);
    float radius = 0.0f;
    switch (cd.cylinderaxis) {
    case 0:
        axis = ori.LeftMultUnitX();
        radius = cd.volume.HalfDims().y;
        break;
    case 1:
        axis = ori.LeftMultUnitY();
        radius = cd.volume.HalfDims().x;
        break;
    case 2:
        axis = ori.LeftMultUnitZ();
        radius = cd.volume.HalfDims().y;
        break;
    }
    axis *= cd.volume.AxisMag(cd.cylinderaxis);
    CCylinder cylinder(cd.volume.Center() - axis * ori, axis * 2.0f, radius);
    return cylinder.Intersects(pos);
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14StickyCS::Detach(SCompactPoolHandle component) {
    Detach(components.Get(component), C3Vector::zero, C3Vector::zero);
}
}}
