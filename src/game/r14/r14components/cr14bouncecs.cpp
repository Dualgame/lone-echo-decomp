#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include <stddef.h>
namespace NRadEngine { class CEventDB; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitBounceCI {
public:
    ::NRadEngine::CEventDB * eventdb;
    ::NRadEngine::CPhysicsCS * pcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitBounceCI) == 16, "sizeof NRadEngine::NRadGame::SInitBounceCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitBounceCI, eventdb) == 0, "offsetof NRadEngine::NRadGame::SInitBounceCI::eventdb");
static_assert(offsetof(::NRadEngine::NRadGame::SInitBounceCI, pcs) == 8, "offsetof NRadEngine::NRadGame::SInitBounceCI::pcs");
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/phevents.h"
#include "physics/cphsystem.h"
#include "game/r14/r14components/cr14bouncecs.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/physics/cphcontact.h"
#include "game/r14/r14components/cr14touchinteractcs.h"

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14BounceCS::PhysicsBodyImpactCB(const SPhCollisionEventRecord &record)
{
    unsigned __int64 bodyidx = 0;
    CPhContact *contact = record.contact.ResolveContact();
    if (!contact)
        return 0;
    CPhBody *body0 = contact->Body(0).ResolveBody();
    CPhBody *body1 = contact->Body(1).ResolveBody();
    if (!body0 || !body1)
        return 0;
    if (body0->StaticMode() == body1->StaticMode())
        return 0;
    if (!body1->StaticMode()) {
        swap(body0, body1);
        bodyidx = 1;
    }
    if (body0->Context() && body0->Context()->IsType<CPhysicsCS::MT>()) {
        CPhysicsCS::MT *physicscs = static_cast<CPhysicsCS::MT *>(body0->Context());
        SCompactPoolHandle physhandle(uint32_(body0->IntContext()));
        RAD_ASSERT(physicscs->PrimaryBody(physhandle).ResolveBody() == body0);
        SActor actor = physicscs->ComponentOwner(physhandle);
        CR14TouchInteractCS::MT *touchcs = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
        if (touchcs) {
            SCompactPoolHandle htouch = touchcs->Component(actor, kEmptySymbol);
            if (touchcs->IsComponentValid(htouch) && touchcs->Held(htouch))
                return 0;
        }
        SCompactPoolHandle hbounce = Component(actor, kEmptySymbol);
        if (IsComponentValid(hbounce)) {
            SR14BounceCI &ci = components.Get(hbounce);
            const SR14BounceCD::SProperties &cd = (*datatable)[ci.dataidx];
            C3Vector normal = record.bodyidx == 0 ? contact->Normal(0) : -contact->Normal(0);
            C3Vector prevvel = body0->PrevVelocity();
            C3Vector perpvel = prevvel.Dot(normal) * normal;
            float restitution = cd.perpendicularrestitution;
            if (cd.flags.True(4)) {
                float t = 1.0f - CMath::Abs(prevvel.Normalized().Dot(normal.Normalized()));
                t = CMath::Saturate(t);
                restitution = CMath::Lerp(t, cd.perpendicularrestitutionbegin, cd.perpendicularrestitutionend);
            }
            C3Vector parvel = prevvel - perpvel;
            if (cd.flags.True(2)) {
                body0->SetVelocity(parvel * restitution + -perpvel * cd.parallelrestitution, 0);
            } else {
                C3Vector impulse = body0->Mass() * -perpvel * cd.parallelrestitution;
                body0->SetVelocity(parvel * restitution, 0);
                body0->ApplyImpulse(contact->PointOfCollision(), contact->SamplePoint(bodyidx), impulse);
            }
            ci.framenumber = gamespace->FrameNumber();
        }
    }
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14BounceCS::InitBounceCI(SR14BounceCI &ci, const SR14BounceCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SInitBounceCI *init = static_cast<const SInitBounceCI *>(context);
    ci.dataidx = dataidx;
    ci.collcallback = (unsigned __int64)-1;
    SCompactPoolHandle ph = init->pcs->Component(compid.actor, kEmptySymbol);
    CPhTarget bodytarget = init->pcs->PrimaryBody(ph);
    CPhBody *body = bodytarget.ResolveBody();
    if (body) {
        CSymbol64 filter = SPhCollisionEventRecord::MakeFilter(SPhCollisionEventRecord::eCollision, *body);
        ci.collcallback = init->eventdb->RegisterListener<SPhCollisionEventRecord>(filter, CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14BounceCS, &CR14BounceCS::PhysicsBodyImpactCB>(this));
    }
    ci.framenumber = (unsigned __int64)-1;
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14BounceCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0) {
        SInitBounceCI init;
        init.eventdb = &CGlobal<CPhSystem>(0)->EventDB();
        init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
        erval = InitializeComponentsFromData(datatable, components, &CR14BounceCS::InitBounceCI, &init);
    }
    return erval;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14BounceCS::Shutdown()
{
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14BounceCI &ci = components.entries[i];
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

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14BounceCS::BouncedOnFrame(SCompactPoolHandle hnd) const { return components.Get(hnd).framenumber; }
}}
