#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14collisioncs.h"
#include "numerics/c3vector.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "nodes/ccameranode.h"
#include <stddef.h>
namespace NRadEngine { class CEventDB; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitCollisionCI {
public:
    ::NRadEngine::CEventDB * eventdb;
    ::NRadEngine::CPhysicsCS * pcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitCollisionCI) == 16, "sizeof NRadEngine::NRadGame::SInitCollisionCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitCollisionCI, eventdb) == 0, "offsetof NRadEngine::NRadGame::SInitCollisionCI::eventdb");
static_assert(offsetof(::NRadEngine::NRadGame::SInitCollisionCI, pcs) == 8, "offsetof NRadEngine::NRadGame::SInitCollisionCI::pcs");
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/phevents.h"
#include "physics/cphsystem.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/essentials/safecast.h"

namespace NRadEngine { namespace NRadGame {

void CR14CollisionCS::HandleCollision(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::C3Vector poc, ::NRadEngine::C3Vector contactnml, ::NRadEngine::C3Vector closingvel)
{
    ::NRadEngine::NRadGame::SR14CollisionCI &ci = components.Get(hcomp);
    const ::NRadEngine::NRadGame::SR14CollisionCD::SProperties &cd = (*datatable)[ci.dataidx];

    ci.poc = poc;
    ci.collnormal = contactnml;

    ::NRadEngine::C3Vector vel = closingvel;
    const ::NRadEngine::C3Vector normalvel = vel.Dot(ci.collnormal) * ci.collnormal;
    if (normalvel.SquaredMag() > cd.impactspeed * cd.impactspeed) {
        EmitOnImpact(hcomp);
        if (cd.impactevent != ::NRadEngine::kEmptySymbol) {
            const unsigned short entryidx = components.GetEntryIndex(hcomp);
            ::NRadEngine::SComponentID compid = components.owners[entryidx];
            gamespace->SendComponentEvent(cd.impactevent, compid.actor, compid.componentname);
        }
    }
}

}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14CollisionCS::PhysicsBodyImpactCB(const SPhCollisionEventRecord &rec) {
    CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    CPhBody *b = rec.bodyidx == 0 ? contact->Body(0).ResolveBody() : contact->Body(1).ResolveBody();
    if (!b)
        return 0;
    CPhysicsCS::MT *physicscs = static_cast<CPhysicsCS::MT *>(b->Context());
    SCompactPoolHandle physhandle(uint32_(b->IntContext()));
    SActor actor = physicscs->ComponentOwner(physhandle);
    SCompactPoolHandle ch = Component(actor, kEmptySymbol);
    if (IsComponentValid(ch)) {
        C3Vector normal = rec.bodyidx == 0 ? contact->Normal(0) : -contact->Normal(0);
        HandleCollision(ch, contact->PointOfCollision(), normal, contact->ClosingVelocity(0));
    }
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14CollisionCS::InitCollisionCI(SR14CollisionCI &ci, const SR14CollisionCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SInitCollisionCI *init = static_cast<const SInitCollisionCI *>(context);
    ci.dataidx = dataidx;
    ci.collcallback = (unsigned __int64)-1;
    ci.collnormal = C3Vector::zero;
    ci.poc = C3Vector::zero;
    ci.ph = init->pcs->Component(compid.actor, kEmptySymbol);
    CPhTarget bodytarget = init->pcs->PrimaryBody(ci.ph);
    CPhBody *body = bodytarget.ResolveBody();
    if (body) {
        CSymbol64 filter = SPhCollisionEventRecord::MakeFilter(SPhCollisionEventRecord::eCollision, *body);
        ci.collcallback = init->eventdb->RegisterListener<SPhCollisionEventRecord>(filter, CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14CollisionCS, &CR14CollisionCS::PhysicsBodyImpactCB>(this));
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14CollisionCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0) {
        SInitCollisionCI init;
        init.eventdb = &CGlobal<CPhSystem>(0)->EventDB();
        init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
        erval = InitializeComponentsFromData(datatable, components, &CR14CollisionCS::InitCollisionCI, &init);
    }
    return erval;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14CollisionCS::Shutdown()
{
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14CollisionCI &ci = components.entries[i];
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
namespace NRadGame {
void CR14CollisionCS::UpdateAfterPhysics()
{
    CPhysicsCS::MT *pcs = gamespace->FindComponentSystemMT<CPhysicsCS>();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14CollisionCI &ci = components.entries[i];
        const SR14CollisionCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (cd.strainevent == kEmptySymbol)
            continue;
        CPhBody *b = pcs->PrimaryBody(ci.ph).ResolveBody();
        if (b && b->WeakCollisionTriggered()) {
            EmitOnStrain(components.HandleFromCompactIndex(i));
            SComponentID compid = components.owners[i];
            gamespace->SendComponentEvent(cd.strainevent, compid.actor, compid.componentname);
        }
    }
}
}
}
