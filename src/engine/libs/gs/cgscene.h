#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/clinearallocator.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgirradiancevolumes.h"
#include "engine/libs/gs/cglightmapresource.h"
#include "engine/libs/gs/cglightmaps.h"
#include "engine/libs/gs/cgmeshlistresource.h"
#include "engine/libs/gs/cgreflectionproberesource.h"
#include "engine/libs/gs/cgreflectionprobes.h"
#include "engine/libs/gs/cgrenderuniformscontext.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/gs/cgstaticinstance.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
#include "engine/libs/gs/cgtexturestreaming.h"
#include "engine/libs/gs/cgtexturestreamingresource.h"
#include "engine/libs/gs/cgvisibility.h"
#include "engine/libs/gs/cgvisibilityresource.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/simulation/cbvhtree.h"
#include <stddef.h>
namespace NRadEngine { class CGMesh; }
namespace NRadEngine { class CGLight; }
namespace NRadEngine { class CGParticleSystemInstance; }
namespace NRadEngine { class CGGPUParticleEffectInstance; }
namespace NRadEngine { class CGMaterialFX; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { class CGBoneCache; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CGVolumetricLightInstance; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine { struct SGForwardLight; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SCullContext; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CFrustumCuller; }
namespace NRadEngine { struct SGProbeResources; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CJointCache; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { struct SActorVisResult; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGIrradianceQuery; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGSceneData; }
namespace NRadEngine { class CGMeshListResource; }
namespace NRadEngine { class CShapeList; }
namespace NRadEngine { struct SShapeLists; }
namespace NRadEngine { struct SPointList; }
namespace NRadEngine { struct STransformList; }
namespace NRadEngine { struct SSphereList; }
namespace NRadEngine { struct SBoxList; }
namespace NRadEngine { struct SSplineList; }
namespace NRadEngine { struct SNodeGraph; }
namespace NRadEngine { class CGRenderUniformsContext; }
namespace NRadEngine { class CGIrradianceVolumes; }
namespace NRadEngine { class CBVHTree; }
namespace NRadEngine { class CGReflectionProbes; }
namespace NRadEngine { class CGLightMaps; }
namespace NRadEngine { class CGVisibility; }
namespace NRadEngine { class CGStaticInstanceResource; }
namespace NRadEngine { class CGStaticInstances; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { struct SSceneSetMaskData; }
namespace NRadEngine { class CActiveSceneSets; }
namespace NRadEngine {
class CGScene : public ::NRadEngine::CResourceInstance {
public:
    enum EInitializeState : int { eNone = 0, eInitSetup = 1, eLoadMaterials = 2, eLoadLightMaps = 3, eInitMeshes = 4, eInitStaticInstances = 5, eInitBoundingSphere = 6, eSetupVisibility = 7, eSetupLights = 8, ePostSetup = 9, eDone = 10, eError = 11 };
    enum EMaterialLoadSate : int { eLoadMaterialsNone = 0, eLoadMaterialsPre = 1, eLoadMaterialsMain = 2, eLoadMaterialsShaderSets = 3, eLoadMaterialsPost = 4, eLoadMaterialsDone = 5 };
    enum EMeshInitState : int { eInitMeshNone = 0, eInitMeshPre = 1, eInitMeshMain = 2, eInitMeshPost = 3, eInitMeshDone = 4 };
    enum EShutdownState : int { eShutdownNone = 0, eShutdownTexStreaming = 1, eShutdownNonActor = 2, eShutdownMeshes = 3, eShutdownLights = 4, eShutdownMaterials = 5, eShutdownDone = 6 };
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGMeshListResource> meshlist;
    ::NRadEngine::CTableXT<::NRadEngine::CGMesh> meshes;
    ::NRadEngine::CGRenderUniformsContext ructxt;
    ::NRadEngine::CTable<::NRadEngine::CGLight> lights;
    ::NRadEngine::CTableXT<::NRadEngine::CGParticleSystemInstance> psinstances;
    ::NRadEngine::CTableXT<::NRadEngine::CGGPUParticleEffectInstance> gpupsinstances;
    ::NRadEngine::CTableXT<::NRadEngine::CGMaterialFX> matfxinstances;
    ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> materials;
    ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> shadersets;
    ::NRadEngine::C44Matrix currtransf;
    ::NRadEngine::C44Matrix currtransfinv;
    ::NRadEngine::C44Matrix prevtransf;
    ::NRadEngine::CGIrradianceVolumes irvolumes;
    unsigned int actorlightmask;
    ::NRadEngine::CGVisibility visdata;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGVisibilityResource> visresource;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > visibilitystrs;
    ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > shadowvisibilitystr;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > cascadevisibilitystrs;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > cullingstrs;
    ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > shadowcullingstr;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<float> > meshfadeamounts;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<float> > instfadeamounts;
    ::NRadEngine::CGTextureStreaming texstreaming;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGTextureStreamingResource> tsresource;
    const ::NRadEngine::CGBoneCache * bonecache;
    ::NRadEngine::CTableXT<::NRadEngine::CGLightInstance> lightinstances;
    ::NRadEngine::CTableXT<::NRadEngine::CGVolumetricLightInstance> vlightinstances;
    unsigned int enablepropediting;
    unsigned int actor;
    unsigned int skinned;
    unsigned int enableaovolumes;
    unsigned int aowarning;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGReflectionProbeResource> reflectionresource;
    ::NRadEngine::CGReflectionProbes reflectionprobes;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGLightMapResource> lightmapresource;
    ::NRadEngine::CGLightMaps lightmaps;
    ::NRadEngine::CSphere boundingsphere;
    ::NRadEngine::CSphere transformedsphere;
    ::NRadEngine::CBox actorbox;
    ::NRadEngine::CBVHTree tree;
    ::NRadEngine::CSymbol64 parentlevel;
    ::NRadEngine::CActiveSceneSets activesets;
    ::NRadEngine::SSceneSetMaskData lockedsets;
    unsigned int disablecullingcount;
    unsigned int useactorviscount;
    unsigned int actorvisboxidx;
    unsigned int viewportmask;
    unsigned int actorvisviewportmask;
    unsigned int primarydirlightidx;
    unsigned short hasdirlight;
    unsigned short forcedirlightmerge;
    ::NRadEngine::CGStaticInstances staticinstances;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CGStaticInstanceResource> staticinstresource;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > cullinginstancestrs;
    unsigned int hasmesheswithmorph;
    ::NRadEngine::CLinearAllocator drawdatagpumem;
    ::NRadEngine::CLinearAllocator drawdatacpumem;
    ::NRadEngine::CTableXT<::NRadEngine::CGTexture> decaltextures;
    ::NRadEngine::SActorVisResult actorvisibility;
    ::NRadEngine::CGScene::EInitializeState initstate;
    ::NRadEngine::CGScene::EMaterialLoadSate materialloadstate;
    ::NRadEngine::CGScene::EMeshInitState meshinitstate;
    ::NRadEngine::CGScene::EShutdownState shutdownstate;
    unsigned __int64 numitemsinitialized;
    ::NRadEngine::CGBuffer dirlightbuffer;
    ::NRadEngine::SGForwardLight * dirlightdata;
protected:
    int LoadParticleSystems(unsigned int);
    int UnloadParticleSystems(unsigned int);
    int LoadGPUParticleSystems(unsigned int);
    int UnloadGPUParticleSystems(unsigned int);
    int LoadMaterialFX(unsigned int);
    int UnloadMaterialFX(unsigned int);
    int LoadMaterials(::NRadEngine::CSymbol64);
    int AsyncLoadMaterials(::NRadEngine::CSymbol64);
    int UnloadMaterials();
    int InitializeMeshes(::NRadEngine::CSymbol64);
    int AsyncInitializeMeshes(::NRadEngine::CSymbol64);
    int ShutdownMeshes();
    void InitializeDrawData();
    void InitializeMeshLightmaps();
    void InitializeStaticInstanceLightmaps();
    int InitializeStaticInstances(::NRadEngine::CSymbol64);
    int ShutdownStaticInstances();
    int InitializeDecals();
    int ShutdownDecals();
    void CullLights(const ::NRadEngine::SCullContext &);
    void CullVolumeLights(const ::NRadEngine::SCullContext &);
    void CullLevelMeshes(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::SCullContext &);
    void CullLevelShadowMeshes(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    void CullLevelShadowInstances(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    unsigned int CullActorMeshes(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::SCullContext &);
    unsigned int CullActorMeshes(const ::NRadEngine::CFrustumCuller &);
    int PrivSetup(unsigned int);
    int PrivInitialize(unsigned int, ::NRadEngine::CSymbol64, float);
    void PrivComputeBoundingSphere();
    void PrivSetupVisibility();
    int PrivLoadMaterials(::NRadEngine::CSymbol64);
    int PrivInitMeshes(::NRadEngine::CSymbol64);
    int PrivSetupLights();
    int PostSetup();
public:
    CGScene();
    virtual ~CGScene();
    static ::NRadEngine::CSymbol64 ID();
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    int AsyncLoad(::NRadEngine::CSymbol64, unsigned int);
    int AsyncUnload(unsigned int);
    virtual int Initialize();
    int Initialize(unsigned int, ::NRadEngine::CSymbol64, float);
    int AsyncInitialize(unsigned int, ::NRadEngine::CSymbol64, float);
    virtual int Shutdown();
    int ShutdownHeartbeat();
    unsigned int ShutdownComplete() const;
    int AsyncShutdown();
    unsigned int InitErrored() const;
    void SetInitErrored();
    void AddLight();
    void ResetLights();
    ::NRadEngine::CGLight & Light(unsigned __int64);
    const ::NRadEngine::CGLight & Light(unsigned __int64) const;
    ::NRadEngine::CGLight * Light(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGLight * Light(::NRadEngine::CSymbol64) const;
    unsigned __int64 NumLights() const;
    ::NRadEngine::CTable<::NRadEngine::CGLight> & LightTable();
    const ::NRadEngine::CTable<::NRadEngine::CGLight> & LightTable() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGLightInstance> & LightInstanceTable();
    const ::NRadEngine::CGLightInstance & LightInstance(unsigned __int64) const;
    ::NRadEngine::CGLightInstance & LightInstance(unsigned __int64);
    const ::NRadEngine::CGLightInstance * LightInstance(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGLightInstance * LightInstance(::NRadEngine::CSymbol64);
    unsigned __int64 LightInstanceCount() const;
    const ::NRadEngine::CGVolumetricLightInstance & VolumetricLightInstance(unsigned __int64) const;
    ::NRadEngine::CGVolumetricLightInstance & VolumetricLightInstance(unsigned __int64);
    const ::NRadEngine::CGVolumetricLightInstance * VolumetricLightInstance(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGVolumetricLightInstance * VolumetricLightInstance(::NRadEngine::CSymbol64);
    unsigned __int64 VolumetricLightInstanceCount() const;
    int UnloadParticles();
    int LoadParticles();
    const ::NRadEngine::SGProbeResources * GetReflectionProbe(const ::NRadEngine::CSphere &, unsigned int, unsigned __int64 &, float &) const;
    void Update();
    void Update(float, const ::NRadEngine::CJointCache *);
    void GetVisibleRegions(::NRadEngine::CSimpleTable<::NRadEngine::COBB> &, ::NRadEngine::CSimpleTable<unsigned short> &) const;
    ::NRadEngine::SActorVisResult QueryActorVis(unsigned int) const;
    void SetActorVisibility(const ::NRadEngine::SActorVisResult &);
    void QueryIrradianceDistance(const ::NRadEngine::C3Vector &, float &, float &, unsigned __int64 &) const;
    void GetIrradiance(unsigned __int64, ::NRadEngine::SGIrradianceQuery &) const;
    void UpdateTransform(const ::NRadEngine::C44Matrix &, unsigned int);
    void BeginUpdateInstanceBuffers();
    void UpdateLODFadeBuffer(unsigned __int64);
    void UpdateVisibleInstanceBuffer(unsigned __int64, unsigned __int64);
    void UpdateVisibleInstanceBufferShadow(unsigned __int64, const ::NRadEngine::CGLightInstance &, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    void UpdateVisibleInstanceBufferCascade(unsigned __int64, unsigned __int64, const ::NRadEngine::CGLightInstance &, unsigned __int64, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    void EndUpdateInstanceBuffers();
    void SubmitBlendShapeBuffers();
    void ComputeLevelFrustumVisibility(const ::NRadEngine::SCullContext &);
    void ComputeLevelInstancesFrustumVisibility(const ::NRadEngine::SCullContext &);
    void ComputeLevelMeshCamDistFade(const ::NRadEngine::SCullContext &);
    void ComputeLevelInstancesCamDistFade(const ::NRadEngine::SCullContext &);
    void ComputeActorFrustumVisibility(const ::NRadEngine::SCullContext &);
    void UpdateLightBoundings(const ::NRadEngine::CJointCache *);
    void UpdateLevelLightTransforms(const ::NRadEngine::C3Vector &);
    void UpdateActorLightTransforms(const ::NRadEngine::C3Vector &, const ::NRadEngine::CJointCache *);
    void UpdateLevelProbeTransforms();
    void ComputeLevelVisibility(const ::NRadEngine::SCullContext &);
    void AddTextureStreamingSamples(const ::NRadEngine::SCullContext &);
    unsigned int SimpleActorVisibilityCheck(const ::NRadEngine::SCullContext *, unsigned __int64);
    unsigned int ComputeActorLightVisibility(const ::NRadEngine::CFrustumCuller &);
    void QueryIrradiance();
    void ApplyReflectionProbes();
    void RenderLevelMeshes(const ::NRadEngine::SRenderContext &) const;
    void RenderActorMeshes(const ::NRadEngine::SRenderContext &) const;
    void RenderInstancing(const ::NRadEngine::SRenderContext &);
    void RenderLevelLights(const ::NRadEngine::SRenderContext &);
    void RenderLevelAtmosphericVolumes();
    void RenderActorLights(const ::NRadEngine::SRenderContext &);
    void RenderParticleSystems(const ::NRadEngine::SRenderContext &);
    void RenderGPUParticleSystems(const ::NRadEngine::SRenderContext &);
    void RenderAOVolumes(const ::NRadEngine::SCullContext &, const ::NRadEngine::SRenderContext &, const ::NRadEngine::CJointCache *);
    void RenderDebugSound(const ::NRadEngine::SRenderContext &);
    void RenderLevelMeshesShadows(const ::NRadEngine::SRenderContext &, const ::NRadEngine::CGLightInstance &, unsigned int &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    void RenderLevelInstancesShadows(const ::NRadEngine::SRenderContext &, const ::NRadEngine::CGLightInstance &, unsigned int &);
    void RenderActorShadows(const ::NRadEngine::SRenderContext &, ::NRadEngine::CGLightInstance &) const;
    void RenderActorCascade(const ::NRadEngine::SRenderContext &, unsigned int) const;
    void RenderLevelCascade(const ::NRadEngine::SRenderContext &);
    void CullLevelInstancesShadow(const ::NRadEngine::CGLightInstance &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    void CullLevelInstancesCascade(unsigned __int64, const ::NRadEngine::CGLightInstance &, unsigned __int64, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    void GetActorCascadeCullBox(::NRadEngine::CBox &);
    void RenderLevelDecals(const ::NRadEngine::SRenderContext &) const;
    void AddLevelRenderContext(::NRadEngine::CGRenderer &, const ::NRadEngine::CGLightInstance *);
    void AddActorRenderContext(::NRadEngine::CGRenderer &);
    void AddParticleRenderContexts(::NRadEngine::CGRenderer &);
    void UpdateLights(float);
    void HideGPUParticles(unsigned int);
    void KillGPUParticles();
    unsigned int ActorLightVPMask(::NRadEngine::CGLightInstance &, unsigned __int64) const;
    unsigned int ActorVolumeLightVPMask(::NRadEngine::CGVolumetricLightInstance &, unsigned __int64) const;
    unsigned int LevelLightVPMask(::NRadEngine::CGLightInstance &, unsigned __int64) const;
    unsigned int LevelVolumeLightVPMask(::NRadEngine::CGVolumetricLightInstance &, unsigned __int64) const;
    const ::NRadEngine::CGSceneData & Data() const;
    const ::NRadEngine::CResourceInstanceT<::NRadEngine::CGMeshListResource> & MeshList() const;
    const ::NRadEngine::CShapeList * ShapeList() const;
    const ::NRadEngine::SShapeLists & ShapeLists() const;
    const ::NRadEngine::SPointList & PointList() const;
    const ::NRadEngine::STransformList & TransformList() const;
    const ::NRadEngine::SSphereList & SphereList() const;
    const ::NRadEngine::SBoxList & BoxList() const;
    const ::NRadEngine::SSplineList & SplineList() const;
    const ::NRadEngine::SNodeGraph & NodeGraph() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGParticleSystemInstance> & ParticleSystems() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGParticleSystemInstance> & ParticleSystems();
    const ::NRadEngine::CTableXT<::NRadEngine::CGGPUParticleEffectInstance> & GPUParticleSystems() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGGPUParticleEffectInstance> & GPUParticleSystems();
    ::NRadEngine::CGRenderUniformsContext & RenderPoolContext();
    ::NRadEngine::CGIrradianceVolumes & IrradianceVolumes();
    const ::NRadEngine::CGIrradianceVolumes & IrradianceVolumes() const;
    ::NRadEngine::CBox Extents() const;
    unsigned int ActorVisBoxIndex() const;
    const ::NRadEngine::CSphere & BoundingSphere() const;
    const ::NRadEngine::CSphere & TransformedBoundingSphere() const;
    const ::NRadEngine::CBox & ActorBox() const;
    const ::NRadEngine::C44Matrix & Transform() const;
    const ::NRadEngine::C44Matrix & PrevTransform() const;
    const ::NRadEngine::CBVHTree & BVHTree() const;
    ::NRadEngine::CBVHTree & BVHTree();
    const ::NRadEngine::CGReflectionProbes & ReflectionProbes() const;
    const ::NRadEngine::CGLightMaps & LightMaps() const;
    const ::NRadEngine::CGMaterialFX & GetMaterialFX(unsigned __int64) const;
    const ::NRadEngine::CGMaterialFX * GetMaterialFX(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CGMaterial & GetMaterial(unsigned __int64) const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> & Materials() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> & Materials();
    const ::NRadEngine::CGMaterial * Material(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGMaterial * Material(::NRadEngine::CSymbol64);
    const ::NRadEngine::CTableXT<::NRadEngine::CGMesh> & Meshes() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGMesh> & Meshes();
    const ::NRadEngine::CGMesh & Mesh(unsigned __int64) const;
    const ::NRadEngine::CGVisibility & Visibility() const;
    ::NRadEngine::CSymbol64 LightingLevel() const;
    ::NRadEngine::CSymbol64 Name() const;
    unsigned int DisableCulling() const;
    unsigned int UseActorVis() const;
    unsigned int HasVisibility() const;
    unsigned int IsVisible() const;
    unsigned int ActorVisibility() const;
    unsigned int ActorVisibility(unsigned __int64) const;
    void ActorVisibility(::NRadEngine::SActorVisResult &) const;
    unsigned __int64 NumRegions() const;
    unsigned int HasMeshesWithMorphs() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> & ShaderSets() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> & ShaderSets();
    unsigned int PrimaryDirLightIndex() const;
    const ::NRadEngine::SGForwardLight * DirLightData() const;
    const ::NRadEngine::CResourceInstanceT<::NRadEngine::CGStaticInstanceResource> & InstancesResourceInstance() const;
    const ::NRadEngine::CGStaticInstances & Instances() const;
    ::NRadEngine::CGStaticInstances & Instances();
    unsigned int HasDirLight() const;
    const ::NRadEngine::CGBuffer & DirLightBuffer() const;
    unsigned int ViewportMask() const;
    unsigned __int64 CalculateMeshStrSize() const;
    unsigned __int64 CalculateInstanceStrSize() const;
    unsigned __int64 CalculateInstanceMeshStrSize() const;
    void BindBoneCache(const ::NRadEngine::CGBoneCache &);
    void SetViewportMask(unsigned int);
    void SetDisableCulling(unsigned int);
    void SetActorVisBoxIndex(unsigned int);
    void SetUseActorVis(unsigned int);
    void SetParentLevel(::NRadEngine::CSymbol64);
    void SetBoundingSphere(const ::NRadEngine::CSphere &);
    void SetActorBox(const ::NRadEngine::COBB &);
    void SetPrevTransform(const ::NRadEngine::C44Matrix &);
    void SetActor(unsigned int);
    void SetEnableAOVolumes(unsigned int);
    void SetForceDirLightMerge(unsigned int);
    void LockSet(unsigned int);
    void UnlockSet(unsigned int);
    unsigned int IsSetLocked(unsigned int) const;
    void ActivateSet(unsigned int, unsigned int, unsigned int);
    void ActivateSetInGroup(unsigned int, unsigned int, unsigned int, unsigned int);
    void DeactivateSet(unsigned int, unsigned int, unsigned int);
    void DeactivateSetInGroup(unsigned int, unsigned int, unsigned int, unsigned int);
    void ActivateGroup(unsigned int, unsigned int);
    void DeactivateGroup(unsigned int, unsigned int);
    const ::NRadEngine::SSceneSetMaskData & ActiveMeshSets(unsigned int) const;
    void SetActiveMeshSets(unsigned int, const ::NRadEngine::SSceneSetMaskData &);
    void ForceActivateSet(unsigned int, unsigned int, unsigned int);
    void ForceActivateSetInGroup(unsigned int, unsigned int, unsigned int, unsigned int);
    void ForceDeactivateSet(unsigned int, unsigned int, unsigned int);
    void ForceDeactivateSetInGroup(unsigned int, unsigned int, unsigned int, unsigned int);
    void ForceActivateGroup(unsigned int, unsigned int);
    void ForceDeactivateGroup(unsigned int, unsigned int);
    void ActivateAllSets();
    void DeactivateAllSets();
    void SetSceneSets(const ::NRadEngine::SSceneSetMaskData &);
    const ::NRadEngine::CActiveSceneSets & SceneSets() const;
    ::NRadEngine::CActiveSceneSets & SceneSets();
    void ResetSceneSetState(unsigned int);
    void SetLightEnabled(::NRadEngine::CSymbol64, unsigned int, unsigned int);
    void SetLightColor(::NRadEngine::CSymbol64, ::NRadEngine::C3Vector, unsigned int);
    void SetLightIntensity(::NRadEngine::CSymbol64, float, unsigned int);
    void SetLightAttenuation(::NRadEngine::CSymbol64, float, unsigned int);
    void FadeLightsInSceneSet(::NRadEngine::CSymbol64, unsigned int, float);
    void SetDefaultMaterialScheme();
    void SetMaterialScheme(::NRadEngine::CSymbol64);
    unsigned int HasMaterialScheme(::NRadEngine::CSymbol64);
    void ShowOutlineMeshesInSet(unsigned int, unsigned int);
    void ShowOutlineMeshesInGroup(unsigned int, unsigned int);
    void ShowAllOutlineMeshes(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGScene) == 3072, "sizeof NRadEngine::CGScene");
static_assert(offsetof(::NRadEngine::CGScene, meshlist) == 24, "offsetof NRadEngine::CGScene::meshlist");
static_assert(offsetof(::NRadEngine::CGScene, meshes) == 48, "offsetof NRadEngine::CGScene::meshes");
static_assert(offsetof(::NRadEngine::CGScene, ructxt) == 104, "offsetof NRadEngine::CGScene::ructxt");
static_assert(offsetof(::NRadEngine::CGScene, lights) == 360, "offsetof NRadEngine::CGScene::lights");
static_assert(offsetof(::NRadEngine::CGScene, psinstances) == 416, "offsetof NRadEngine::CGScene::psinstances");
static_assert(offsetof(::NRadEngine::CGScene, gpupsinstances) == 472, "offsetof NRadEngine::CGScene::gpupsinstances");
static_assert(offsetof(::NRadEngine::CGScene, matfxinstances) == 528, "offsetof NRadEngine::CGScene::matfxinstances");
static_assert(offsetof(::NRadEngine::CGScene, materials) == 584, "offsetof NRadEngine::CGScene::materials");
static_assert(offsetof(::NRadEngine::CGScene, shadersets) == 640, "offsetof NRadEngine::CGScene::shadersets");
static_assert(offsetof(::NRadEngine::CGScene, currtransf) == 696, "offsetof NRadEngine::CGScene::currtransf");
static_assert(offsetof(::NRadEngine::CGScene, currtransfinv) == 760, "offsetof NRadEngine::CGScene::currtransfinv");
static_assert(offsetof(::NRadEngine::CGScene, prevtransf) == 824, "offsetof NRadEngine::CGScene::prevtransf");
static_assert(offsetof(::NRadEngine::CGScene, irvolumes) == 888, "offsetof NRadEngine::CGScene::irvolumes");
static_assert(offsetof(::NRadEngine::CGScene, actorlightmask) == 1304, "offsetof NRadEngine::CGScene::actorlightmask");
static_assert(offsetof(::NRadEngine::CGScene, visdata) == 1312, "offsetof NRadEngine::CGScene::visdata");
static_assert(offsetof(::NRadEngine::CGScene, visresource) == 1320, "offsetof NRadEngine::CGScene::visresource");
static_assert(offsetof(::NRadEngine::CGScene, visibilitystrs) == 1344, "offsetof NRadEngine::CGScene::visibilitystrs");
static_assert(offsetof(::NRadEngine::CGScene, shadowvisibilitystr) == 1376, "offsetof NRadEngine::CGScene::shadowvisibilitystr");
static_assert(offsetof(::NRadEngine::CGScene, cascadevisibilitystrs) == 1408, "offsetof NRadEngine::CGScene::cascadevisibilitystrs");
static_assert(offsetof(::NRadEngine::CGScene, cullingstrs) == 1440, "offsetof NRadEngine::CGScene::cullingstrs");
static_assert(offsetof(::NRadEngine::CGScene, shadowcullingstr) == 1472, "offsetof NRadEngine::CGScene::shadowcullingstr");
static_assert(offsetof(::NRadEngine::CGScene, meshfadeamounts) == 1504, "offsetof NRadEngine::CGScene::meshfadeamounts");
static_assert(offsetof(::NRadEngine::CGScene, instfadeamounts) == 1536, "offsetof NRadEngine::CGScene::instfadeamounts");
static_assert(offsetof(::NRadEngine::CGScene, texstreaming) == 1568, "offsetof NRadEngine::CGScene::texstreaming");
static_assert(offsetof(::NRadEngine::CGScene, tsresource) == 1592, "offsetof NRadEngine::CGScene::tsresource");
static_assert(offsetof(::NRadEngine::CGScene, bonecache) == 1616, "offsetof NRadEngine::CGScene::bonecache");
static_assert(offsetof(::NRadEngine::CGScene, lightinstances) == 1624, "offsetof NRadEngine::CGScene::lightinstances");
static_assert(offsetof(::NRadEngine::CGScene, vlightinstances) == 1680, "offsetof NRadEngine::CGScene::vlightinstances");
static_assert(offsetof(::NRadEngine::CGScene, enablepropediting) == 1736, "offsetof NRadEngine::CGScene::enablepropediting");
static_assert(offsetof(::NRadEngine::CGScene, actor) == 1740, "offsetof NRadEngine::CGScene::actor");
static_assert(offsetof(::NRadEngine::CGScene, skinned) == 1744, "offsetof NRadEngine::CGScene::skinned");
static_assert(offsetof(::NRadEngine::CGScene, enableaovolumes) == 1748, "offsetof NRadEngine::CGScene::enableaovolumes");
static_assert(offsetof(::NRadEngine::CGScene, aowarning) == 1752, "offsetof NRadEngine::CGScene::aowarning");
static_assert(offsetof(::NRadEngine::CGScene, reflectionresource) == 1760, "offsetof NRadEngine::CGScene::reflectionresource");
static_assert(offsetof(::NRadEngine::CGScene, reflectionprobes) == 1784, "offsetof NRadEngine::CGScene::reflectionprobes");
static_assert(offsetof(::NRadEngine::CGScene, lightmapresource) == 1872, "offsetof NRadEngine::CGScene::lightmapresource");
static_assert(offsetof(::NRadEngine::CGScene, lightmaps) == 1896, "offsetof NRadEngine::CGScene::lightmaps");
static_assert(offsetof(::NRadEngine::CGScene, boundingsphere) == 1968, "offsetof NRadEngine::CGScene::boundingsphere");
static_assert(offsetof(::NRadEngine::CGScene, transformedsphere) == 1984, "offsetof NRadEngine::CGScene::transformedsphere");
static_assert(offsetof(::NRadEngine::CGScene, actorbox) == 2000, "offsetof NRadEngine::CGScene::actorbox");
static_assert(offsetof(::NRadEngine::CGScene, tree) == 2024, "offsetof NRadEngine::CGScene::tree");
static_assert(offsetof(::NRadEngine::CGScene, parentlevel) == 2032, "offsetof NRadEngine::CGScene::parentlevel");
static_assert(offsetof(::NRadEngine::CGScene, activesets) == 2040, "offsetof NRadEngine::CGScene::activesets");
static_assert(offsetof(::NRadEngine::CGScene, lockedsets) == 2072, "offsetof NRadEngine::CGScene::lockedsets");
static_assert(offsetof(::NRadEngine::CGScene, disablecullingcount) == 2104, "offsetof NRadEngine::CGScene::disablecullingcount");
static_assert(offsetof(::NRadEngine::CGScene, useactorviscount) == 2108, "offsetof NRadEngine::CGScene::useactorviscount");
static_assert(offsetof(::NRadEngine::CGScene, actorvisboxidx) == 2112, "offsetof NRadEngine::CGScene::actorvisboxidx");
static_assert(offsetof(::NRadEngine::CGScene, viewportmask) == 2116, "offsetof NRadEngine::CGScene::viewportmask");
static_assert(offsetof(::NRadEngine::CGScene, actorvisviewportmask) == 2120, "offsetof NRadEngine::CGScene::actorvisviewportmask");
static_assert(offsetof(::NRadEngine::CGScene, primarydirlightidx) == 2124, "offsetof NRadEngine::CGScene::primarydirlightidx");
static_assert(offsetof(::NRadEngine::CGScene, hasdirlight) == 2128, "offsetof NRadEngine::CGScene::hasdirlight");
static_assert(offsetof(::NRadEngine::CGScene, forcedirlightmerge) == 2130, "offsetof NRadEngine::CGScene::forcedirlightmerge");
static_assert(offsetof(::NRadEngine::CGScene, staticinstances) == 2136, "offsetof NRadEngine::CGScene::staticinstances");
static_assert(offsetof(::NRadEngine::CGScene, staticinstresource) == 2688, "offsetof NRadEngine::CGScene::staticinstresource");
static_assert(offsetof(::NRadEngine::CGScene, cullinginstancestrs) == 2712, "offsetof NRadEngine::CGScene::cullinginstancestrs");
static_assert(offsetof(::NRadEngine::CGScene, hasmesheswithmorph) == 2744, "offsetof NRadEngine::CGScene::hasmesheswithmorph");
static_assert(offsetof(::NRadEngine::CGScene, drawdatagpumem) == 2752, "offsetof NRadEngine::CGScene::drawdatagpumem");
static_assert(offsetof(::NRadEngine::CGScene, drawdatacpumem) == 2840, "offsetof NRadEngine::CGScene::drawdatacpumem");
static_assert(offsetof(::NRadEngine::CGScene, decaltextures) == 2928, "offsetof NRadEngine::CGScene::decaltextures");
static_assert(offsetof(::NRadEngine::CGScene, actorvisibility) == 2984, "offsetof NRadEngine::CGScene::actorvisibility");
static_assert(offsetof(::NRadEngine::CGScene, initstate) == 2988, "offsetof NRadEngine::CGScene::initstate");
static_assert(offsetof(::NRadEngine::CGScene, materialloadstate) == 2992, "offsetof NRadEngine::CGScene::materialloadstate");
static_assert(offsetof(::NRadEngine::CGScene, meshinitstate) == 2996, "offsetof NRadEngine::CGScene::meshinitstate");
static_assert(offsetof(::NRadEngine::CGScene, shutdownstate) == 3000, "offsetof NRadEngine::CGScene::shutdownstate");
static_assert(offsetof(::NRadEngine::CGScene, numitemsinitialized) == 3008, "offsetof NRadEngine::CGScene::numitemsinitialized");
static_assert(offsetof(::NRadEngine::CGScene, dirlightbuffer) == 3016, "offsetof NRadEngine::CGScene::dirlightbuffer");
static_assert(offsetof(::NRadEngine::CGScene, dirlightdata) == 3064, "offsetof NRadEngine::CGScene::dirlightdata");
namespace NRadEngine {
inline void CGScene::SetBoundingSphere(const CSphere & sphere) { boundingsphere = sphere; }
}
namespace NRadEngine {
inline CTableXT<CGMaterial> & CGScene::Materials() { return materials; }
}

#include "engine/libs/gs/cgsceneresource.h"
namespace NRadEngine {
inline const CTable<SGStaticSoundData> &CGSceneData::StaticSoundList() const { return staticsoundlist; }
inline const CGSceneData &CGSceneResource::Data() const { return data; }
inline CGSceneData &CGSceneResource::Data() { return data; }
inline const CGSceneData &CGScene::Data() const { return static_cast<const CGSceneResource *>(resource)->Data(); }
}
namespace NRadEngine { inline void CGScene::SetUseActorVis(unsigned int use) { RAD_ASSERT(use || useactorviscount > 0); useactorviscount += use ? 1 : -1; } }

#include "engine/libs/gs/cgmaterialfx.h"
namespace NRadEngine {
inline const CGMaterialFX &CGScene::GetMaterialFX(unsigned __int64 idx) const { RAD_ASSERT(actor == false); RAD_ASSERT(idx < matfxinstances.Used()); return matfxinstances[idx]; }
inline CBVHTree &CGScene::BVHTree() { RAD_ASSERT(actor == false); return tree; }
}

namespace NRadEngine { inline CTableXT<CGMesh> &CGScene::Meshes() { return meshes; } }
namespace NRadEngine { inline const SShapeLists &CGScene::ShapeLists() const { return Data().shapelists; } }

inline void NRadEngine::CGScene::SetInitErrored() { initstate = eError; }

namespace NRadEngine {
inline const CShapeList *CGScene::ShapeList() const { return &Data().ShapeList(); }
}

namespace NRadEngine {
inline void CGScene::ActivateGroup(unsigned int group, unsigned int viewports) { Data().Sets().ActivateGroup(group, activesets, viewports, &lockedsets); }
}

namespace NRadEngine {
inline void CGScene::DeactivateGroup(unsigned int group, unsigned int viewports) { Data().Sets().DeactivateGroup(group, activesets, viewports, &lockedsets); }
}

namespace NRadEngine {
inline void CGScene::ForceActivateGroup(unsigned int group, unsigned int viewports) { Data().Sets().ActivateGroup(group, activesets, viewports, 0); }
}

namespace NRadEngine {
inline void CGScene::ForceDeactivateGroup(unsigned int group, unsigned int viewports) { Data().Sets().DeactivateGroup(group, activesets, viewports, 0); }
}
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
inline void CGScene::ResetSceneSetState(unsigned int clear)
{
    CGSceneSetsData &sets = static_cast<CGSceneResource *>(resource)->Data().Sets();
    if (clear)
        activesets.ClearAll();
    for (unsigned int i = 0, count = uint32_(sets.NumSets()); i < count; ++i) {
        if (sets.Set(i).flags.True(1))
            sets.ActivateSet(i, 0, activesets, 0xffffffff, 0);
    }
}
}

namespace NRadEngine {
inline void CGScene::LockSet(unsigned int set) { lockedsets.SetBit(set); }
inline void CGScene::UnlockSet(unsigned int set) { lockedsets.ClearBit(set); }
inline void CGScene::SetActorVisBoxIndex(unsigned int idx) { actorvisboxidx = idx; }
inline void CGScene::SetEnableAOVolumes(unsigned int enable) { enableaovolumes = enable; }
inline void CGScene::ActivateSet(unsigned int set, unsigned int exclusive, unsigned int viewports) { Data().Sets().ActivateSet(set, exclusive, activesets, viewports, &lockedsets); }
inline void CGScene::DeactivateSet(unsigned int set, unsigned int exclusive, unsigned int viewports) { Data().Sets().DeactivateSet(set, exclusive, activesets, viewports, &lockedsets); }
inline void CGScene::ForceActivateSet(unsigned int set, unsigned int exclusive, unsigned int viewports) { Data().Sets().ActivateSet(set, exclusive, activesets, viewports, 0); }
inline void CGScene::ForceDeactivateSet(unsigned int set, unsigned int exclusive, unsigned int viewports) { Data().Sets().DeactivateSet(set, exclusive, activesets, viewports, 0); }
inline const SNodeGraph &CGScene::NodeGraph() const { return Data().nodegraph; }
inline void CGScene::ActivateAllSets() { activesets.SetAll(); }
inline void CGScene::DeactivateAllSets() { activesets.ClearAll(); }
}

inline unsigned int NRadEngine::CGScene::HasMeshesWithMorphs() const { return hasmesheswithmorph; }
inline ::NRadEngine::CGStaticInstances & NRadEngine::CGScene::Instances() { return staticinstances; }
inline unsigned __int64 NRadEngine::CGScene::CalculateInstanceStrSize() const {
    const unsigned __int64 numinstances = visdata.VisData()->offsets.numinstances;
    return (numinstances + 31) / 32;
}
inline unsigned __int64 NRadEngine::CGScene::CalculateMeshStrSize() const {
    const unsigned __int64 shadowstrsize = visdata.VisibilityStringSize();
    return shadowstrsize;
}
inline const ::NRadEngine::CGReflectionProbes & NRadEngine::CGScene::ReflectionProbes() const { return reflectionprobes; }
inline unsigned int NRadEngine::CGScene::ViewportMask() const { return viewportmask; }
inline unsigned int NRadEngine::CGScene::PrimaryDirLightIndex() const { return primarydirlightidx; }

namespace NRadEngine {
inline CActiveSceneSets &CGScene::SceneSets() { return activesets; }
inline unsigned __int64 CGScene::NumLights() const { return lights.Used(); }
inline const CResourceInstanceT<CGMeshListResource> &CGScene::MeshList() const { return meshlist; }
inline CGLight &CGScene::Light(unsigned __int64 i) { RAD_ASSERT(i < NumLights()); return lights[i]; }
}

#include "engine/libs/numerics/cobb.h"
namespace NRadEngine {
inline unsigned int CGScene::DisableCulling() const { return disablecullingcount != 0 ? 1 : 0; }
inline void CGScene::SetActorBox(const COBB &box)
{
    actorbox = CBox();
    box.ComputeAABB(&actorbox);
}
}

inline const ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> & NRadEngine::CGScene::Materials() const { return materials; }

namespace NRadEngine {
inline CSymbol64 CGScene::Name() const { return resource ? resource->Name() : kEmptySymbol; }
inline unsigned int CGScene::UseActorVis() const { return useactorviscount ? 1 : 0; }
inline CGMaterial *CGScene::Material(CSymbol64 name)
{
    for (unsigned __int64 i = 0; i < materials.Used(); ++i) {
        if (materials[i].AssetID() == name)
            return &materials[i];
    }
    return 0;
}
inline const CTableXT<CGMesh> &CGScene::Meshes() const { return meshes; }
}
inline unsigned int NRadEngine::CGScene::ShutdownComplete() const { return shutdownstate == eShutdownDone; }
inline void NRadEngine::CGScene::SetActor(unsigned int on) { actor = on; }

#include "engine/libs/gs/cgvisibility.h"
namespace NRadEngine {
inline unsigned __int64 CGScene::NumRegions() const { return visdata.NumRegions(); }
inline const C44Matrix &CGScene::Transform() const { return currtransf; }
inline unsigned int CGScene::ActorVisibility() const { return actorvisibility.vpmask ? 1 : 0; }
inline unsigned int CGScene::ActorVisibility(unsigned __int64 viewportidx) const { return actorvisibility.vpmask & (1 << viewportidx); }
inline void CGScene::ActorVisibility(SActorVisResult &result) const { result = actorvisibility; }
inline const CSphere &CGScene::TransformedBoundingSphere() const { return transformedsphere; }
}

inline unsigned int NRadEngine::CGScene::InitErrored() const { return initstate == eError; }

#include "engine/libs/gs/cggpuparticleeffectinstance.h"
#include "engine/libs/gs/cglight.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgmesh.h"
#include "engine/libs/gs/cgparticlesysteminstance.h"
#include "engine/libs/gs/cgshadersetresource.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/cgvolumetriclightinstance.h"
namespace NRadEngine {
inline CGScene::CGScene()
    : actorlightmask(0), bonecache(nullptr), actor(0), skinned(1), enableaovolumes(1), aowarning(1), disablecullingcount(0), useactorviscount(1),
      actorvisboxidx(0xffffffff), viewportmask(0xffffffff), actorvisviewportmask(0), primarydirlightidx(0xffffffff), hasdirlight(0), forcedirlightmerge(0),
      hasmesheswithmorph(0), initstate(eNone), shutdownstate(eShutdownNone), dirlightdata(nullptr) {
    actorvisibility.vpmask = 0xffff;
}
}

namespace NRadEngine {
inline CGScene::~CGScene() {}
}

#include "engine/libs/gs/cglight.h"
namespace NRadEngine {
inline void CGScene::AddLight() { lights.Grow(CGLight()); }
}

#include "engine/libs/gs/cgscenesetsdata.h"
namespace NRadEngine {
inline unsigned int CGScene::IsSetLocked(unsigned int index) const { return lockedsets.GetBit(index); }
inline const CBox &CGScene::ActorBox() const { return actorbox; }
}

namespace NRadEngine {
inline unsigned int CGScene::IsVisible() const { return actorvisviewportmask != 0; }
}
