#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/nodes/cnode3d.h"
#include <stddef.h>
namespace NRadEngine { class CPresence; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CLevel; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CModelFeature; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { enum EModelFeatures : int; }
namespace NRadEngine { class CNode; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CFrustumCuller; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CShapeList; }
namespace NRadEngine { class CJointCache; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CAnimationFeature; }
namespace NRadEngine { class CSkinningFeature; }
namespace NRadEngine { class CPhysicsFeature; }
namespace NRadEngine { class CAttachmentFeature; }
namespace NRadEngine {
enum EModelFeatures : int { eAnimationFeature = 0, ePhysicsFeature = 1, eSkinningFeature = 2, eAttachmentFeature = 3, eNumModelFeatures = 4 };
}
namespace NRadEngine {
class CModelLoadOptions {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float streamingpreloaddist;
    unsigned int evallookuptype;
    unsigned int maxattachments;
    ::NRadEngine::CSymbol64 overridematerial;
    ::NRadEngine::CPresence * physicscontext;
    unsigned __int64 physicsicontext;
    ::NRadEngine::CModel * offsetmodel;
    ::NRadEngine::CSymbol64 modelxfname;
    ::NRadEngine::CSymbol64 offsetmodelxfname;
    ::NRadEngine::CLevel * level;
    CModelLoadOptions();
    ::NRadEngine::CSymbol64 OverrideMaterial() const;
    unsigned int HasMaterialPropertyEditing() const;
    unsigned int HasPhysics() const;
    unsigned int IsActor() const;
    unsigned int IsLevel() const;
    unsigned int ShouldActivatePhysics() const;
    ::NRadEngine::CPresence * PhysicsContext() const;
    unsigned __int64 PhysicsIntContext() const;
    unsigned int StaticPhysics() const;
    unsigned int EvalLookupType() const;
    ::NRadEngine::CModel * OffsetModel() const;
    unsigned int UseOffsetModelOrigin() const;
    ::NRadEngine::CSymbol64 ModelTransformName() const;
    ::NRadEngine::CSymbol64 OffsetModelTransformName() const;
    ::NRadEngine::CLevel * Level() const;
    float PreloadDistance() const;
    unsigned int AsyncLoadScene() const;
    unsigned int MaxAttachments() const;
    void SetOverrideMaterial(::NRadEngine::CSymbol64);
    void SetHasMaterialPropertyEditing(unsigned int);
    void SetHasPhysics(unsigned int);
    void SetIsActor(unsigned int);
    void SetIsLevel(unsigned int);
    void SetShouldActivatePhysics(unsigned int);
    void SetPhysicsContext(::NRadEngine::CPresence *);
    void SetPhysicsIntContext(unsigned __int64);
    void SetStaticPhysics(unsigned int);
    void SetEvalLookupType(unsigned int);
    void SetOffsetModel(::NRadEngine::CModel *);
    void SetOffsetModelTransforms(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetUseOffsetModelOrigin(unsigned int);
    void SetLevel(::NRadEngine::CLevel *);
    void SetPreloadDistance(float);
    void SetAsyncLoadScene(unsigned int);
    void SetMaxAttachments(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CModelLoadOptions) == 72, "sizeof NRadEngine::CModelLoadOptions");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, flags) == 0, "offsetof NRadEngine::CModelLoadOptions::flags");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, streamingpreloaddist) == 4, "offsetof NRadEngine::CModelLoadOptions::streamingpreloaddist");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, evallookuptype) == 8, "offsetof NRadEngine::CModelLoadOptions::evallookuptype");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, maxattachments) == 12, "offsetof NRadEngine::CModelLoadOptions::maxattachments");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, overridematerial) == 16, "offsetof NRadEngine::CModelLoadOptions::overridematerial");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, physicscontext) == 24, "offsetof NRadEngine::CModelLoadOptions::physicscontext");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, physicsicontext) == 32, "offsetof NRadEngine::CModelLoadOptions::physicsicontext");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, offsetmodel) == 40, "offsetof NRadEngine::CModelLoadOptions::offsetmodel");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, modelxfname) == 48, "offsetof NRadEngine::CModelLoadOptions::modelxfname");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, offsetmodelxfname) == 56, "offsetof NRadEngine::CModelLoadOptions::offsetmodelxfname");
static_assert(offsetof(::NRadEngine::CModelLoadOptions, level) == 64, "offsetof NRadEngine::CModelLoadOptions::level");
namespace NRadEngine {
class CModel : public ::NRadEngine::CNode3D {
public:
    enum EShutdownState : int { eShutdownNone = 0, eShutdownFeatures = 1, eShutdownSceneShutdown = 2, eShutdownSceneUnload = 3, eShutdownDone = 4 };
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CGScene scene;
    ::NRadEngine::CSymbol64 assetname;
    ::NRadEngine::CFixedTable<::NRadEngine::CModelFeature *,4> features;
    ::NRadEngine::CModelFeature * featurecache[4];
    ::NRadEngine::CFlagsT<unsigned int,1> opts;
    unsigned int loadstatus;
    ::NRadEngine::CModel::EShutdownState shutdownstate;
    ::NRadEngine::SPad<4> _pad;
protected:
    int ShutdownFeatures();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CModel(unsigned int, const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CModel();
    int LoadHeartbeat(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &);
    virtual int Load(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &);
    virtual int Unload();
    virtual int UnloadHeartbeat();
    unsigned int ShutdownComplete() const;
    virtual int Swap(::NRadEngine::CSymbol64, const ::NRadEngine::CModelLoadOptions &);
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    void OnSimulationBefore(float);
    void OnSimulation(float);
    void OnSimulationAfter(float);
    void SubmitBlendShapeBuffers();
    void RenderLevelMeshes(const ::NRadEngine::SRenderContext &);
    void RenderActorMeshes(const ::NRadEngine::SRenderContext &);
    void RenderLevelCascade(const ::NRadEngine::SRenderContext &);
    void RenderActorCascade(const ::NRadEngine::SRenderContext &, unsigned int);
    void RenderLevelMeshesShadows(const ::NRadEngine::SRenderContext &, const ::NRadEngine::CGLightInstance &, unsigned int &, ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > &);
    void RenderLevelInstancesShadows(const ::NRadEngine::SRenderContext &, const ::NRadEngine::CGLightInstance &, unsigned int &);
    void RenderActorShadows(const ::NRadEngine::SRenderContext &, ::NRadEngine::CGLightInstance &);
    int InstallFeature(::NRadEngine::EModelFeatures, ::NRadEngine::CModelFeature *);
    virtual void SetCurrentLevel(::NRadEngine::CSymbol64);
    virtual void LinkChild(::NRadEngine::CNode *);
    virtual void PushTransformToPhysics(const ::NRadEngine::CTransfQ &, unsigned int, unsigned int);
    virtual void PullTransformFromPhysics(const ::NRadEngine::CTransfQ &);
    unsigned int Loaded() const;
    unsigned int Initialized() const {
        if (status.True(0x100u)) {
            if (loadstatus == 8)
                return 1;
        }
        return 0;
    }
    ::NRadEngine::CSymbol64 AssetName() const;
    void HideMesh();
    void ShowMesh();
    void HideGPUParticles();
    void ShowGPUParticles();
    void KillGPUParticles();
    unsigned int IsMeshHidden() const;
    unsigned int IsVisible() const;
    unsigned int HasMeshWithMorphs() const;
    unsigned int ShouldRender() const;
    unsigned int ShouldRenderShadow() const;
    unsigned int ActorCulled(const ::NRadEngine::CFrustumCuller &);
    const ::NRadEngine::CSphere & GetActorBoundSphere() const;
    const ::NRadEngine::CBox & GetActorBoundBox() const;
    unsigned int HasActiveEffects() const;
    void DisableEffects();
    void EnableEffects(unsigned int);
    void OverrideTexture(::NRadEngine::CSymbol64, const ::NRadEngine::SGTexture *);
    const ::NRadEngine::CGScene & Scene() const;
    ::NRadEngine::CGScene & Scene();
    const ::NRadEngine::CShapeList * ShapeList() const;
    ::NRadEngine::CSymbol64 CurrentLevel() const;
    const ::NRadEngine::CJointCache * JointCache() const;
    unsigned int IsLevel() const;
    const ::NRadEngine::C44Matrix & PrevModelTransf() const;
    void SetPrevModelTransf(const ::NRadEngine::C44Matrix &);
    void SetVisBoxIndex(unsigned int);
    void SetUseVisibility(unsigned int);
    void SetDisableCulling(unsigned int);
    void ClearMotionBlur();
    void SetEnableAOVolumes(unsigned int);
    const ::NRadEngine::CAnimationFeature * Animation() const;
    ::NRadEngine::CAnimationFeature * Animation();
    const ::NRadEngine::CSkinningFeature * Skinning() const;
    ::NRadEngine::CSkinningFeature * Skinning();
    const ::NRadEngine::CPhysicsFeature * Physics() const;
    ::NRadEngine::CPhysicsFeature * Physics();
    const ::NRadEngine::CAttachmentFeature * Attachments() const;
    ::NRadEngine::CAttachmentFeature * Attachments();
};
}
static_assert(sizeof(::NRadEngine::CModel) == 3328, "sizeof NRadEngine::CModel");
static_assert(offsetof(::NRadEngine::CModel, level) == 152, "offsetof NRadEngine::CModel::level");
static_assert(offsetof(::NRadEngine::CModel, scene) == 160, "offsetof NRadEngine::CModel::scene");
static_assert(offsetof(::NRadEngine::CModel, assetname) == 3232, "offsetof NRadEngine::CModel::assetname");
static_assert(offsetof(::NRadEngine::CModel, features) == 3240, "offsetof NRadEngine::CModel::features");
static_assert(offsetof(::NRadEngine::CModel, featurecache) == 3280, "offsetof NRadEngine::CModel::featurecache");
static_assert(offsetof(::NRadEngine::CModel, opts) == 3312, "offsetof NRadEngine::CModel::opts");
static_assert(offsetof(::NRadEngine::CModel, loadstatus) == 3316, "offsetof NRadEngine::CModel::loadstatus");
static_assert(offsetof(::NRadEngine::CModel, shutdownstate) == 3320, "offsetof NRadEngine::CModel::shutdownstate");
static_assert(offsetof(::NRadEngine::CModel, _pad) == 3324, "offsetof NRadEngine::CModel::_pad");
namespace NRadEngine {
inline unsigned int CModel::Loaded() const { return status.True(0x100); }
}
#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CModelLoadOptions::CModelLoadOptions()
    : flags(0x96),
      streamingpreloaddist(0.0f),
      evallookuptype(0),
      maxattachments(16),
      overridematerial(kEmptySymbol),
      physicscontext(0),
      physicsicontext(-1),
      offsetmodel(0),
      modelxfname(kEmptySymbol),
      offsetmodelxfname(kEmptySymbol),
      level(0) {}
namespace NRadEngine {
inline CGScene & CModel::Scene() { return scene; }
}

namespace NRadEngine { inline unsigned int CModel::ShutdownComplete() const { return shutdownstate == eShutdownDone; } }

inline unsigned int NRadEngine::CModel::ShouldRender() const { return status.False(0x200); }
inline const NRadEngine::CGScene &NRadEngine::CModel::Scene() const { return scene; }

inline ::NRadEngine::CSymbol64 NRadEngine::CModel::AssetName() const { return assetname; }

namespace NRadEngine {
inline void CModel::HideMesh() { status.Set(0x200); }
inline void CModel::ShowMesh() { status.Clear(0x200); }
}

namespace NRadEngine {
inline unsigned int CModel::ShouldRenderShadow() const { return ShouldRender(); }
}

namespace NRadEngine {
inline void CModel::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}
inline unsigned int NRadEngine::CModel::IsLevel() const { return opts.True(0x400); }

#include "nodes/cmodelfeature.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CModel::ActorCulled(const ::NRadEngine::CFrustumCuller &a0) { return scene.ComputeActorLightVisibility(a0); }
inline ::NRadEngine::CSymbol64 NRadEngine::CModel::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CModel::CurrentLevel() const { return level; }
inline const ::NRadEngine::CBox & NRadEngine::CModel::GetActorBoundBox() const { return scene.ActorBox(); }
inline unsigned int NRadEngine::CModel::HasMeshWithMorphs() const { return scene.HasMeshesWithMorphs(); }
inline void NRadEngine::CModel::HideGPUParticles() { scene.HideGPUParticles(1); }
inline ::NRadEngine::CSymbol64 NRadEngine::CModel::Identity_() { return RAD_SYM("CModel"); }
inline void NRadEngine::CModel::KillGPUParticles() { scene.KillGPUParticles(); }
inline void NRadEngine::CModel::SetEnableAOVolumes(unsigned int a0) { scene.SetEnableAOVolumes(a0); }
inline void NRadEngine::CModel::SetUseVisibility(unsigned int a0) { scene.SetUseActorVis(a0); }
inline const ::NRadEngine::CShapeList * NRadEngine::CModel::ShapeList() const { return scene.ShapeList(); }
inline void NRadEngine::CModel::ShowGPUParticles() { scene.HideGPUParticles(0); }
inline void NRadEngine::CModel::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned int NRadEngine::CModelLoadOptions::AsyncLoadScene() const { return flags.True(128); }
inline unsigned int NRadEngine::CModelLoadOptions::EvalLookupType() const { return evallookuptype; }
inline unsigned int NRadEngine::CModelLoadOptions::HasMaterialPropertyEditing() const { return flags.True(1); }
inline unsigned int NRadEngine::CModelLoadOptions::HasPhysics() const { return flags.True(2); }
inline unsigned int NRadEngine::CModelLoadOptions::IsActor() const { return flags.True(4); }
inline unsigned int NRadEngine::CModelLoadOptions::IsLevel() const { return flags.True(8); }
inline ::NRadEngine::CLevel * NRadEngine::CModelLoadOptions::Level() const { return level; }
inline unsigned int NRadEngine::CModelLoadOptions::MaxAttachments() const { return maxattachments; }
inline ::NRadEngine::CSymbol64 NRadEngine::CModelLoadOptions::ModelTransformName() const { return modelxfname; }
inline ::NRadEngine::CModel * NRadEngine::CModelLoadOptions::OffsetModel() const { return offsetmodel; }
inline ::NRadEngine::CSymbol64 NRadEngine::CModelLoadOptions::OffsetModelTransformName() const { return offsetmodelxfname; }
inline ::NRadEngine::CSymbol64 NRadEngine::CModelLoadOptions::OverrideMaterial() const { return overridematerial; }
inline ::NRadEngine::CPresence * NRadEngine::CModelLoadOptions::PhysicsContext() const { return physicscontext; }
inline unsigned __int64 NRadEngine::CModelLoadOptions::PhysicsIntContext() const { return physicsicontext; }
inline float NRadEngine::CModelLoadOptions::PreloadDistance() const { return streamingpreloaddist; }
inline void NRadEngine::CModelLoadOptions::SetAsyncLoadScene(unsigned int a0) { flags.SetTo(128, a0); }
inline void NRadEngine::CModelLoadOptions::SetHasPhysics(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::CModelLoadOptions::SetLevel(::NRadEngine::CLevel *a0) { level = a0; }
inline void NRadEngine::CModelLoadOptions::SetMaxAttachments(unsigned int a0) { maxattachments = a0; }
inline void NRadEngine::CModelLoadOptions::SetOffsetModel(::NRadEngine::CModel *a0) { offsetmodel = a0; }
inline void NRadEngine::CModelLoadOptions::SetPhysicsContext(::NRadEngine::CPresence *a0) { physicscontext = a0; }
inline void NRadEngine::CModelLoadOptions::SetPreloadDistance(float a0) { streamingpreloaddist = a0; }
inline void NRadEngine::CModelLoadOptions::SetShouldActivatePhysics(unsigned int a0) { flags.SetTo(16, a0); }
inline void NRadEngine::CModelLoadOptions::SetUseOffsetModelOrigin(unsigned int a0) { flags.SetTo(64, a0); }
inline unsigned int NRadEngine::CModelLoadOptions::ShouldActivatePhysics() const { return flags.True(16); }
inline unsigned int NRadEngine::CModelLoadOptions::StaticPhysics() const { return flags.True(32); }
inline unsigned int NRadEngine::CModelLoadOptions::UseOffsetModelOrigin() const { return flags.True(64); }
