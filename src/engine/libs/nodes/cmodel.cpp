#include "nodes/cmodel.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/nodes/cmodelfeature.h"
#include "engine/libs/nodes/cmodel.h"
#include "nodes/cnode3d.h"
#include "presence/cpresencetagged.h"
#include "gs/cgdrawdataset.h"
#include "gs/cgmesh.h"
#include "essentials/csymbol64.h"
#include "gs/gstypes_win7.h"
#include "scene/cupdatelists.h"
#include "scene/cnode.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "scene/c3dscenegraph.h"
#include "engine/libs/nodes/clevel.h"
#include "threading/cfiber.h"
#include "error/errormacros.h"
#include "nodes/canimationfeature.h"
#include "nodes/cphysicsfeature.h"
#include "essentials/cglobal.h"
#include "simulation/cclock.h"
#include "gs/cgscene.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/utils.h"
#include "nodes/cskinningfeature.h"
#include "nodes/cattachmentfeature.h"
#include "numerics/c34matrix.h"
#include "numerics/c44matrix.h"

namespace NRadEngine {
int CModel::ShutdownFeatures()
{
    for (unsigned __int64 i = features.Used(); i > 0; --i) {
        RAD_RETURN_ON_ERROR(features.data[i - 1]->Shutdown());
    }
    unsigned __int64 used = features.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        CAllocator *prev = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(mspace);
        char *mem = CMemory::Destruct(features.data[i]);
        mspace->Free(mem);
        CMemoryContext::SetCurrent(prev);
    }
    features.RemoveAll();
    for (int k = 0; k < 4; ++k)
        featurecache[k] = 0;
    return 0;
}
}

namespace NRadEngine {
CModel::CModel(unsigned int islevel, const CPresenceTaggedInit &init)
    : CNode3D(init)
    , level(-1LL)
    , assetname(-1LL)
    , opts(0)
    , _pad(0)
{
    for (unsigned __int64 i = 0; i < 4; ++i)
        featurecache[i] = 0;
    opts.SetTo(0x400u, islevel);
    loadstatus = 0;
    shutdownstate = eShutdownNone;
}
}

namespace NRadEngine {
CModel::~CModel() {
    OutputError(ShutdownFeatures(), NWriteLog::eError);
    LinkToParent(0);
}
}

namespace NRadEngine {
int CModel::Load(CSymbol64 assetname_, const CModelLoadOptions &loadopts)
{
    while (!Initialized()) {
        RAD_RETURN_ON_ERROR(LoadHeartbeat(assetname_, loadopts));
        CFiber::Suspend(0);
    }
    shutdownstate = eShutdownNone;
    return 0;
}
}

namespace NRadEngine {
int CModel::Unload()
{
    if (status.False(0x100))
        return 0;
    while (!ShutdownComplete()) {
        RAD_RETURN_ON_ERROR(UnloadHeartbeat());
        CFiber::Suspend(0);
    }
    loadstatus = 0;
    return 0;
}
}

namespace NRadEngine {
int CModel::UnloadHeartbeat()
{
    CAllocatorSelect select_(mspace);
    switch (shutdownstate) {
    case eShutdownNone:
        shutdownstate = eShutdownFeatures;
    case eShutdownFeatures:
        RAD_RETURN_ON_ERROR(ShutdownFeatures());
        shutdownstate = eShutdownSceneShutdown;
        break;
    case eShutdownSceneShutdown:
        if (scene.Initialized()) {
            if (opts.True(0x1000)) {
                RAD_RETURN_ON_ERROR(scene.AsyncShutdown());
                while (!scene.ShutdownComplete()) {
                    CThreadData<CTaskKernel, 0>::Instance()->ExecuteTask(0);
                    CFiber::Suspend(0);
                }
            } else {
                RAD_RETURN_ON_ERROR(scene.Shutdown());
            }
        } else {
            shutdownstate = eShutdownSceneUnload;
        }
        break;
    case eShutdownSceneUnload:
        if (scene.Loaded()) {
            if (opts.True(0x1000)) {
                RAD_RETURN_ON_ERROR(scene.AsyncUnload(1));
            } else {
                RAD_RETURN_ON_ERROR(scene.Unload(1));
            }
        }
        while (scene.Loaded())
            CFiber::Suspend(0);
        assetname = kEmptySymbol;
        status.Clear(0x100);
        shutdownstate = eShutdownDone;
        break;
    }
    return 0;
}
}

namespace NRadEngine {
int CModel::Swap(CSymbol64 assetid, const CModelLoadOptions &options)
{
    if (status.False(0x100))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/cmodel.cpp", 0x16d, RAD_SYM("RAD:CODE ERROR"), "Cannot swap a model that has never been loaded");
    if (assetid == assetname)
        return 0;
    assetname = assetid;
    if (scene.Initialized())
        RAD_RETURN_ON_ERROR(scene.Shutdown());
    if (scene.Loaded())
        RAD_RETURN_ON_ERROR(scene.Unload(1));
    scene.SetActor(options.IsActor());
    RAD_RETURN_ON_ERROR(scene.Load(assetid, 1));
    for (unsigned __int64 i = 0; i < features.Used(); ++i)
        RAD_RETURN_ON_ERROR(features[i]->Swap(options));
    RAD_RETURN_ON_ERROR(scene.Initialize(options.HasMaterialPropertyEditing(), options.OverrideMaterial(), options.PreloadDistance()));
    return 0;
}
}

namespace NRadEngine {
void CModel::OverrideTexture(CSymbol64 name, const SGTexture *texture)
{
    CTableXT<CGMesh> &meshes = scene.meshes;
    unsigned __int64 mused = meshes.Used();
    for (unsigned __int64 m = 0; m < mused; ++m) {
        CTableXT<CGDrawDataSet> &sets = meshes[m].drawdatasets;
        unsigned __int64 dused = sets.Used();
        for (unsigned __int64 d = 0; d < dused; ++d)
            sets[d].OverrideTexture(name, ePixelShader, texture);
    }
}
}

namespace NRadEngine {
SUpdateIdx CModel::AddToUpdateList()
{
    if (!IsLevel())
        return UpdateLists().AddNode(this);
    return SUpdateIdx();
}
}

namespace NRadEngine {
void CModel::OnSimulationBefore(float elapsed)
{
    if (Physics())
        Physics()->OnSimulationBefore(elapsed);
}
}

namespace NRadEngine {
void CModel::OnSimulation(float dt)
{
    if (featurecache[0])
        static_cast<CAnimationFeature *>(featurecache[0])->OnSimulation(dt);
    if (featurecache[1])
        static_cast<CPhysicsFeature *>(featurecache[1])->OnSimulation(dt);
    if (featurecache[2])
        featurecache[2]->OnSimulation(dt);
    if (featurecache[3])
        featurecache[3]->OnSimulation(dt);
    if (RealTimeSim())
        scene.UpdateLights(CGlobal<CClock>::Instance()->RealTimeDelta());
    else
        scene.UpdateLights(dt);
}
}

#define RAD_MODEL_LOAD_CHECK(expr) \
    do { \
        int erval = (expr); \
        if (erval == 0) { \
            HandleSuccess(erval); \
        } else { \
            loadstatus = 9; \
            return erval; \
        } \
    } while (0)
namespace NRadEngine {
const CAnimationFeature *CModel::Animation() const { return static_cast<const CAnimationFeature *>(featurecache[eAnimationFeature]); }
CAnimationFeature *CModel::Animation() { return static_cast<CAnimationFeature *>(featurecache[eAnimationFeature]); }
const CSkinningFeature *CModel::Skinning() const { return static_cast<const CSkinningFeature *>(featurecache[eSkinningFeature]); }
CSkinningFeature *CModel::Skinning() { return static_cast<CSkinningFeature *>(featurecache[eSkinningFeature]); }
const CPhysicsFeature *CModel::Physics() const { return static_cast<const CPhysicsFeature *>(featurecache[ePhysicsFeature]); }
CPhysicsFeature *CModel::Physics() { return static_cast<CPhysicsFeature *>(featurecache[ePhysicsFeature]); }
const CAttachmentFeature *CModel::Attachments() const { return static_cast<const CAttachmentFeature *>(featurecache[eAttachmentFeature]); }
CAttachmentFeature *CModel::Attachments() { return static_cast<CAttachmentFeature *>(featurecache[eAttachmentFeature]); }

int CModel::LoadHeartbeat(CSymbol64 assetname_, const CModelLoadOptions &options)
{
    CAllocatorSelect select_(&Allocator());
    RAD_ASSERT(assetname_ != kEmptySymbol);
    switch (loadstatus) {
    case 0:
        assetname = assetname_;
        loadstatus = 1;
        shutdownstate = eShutdownNone;
        opts.SetTo(0x1000, options.AsyncLoadScene());
    case 1:
        scene.SetActor(options.IsActor());
        if (options.AsyncLoadScene())
            RAD_MODEL_LOAD_CHECK(scene.AsyncLoad(assetname, 1));
        else
            RAD_MODEL_LOAD_CHECK(scene.Load(assetname, 1));
        while (!scene.Loaded()) {
            if (scene.InitErrored())
                RAD_MODEL_LOAD_CHECK(CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/cmodel.cpp", 0x75, RAD_SYM("RAD:DATA ERROR"), "Failed to load scene %s", assetname.String()));
            CFiber::Suspend(0);
        }
        status.Set(0x100);
        loadstatus = 2;
        break;
    case 2:
        if (Animation())
            RAD_MODEL_LOAD_CHECK(Animation()->InitializeHeartbeat(options));
        else
            RAD_MODEL_LOAD_CHECK(CAnimationFeature::InstallIfRequired(*this, options));
        if (!Animation() || Animation()->Initialized())
            loadstatus = 3;
        break;
    case 3:
        if (Physics())
            RAD_MODEL_LOAD_CHECK(Physics()->InitializeHeartbeat(options));
        else
            RAD_MODEL_LOAD_CHECK(CPhysicsFeature::InstallIfRequired(*this, options));
        if (!Physics() || Physics()->Initialized())
            loadstatus = 4;
        break;
    case 4:
        if (Skinning())
            RAD_MODEL_LOAD_CHECK(Skinning()->InitializeHeartbeat(options));
        else
            RAD_MODEL_LOAD_CHECK(CSkinningFeature::InstallIfRequired(*this, options));
        if (!Skinning() || Skinning()->Initialized())
            loadstatus = 5;
        break;
    case 5:
        if (Attachments())
            RAD_MODEL_LOAD_CHECK(Attachments()->InitializeHeartbeat(options));
        else
            RAD_MODEL_LOAD_CHECK(CAttachmentFeature::InstallIfRequired(*this, options));
        if (!Attachments() || Attachments()->Initialized())
            loadstatus = 6;
        break;
    case 6:
        if (options.AsyncLoadScene()) {
            RAD_MODEL_LOAD_CHECK(scene.AsyncInitialize(options.HasMaterialPropertyEditing(), options.OverrideMaterial(), options.PreloadDistance()));
            while (!scene.Initialized()) {
                if (scene.InitErrored())
                    RAD_MODEL_LOAD_CHECK(CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/cmodel.cpp", 0xb4, RAD_SYM("RAD:DATA ERROR"), "Failed to init scene %s", assetname.String()));
                CFiber::Suspend(0);
            }
        } else {
            RAD_MODEL_LOAD_CHECK(scene.Initialize(options.HasMaterialPropertyEditing(), options.OverrideMaterial(), options.PreloadDistance()));
        }
        if (scene.Initialized()) {
            C34Matrix toworld;
            ComputeLocalToWorld(toworld);
            scene.UpdateTransform(toworld, 1);
            loadstatus = 7;
        }
        break;
    case 7:
        if (Animation())
            RAD_MODEL_LOAD_CHECK(Animation()->PostInitialize());
        if (Skinning())
            RAD_RETURN_ON_ERROR(Skinning()->PostInitialize());
        loadstatus = 8;
        break;
    case 8:
        break;
    default:
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/cmodel.cpp", 0xe3, RAD_SYM("RAD:DATA ERROR"), "Error while loading %s", assetname.String());
    }
    return 0;
}
}
#undef RAD_MODEL_LOAD_CHECK

namespace NRadEngine {
void CModel::OnSimulationAfter(float elapsed)
{
    scene.UpdateTransform(C44Matrix(FlattenedWorldTransform()), opts.True(0x800));
    opts.Clear(0x800);
    const CJointCache *jointcache = 0;
    if (Animation() && Animation()->JointCache().Active())
        jointcache = &Animation()->JointCache();
    scene.Update(elapsed, jointcache);
}
}

void NRadEngine::CModel::SubmitBlendShapeBuffers() { scene.SubmitBlendShapeBuffers(); }

namespace NRadEngine {
void CModel::RenderLevelMeshes(const SRenderContext &ctxt)
{
    scene.RenderLevelMeshes(ctxt);
}
}

namespace NRadEngine {
void CModel::RenderActorMeshes(const SRenderContext &ctxt)
{
    scene.RenderActorMeshes(ctxt);
}
}

namespace NRadEngine {
void CModel::RenderLevelCascade(const SRenderContext &context)
{
    if (ShouldRenderShadow())
        scene.RenderLevelCascade(context);
}
}

namespace NRadEngine {
void CModel::RenderLevelMeshesShadows(const SRenderContext &context, const CGLightInstance &light, unsigned int &lightneedsshadow, CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    if (ShouldRenderShadow())
        scene.RenderLevelMeshesShadows(context, light, lightneedsshadow, cullingstr);
}
}

namespace NRadEngine {
void CModel::RenderLevelInstancesShadows(const SRenderContext &context, const CGLightInstance &light, unsigned int &lightneedsshadow)
{
    if (ShouldRenderShadow())
        scene.RenderLevelInstancesShadows(context, light, lightneedsshadow);
}
}

namespace NRadEngine {
void CModel::RenderActorShadows(const SRenderContext &context, CGLightInstance &light)
{
    if (ShouldRenderShadow())
        scene.RenderActorShadows(context, light);
}
}

namespace NRadEngine {
int CModel::InstallFeature(EModelFeatures type, CModelFeature *feature)
{
    if (featurecache[type])
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/cmodel.cpp", 593, RAD_SYM("RAD:CODE ERROR"), "Attempting to install the same feature twice");
    features.Grow(feature);
    featurecache[type] = feature;
    feature->SetModel(this);
    return 0;
}
}
const ::NRadEngine::CSphere & NRadEngine::CModel::GetActorBoundSphere() const { return scene.TransformedBoundingSphere(); }

namespace NRadEngine {
void CModel::SetCurrentLevel(CSymbol64 level_)
{
    level = level_;
    scene.parentlevel = level;
    CNode::SetCurrentLevel(level);
}
}

namespace NRadEngine {
void CModel::LinkChild(CNode *node)
{
    CNode::LinkChild(node);
    node->SetCurrentLevel(level);
}
}

namespace NRadEngine {
void CModel::PushTransformToPhysics(const CTransfQ &ptoworld, unsigned int dirty, unsigned int unitscale)
{
    if (!status.True(0x10))
        return;
    CQuaternion q;
    C3Vector v(0.0f);
    CTransfQ ltoworld(v, q, 1.0f);
    ltoworld.SetT(scenegraph->ctrs[nodeidx].T());
    ltoworld.SetR(scenegraph->ctrs[nodeidx].R());
    ltoworld.SetS(1.0f);
    ltoworld.Append(ptoworld);
    for (CNode *iterator = children.Head(); iterator; iterator = static_cast<CNode *>(iterator->Next())) {
        if (iterator->IsA(RAD_SYM("CNode3D"), RAD_SYM("CNode3D")))
            static_cast<CNode3D *>(iterator)->PushTransformToPhysics(ltoworld, dirty, unitscale);
    }
}
}

namespace NRadEngine {
void CModel::PullTransformFromPhysics(const CTransfQ& worldtoparent) {
    if (!status.True(0x10))
        return;
    CTransfQ parenttolocal(C3Vector(0.0f), CQuaternion(), 1.0f);
    parenttolocal.SetT(scenegraph->ctrs[nodeidx].T());
    parenttolocal.SetR(scenegraph->ctrs[nodeidx].R());
    parenttolocal.SetS(1.0f);
    parenttolocal.Invert();
    parenttolocal.Prepend(worldtoparent);
    for (CNode* iterator = children.Head(); iterator; iterator = static_cast<CNode*>(iterator->Next())) {
        if (iterator->IsA(RAD_SYM("CNode3D"), RAD_SYM("CNode3D")))
            static_cast<CNode3D*>(iterator)->PullTransformFromPhysics(parenttolocal);
    }
}
}

namespace NRadEngine {
const CJointCache *CModel::JointCache() const
{
    if (Animation() && Animation()->JointCache().Active())
        return &Animation()->JointCache();
    return 0;
}
}
