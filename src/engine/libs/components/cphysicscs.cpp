#include "components/cphysicscs.h"
#include "components/ccomponentsystem.h"
#include "essentials/cmemorycontext.h"
#include "physics/cphid.h"
#include "containers/ccompactpool.h"
#include "physics/cphbody.h"
#include "containers/csparsegrid.h"
#include "physics/data/cphdata.h"
#include "physics/resource/cphysicsresource.h"
#include "components/cinstancemodelcs.h"
#include "components/cmodelcs.h"
#include "components/ctransformcs.h"
#include "containers/clinkedlist.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "gs/cgscene.h"
#include "nodes/clevel.h"
#include "numerics/c34matrix.h"
#include "physics/cphforcefield.h"
#include "physics/cphjoint.h"
#include "physics/cphskeleton.h"
#include "physics/cphzone.h"
#include "scene/c3dscenegraph.h"
#include "simulation/cclock.h"
#include "threading/cfiber.h"
#include "threading/cthreaddata.h"
#include "numerics/c3ivector.h"
#include "game/cgamesavestream.h"
#include "essentials/cstream.h"
#include "numerics/ctransf.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include <stddef.h>
#include "physics/resource/cphysicsresourceinstance.h"
#include "nodes/cphysicsfeature.h"
#include "numerics/c3vector.h"
#include "nodes/cnode3d.h"
#include "nodes/cphysicsnode.h"
#include "numerics/csphere.h"
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CInstanceModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { namespace  {
struct SInitPhysicsCI {
public:
    ::NRadEngine::CModelCS * mcs;
    ::NRadEngine::CInstanceModelCS * instancemodelcs;
    ::NRadEngine::CTransformCS * transformcs;
    ::NRadEngine::CAllocator * allocator;
};
}}
static_assert(sizeof(::NRadEngine::SInitPhysicsCI) == 32, "sizeof NRadEngine::SInitPhysicsCI");
static_assert(offsetof(::NRadEngine::SInitPhysicsCI, mcs) == 0, "offsetof NRadEngine::SInitPhysicsCI::mcs");
static_assert(offsetof(::NRadEngine::SInitPhysicsCI, instancemodelcs) == 8, "offsetof NRadEngine::SInitPhysicsCI::instancemodelcs");
static_assert(offsetof(::NRadEngine::SInitPhysicsCI, transformcs) == 16, "offsetof NRadEngine::SInitPhysicsCI::transformcs");
static_assert(offsetof(::NRadEngine::SInitPhysicsCI, allocator) == 24, "offsetof NRadEngine::SInitPhysicsCI::allocator");

namespace NRadEngine {
static void WarpAttachments(const CLinkedList<CNode> &children)
{
    for (const CNode *iter = children.Head(); iter; iter = static_cast<const CNode *>(iter->Next())) {
        if (iter->IsType<CPhysicsNode>()) {
            const CPhBody *body = static_cast<const CPhysicsNode *>(iter)->Body().ResolveBody();
            if (body && body->Context() && body->Context()->IsType<CPhysicsCS>())
                static_cast<CPhysicsCS *>(body->Context())->WarpInPlace(SCompactPoolHandle((unsigned int)body->IntContext()), 1);
        }
        WarpAttachments(iter->Children());
    }
}
}

namespace NRadEngine {
static int LoadPhysicsResource(SPhysicsCI &ci, CAllocator *allocator, CPhysicsNode *transformnode, CSymbol64 assetname)
{
    ci.physnode = transformnode;
    RAD_ASSERT(ci.physresource == nullptr);
    ci.physresource = RAD_NEW_IN_(*allocator, CPhysicsResourceInstance);
    RAD_CHECK_RETURN(ci.physresource->Load(assetname, 1));
    ci.physresource->SetZone(transformnode->Zone());
    CTransfQ toworld;
    transformnode->ComputeLocalToWorld(toworld);
    if (CMath::FuzzyCmpEQ(toworld.S(), 1.0f, 3.8146973e-06f))
        toworld.SetS(1.0f);
    toworld.R().Normalize();
    ci.physresource->SetWorldTransform(toworld);
    RAD_CHECK_RETURN(ci.physresource->Initialize());
    CPhBody *primbody = nullptr;
    for (unsigned __int64 i = 0, numbodies = ci.physresource->Bodies().Used(); i < numbodies; ++i) {
        CPhBody *body = ci.physresource->Bodies()[i].ResolveBody();
        if (!body)
            continue;
        if (!body->Geo().HasFull() || !body->Geo().Full().partj.Used()) {
            unsigned int primary = body->Primary();
            if (!primary && !primbody)
                primary = body->BodyData().flags0.True(0x10000000);
            if (primary)
                primbody = body;
        } else if (body->BodyData().flags0.True(0x18000000)) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Skinned bodies cannot be primary candidates (physics resource: '%s')", assetname.String()); } while (0);
            body->BodyData().flags0.Clear(0x18000000);
        }
    }
    if (primbody) {
        ci.primarybody = primbody->Target();
        ci.physnode->SetBody(ci.primarybody);
    }
    return 0;
}
}

namespace NRadEngine {
static void Activate(SPhysicsCI &ci)
{
    if (ci.isactive)
        return;
    if (ci.physfeature) {
        OutputError(ci.physfeature->Activate(0, 0), NWriteLog::eError);
        ci.isactive = 1;
    } else {
        CPhysicsNode *phnode = ci.physnode;
        CPhZone &zone_ = *ci.physresource->Zone().ResolveZone();
        CPhBody *primbody = ci.primarybody.ResolveBody();
        if (primbody && phnode->Body() != ci.primarybody)
            phnode->SetBody(ci.primarybody);
        zone_.MTLock();
        ci.physresource->Activate(0, 0);
        zone_.MTUnlock();
        ci.isactive = 1;
    }
}
}

namespace NRadEngine {
static void Deactivate(SPhysicsCI &ci)
{
    if (!ci.isactive)
        return;
    if (ci.physfeature) {
        OutputError(ci.physfeature->Deactivate(0), NWriteLog::eError);
        ci.isactive = 0;
    } else {
        ci.physresource->Deactivate(0, 0);
        ci.isactive = 0;
    }
}
}

namespace NRadEngine {
int SPhysicsCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp)
{
    CPhysicsCS &physcs = static_cast<CPhysicsCS &>(cs);
    s.Copy(inheritedvelocity);
    CPhBody *body = physresource ? primarybody.ResolveBody() : nullptr;
    unsigned char hasbody = body ? 1 : 0;
    s.Copy(hasbody);
    if (!hasbody) {
        if (s.Loading())
            physcs.WarpInPlace(hcomp, 0);
        return 0;
    }
    struct {
        unsigned char featureactive : 1;
        unsigned char locallyactive : 1;
        unsigned char collides : 1;
        unsigned char integrates : 1;
        unsigned char staticmode : 1;
        unsigned char querycollision : 1;
        unsigned char dynamiccollision : 1;
        unsigned char staticcollision : 1;
    } physstate;
    physstate.featureactive = isactive ? 1 : 0;
    physstate.locallyactive = body->Active() ? 1 : 0;
    physstate.collides = body->Collides() ? 1 : 0;
    physstate.integrates = body->Integrates() ? 1 : 0;
    physstate.staticmode = body->StaticMode() ? 1 : 0;
    physstate.querycollision = body->QueryCollision() ? 1 : 0;
    physstate.dynamiccollision = body->DynamicCollision() ? 1 : 0;
    physstate.staticcollision = body->StaticCollision() ? 1 : 0;
    CLevel *level = cs.GameSpaceMT()->GetST()->Level();
    CPhZone *zone = level->Zone().ResolveZone();
    C3Vector zonetrans = zone->ContentsTranslation();
    CTransfQ curtrans(body->PosImmediate(), body->OrientImmediate(), 1.0f);
    CTransfQ goaltrans(body->PosGoal(), body->OrientGoal(), 1.0f);
    C3Vector velocity = body->Velocity();
    C3Vector angularvelocity = body->AngularVelocity();
    CFlagsT<unsigned int, 1> bodytype(body->BodyType());
    CFlagsT<unsigned int, 1> collisionmask(body->ColExclude());
    s.Copy(physstate);
    s.Copy(zonetrans);
    s.Copy(curtrans);
    s.Copy(goaltrans);
    s.Copy(velocity);
    s.Copy(angularvelocity);
    s.Copy(bodytype);
    s.Copy(collisionmask);
    s.Copy(integrationdisabled);
    if (s.Loading()) {
        if (physstate.featureactive)
            Activate(*this);
        else
            Deactivate(*this);
        body->SetCollides(physstate.collides);
        body->SetIntegrates(physstate.integrates);
        body->SetQueryCollision(physstate.querycollision);
        body->SetDynamicCollision(physstate.dynamiccollision);
        body->SetStaticCollision(physstate.staticcollision);
        body->BodyType() = bodytype;
        body->ColExclude() = collisionmask;
        body->SetLocallyActive(1, 0);
        body->WakeUp_(0);
        body->SetDynamicMode();
        const C3Vector offset = zone->ContentsTranslation() - zonetrans;
        body->SetOrientImmediate(curtrans.R(), 1, 0, 1);
        body->SetOrientGoal(goaltrans.R());
        const unsigned __int64 particleidx = body->ParticleIndex();
        if (particleidx == 0xffffffffffffffff)
            body->SetPosImmediate(curtrans.T() + offset, 1, 0, 1);
        else
            body->SetParticleImmediate(curtrans.T() + offset, particleidx, 1, 0, 1);
        body->SetPosGoal(goaltrans.T() + offset);
        body->SetVelocity(velocity, 1);
        body->SetAngularVelocity(angularvelocity);
        if (physstate.staticmode)
            body->SetStaticMode();
        if (physstate.locallyactive) {
            const unsigned int neverpulls = physnode->NeverPullsFromPhysics();
            const CTransfQS tolocal = physnode->ToLocal();
            physnode->SetNeverPulls(0);
            physnode->PullAllTransformsFromPhysics();
            physnode->SetNeverPulls(neverpulls);
            if (!physcs.Data(dataidx).NoWarpDuringTranslate())
                physcs.WarpInPlace(hcomp, 0);
            if (neverpulls)
                physnode->ToLocal() = tolocal;
        }
        body->SetLocallyActive(0, 1);
    }
    if (s.Version() >= 1) {
        float priority = body->Priority();
        s.Copy(priority);
        if (s.Loading())
            body->SetPriority(priority);
        unsigned int neverpulls = physnode ? physnode->NeverPullsFromPhysics() : 0;
        s.Copy(neverpulls);
        if (s.Loading()) {
            if (physnode)
                physnode->SetNeverPulls(neverpulls);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CPhysicsCS::InitPhysicsCI(SPhysicsCI &physci, const SPhysicsCD::SProperties &physcd, SComponentID compid, SCompactPoolHandle comphandle,
                              unsigned __int64 dataidx, void *context)
{
    physci.dataidx = dataidx;
    physci.inheritedvelocity = C3Vector::zero;
    physci.physnode = nullptr;
    physci.physfeature = nullptr;
    physci.physresource = nullptr;
    physci.primarybody = CPhTarget();
    const SInitPhysicsCI &compinit = *static_cast<const SInitPhysicsCI *>(context);
    if (physcd.useinstancemodel) {
        if (!compinit.instancemodelcs)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cphysicscs.cpp", 351, RAD_SYM("RAD:CODE ERROR"),
                                              "CInstanceModelCS not found in game space during CPhysicsCS::Initialize");
        if (!compinit.transformcs)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cphysicscs.cpp", 355, RAD_SYM("RAD:CODE ERROR"),
                                              "CTransformCS not found in game space during CPhysicsCS::Initialize");
        SCompactPoolHandle htransform = compinit.transformcs->Component(compid.actor, kEmptySymbol);
        if (!compinit.transformcs->IsComponentValid(htransform))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cphysicscs.cpp", 359, RAD_SYM("RAD:DATA ERROR"),
                                              "Physics requires Transform");
        CSymbol64 instmodelname = compid.componentname;
        if (instmodelname == identity)
            instmodelname = CInstanceModelCS::Identity_();
        SCompactPoolHandle hinstmodel = compinit.instancemodelcs->Component(compid.actor, instmodelname);
        if (!compinit.instancemodelcs->IsComponentValid(hinstmodel))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cphysicscs.cpp", 368, RAD_SYM("RAD:DATA ERROR"),
                                              "Physics requires Instance Model");
        CPhysicsNode *phnode = compinit.transformcs->Node(htransform);
        CSymbol64 assetname = compinit.instancemodelcs->AssetName(hinstmodel);
        assetname = CSymbol64(CSymbol64::CalculateSymbolValue("~instance_phys", assetname, 0, 0xffffffffffffffff, 1));
        RAD_CHECK_RETURN(LoadPhysicsResource(physci, compinit.allocator, phnode, assetname));
    } else {
        if (!compinit.mcs)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cphysicscs.cpp", 379, RAD_SYM("RAD:CODE ERROR"),
                                              "CModelCS not found in game space during CPhysicsCS::Initialize");
        compinit.mcs->BindPhysics(*this, compid);
        physci.physfeature->SetManualUpdate(1);
        physci.primarybody = physci.physfeature->PrimaryBody();
        physci.physresource = &physci.physfeature->Resource();
    }
    CPhBody *b = physci.primarybody.ResolveBody();
    physci.integrationdisabled = b && !b->Integrates() ? 1 : 0;
    SetBodyContexts(comphandle);
    physci.warpedonframe = 0xffffffffffffffff;
    if (gamespace->ActorTransferable(compid.actor)) {
        b->BodyData().bodytype.Set(0x8000000);
        b->SetVisibleToEvents(1);
    }
    CFiber::Suspend(0);
    return 0;
}
}

namespace NRadEngine {
int CPhysicsCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CPhysicsCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
void CPhysicsCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SPhysicsCI &physci = components.Get(hcomp);
    SetBodyContexts(hcomp);
    Activate(physci);
    DisablePrimaryCandidates(physci);
    if (!gamespace->Enabling() && !(*datatable)[physci.dataidx].NoWarpDuringTranslate())
        WarpInPlace(hcomp, 1);
}
}

namespace NRadEngine {
void CPhysicsCS::OnComponentDisabled(SCompactPoolHandle cmpt) {
    SPhysicsCI &ci = components.Get(cmpt);
    Deactivate(ci);
}
}

namespace NRadEngine {
void CPhysicsCS::OnComponentRecycled(SCompactPoolHandle hcomp) { ClearBodyContexts(hcomp); }
}

namespace NRadEngine {
void CPhysicsCS::SetBodyContexts(SCompactPoolHandle hcomp)
{
    SPhysicsCI &physci = components.Get(hcomp);
    CPhysicsResourceInstance &physinst = *physci.physresource;
    for (unsigned __int64 i = 0; i < physinst.Bodies().Used(); ++i) {
        CPhBody *body = physinst.Bodies()[i].ResolveBody();
        if (body) {
            body->SetContext(GetMT());
            body->SetIntContext(hcomp.AsUint32());
        }
    }
}
}

namespace NRadEngine {
void CPhysicsCS::ClearBodyContexts(SCompactPoolHandle hcomp)
{
    CPhysicsResourceInstance &physinst = *components.Get(hcomp).physresource;
    for (unsigned __int64 i = 0; i < physinst.Bodies().Used(); ++i) {
        CPhBody *body = physinst.Bodies()[i].ResolveBody();
        if (body) {
            body->SetContext(nullptr);
            body->SetIntContext(0xffffffffffffffff);
        }
    }
}
unsigned int CPhysicsCS::IsClothBody(const CPhBody *b)
{
    return b && !b->HitDetectionBody() && (b->SoftEffect() || b->EarlyFailure());
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::EnableCollision(SCompactPoolHandle hcomp, CPhBody &body, const SEnableCollisionOpts &opts)
{
    (void)hcomp;
    unsigned int enabledcollision = 0;
    if (opts.affectdynamics) {
        enabledcollision |= (opts.enable && !body.data.flags0.True(0x20000)) ? 1u : 0u;
        body.SetDynamicCollision(opts.enable);
        if (body.data.flags0.True(4))
            body.SetQueryCollision(opts.enable);
    }
    if (opts.affectstatics) {
        enabledcollision |= (opts.enable && !body.data.flags0.True(0x10000)) ? 1u : 0u;
        body.SetStaticCollision(opts.enable);
        if (!opts.enable)
            body.data.flags2.SetTo(0x4000000, 1);
    }
    body.SetCollides((body.data.flags0.True(0x10000) || body.data.flags0.True(0x20000)) ? 1u : 0u);
    if (opts.affectqueries)
        body.SetQueryCollision(body.data.flags0.True(0x1000));
    return enabledcollision;
}
}

namespace NRadEngine {
void CPhysicsCS::EnableIntegration_(SPhysicsCI &ci, unsigned int enable)
{
    CPhysicsResourceInstance &physinst = *ci.physresource;
    for (unsigned __int64 i = 0, numbodies = physinst.Bodies().Used(); i < numbodies; ++i) {
        CPhBody *body = physinst.Bodies()[i].ResolveBody();
        if (!body)
            continue;
        if (body->HitDetectionBody() || IsClothBody(body))
            continue;
        body->SetIntegrates(enable);
    }
}
}

namespace NRadEngine {
void CPhysicsCS::DisablePrimaryCandidates(SPhysicsCI &ci)
{
    CPhBody *primary = ci.physnode->Body().ResolveBody();
    if (primary) {
        primary->SetPrimary(1);
        primary->SetLocallyActive(1, 0);
    }
    const CTable<CPhTarget> &bodies = ci.physresource->Bodies();
    for (unsigned __int64 i = 0, numbodies = bodies.Used(); i < numbodies; ++i) {
        CPhBody *body = bodies[i].ResolveBody();
        if (body && body->BodyData().flags0.True(0x10000000) && !body->Primary() && !body->IsSkinned()) {
            if (primary) {
                body->SetLocallyActive(0, 0);
            } else {
                primary = body;
                ci.physnode->SetBody(body->Target());
                body->SetPrimary(1);
                body->SetLocallyActive(1, 0);
            }
        }
    }
}
}

namespace NRadEngine {
CPhysicsCS::CPhysicsCS(const CComponentSystemInit &init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , components()
    , pad_()
    , skeletonstoupdate(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
{
    saveversion = 1;
    warpinginplace = 0;
    warpidx = 0;
}
}

namespace NRadEngine {
CPhysicsCS::~CPhysicsCS() {}
}

namespace NRadEngine {
int CPhysicsCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    SInitPhysicsCI compinit;
    compinit.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    compinit.instancemodelcs = gamespace->GetST()->FindComponentSystem<CInstanceModelCS>();
    compinit.transformcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    compinit.allocator = gamespace->GetST()->Allocator();
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CPhysicsCS::InitPhysicsCI, &compinit));
    skeletonstoupdate.Setup(CMemParmsT<unsigned __int64>(components.numitems, 0, CMemoryContext::CurrentPtr()));
    return 0;
}
}

namespace NRadEngine {
int CPhysicsCS::InitializeBodyTransform()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SPhysicsCI &ci = components.entries[i];
        CPhBody *b = ci.primarybody.ResolveBody();
        if (b && b->DynamicMode()) {
            CTransfQ trans = CNode3D::ComputeLocalToWorldTransfQ(ci.physnode);
            b->SetOrientImmediate(trans.R(), 0, 0, 0);
            b->SetPolarization(trans.R(), 0);
            const unsigned __int64 particleidx = b->ParticleIndex();
            if (particleidx == 0xffffffffffffffff)
                b->SetPosImmediate(trans.T(), 0, 0, 0);
            else
                b->SetParticleImmediate(trans.T(), particleidx, 0, 0, 0);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CPhysicsCS::RemoveReferences()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SPhysicsCI &physci = components.entries[i];
        ClearBodyContexts(components.HandleFromCompactIndex(i));
        Deactivate(physci);
        if (!physci.physfeature && physci.physresource) {
            RAD_RETURN_ON_ERROR(physci.physresource->UnloadAndShutdown());
            RAD_DELETE_IN_(*gamespace->GetST()->Allocator(), physci.physresource);
        }
        physci.physnode->ClearBody();
        physci.physfeature = nullptr;
        physci.physresource = nullptr;
        physci.physnode = nullptr;
        physci.primarybody = CPhTarget();
        physci.isactive = 0;
    }
    return CComponentSystem::RemoveReferences();
}
}

namespace NRadEngine {
int CPhysicsCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CPhysicsCS::BindFeature(SCompactPoolHandle component, CPhysicsNode *node, CPhysicsFeature *feature) {
    SPhysicsCI &physci = components.Get(component);
    physci.physnode = node;
    physci.physfeature = feature;
    physci.physnode->SetNeverPulls((*datatable)[physci.dataidx].flags.True(2));
}
}

namespace NRadEngine {
void CPhysicsCS::UpdatePhysicsPosesMT(unsigned int start, unsigned int end)
{
    for (unsigned int i = start; i < end; ++i) {
        SPhysicsCI &physci = components.entries[skeletonstoupdate[i]];
        if (physci.physfeature)
            physci.physfeature->UpdatePhysicsPose();
    }
}
}

namespace NRadEngine {
void CPhysicsCS::UpdatePhysics()
{
    skeletonstoupdate.RemoveAll();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SPhysicsCI &physci = components.entries[i];
        if (physci.physfeature && physci.physfeature->skeleton.ResolveSkeleton())
            skeletonstoupdate.Grow(i);
    }
    const unsigned __int64 used = skeletonstoupdate.Used();
    unsigned short count = (unsigned short)used;
    if (used == (unsigned __int64)-1)
        count = 0xffff;
    TaskedUpdate(&CPhysicsCS::UpdatePhysicsPosesMT, count, 2, "CPhysicsCS::UpdatePhysicsPosesMT");
    if (warpinginplace)
        RegisterExclusiveUpdate(&CPhysicsCS::ExclusiveUpdateWarpInPlace, eExclusiveUpdatePriorityNormal);
}
}

namespace NRadEngine {
void CPhysicsCS::ExclusiveUpdateWarpInPlace()
{
    if (gamespace->ShuttingDown()) {
        warpinginplace = 0;
        return;
    }
    unsigned __int64 bodiestowarp = (unsigned __int64)(components.numitems * GameSpaceClock()->TimeDelta() / 3.0f);
    if (bodiestowarp == 0)
        bodiestowarp = 1;
    for (; bodiestowarp > 0 && warpidx < components.numitems; ++warpidx) {
        SCompactPoolHandle h = components.HandleFromSparseIndex(warpidx);
        if (components.Enabled(h)) {
            if (!(*datatable)[components.entries[warpidx].dataidx].NoWarpDuringTranslate())
                WarpInPlace(h, 0);
            --bodiestowarp;
        }
    }
    if (warpidx == components.numitems)
        warpinginplace = 0;
}
}

namespace NRadEngine {
CComponentHandle<CPhysicsCS> CPhysicsCS::ComponentFromBody(const CPhBody *body)
{
    CComponentHandle<CPhysicsCS> phandle;
    if (body && body->Context() && body->Context()->IsType<CPhysicsCS>())
        phandle.Set(prcast_<CPhysicsCS>(body->Context())->GetMT(), SCompactPoolHandle((unsigned int)body->IntContext()));
    return phandle;
}
SActorGUID CPhysicsCS::ActorFromBody(const CPhBody *body)
{
    CComponentHandle<CPhysicsCS> phandle = ComponentFromBody(body);
    if (phandle.Valid()) {
        CPhysicsCS::MT *physicscs = phandle.ComponentSystem<CPhysicsCS>();
        return SActorGUID(physicscs->GameSpaceMT()->LevelName(), physicscs->ComponentOwner(phandle.Component()));
    }
    return SActorGUID();
}
}

namespace NRadEngine {
const CGMaterialFX *CPhysicsCS::MaterialFXFromBody(const CPhBody *b, const CPhSamplePoint *pt)
{
    if (!b)
        return nullptr;
    const CGMaterialFX *fx = &b->Fx();
    if (pt) {
        const SPhGeoFull *geof = b->Geo().HasFull() ? &b->Geo().Full() : nullptr;
        if (geof && geof->trifx.Used()) {
            CPresence *cxt = b->Context();
            if (cxt && cxt->IsType<CLevel>()) {
                unsigned __int64 tidx = 0xffffffffffffffff;
                switch (pt->type) {
                case CPhSamplePoint::eTriangle:
                    tidx = pt->feature;
                    break;
                case CPhSamplePoint::eEdge:
                    tidx = geof->edgeown[pt->feature];
                    break;
                case CPhSamplePoint::eParticle:
                    tidx = geof->partown[pt->feature];
                    break;
                }
                int matfx = tidx < geof->trifx.Used() ? geof->trifx[tidx] : -1;
                if (matfx >= 0)
                    fx = &prcast_<CLevel>(cxt)->Scene()->GetMaterialFX(matfx);
            }
        }
    }
    return fx && fx->Initialized() && fx->Loaded() ? fx : nullptr;
}
}

namespace NRadEngine {
C3Vector CPhysicsCS::LocalVelocity(SCompactPoolHandle handle) const {
    const SPhysicsCI &ci = components.Get(handle);
    return ci.physnode->Velocity() - ci.inheritedvelocity;
}
}

namespace NRadEngine {
C3Vector CPhysicsCS::LocalAngularVelocity(SCompactPoolHandle handle) const { return components.Get(handle).physnode->AngularVelocity(); }
}

namespace NRadEngine {
C3Vector CPhysicsCS::InheritedLocalVelocity(SCompactPoolHandle component) const { return components.Get(component).inheritedvelocity; }
}

namespace NRadEngine {
CSphere CPhysicsCS::LocalBoundingSphere(SCompactPoolHandle component) const
{
    const SPhysicsCI &ci = components.Get(component);
    CSphere sphere = WorldBoundingSphere(component);
    sphere.c = sphere.c * CNode3D::ComputeWorldToParentTransfQ(ci.physnode);
    return sphere;
}
}

namespace NRadEngine {
CSphere CPhysicsCS::WorldBoundingSphere(SCompactPoolHandle component) const
{
    const SPhysicsCI &ci = components.Get(component);
    const CPhBody *body = ci.physnode->Body().ResolveBody();
    return body ? body->BoundingSphere() : CSphere(ci.physnode->ToLocal().T(), 0.0f);
}
}

namespace NRadEngine {
CBox CPhysicsCS::WorldBoundingBox(SCompactPoolHandle component) const
{
    const SPhysicsCI &ci = components.Get(component);
    const CPhBody *body = ci.physnode->Body().ResolveBody();
    return body ? body->ComputedBounds() : CBox(ci.physnode->ToLocal().T(), ci.physnode->ToLocal().T());
}

CPhTarget CPhysicsCS::PrimaryBody(SCompactPoolHandle component) const
{
    const SPhysicsCI &ci = components.Get(component);
    if ((gamespace->Initializing() || components.Enabled(component)) && ci.physresource)
        return ci.physnode->Body();
    return CPhTarget();
}
}

namespace NRadEngine {
CPhTarget CPhysicsCS::PrimaryBody_(SCompactPoolHandle component) const
{
    const SPhysicsCI &ci = components.Get(component);
    if (ci.physresource)
        return ci.physnode->Body();
    return CPhTarget();
}
void CPhysicsCS::EnableCollision(SCompactPoolHandle component, SEnableCollisionOpts opts, CSymbol64 bodyname)
{
    SPhysicsCI &ci = components.Get(component);
    unsigned int enabledcollision = 0;
    if (opts.allbodies) {
        CPhysicsResourceInstance &physinst = *ci.physresource;
        for (unsigned __int64 i = 0, numbodies = physinst.Bodies().Used(); i < numbodies; ++i) {
            CPhBody *body = physinst.Bodies()[i].ResolveBody();
            if (!body)
                continue;
            if (body->HitDetectionBody() || IsClothBody(body))
                continue;
            enabledcollision |= EnableCollision(component, *body, opts);
        }
    } else {
        CPhBody *foundbody = nullptr;
        if (bodyname == kEmptySymbol) {
            foundbody = PrimaryBody_(component).ResolveBody();
        } else {
            CPhysicsResourceInstance &physinst = *ci.physresource;
            for (unsigned __int64 i = 0, numbodies = physinst.Bodies().Used(); i < numbodies; ++i) {
                CPhBody *body = physinst.Bodies()[i].ResolveBody();
                if (body && body->BodyData().name == bodyname)
                    foundbody = body;
            }
        }
        if (foundbody)
            enabledcollision |= EnableCollision(component, *foundbody, opts);
    }
    if (opts.enable && opts.warp && enabledcollision && Enabled(component))
        WarpInPlace(component, 1);
}
}

namespace NRadEngine {
const CTable<CPhTarget> *CPhysicsCS::Bodies(SCompactPoolHandle component) const {
    if (gamespace->Initializing() || components.Enabled(component)) {
        const SPhysicsCI &ci = components.Get(component);
        if (ci.physresource)
            return &ci.physresource->Bodies();
    }
    return nullptr;
}
}

namespace NRadEngine {
const CTable<CPhTarget> *CPhysicsCS::Bodies_(SCompactPoolHandle component) const
{
    const SPhysicsCI &ci = components.Get(component);
    if (ci.physresource)
        return &ci.physresource->Bodies();
    return nullptr;
}

CPhSkeleton *CPhysicsCS::Skeleton(SCompactPoolHandle component, unsigned __int64 idx)
{
    const CPhysicsFeature *feature = components.Get(component).physfeature;
    if (feature) {
        const CTable<CPhTarget> &skeletons = feature->Resource().Skeletons();
        if (idx < skeletons.Used())
            return skeletons[idx].ResolveSkeleton();
    }
    return nullptr;
}
}

namespace NRadEngine {
CPhTarget CPhysicsCS::FindBody(SCompactPoolHandle component, CSymbol64 name) const
{
    if (gamespace->Initializing() || components.Enabled(component)) {
        const SPhysicsCI &ci = components.Get(component);
        if (!ci.physresource)
            return CPhTarget();
        const CTable<CPhTarget> &bodies = ci.physresource->Bodies();
        for (unsigned __int64 i = 0, numbodies = bodies.Used(); i < numbodies; ++i) {
            const CPhBody *b = bodies[i].ResolveBody();
            if (b && b->Name() == name)
                return bodies[i];
        }
    }
    return CPhTarget();
}
}

namespace NRadEngine {
float CPhysicsCS::Priority(SCompactPoolHandle component) const
{
    CPhTarget primary = PrimaryBody_(component);
    const CPhBody *body = primary.ResolveBody();
    if (body)
        return body->Priority();
    return 3.402823466e+38f * 2.0f;
}
}

namespace NRadEngine {
float CPhysicsCS::Mass(SCompactPoolHandle component) const
{
    const CPhBody *body = PrimaryBody_(component).ResolveBody();
    if (body)
        return body->Mass();
    return 3.402823466e+38f * 2.0f;
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::IsClothBody(SCompactPoolHandle component, unsigned __int64 idx) const
{
    CPhysicsResourceInstance &physinst = *components.Get(component).physresource;
    RAD_ASSERT(idx < physinst.Bodies().Used());
    const CPhBody *body = physinst.Bodies()[idx].ResolveBody();
    return IsClothBody(body);
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::IntegrationEnabled(SCompactPoolHandle component) const
{
    const CPhBody *body = PrimaryBody_(component).ResolveBody();
    return body && body->Integrates();
}
}

namespace NRadEngine {
unsigned short CPhysicsCS::IntegrationDisabledCount(SCompactPoolHandle handle) const { return components.Get(handle).integrationdisabled; }
}

namespace NRadEngine {
unsigned int CPhysicsCS::StaticOnInit(SCompactPoolHandle component) const {
    const SPhysicsCI &ci = components.Get(component);
    if (!ci.primarybody.ResolveBody())
        return 0;
    unsigned __int64 primidx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < ci.physresource->bodies.Used(); ++i) {
        if (ci.physresource->bodies[i] == ci.primarybody) {
            primidx = i;
            break;
        }
    }
    const CPhData &phdata = static_cast<const CPhysicsResource *>(ci.physresource->resource)->physicsdata;
    return phdata.Bodies()[primidx].data.flags0.True(4);
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::BodyTypeExclusionFlags(SCompactPoolHandle handle) const
{
    CPhBody *body = PrimaryBody_(handle).ResolveBody();
    if (body)
        return body->ColExclude().Flags();
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::UsePhysicsBounds(SCompactPoolHandle component) const {
    const SPhysicsCI &ci = components.Get(component);
    if (ci.physfeature)
        return ci.physfeature->UsePhysicsBounds();
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::Static(SCompactPoolHandle h) const
{
    const auto* body = PrimaryBody_(h).ResolveBody();
    return body && body->StaticMode();
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::Dynamic(SCompactPoolHandle component) const
{
    const CPhBody *body = PrimaryBody_(component).ResolveBody();
    return body && body->DynamicMode();
}
}

namespace NRadEngine {
void CPhysicsCS::SetLocalVelocity(SCompactPoolHandle handle, C3Vector velocity) {
    SPhysicsCI &ci = components.Get(handle);
    ci.physnode->SetVelocity(velocity + ci.inheritedvelocity);
}
}

namespace NRadEngine {
void CPhysicsCS::SetLocalAngularVelocity(SCompactPoolHandle handle, C3Vector angularvelocity) {
    SPhysicsCI &ci = components.Get(handle);
    ci.physnode->SetAngularVelocity(angularvelocity);
}
}

namespace NRadEngine {
void CPhysicsCS::SetLocalAngularVelocity(SCompactPoolHandle handle, C3Vector axis, float speed) { RAD_ASSERT(axis.IsUnit());
    SetLocalAngularVelocity(handle, axis * speed);
}
}

namespace NRadEngine {
void CPhysicsCS::SetInheritedLocalVelocity(SCompactPoolHandle comp, C3Vector vel) {
    SPhysicsCI &ci = components.Get(comp);
    const C3Vector localvel = LocalVelocity(comp);
    ci.inheritedvelocity = vel;
    SetLocalVelocity(comp, localvel);
}
}

namespace NRadEngine {
void CPhysicsCS::ClearVelocity(SCompactPoolHandle handle)
{
    SetLocalVelocity(handle, C3Vector::zero);
    SetLocalAngularVelocity(handle, C3Vector::zero);
}
}

namespace NRadEngine {
void CPhysicsCS::SetWorldVelocity(SCompactPoolHandle handle, C3Vector velocity) {
    SetLocalVelocity(handle, velocity * CNode3D::ComputeWorldToParentTransfQ(components.Get(handle).physnode).R());
}
}

namespace NRadEngine {
void CPhysicsCS::SetWorldAngularVelocity(SCompactPoolHandle handle, C3Vector velocity)
{
    SetLocalAngularVelocity(handle, velocity * CNode3D::ComputeWorldToParentTransfQ(components.Get(handle).physnode).R());
}
}

namespace NRadEngine {
void CPhysicsCS::SetWorldAngularVelocity(SCompactPoolHandle h, C3Vector w, float s) { SetWorldAngularVelocity(h, w * s); }
}

namespace NRadEngine {
void CPhysicsCS::SetPrimaryBody(SCompactPoolHandle comp, CSymbol64 name, std::function<void()> cb)
{
    if (!gamespace->Initializing() && !components.Enabled(comp))
        return;
    CPhBody *newbody = FindBody(comp, name).ResolveBody();
    if (!newbody)
        return;
    if (!newbody->PrimaryCandidate())
        return;
    SPhysicsCI &ci = components.Get(comp);
    CPhBody *oldbody = ci.physnode->Body().ResolveBody();
    if (!oldbody) {
        ci.physnode->SetBody(newbody->Target());
        newbody->SetPrimary(1);
        newbody->SetLocallyActive(1, 1);
        return;
    }
    if (oldbody->Name() == name)
        return;
    newbody->ItemZone().MTLock();
    newbody->SetLocallyActive(1, 1);
    newbody->SetWarped(0, nullptr);
    newbody->SetParticleImmediate(oldbody->ParticleImmediate(oldbody->ParticleIndex()), newbody->ParticleIndex(), 1, 1, 1);
    newbody->SetParticleGoal(oldbody->ParticleGoal(oldbody->ParticleIndex()), newbody->ParticleIndex());
    newbody->SetOrientImmediate(oldbody->OrientImmediate(), 1, 1, 1);
    newbody->SetOrientGoal(oldbody->OrientGoal());
    newbody->SetPolarization(oldbody->Polarization(), 1);
    newbody->SetPolarizationK(oldbody->PolarizationK());
    newbody->SetVelocity(oldbody->Velocity(), 0);
    newbody->SetCollides(oldbody->Collides());
    newbody->SetIntegrates(oldbody->Integrates());
    newbody->SetStaticCollision(oldbody->StaticCollision());
    newbody->SetDynamicCollision(oldbody->DynamicCollision());
    newbody->SetQueryCollision(oldbody->QueryCollision());
    for (unsigned __int64 i = 0, iused = newbody->ParticleVelocities().Used(); i < iused; ++i)
        newbody->PrevParticleVelocities()[i] = newbody->ParticleVelocities()[i];
    oldbody->SetLocallyActive(0, 1);
    CPhSkeleton *skel = ci.physfeature ? ci.physfeature->Skeleton().ResolveSkeleton() : nullptr;
    if (skel) {
        for (unsigned __int64 i = 0, numjoints = skel->Joints().Used(); i < numjoints; ++i) {
            if (skel->Joints()[i].Driver() == oldbody->Target())
                skel->Joints()[i].SetDriver(newbody->Target());
        }
    }
    newbody->ItemZone().MTUnlock();
    oldbody->ReplaceOrExitEvents(*newbody);
    newbody->ItemZone().MTLock();
    ci.physfeature->PrimaryBody() = newbody->Target();
    ci.physnode->SetBody(newbody->Target());
    oldbody->SetPrimary(0);
    newbody->SetPrimary(1);
    newbody->ItemZone().MTUnlock();
    if (cb)
        cb();
}
}

namespace NRadEngine {
void CPhysicsCS::SetStaticMode(SCompactPoolHandle handle) {
    SPhysicsCI &ci = components.Get(handle);
    CPhysicsResourceInstance &physinst = *ci.physresource;
    unsigned __int64 numbodies = physinst.bodies.Used();
    for (unsigned __int64 i = 0; i < numbodies; ++i) {
        CPhBody *body = physinst.bodies[i].ResolveBody();
        if (body)
            body->SetStaticMode();
    }
}
}

namespace NRadEngine {
void CPhysicsCS::SetDynamicMode(SCompactPoolHandle handle)
{
    CPhysicsResourceInstance &physinst = *components.Get(handle).physresource;
    for (unsigned __int64 i = 0, numbodies = physinst.Bodies().Used(); i < numbodies; ++i) {
        CPhBody *body = physinst.Bodies()[i].ResolveBody();
        if (body && !body->DynamicMode()) {
            body->SetDynamicMode();
            body->SetWarped(1, nullptr);
        }
    }
}
}

namespace NRadEngine {
void CPhysicsCS::SetPriority(SCompactPoolHandle component, float priority)
{
    CPhBody *body = PrimaryBody_(component).ResolveBody();
    if (body)
        body->SetPriority(priority);
}
}

namespace NRadEngine {
void CPhysicsCS::SetBodyTypeExclusionFlags(SCompactPoolHandle hcomp, unsigned int mask) {
    CPhBody *body = PrimaryBody_(hcomp).ResolveBody();
    if (body)
        body->ColExclude().SetFlags(mask);
}
}

namespace NRadEngine {
void CPhysicsCS::EnableIntegration(SCompactPoolHandle comp, unsigned int enable)
{
    SPhysicsCI &ci = components.Get(comp);
    unsigned short prev = ci.integrationdisabled;
    ci.integrationdisabled += enable == 0 ? 1 : -1;
    if (ci.integrationdisabled == 0)
        EnableIntegration_(ci, 1);
    else if (prev == 0)
        EnableIntegration_(ci, 0);
}
}

namespace NRadEngine {
void CPhysicsCS::ForceIntegration(SCompactPoolHandle comp, unsigned int enable) {
    SPhysicsCI &ci = components.Get(comp);
    ci.integrationdisabled = enable ? 0 : 1;
    EnableIntegration_(ci, enable);
}
}

namespace NRadEngine {
void CPhysicsCS::EnableAllSkeletons(SCompactPoolHandle hcomp, unsigned int enable) {
    const CPhysicsFeature *feature = components.Get(hcomp).physfeature;
    if (!feature) return;
    for (const CPhTarget &skeltgt : feature->Resource().Skeletons()) {
        CPhSkeleton *skel = skeltgt.ResolveSkeleton();
        if (skel && skel->LocallyActive() != enable) {
            skel->SetLocallyActive(enable);
            for (const CPhTarget &bodytgt : skel->Bodies()) {
                CPhBody *body = bodytgt.ResolveBody();
                if (body && body->IsSkinned() && !body->Primary()) body->SetLocallyActive(enable, 1);
            }
        }
    }
}
}

namespace NRadEngine {
void CPhysicsCS::ApplyRigidImpulse(SCompactPoolHandle handle, C3Vector impulse, C3Vector position)
{
    CPhBody *body = PrimaryBody(handle).ResolveBody();
    if (body && !body->SoftEffect())
        body->ApplyRigidImpulse(impulse, position);
}
}

namespace NRadEngine {
void CPhysicsCS::AddCollisionExclusionRecord(SCompactPoolHandle comp, CComponentHandle<CPhysicsCS> other, unsigned int recoverable, float distance)
{
    for (CPhTarget bodytgt : *Bodies(comp)) {
        CPhBody *body = bodytgt.ResolveBody();
        CPhZone &zone = body->ItemZone();
        const CTable<CPhTarget> *otherbodies = other.ComponentSystem<CPhysicsCS>()->Bodies(other.Component());
        if (!otherbodies) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "AddCollisionExclusionRecord could not find valid bodies to exclude"); } while (0);
            return;
        }
        if (recoverable) {
            for (CPhTarget othertgt : *otherbodies)
                zone.AddUniqueRecoverableExclusionRecord(bodytgt, othertgt, distance, 0xffff);
        } else {
            for (CPhTarget othertgt : *otherbodies)
                zone.AddUniqueExclusionRecord(bodytgt, othertgt);
        }
    }
}
}

namespace NRadEngine {
void CPhysicsCS::RemoveCollisionExclusionRecord(SCompactPoolHandle comp, CComponentHandle<CPhysicsCS> other)
{
    for (CPhTarget bodytgt : *Bodies(comp)) {
        CPhBody *body = bodytgt.ResolveBody();
        CPhZone &zone = body->ItemZone();
        const CTable<CPhTarget> *otherbodies = other.ComponentSystem<CPhysicsCS>()->Bodies(other.Component());
        if (!otherbodies) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "RemoveCollisionExclusionRecord could not find valid bodies to exclude"); } while (0);
            return;
        }
        for (CPhTarget othertgt : *otherbodies)
            zone.RemoveExclusionRecord(bodytgt, othertgt);
    }
}
}

namespace NRadEngine {
void CPhysicsCS::SetForceWarp(SCompactPoolHandle handle, unsigned int on) {
    components.Get(handle).physnode->SetForceWarp(on);
}
}

namespace NRadEngine {
void CPhysicsCS::WarpPosition(SCompactPoolHandle hcomp, C3Vector localt, unsigned int freeze)
{
    SPhysicsCI &ci = components.Get(hcomp);
    CPhBody *b = ci.physnode->Body().ResolveBody();
    if (b && b->DynamicMode()) {
        const unsigned __int64 particleidx = b->ParticleIndex();
        C3Vector worldt = localt * CNode3D::ComputeParentToWorldTransform(ci.physnode);
        if (particleidx == 0xffffffffffffffff) {
            b->SetPosImmediate(worldt, 1, 1, freeze);
            b->SetPosGoal(b->PosImmediate());
        } else {
            b->SetParticleImmediate(worldt, particleidx, 1, 1, freeze);
            b->SetParticleGoal(b->ParticleImmediate(particleidx), particleidx);
        }
    }
    ci.physnode->SetT(localt);
    WarpAttachments(ci.physnode->Children());
    ci.warpedonframe = FrameNumber();
}
}

namespace NRadEngine {
void CPhysicsCS::WarpAllPhysics(SCompactPoolHandle hcomp, C3Vector localt, unsigned int freeze)
{
    SPhysicsCI &ci = components.Get(hcomp);
    CPhysicsResourceInstance &physinst = *ci.physresource;
    WarpPosition(hcomp, localt, freeze);
    CTransfQ newtrans = CNode3D::ComputeLocalToWorldTransfQ(ci.physnode);
    const CPhBody *leadbody = ci.physnode->Body().ResolveBody();
    for (unsigned __int64 i = 0; i < physinst.Bodies().Used(); ++i) {
        CPhBody *body = physinst.Bodies()[i].ResolveBody();
        if (!body)
            continue;
        if (body == leadbody || !body->DynamicMode() || body->HitDetectionBody())
            continue;
        body->SetOrientImmediate(newtrans.R(), 1, 1, freeze);
        body->SetOrientGoal(newtrans.R());
        body->SetPosImmediate(newtrans.T(), 1, 1, freeze);
        body->SetPosGoal(newtrans.T());
        if (IsClothBody(hcomp, i) && body->Skeleton().ResolveSkeleton())
            body->SetSkinningRecovery();
    }
    for (unsigned __int64 i = 0; i < physinst.Fields().Used(); ++i) {
        CPhForceField *field = physinst.Fields()[i].ResolveForceField();
        if (field)
            field->SetWarped();
    }
    ci.warpedonframe = FrameNumber();
}
}

namespace NRadEngine {
void CPhysicsCS::WarpAllPhysics(SCompactPoolHandle hcomp, CTransfQ localxf, unsigned int freeze)
{
    SPhysicsCI &ci = components.Get(hcomp);
    CPhBody *b = ci.physnode->Body().ResolveBody();
    if (b && b->DynamicMode()) {
        C3Vector savedpos = b->PosImmediate();
        b->SetOrientImmediate(CNode3D::ComputeParentToWorldTransfQ(ci.physnode).R() * localxf.R(), 1, 1, freeze);
        b->SetPosImmediate(savedpos, 1, 1, freeze);
    }
    ci.physnode->SetQ(localxf.R());
    WarpAllPhysics(hcomp, localxf.T(), freeze);
    ci.warpedonframe = FrameNumber();
}
}

namespace NRadEngine {
void CPhysicsCS::WarpInPlace(SCompactPoolHandle hcomp, unsigned int freeze)
{
    SPhysicsCI &ci = components.Get(hcomp);
    if (ci.physnode)
        WarpAllPhysics(hcomp, CTransfQ(ci.physnode->ToLocal()), freeze);
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::AnyWarpPending(CncaGameSpace::MT *gs)
{
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CPhysicsCS::MT *> scs(mparms);
    gs->GlobalFindComponentSystemMT<CPhysicsCS>(&scs);
    for (unsigned __int64 i = 0, numgs = scs.Used(); i < numgs; ++i) {
        if (scs[i]->WarpPending())
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CPhysicsCS::Translate(const C3Vector &offset) {
    if (gamespace->flags.False(0xcu)) {
        warpinginplace = 1;
        warpidx = 0;
    }
}
}

namespace NRadEngine {
void CPhysicsCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &levelxf)
{
    SPhysicsCI &ci = components.Get(hcomp);
    CTransfQ leveltoparent;
    gamespace->ComputeLevelToParent(leveltoparent, *ci.physnode);
    CTransfQ localxf = CTransfQ::Combine(levelxf, leveltoparent);
    WarpAllPhysics(hcomp, localxf, 1);
    ClearVelocity(hcomp);
}
}

namespace NRadEngine {
void CPhysicsCS::WakeDescendants(SCompactPoolHandle hcomp) {
    const SPhysicsCI &ci = components.Get(hcomp);
    ci.physnode->WakeDescendants();
}
}

namespace NRadEngine {
unsigned int CPhysicsCS::PullsFromPhysics(SCompactPoolHandle hcomp) const { return !components.Get(hcomp).physnode->NeverPullsFromPhysics(); }
}

namespace NRadEngine {
void CPhysicsCS::SetPullsFromPhysics(SCompactPoolHandle handle, unsigned int pulls) {
    components.Get(handle).physnode->SetNeverPulls(!pulls);
}
}
