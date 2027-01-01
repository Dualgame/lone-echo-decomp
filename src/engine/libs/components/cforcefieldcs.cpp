#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "components/cforcefieldcs.h"
#include "components/ccomponentsystem.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "engine/cengine.h"
#include "physics/cphzone.h"
#include "nodes/cphysicsnode.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitForceFieldCI {
public:
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitForceFieldCI) == 8, "sizeof NRadEngine::SInitForceFieldCI");
static_assert(offsetof(::NRadEngine::SInitForceFieldCI, tcs) == 0, "offsetof NRadEngine::SInitForceFieldCI::tcs");
#include "engine/libs/physics/cphforcefield.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/data/cphdata.h"
#include "engine/libs/numerics/ctransf.h"

namespace NRadEngine {
int CForceFieldCS::InitForceFieldCI(SForceFieldCI &ci, const SForceFieldCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SInitForceFieldCI &initci = *static_cast<SInitForceFieldCI *>(context);
    ci.th = initci.tcs->Component(compid.actor, kEmptySymbol);
    ci.dataidx = dataidx;
    CPhZone *phzone = CGlobal<CEngine>::Instance()->RootNode3D()->Zone().ResolveZone();
    ci.forcefieldid = phzone->CreateForceField();
    CPhForceField &field = phzone->forcefields[ci.forcefieldid];
    SPhApplyForceData fielddata;
    fielddata.flags.SetTo((cd.fieldtype == RAD_SYM("radial") ? 1 : 0) | 0x1ca, 1);
    fielddata.fstrength = cd.strength;
    fielddata.fdecay = cd.decay;
    field.Setup(fielddata);
    field.SetApplyAsForceField(1);
    field.SetResolveAsCollision(0);
    field.SetManualUpdate(1);
    const CTransfQ toworld = initci.tcs->ComputeLocalToWorldTransfQ(ci.th);
    const CSphere from(cd.from.c * toworld, cd.from.r);
    const CSphere to(cd.to.c * toworld, cd.to.r);
    field.SetDesiredFrom(from);
    field.SetDesiredTo(to);
    if (cd.flags.True(1))
        field.SetEnabled(0);
    if (cd.flags.True(2)) {
        CComponentHandle<CPhysicsCS> phys;
        phys.Find(gamespace->GetMT(), compid.actor, kEmptySymbol);
        field.SetExcludedBody(phys.ComponentSystem<CPhysicsCS>()->PrimaryBody_(phys.Component()));
    }
    return 0;
}
}

namespace NRadEngine {
void CForceFieldCS::OnComponentEnabled(SCompactPoolHandle hcomp) {
    CComponentSystem::OnComponentEnabled(hcomp);
    RAD_ASSERT(IsComponentValid(hcomp));
    SForceFieldCI &ci = components.Get(hcomp);
    CPhZone *zone = gamespace->ResolveZone();
    CPhForceField &field = zone->ForceField(ci.forcefieldid);
    field.SetEnabled(1);
    field.SetWarped();
}
}

namespace NRadEngine {
void CForceFieldCS::OnComponentDisabled(SCompactPoolHandle hcomp) {
    CComponentSystem::OnComponentDisabled(hcomp);
    RAD_ASSERT(IsComponentValid(hcomp));
    SForceFieldCI &ci = components.Get(hcomp);
    CPhZone *zone = gamespace->ResolveZone();
    CPhForceField &field = zone->ForceField(ci.forcefieldid);
    field.SetEnabled(0);
}
}

namespace NRadEngine {
CForceFieldCS::CForceFieldCS(const CComponentSystemInit & init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , components()
{
}
}

namespace NRadEngine {
CForceFieldCS::~CForceFieldCS() {}
}

namespace NRadEngine {
int CForceFieldCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    SInitForceFieldCI compinit;
    compinit.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();

    return InitializeComponentsFromData(datatable, components, &CForceFieldCS::InitForceFieldCI, &compinit);
}
}

namespace NRadEngine {
int CForceFieldCS::Shutdown()
{
    CPhZone *zone = CGlobal<CEngine>::Instance()->root3d->Zone().ResolveZone();
    for (unsigned short i = 0; i < components.numitems; ++i)
        zone->DeleteForceField(components.entries[i].forcefieldid);
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CForceFieldCS::Update()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CGlobal<CEngine> engine(0);
    CPhZone *phzone = engine->RootNode3D()->Zone().ResolveZone();
    phzone->MTLock();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SForceFieldCI &ci = components.entries[i];
        const SForceFieldCD::SProperties &cd = (*datatable)[ci.dataidx];
        CTransfQ toworld = tcs->ComputeLocalToWorldTransfQ(ci.th);
        CSphere from(cd.from.c * toworld, cd.from.r);
        CSphere to(cd.to.c * toworld, cd.to.r);
        CPhForceField &field = phzone->ForceFields()[ci.forcefieldid];
        field.SetDesiredFrom(from);
        field.SetDesiredTo(to);
    }
    phzone->MTUnlock();
}
}
