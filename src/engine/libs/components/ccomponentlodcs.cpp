#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "components/ccomponentlodcs.h"
#include "numerics/c3vector.h"
#include "components/ccomponentsystem.h"
#include "numerics/cquaternion.h"
#include "engine/libs/game/cncagame.h"
#include "components/ccomponenthandle.h"
#include "components/cphysicscs.h"
#include "components/csimplefullbodycs.h"
#include "components/cmodelcs.h"
#include "containers/cstackallocator.h"
#include "error/cerrmsg.h"
#include "threading/cthreaddata.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CComponentLODCS; }
namespace NRadEngine { namespace  {
struct SInitLODCI {
public:
    ::NRadEngine::CTable<::NRadEngine::CComponentHandle<::NRadEngine::CComponentLODCS> > * todisable;
};
}}
static_assert(sizeof(::NRadEngine::SInitLODCI) == 8, "sizeof NRadEngine::SInitLODCI");
static_assert(offsetof(::NRadEngine::SInitLODCI, todisable) == 0, "offsetof NRadEngine::SInitLODCI::todisable");

namespace NRadEngine {
int CComponentLODCS::InitComponentLODCI(SComponentLODCI &ci, const SComponentLODCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitLODCI &initlodci = *(SInitLODCI *)context;
    ci.dataidx = dataidx;
    ci.targettransf = transfcs->Component(compid.actor, kEmptySymbol);
    CncaGameSpace *gs = gamespace->GetST();

    float bounds = 0.0f;
    CLocalComponentHandle<CPhysicsCS> hphysics(gamespace, compid.actor, kEmptySymbol);
    CLocalComponentHandle<CSimpleFullBodyCS> hsimplefullbody(gamespace, compid.actor, kEmptySymbol);
    if (hphysics.Valid())
        bounds = hphysics.ComponentSystem<CPhysicsCS>()->LocalBoundingSphere(hphysics.Component()).Diameter() * 0.5f;
    else if (hsimplefullbody.Valid())
        bounds = hsimplefullbody.ComponentSystem<CSimpleFullBodyCS>()->BoundingSphere(hsimplefullbody.Component()).Diameter() * 0.5f;

    unsigned __int64 numlodentries = 0;
    unsigned __int64 numscenesetlodentries = 0;
    for (unsigned __int64 i = 0; i < cd.lodentries.Used(); ++i) {
        if (cd.lodentries[i].sceneset == kEmptySymbol)
            ++numlodentries;
        else
            ++numscenesetlodentries;
    }
    ci.lodentries.Setup(CMemParmsT<unsigned __int64>(numlodentries, 0, mspace));
    ci.scenesetlodentries.Setup(CMemParmsT<unsigned __int64>(numscenesetlodentries, 0, mspace));

    for (unsigned __int64 i = 0; i < cd.lodentries.Used(); ++i) {
        const SComponentLODCD::SLODEntry &entry = cd.lodentries[i];
        CRange range(0.0f);
        range.l = categorydists[entry.lowrange] + bounds;
        if (entry.lowrange == 0)
            range.l = 0.0f;
        else if (entry.lowrange == 6)
            range.l = entry.customlowdist + bounds;
        range.h = categorydists[entry.highrange] + bounds;
        if (entry.highrange == 0)
            range.h = INFINITY;
        else if (entry.highrange == 6)
            range.h = entry.customhighdist + bounds;
        range.l = CMath::Square(range.l);
        range.h = CMath::Square(range.h);
        if (range.Invalid() || CMath::FuzzyCmpLE(range.Magnitude(), 0.0f, 4.7683716e-07f)) {
            if (entry.sceneset != kEmptySymbol)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ccomponentlodcs.cpp", 107, RAD_SYM("RAD:DATA ERROR"),
                                                  "Actor %s has a component LOD entry for scenset %s with an invalid range!",
                                                  gamespace->ActorDisplayName(compid.actor), entry.sceneset.String());
            else
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ccomponentlodcs.cpp", 113, RAD_SYM("RAD:DATA ERROR"),
                                                  "Actor %s has a component LOD entry for component type %s, name %s, with an invalid range!",
                                                  gamespace->ActorDisplayName(compid.actor), entry.componenttype.String(), entry.componentname.String());
        }

        SActor actor = compid.actor;
        CncaGameSpace *actorgs = gs;
        if (entry.actor.NodeID() != kEmptySymbol) {
            if (gs->Actor(entry.actor.NodeID(), actorgs, actor) && actor != compid.actor) {
                SActorGUID actorguid(actorgs->LevelName(), actor);
                CComponentHandle<CComponentLODCS> hlod(actorgs->GetMT(), actorguid, kEmptySymbol);
                if (hlod.Valid())
                    initlodci.todisable->Grow(hlod);
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Actor %s not found. It was specified in ComponentLOD for %s / %s.",
                                    entry.actor.NodeID().String(), cd.lookup.actornodeid.String(), cd.lookup.name.String()); } while (0);
                continue;
            }
        }

        const CTable<CComponentSystem *> *compsystems = actorgs->FindComponentSystemsOfType(entry.componenttype);
        for (unsigned __int64 j = 0; compsystems && j < compsystems->Used(); ++j) {
            CComponentSystem *cs = (*compsystems)[j];
            SCompactPoolHandle hcomp = cs->Component(actor, entry.componentname);
            if (cs->IsComponentValid(hcomp)) {
                SComponentLODCI::SLODEntry lodentry;
                lodentry.dataidx = i;
                lodentry.targetcs = static_cast<CComponentSystemMT *>(cs);
                lodentry.targetcomp = hcomp;
                lodentry.enabledrangesq = range;
                if (entry.sceneset == kEmptySymbol) {
                    lodentry.sceneset = (unsigned int)-1;
                    ci.lodentries.Grow(lodentry);
                } else if (cs->IsType<CModelCS>()) {
                    lodentry.sceneset = static_cast<CModelCS *>(cs)->LookupSceneSetSet(hcomp, entry.sceneset);
                    if (lodentry.sceneset != (unsigned int)-1)
                        ci.scenesetlodentries.Grow(lodentry);
                }
                break;
            }
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CComponentLODCS::OnComponentRecycled(SCompactPoolHandle component)
{
    SComponentLODCI &ci = components.Get(component);
    SComponentID owner = components.Owner(component);
    ++ci.targettransf.generation;
    for (unsigned __int64 i = 0; i < ci.lodentries.Used(); ++i) {
        SComponentLODCI::SLODEntry &entry = ci.lodentries[i];
        if (!(entry.targetcs->ComponentOwner(entry.targetcomp) != owner.actor))
            ++entry.targetcomp.generation;
    }
    for (unsigned __int64 i = 0; i < ci.scenesetlodentries.Used(); ++i) {
        SComponentLODCI::SLODEntry &entry = ci.scenesetlodentries[i];
        if (!(entry.targetcs->ComponentOwner(entry.targetcomp) != owner.actor))
            ++entry.targetcomp.generation;
    }
}
}

namespace NRadEngine {
void CComponentLODCS::UpdateMT(unsigned int start, unsigned int end)
{
    for (unsigned int i = start; i < end; ++i) {
        SComponentLODCI &ci = components.entries[i];
        const SComponentLODCD::SProperties &cd = (*datatable)[ci.dataidx];
        CTransfQ targetxf = transfcs->ComputeLocalToWorldTransfQ(ci.targettransf);
        float distsq = (targetxf.T() - camxf.T()).SquaredMag();
        SCompactPoolHandle lodzonecomp;
        unsigned int caminzone = 1;
        if (lodzonecs) {
            lodzonecomp = lodzonecs->FindZone(targetxf.T());
            if (lodzonecomp.Valid())
                caminzone = lodzonecs->IsWithinZone(lodzonecomp, camxf.T());
        }
        for (unsigned __int64 j = 0; j < ci.lodentries.Used(); ++j) {
            SComponentLODCI::SLODEntry &entry = ci.lodentries[j];
            unsigned int enabled = entry.targetcs->Enabled(entry.targetcomp, eEnableLOD);
            unsigned int enable = distsq >= entry.enabledrangesq.l && distsq < entry.enabledrangesq.h;
            unsigned int disable = !enable;
            if (lodzonecomp.Valid() && lodzonecs->ZoneAffectsComponentType(lodzonecomp, cd.lodentries[j].componenttype))
                enable &= caminzone;
            if (enable && !enabled)
                entry.targetcs->DeferredEnableComponent(entry.targetcomp, eEnableLOD);
            else if (disable && enabled)
                entry.targetcs->DeferredDisableComponent(entry.targetcomp, eEnableLOD);
        }
        for (unsigned __int64 j = 0; j < ci.scenesetlodentries.Used(); ++j) {
            SComponentLODCI::SLODEntry &entry = ci.scenesetlodentries[j];
            CModelCS::MT *modelcs = static_cast<CModelCS::MT *>(static_cast<CComponentSystem *>(entry.targetcs));
            unsigned int enable = distsq >= entry.enabledrangesq.l && distsq < entry.enabledrangesq.h;
            if (enable)
                modelcs->DeferredActivateSceneSet(entry.targetcomp, entry.sceneset, 0, 0xffffffff);
            else
                modelcs->DeferredDeactivateSceneSet(entry.targetcomp, entry.sceneset, 0, 0xffffffff);
        }
    }
}
}

namespace NRadEngine {
CComponentLODCS::CComponentLODCS(const CComponentSystemInit &init)
    : CComponentSystem(init),
      datatable(nullptr),
      components(),
      transfcs(nullptr),
      lodzonecs(nullptr),
      pad_(0),
      camxf(C3Vector(0.0f), CQuaternion(), 1.0f) {}
}

namespace NRadEngine {
CComponentLODCS::~CComponentLODCS() {}
}

namespace NRadEngine {
extern const float kComponentLODVeryNearDistance;
extern const float kComponentLODNearDistance;
extern const float kComponentLODMidDistance;
extern const float kComponentLODFarDistance;
extern const float kComponentLODVeryFarDistance;

int CComponentLODCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    categorydists[0] = 0.0f;
    categorydists[1] = kComponentLODVeryNearDistance;
    categorydists[2] = kComponentLODNearDistance;
    categorydists[3] = kComponentLODMidDistance;
    categorydists[4] = kComponentLODFarDistance;
    categorydists[5] = kComponentLODVeryFarDistance;
    categorydists[6] = 0.0f;
    transfcs = gamespace->FindComponentSystemMT<CTransformCS>();
    if (!transfcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ccomponentlodcs.cpp", 281, RAD_SYM("RAD:CODE ERROR"),
                                          "CTransformCS not found in game space during CComponentLODCS::Initialize");
    lodzonecs = gamespace->FindComponentSystemMT<CComponentLODZoneCS>();

    CTable<CComponentHandle<CComponentLODCS> > todisable(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()));
    todisable.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    SInitLODCI initlodci;
    initlodci.todisable = &todisable;
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CComponentLODCS::InitComponentLODCI, &initlodci));
    for (unsigned __int64 i = 0; i < todisable.Used(); ++i) {
        if (todisable[i].Valid())
            todisable[i].ComponentSystem<CComponentLODCS>()->GetST()->DisableComponent(todisable[i].Component(), eEnableLOD);
    }
    camxf = gamespace->GameMT()->CameraTransform();
    UpdateMT(0, components.numenabled);
    return 0;
}
}

namespace NRadEngine {
int CComponentLODCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
extern const unsigned __int64 kComponentLODUpdateMT;

void CComponentLODCS::Update()
{
    camxf = gamespace->GameMT()->CameraTransform();
    if (kComponentLODUpdateMT)
        TaskedUpdate(&CComponentLODCS::UpdateMT, components.numenabled, 10, "CComponentLODCS");
    else
        UpdateMT(0, components.numenabled);
}
}
