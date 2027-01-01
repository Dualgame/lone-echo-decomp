#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/physics/cphskeleton.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
#include "nodes/cphysicsfeature.h"
#include "physics/cphbody.h"
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
struct SLuaForce {
public:
    unsigned int statics;
    unsigned int dynamics;
    unsigned int effects;
    unsigned int type;
    unsigned int mask;
    unsigned int settype;
    unsigned int setmask;
    float startradius;
    float endradius;
    float seconds;
    float perturbation;
    float strength;
    float decay;
    float lift;
    ::NRadEngine::CRange linearstrength;
    float linearperturbation;
    SLuaForce();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SLuaForce) == 68, "sizeof NRadEngine::SLuaForce");
static_assert(offsetof(::NRadEngine::SLuaForce, statics) == 0, "offsetof NRadEngine::SLuaForce::statics");
static_assert(offsetof(::NRadEngine::SLuaForce, dynamics) == 4, "offsetof NRadEngine::SLuaForce::dynamics");
static_assert(offsetof(::NRadEngine::SLuaForce, effects) == 8, "offsetof NRadEngine::SLuaForce::effects");
static_assert(offsetof(::NRadEngine::SLuaForce, type) == 12, "offsetof NRadEngine::SLuaForce::type");
static_assert(offsetof(::NRadEngine::SLuaForce, mask) == 16, "offsetof NRadEngine::SLuaForce::mask");
static_assert(offsetof(::NRadEngine::SLuaForce, settype) == 20, "offsetof NRadEngine::SLuaForce::settype");
static_assert(offsetof(::NRadEngine::SLuaForce, setmask) == 24, "offsetof NRadEngine::SLuaForce::setmask");
static_assert(offsetof(::NRadEngine::SLuaForce, startradius) == 28, "offsetof NRadEngine::SLuaForce::startradius");
static_assert(offsetof(::NRadEngine::SLuaForce, endradius) == 32, "offsetof NRadEngine::SLuaForce::endradius");
static_assert(offsetof(::NRadEngine::SLuaForce, seconds) == 36, "offsetof NRadEngine::SLuaForce::seconds");
static_assert(offsetof(::NRadEngine::SLuaForce, perturbation) == 40, "offsetof NRadEngine::SLuaForce::perturbation");
static_assert(offsetof(::NRadEngine::SLuaForce, strength) == 44, "offsetof NRadEngine::SLuaForce::strength");
static_assert(offsetof(::NRadEngine::SLuaForce, decay) == 48, "offsetof NRadEngine::SLuaForce::decay");
static_assert(offsetof(::NRadEngine::SLuaForce, lift) == 52, "offsetof NRadEngine::SLuaForce::lift");
static_assert(offsetof(::NRadEngine::SLuaForce, linearstrength) == 56, "offsetof NRadEngine::SLuaForce::linearstrength");
static_assert(offsetof(::NRadEngine::SLuaForce, linearperturbation) == 64, "offsetof NRadEngine::SLuaForce::linearperturbation");
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/nodes/canimationfeature.h"
#include "engine/libs/gs/cgsceneresource.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/containers/ccallback.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/physics/cphforcefield.h"
#include "engine/libs/physics/cphscript.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/runtime/data/sshapelist.h"
namespace NRadEngine {
static const CSymbol64 kPhysicsError = RAD_SYM("Physics: ");
extern const unsigned __int64 kOutputLevelLoadsToConsole;
}

namespace NRadEngine {
void CPhysicsFeature::SpawnAssetCB(const SPhScriptEventRecord &rec)
{
    switch (rec.mode) {
    case SPhScriptEventRecord::eCreate: {
        CGlobal<CEngine> engine(0);
        CPhysicsNode *node = RAD_NEW(CPhysicsNode)(CPhysicsNode::DefaultInit());
        node->LinkToParent(engine->RootNode3D());
        node->SetNoParentDelete(1);
        CModel *model = RAD_NEW(CModel)(0, CModel::DefaultInit());
        model->LinkToParent(node);
        CModelLoadOptions options;
        options.SetHasPhysics(1);
        options.SetShouldActivatePhysics(0);
        if (!OutputError(model->Load(rec.asset->asset.Name(), options), NWriteLog::eError)) {
            model->HideMesh();
            rec.asset->opaque = model;
            rec.asset->bodies = &model->Physics()->Resource().Bodies();
        }
        break;
    }
    case SPhScriptEventRecord::eDestroy: {
        RAD_ASSERT(rec.asset->opaque);
        RAD_ASSERT(rec.asset->bodies);
        CModel *model = static_cast<CModel *>(rec.asset->opaque);
        CPhysicsNode *node = static_cast<CPhysicsNode *>(model->Parent());
        OutputError(model->Unload(), NWriteLog::eError);
        {
            CAllocatorSelect s_(&model->Allocator());
            RAD_DELETE_IN_(model->Allocator(), model);
        }
        {
            CAllocatorSelect s_(&node->Allocator());
            RAD_DELETE_IN_(node->Allocator(), node);
        }
        break;
    }
    case SPhScriptEventRecord::eActivate: {
        RAD_ASSERT(rec.asset->opaque);
        RAD_ASSERT(rec.asset->bodies);
        CModel *model = static_cast<CModel *>(rec.asset->opaque);
        model->ShowMesh();
        RAD_CHECK_NOBREAK(model->Physics()->Activate(1, 1));
        break;
    }
    case SPhScriptEventRecord::eDeactivate: {
        RAD_ASSERT(rec.asset->opaque);
        RAD_ASSERT(rec.asset->bodies);
        CModel *model = static_cast<CModel *>(rec.asset->opaque);
        model->HideMesh();
        RAD_CHECK_NOBREAK(model->Physics()->Deactivate(1));
        break;
    }
    }
}
}

namespace NRadEngine {
int CPhysicsFeature::PhysicsNode_(CPhysicsNode *&node)
{
    CNode *parent = model->Parent();
    if (!parent || !parent->IsType<CPhysicsNode>())
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/cphysicsfeature.cpp", 579, kPhysicsError,
                                    "A model with a physics feature must be parented to a physics node"));
    node = prcast_<CPhysicsNode>(parent);
    return 0;
}
}

namespace NRadEngine {
int CPhysicsFeature::InstallIfRequired(CModel &model, const CModelLoadOptions &options)
{
    if (model.Scene().Data().HasPhysics() && options.HasPhysics()) {
        if (int erval = model.InstallFeature(ePhysicsFeature, RAD_NEW(CPhysicsFeature)))
            return erval;
    }
    return 0;
}
}

namespace NRadEngine {
CPhysicsFeature::CPhysicsFeature() {}
}

namespace NRadEngine {
CPhysicsFeature::~CPhysicsFeature() {}
}

namespace NRadEngine {
int CPhysicsFeature::InitializeHeartbeat(const CModelLoadOptions &options)
{
    RAD_ASSERT(model);
    RAD_ASSERT(model->Loaded());
    if (!physics.Loaded()) {
        RAD_RETURN_ON_ERROR(physics.Load(model->AssetName(), 1));
        physics.SetContext(options.PhysicsContext());
        physics.SetIntContext(options.PhysicsIntContext());
        physics.SetForceFrozen(options.StaticPhysics());
        flags.SetTo(8 | 0x10, model->Scene().Data().UsePhysicsBounds());
    }
    if (flags.False(0x100)) {
        CModel *offsetmodel = options.OffsetModel();
        if (offsetmodel) {
            if (!offsetmodel->Initialized())
                return 0;
            flags.Set(0x100);
            CTable<C3Vector> points;
            CTable<C3Vector> opoints;
            CTable<CTransfQ> transfs;
            CTable<CTransfQ> otransfs;
            C3Vector refpos(0.0f);
            C3Vector orefpos(0.0f);
            unsigned int hasrefpos = 0;
            unsigned int ohasrefpos = 0;
            points.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
            opoints.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
            transfs.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
            otransfs.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
            CSymbol64 modelxfname = options.ModelTransformName();
            if (modelxfname == kEmptySymbol)
                modelxfname = model->AssetName();
            CSymbol64 offsetmodelxfname = options.OffsetModelTransformName();
            if (offsetmodelxfname == kEmptySymbol)
                offsetmodelxfname = offsetmodel->AssetName();
            model->Scene().ShapeLists().Points(offsetmodelxfname, points);
            model->Scene().ShapeLists().Transforms(offsetmodelxfname, transfs);
            offsetmodel->Scene().ShapeLists().Points(modelxfname, opoints);
            offsetmodel->Scene().ShapeLists().Transforms(modelxfname, otransfs);
            if (transfs.Used()) {
                RAD_ASSERT(transfs.Used() == 1);
                hasrefpos = 1;
                refpos = transfs[0].T();
            } else if (points.Used()) {
                RAD_ASSERT(points.Used() == 1);
                hasrefpos = 1;
                refpos = points[0];
            } else if (options.UseOffsetModelOrigin()) {
                hasrefpos = 1;
                refpos = C3Vector::zero;
            }
            if (otransfs.Used()) {
                RAD_ASSERT(otransfs.Used() == 1);
                ohasrefpos = 1;
                orefpos = otransfs[0].T();
            } else if (opoints.Used()) {
                RAD_ASSERT(opoints.Used() == 1);
                ohasrefpos = 1;
                orefpos = opoints[0];
            } else if (options.UseOffsetModelOrigin()) {
                ohasrefpos = 1;
                orefpos = C3Vector::zero;
            }
            if (hasrefpos && ohasrefpos) {
                C3Vector offset = CNode3D::ComputeLocalToWorldTransfQ(offsetmodel).T() + (orefpos - refpos);
                RAD_ASSERT(model->Parent() && model->Parent()->IsType<CPhysicsNode>());
                CPhysicsNode *parent3dnode = prcast_<CPhysicsNode>(model->Parent());
                parent3dnode->Translate(offset);
                if (options.IsLevel() && kOutputLevelLoadsToConsole)
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Level '%s' offset by (%.3f, %.3f, %.3f)",
                                        model->AssetName().String(), offset.x, offset.y, offset.z); } while (0);
            }
        } else {
            flags.Set(0x100);
        }
        return 0;
    }
    if (!physics.Initialized()) {
        RAD_RETURN_ON_ERROR(InitializePhysicsResource());
        if (!options.IsLevel() && physics.Events().Used() > 0)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "Events on Physics Resource Instance not supported on models, just on levels (model has %u).",
                                (unsigned int)physics.Events().Used()); } while (0);
        RAD_RETURN_ON_ERROR(Activate(0, 0));
        if (!options.ShouldActivatePhysics())
            RAD_RETURN_ON_ERROR(Deactivate(0));
        initbodyidx = 0;
        initstepidx = 0;
        return 0;
    }
    if (flags.False(0x40)) {
        const unsigned __int64 numbodies = physics.Bodies().Used();
        if (initbodyidx >= numbodies) {
            initbodyidx = 0;
            initstepidx = 0;
            flags.Set(0x40);
            return 0;
        }
        CPhBody *body = physics.Bodies()[initbodyidx].ResolveBody();
        if (body->StaticMode() && body->SetupGridsDataHeartbeat(initstepidx)) {
            ++initstepidx;
        } else {
            ++initbodyidx;
            initstepidx = 0;
        }
        return 0;
    }
    if (flags.False(0x80)) {
        const unsigned __int64 numbodies = physics.Bodies().Used();
        if (initbodyidx >= numbodies) {
            initbodyidx = 0;
            initstepidx = 0;
            flags.Set(0x80);
            return CModelFeature::InitializeHeartbeat(options);
        }
        CPhZone *zone = physics.Zone().ResolveZone();
        CPhBody *body = physics.Bodies()[initbodyidx].ResolveBody();
        zone->MTLock();
        if (body->SetupCachedHullHeartbeat(initstepidx)) {
            ++initstepidx;
        } else {
            ++initbodyidx;
            initstepidx = 0;
        }
        zone->MTUnlock();
        return 0;
    }
    return CModelFeature::InitializeHeartbeat(options);
}
}

namespace NRadEngine {
CPhSkeleton *CPhysicsFeature::FindPhysicsSkeleton()
{
    if (!model->Animation())
        return 0;
    for (unsigned __int64 i = 0, iused = physics.Skeletons().Used(); i < iused; i++) {
        CPhSkeleton *result = physics.Skeletons()[i].ResolveSkeleton();
        if (result)
            return result;
    }
    return 0;
}
}

namespace NRadEngine {
int CPhysicsFeature::InitializePhysicsResource()
{
    CPhysicsNode *phnode;
    RAD_RETURN_ON_ERROR(PhysicsNode_(phnode));
    physics.SetZone(phnode->Zone());
    CTransfQ toworld(C3Vector(0.0f), CQuaternion(), 1.0f);
    phnode->ComputeLocalToWorld(toworld);
    if (CMath::FuzzyCmpEQ(toworld.S(), 1.0f, 3.81469727e-06f))
        toworld.S() = 1.0f;
    toworld.R().Normalize();
    physics.SetWorldTransform(toworld);
    physics.SetAssetCallback(CCallback<const SPhScriptEventRecord &, void>::Create<CPhysicsFeature, &CPhysicsFeature::SpawnAssetCB>(this));
    RAD_RETURN_ON_ERROR(physics.Initialize());
    CEngine *engine = CGlobal<CEngine>::Instance();
    const unsigned int disablecloth = engine && engine->DisableCloth();
    CPhBody *primbody = 0;
    const unsigned __int64 numbodies = physics.Bodies().Used();
    for (unsigned __int64 i = 0; i < numbodies; ++i) {
        CPhBody *body = physics.Bodies()[i].ResolveBody();
        if (!body)
            continue;
        body->SetBodySet(model->BirthTag());
        if (body->HasBones())
            skinningbodies.Grow(body->Target());
        const unsigned int clothbody = !body->HitDetectionBody() && (body->EarlyFailure() || body->SoftEffect());
        if (clothbody && disablecloth) {
            body->SetLocallyActive(0, 1);
            body->SetLodEnabled(0);
        }
        if (!body->Geo().HasFull() || !body->Geo().Full().partj.Used()) {
            unsigned int primary = body->Primary();
            if (!primary && !primbody)
                primary = body->BodyData().flags0.True(0x10000000);
            if (primary)
                primbody = body;
        } else if (body->BodyData().flags0.True(0x8000000 | 0x10000000)) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Skinned bodies cannot be primary candidates (model: '%s')", model->AssetName().String()); } while (0);
            body->BodyData().flags0.Clear(0x8000000 | 0x10000000);
        }
    }
    if (primbody)
        primarybody = primbody->Target();
    CPhSkeleton *skel = FindPhysicsSkeleton();
    if (skel) {
        skeleton = skel->Target();
        const CGSceneData &cgd = model->Scene().Data();
        skel->SetMasked(0);
        skel->SetSimulates(cgd.StartRagdoll());
        skel->SetResolveSoft(cgd.RagdollSoft());
        skel->SetResolveAveraged(cgd.RagdollAveraged());
        skel->SetDetachDrivers(!cgd.RagdollResolveDrivers());
    }
    CPhForceField *field = 0;
    for (unsigned __int64 i = 0; i < physics.Fields().Used(); ++i) {
        field = physics.Fields()[i].ResolveForceField();
        if (field)
            field->Data().fieldset = model->BirthTag();
    }
    return 0;
}
}

namespace NRadEngine {
int CPhysicsFeature::ShutdownPhysicsResource()
{
    skeleton = CPhTarget();
    primarybody = CPhTarget();
    skinningbodies.RemoveAll();
    RAD_RETURN_ON_ERROR(physics.Shutdown());
    return 0;
}
}

namespace NRadEngine {
int CPhysicsFeature::Activate(unsigned int updategrids, unsigned int pulltransforms)
{
    RAD_ASSERT(model);
    RAD_ASSERT(model->Loaded());
    RAD_ASSERT(physics.Loaded());
    RAD_ASSERT(physics.Zone().ResolveZone());
    if (flags.True(4))
        return 0;
    CPhysicsNode *phnode;
    RAD_RETURN_ON_ERROR(PhysicsNode_(phnode));
    CPhZone &zone_ = *physics.Zone().ResolveZone();
    if (primarybody.ResolveBody()) {
        if (phnode->Body() != primarybody)
            phnode->SetBody(primarybody);
        if (pulltransforms)
            phnode->PullAllTransformsFromPhysics();
    }
    CEngine *engine = CGlobal<CEngine>::Instance();
    const unsigned int disablecloth = engine && engine->DisableCloth();
    zone_.MTLock();
    physics.Activate(disablecloth, updategrids);
    zone_.MTUnlock();
    flags.Set(4);
    return 0;
}
}

namespace NRadEngine {
int CPhysicsFeature::Deactivate(unsigned int updategrids)
{
    RAD_ASSERT(model);
    RAD_ASSERT(model->Loaded());
    RAD_ASSERT(physics.Loaded());
    if (flags.False(4))
        return 0;
    CEngine *engine = CGlobal<CEngine>::Instance();
    const unsigned int disablecloth = engine && engine->DisableCloth();
    physics.Deactivate(disablecloth, updategrids);
    flags.Clear(4);
    return 0;
}
}

namespace NRadEngine {
int CPhysicsFeature::Shutdown()
{
    if (!physics.Initialized())
        return 0;
    if (int erval = ShutdownPhysicsResource())
        return erval;
    flags.Clear(1 | 4);
    if (int erval = physics.Unload(1))
        return erval;
    skeleton = primarybody = CPhTarget();
    skinningbodies.RemoveAll();
    return 0;
}
}

namespace NRadEngine {
void CPhysicsFeature::OnSimulationBefore(float) { UpdateVisibility(model->Scene().ActorVisibility() && model->Scene().IsVisible()); }
}
namespace NRadEngine {
void CPhysicsFeature::OnSimulation(float elapsed) {
    if (flags.False(2)) UpdatePhysicsPose();
}
}

namespace NRadEngine {
void CPhysicsFeature::OnSimulationAfter(float)
{
    if (flags.True(8)) {
        const CTable<CPhTarget> &bodies = physics.Bodies();
        const unsigned __int64 count = bodies.Used();
        if (count > 0) {
            CThreadData<CStackAllocator, 0> alloc;
            CSimpleTable<CSphere> spheres;
            spheres.AllocTemp(*alloc, bodies.Used());
            for (unsigned __int64 i = 0; i < count; ++i) {
                CPhBody *b = bodies[i].ResolveBody();
                if (b && b->Active())
                    spheres.Grow(b->BoundingSphere());
            }
            if (spheres.Used() > 0) {
                CSphere bsphere = CSphere::Bounding(&spheres[0], spheres.Used());
                C34Matrix zonet;
                CPhZone *z = physics.Zone().ResolveZone();
                if (z)
                    z->Transf().ToMatrix(zonet);
                C34Matrix world = model->FlattenedWorldTransform();
                world = world.Inverse();
                bsphere.c = bsphere.c * zonet * world;
                COBB bbox(bsphere.c, CQuaternion(), C3Vector(bsphere.r));
                model->Scene().SetBoundingSphere(bsphere);
                model->Scene().SetActorBox(bbox);
            }
            spheres.FreeTemp(*alloc);
        }
    }
}
}

namespace NRadEngine {
void CPhysicsFeature::UpdatePhysicsPose()
{
    CPhSkeleton *skel = skeleton.ResolveSkeleton();
    if (skel && !skel->Simulates() && skel->Active()) {
        const CAnimationFeature *animation = static_cast<const CModel *>(model)->Animation();
        CTransfQ toworld;
        model->ComputeLocalToWorld(toworld);
        if (!skel->UsesDriver())
            skel->SetOrigin(toworld);
        skel->SetPose(animation->Controller().CurrentPose(), toworld);
    }
}
}

namespace NRadEngine {
void CPhysicsFeature::UpdateVisibility(unsigned int visible)
{
    if (!flags.True(0x10))
        return;

    if (visible == flags.True(0x20))
        return;

    flags.SetTo(0x20, visible);

    for (unsigned __int64 i = 0; i < physics.bodies.Used(); ++i)
    {
        CPhBody *b = physics.bodies[i].ResolveBody();
        if (b && b->Active())
            b->data.flags1.SetTo(0x80000000u, visible);
    }
}
}
