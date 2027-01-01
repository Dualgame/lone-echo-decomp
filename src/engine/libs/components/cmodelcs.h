#pragma once

#include "engine/libs/resource/cassetname.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAssetName; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SModelCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CTransformData; }
namespace NRadEngine { class CGMeshListResource; }
namespace NRadEngine { class CGMaterialFX; }
namespace NRadEngine { struct SShapeLists; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine {
struct SModelCD {
public:
    struct SResource;
    struct SProperties;
    struct SInitData;
    struct SSceneSetConfig;
};
}
static_assert(sizeof(::NRadEngine::SModelCD) == 1, "sizeof NRadEngine::SModelCD");
struct NRadEngine::SModelCD::SSceneSetConfig {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 radscnname;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> activescenesets;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> inactivescenesets;
    SSceneSetConfig()
        : radscnname(-1LL)
        , activescenesets(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
        , inactivescenesets(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    {
    }
    static __int64 Compare(const ::NRadEngine::SModelCD::SSceneSetConfig &, const ::NRadEngine::CSymbol64 &);
    static __int64 Compare(const ::NRadEngine::SModelCD::SSceneSetConfig &, const ::NRadEngine::SModelCD::SSceneSetConfig &);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(radscnname);
        RAD_INSPECT_TABLE(activescenesets, "activescenesets");
        RAD_INSPECT_TABLE(inactivescenesets, "inactivescenesets");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SModelCD::SSceneSetConfig) == 120, "sizeof NRadEngine::SModelCD::SSceneSetConfig");
static_assert(offsetof(::NRadEngine::SModelCD::SSceneSetConfig, radscnname) == 0, "offsetof NRadEngine::SModelCD::SSceneSetConfig::radscnname");
static_assert(offsetof(::NRadEngine::SModelCD::SSceneSetConfig, activescenesets) == 8, "offsetof NRadEngine::SModelCD::SSceneSetConfig::activescenesets");
static_assert(offsetof(::NRadEngine::SModelCD::SSceneSetConfig, inactivescenesets) == 64, "offsetof NRadEngine::SModelCD::SSceneSetConfig::inactivescenesets");
struct NRadEngine::SModelCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::CAssetName> modelassets;
    unsigned int attachmode;
    unsigned int maxattachments;
    ::NRadEngine::CSymbol64 transformname;
    ::NRadEngine::CSymbol64 attachmodel;
    ::NRadEngine::CSymbol64 attachname;
    ::NRadEngine::CTableXT<::NRadEngine::SModelCD::SSceneSetConfig> defaultscenesetconfigs;
    SInitData()
        : attachmode(0), maxattachments(16), transformname((__int64)-1), attachmodel((__int64)-1), attachname((__int64)-1) {}
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_TABLE(modelassets, "modelassets");
        RAD_INSPECT(attachmode);
        RAD_INSPECT(maxattachments);
        RAD_INSPECT(transformname);
        RAD_INSPECT(attachmodel);
        RAD_INSPECT(attachname);
        RAD_INSPECT_TABLE(defaultscenesetconfigs, "defaultscenesetconfigs");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SModelCD::SInitData) == 144, "sizeof NRadEngine::SModelCD::SInitData");
static_assert(offsetof(::NRadEngine::SModelCD::SInitData, modelassets) == 0, "offsetof NRadEngine::SModelCD::SInitData::modelassets");
static_assert(offsetof(::NRadEngine::SModelCD::SInitData, attachmode) == 56, "offsetof NRadEngine::SModelCD::SInitData::attachmode");
static_assert(offsetof(::NRadEngine::SModelCD::SInitData, maxattachments) == 60, "offsetof NRadEngine::SModelCD::SInitData::maxattachments");
static_assert(offsetof(::NRadEngine::SModelCD::SInitData, transformname) == 64, "offsetof NRadEngine::SModelCD::SInitData::transformname");
static_assert(offsetof(::NRadEngine::SModelCD::SInitData, attachmodel) == 72, "offsetof NRadEngine::SModelCD::SInitData::attachmodel");
static_assert(offsetof(::NRadEngine::SModelCD::SInitData, attachname) == 80, "offsetof NRadEngine::SModelCD::SInitData::attachname");
static_assert(offsetof(::NRadEngine::SModelCD::SInitData, defaultscenesetconfigs) == 88, "offsetof NRadEngine::SModelCD::SInitData::defaultscenesetconfigs");
struct NRadEngine::SModelCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SModelCD::SInitData init;
    SProperties() { flags.Set(2); }
    unsigned int StartVisible() const;
    unsigned int Unpickable() const;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SModelCD::SProperties) == 176, "sizeof NRadEngine::SModelCD::SProperties");
static_assert(offsetof(::NRadEngine::SModelCD::SProperties, init) == 32, "offsetof NRadEngine::SModelCD::SProperties::init");
struct NRadEngine::SModelCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach() {
        CContainerDetachInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SModelCD::SInitData> inittable;
    ::NRadEngine::CBitMap startvisible;
    ::NRadEngine::CBitMap unpickable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        inittable.Grow(entry.init);
        startvisible.Grow(1);
        entry.StartVisible() ? startvisible.Set(inittable.Last()) : startvisible.Clear(inittable.Last());
        unpickable.Grow(1);
        entry.Unpickable() ? unpickable.Set(inittable.Last()) : unpickable.Clear(inittable.Last());
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(inittable, "inittable");
        RAD_INSPECT(startvisible);
        RAD_INSPECT(unpickable);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SModelCD::SResource) == 232, "sizeof NRadEngine::SModelCD::SResource");
static_assert(offsetof(::NRadEngine::SModelCD::SResource, inittable) == 96, "offsetof NRadEngine::SModelCD::SResource::inittable");
static_assert(offsetof(::NRadEngine::SModelCD::SResource, startvisible) == 152, "offsetof NRadEngine::SModelCD::SResource::startvisible");
static_assert(offsetof(::NRadEngine::SModelCD::SResource, unpickable) == 192, "offsetof NRadEngine::SModelCD::SResource::unpickable");
namespace NRadEngine {
struct SModelCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 modelidx;
    ::NRadEngine::CModel * model;
    unsigned int visible;
    ::NRadEngine::SPad<4> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SModelCI) == 32, "sizeof NRadEngine::SModelCI");
static_assert(offsetof(::NRadEngine::SModelCI, dataidx) == 0, "offsetof NRadEngine::SModelCI::dataidx");
static_assert(offsetof(::NRadEngine::SModelCI, modelidx) == 8, "offsetof NRadEngine::SModelCI::modelidx");
static_assert(offsetof(::NRadEngine::SModelCI, model) == 16, "offsetof NRadEngine::SModelCI::model");
static_assert(offsetof(::NRadEngine::SModelCI, visible) == 24, "offsetof NRadEngine::SModelCI::visible");
static_assert(offsetof(::NRadEngine::SModelCI, pad_) == 28, "offsetof NRadEngine::SModelCI::pad_");
namespace NRadEngine {
class CModelCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::SModelCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::SModelCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::SModelCI,::NRadEngine::SComponentID> components;
protected:
    ::NRadEngine::CGScene & Scene(::NRadEngine::SCompactPoolHandle) const;
    int InitModelCI(::NRadEngine::SModelCI &, const ::NRadEngine::SModelCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SModelCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CModelCS::Category_() && a1 == ::NRadEngine::CModelCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CModelCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CModelCS::MT *> &);
    ::NRadEngine::CModelCS * GetST();
    const ::NRadEngine::CModelCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CModelCS *> &);
    ::NRadEngine::CModelCS * UnsafeGetST();
    const ::NRadEngine::CModelCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CModelCS, SModelCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SModelCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SModelCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SModelCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SModelCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SModelCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SModelCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SModelCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SModelCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SModelCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SModelCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual ::NRadEngine::SCompactPoolHandle Component(::NRadEngine::SComponentID id) const { if (id.componentname == ::NRadEngine::kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SModelCI>(components, a, id)) return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SModelCD>(*(SncaComponentData::SCombinedData<SModelCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SModelCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorResourceDataT<SModelCD>(*(SncaComponentData::SCombinedData<SModelCD> *)dest, actor); }
    void SetData(const ::NRadEngine::SModelCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::SModelCD::SProperties> *a0) { properties = a0; }
    CModelCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CModelCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void BindAnimation(::NRadEngine::CAnimationCS &, ::NRadEngine::SComponentID);
    void BindPhysics(::NRadEngine::CPhysicsCS &, ::NRadEngine::SComponentID);
    ::NRadEngine::C34Matrix FlattenedWorldTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ TransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CBox AABB(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CBox LocalAABB(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSphere TransformedBoundingSphere(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeLocalToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeParentToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeHigherToLocalTransfQ(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeJointToWorldTransfQ(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQ ComputeRefPointToWorldTransfQ(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    void SetVisible(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetUseVisibility(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int Visible(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Visibility(::NRadEngine::SCompactPoolHandle) const;
    unsigned int SceneVisible(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CModel * Model(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector OffsetPosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CQuaternion OffsetRotation(::NRadEngine::SCompactPoolHandle) const;
    void SetOffsetPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetOffsetRotation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CQuaternion);
    unsigned int LookupSceneSetSet(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    unsigned int LookupSceneSetGroup(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 SceneSetName(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    unsigned int GetSceneSetActiveMaskBit(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    unsigned int GetSceneSetActiveViewportMask(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    void LockSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int);
    void UnlockSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int IsSceneSetLocked(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    void ForceActivateSceneSetGroup(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void ForceActivateSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, unsigned int);
    void ForceDeactivateSceneSetGroup(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void ForceDeactivateSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, unsigned int);
    void ActivateSceneSetGroup(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void ActivateSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, unsigned int);
    void DeactivateSceneSetGroup(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void DeactivateSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, unsigned int);
    void ShowOutlineMeshesInSet(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void SetLightEnabled(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int, unsigned int);
    void SetLightColor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C3Vector, unsigned int);
    void SetLightIntensity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float, unsigned int);
    void SetLightAttenuation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float, unsigned int);
    void FadeLights(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int, float);
    void OverrideTexture(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const ::NRadEngine::SGTexture *);
    void SetMaterialProperty(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float);
    void SetMaterialProperty(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::C4Vector);
    void SetPropertyOnMaterials(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float);
    void SetPropertyOnMaterials(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C4Vector);
    unsigned __int64 RefPointIndex(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CTransformData * RefPoint(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    unsigned int JointIndex(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::C3Vector JointScale(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    const ::NRadEngine::CGMeshListResource * MeshListResource(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CGMaterialFX * GetMaterialFX(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    const ::NRadEngine::SShapeLists & ShapeLists(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CBox ActorBox(::NRadEngine::SCompactPoolHandle) const;
    void AttachModelToJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SCompactPoolHandle, unsigned int);
    void AttachToModel(::NRadEngine::CNode3D *, ::NRadEngine::SCompactPoolHandle);
    void AttachToJoint(::NRadEngine::CNode3D *, ::NRadEngine::SCompactPoolHandle, unsigned int);
    void AttachToRefPoint(::NRadEngine::CNode3D *, ::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int);
    void DetachFromJoint(::NRadEngine::CNode3D *, ::NRadEngine::SCompactPoolHandle);
    void DeferredSetVisible(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CModelCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::SetVisible, a0, a1);
    }
    void DeferredSetUseVisibility(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetOffsetPosition(SCompactPoolHandle a0, C3Vector a1) {
        CDeferredMethodQueue::SFunctor2<void, CModelCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CModelCS::SetOffsetPosition, a0, a1);
    }
    void DeferredSetOffsetRotation(::NRadEngine::SCompactPoolHandle handle, ::NRadEngine::CQuaternion rotation) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor2<void, ::NRadEngine::CModelCS, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::CQuaternion>::QueueMethod(__MethodQueue(), this, &::NRadEngine::CModelCS::SetOffsetRotation, handle, rotation);
    }
    void DeferredLockSceneSet(SCompactPoolHandle component, unsigned int index) {
        CDeferredMethodQueue::SFunctor2<void,CModelCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::LockSceneSet, component, index);
    }
    void DeferredUnlockSceneSet(SCompactPoolHandle component, unsigned int index) {
        CDeferredMethodQueue::SFunctor2<void,CModelCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::UnlockSceneSet, component, index);
    }
    void DeferredForceActivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask) {
        CDeferredMethodQueue::SFunctor3<void,CModelCS,SCompactPoolHandle,unsigned int,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::ForceActivateSceneSetGroup, component, group, vpmask);
    }
    void DeferredForceActivateSceneSet(SCompactPoolHandle component, unsigned int set, unsigned int exclusive, unsigned int vpmask) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,unsigned int,unsigned int,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::ForceActivateSceneSet, component, set, exclusive, vpmask);
    }
    void DeferredForceDeactivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask) {
        CDeferredMethodQueue::SFunctor3<void,CModelCS,SCompactPoolHandle,unsigned int,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::ForceDeactivateSceneSetGroup, component, group, vpmask);
    }
    void DeferredForceDeactivateSceneSet(SCompactPoolHandle component, unsigned int set, unsigned int exclusive, unsigned int vpmask) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,unsigned int,unsigned int,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::ForceDeactivateSceneSet, component, set, exclusive, vpmask);
    }
    void DeferredActivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask) {
        CDeferredMethodQueue::SFunctor3<void,CModelCS,SCompactPoolHandle,unsigned int,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::ActivateSceneSetGroup, component, group, vpmask);
    }
    void DeferredActivateSceneSet(SCompactPoolHandle a0, unsigned int a1, unsigned int a2, unsigned int a3) {
        CDeferredMethodQueue::SFunctor4<void, CModelCS, SCompactPoolHandle, unsigned int, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::ActivateSceneSet, a0, a1, a2, a3);
    }
    void DeferredDeactivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask) {
        CDeferredMethodQueue::SFunctor3<void,CModelCS,SCompactPoolHandle,unsigned int,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::DeactivateSceneSetGroup, component, group, vpmask);
    }
    void DeferredDeactivateSceneSet(SCompactPoolHandle a0, unsigned int a1, unsigned int a2, unsigned int a3) {
        CDeferredMethodQueue::SFunctor4<void, CModelCS, SCompactPoolHandle, unsigned int, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::DeactivateSceneSet, a0, a1, a2, a3);
    }
    void DeferredShowOutlineMeshesInSet(SCompactPoolHandle h, unsigned int set, unsigned int show) { CDeferredMethodQueue::SFunctor3<void, CModelCS, SCompactPoolHandle, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::ShowOutlineMeshesInSet, h, set, show); }
    void DeferredSetLightEnabled(SCompactPoolHandle component, CSymbol64 name, unsigned int enable, unsigned int hex) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,CSymbol64,unsigned int,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::SetLightEnabled, component, name, enable, hex);
    }
    void DeferredSetLightColor(SCompactPoolHandle component, CSymbol64 name, C3Vector color, unsigned int hex) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,CSymbol64,C3Vector,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::SetLightColor, component, name, color, hex);
    }
    void DeferredSetLightIntensity(SCompactPoolHandle component, CSymbol64 name, float intensity, unsigned int hex) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,CSymbol64,float,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::SetLightIntensity, component, name, intensity, hex);
    }
    void DeferredSetLightAttenuation(SCompactPoolHandle handle, CSymbol64 light, float attenuation, unsigned int flags) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,CSymbol64,float,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::SetLightAttenuation, handle, light, attenuation, flags);
    }
    void DeferredFadeLights(SCompactPoolHandle component, CSymbol64 set, unsigned int on, float time) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,CSymbol64,unsigned int,float>::QueueMethod(__MethodQueue(), this, &CModelCS::FadeLights, component, set, on, time);
    }
    void DeferredAttachModelToJoint(SCompactPoolHandle child, SCompactPoolHandle parent, unsigned int joint) {
        CDeferredMethodQueue::SFunctor3<void,CModelCS,SCompactPoolHandle,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::AttachModelToJoint, child, parent, joint);
    }
    void DeferredAttachToModel(CNode3D * childnode, SCompactPoolHandle component) {
        CDeferredMethodQueue::SFunctor2<void,CModelCS,CNode3D *,SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CModelCS::AttachToModel, childnode, component);
    }
    void DeferredAttachToJoint(CNode3D * node, SCompactPoolHandle parent, unsigned int joint) {
        CDeferredMethodQueue::SFunctor3<void,CModelCS,CNode3D *,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::AttachToJoint, node, parent, joint);
    }
    void DeferredAttachToRefPoint(CNode3D * childnode, SCompactPoolHandle component, unsigned __int64 index, unsigned int appendtolocalxform) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,CNode3D *,SCompactPoolHandle,unsigned __int64,unsigned int>::QueueMethod(__MethodQueue(), this, &CModelCS::AttachToRefPoint, childnode, component, index, appendtolocalxform);
    }
    void DeferredDetachFromJoint(CNode3D * node, SCompactPoolHandle component) {
        CDeferredMethodQueue::SFunctor2<void,CModelCS,CNode3D *,SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CModelCS::DetachFromJoint, node, component);
    }
    void DeferredOverrideTexture(SCompactPoolHandle comp, CSymbol64 name, SGTexture const * texture) {
        CDeferredMethodQueue::SFunctor3<void,CModelCS,SCompactPoolHandle,CSymbol64,SGTexture const *>::QueueMethod(__MethodQueue(), this, &CModelCS::OverrideTexture, comp, name, texture);
    }
    void DeferredSetMaterialProperty(SCompactPoolHandle component, CSymbol64 matname, CSymbol64 propname, float val) {
        CDeferredMethodQueue::SFunctor4<void,CModelCS,SCompactPoolHandle,CSymbol64,CSymbol64,float>::QueueMethod(__MethodQueue(), this, &CModelCS::SetMaterialProperty, component, matname, propname, val);
    }
    void DeferredSetMaterialProperty(SCompactPoolHandle a0, CSymbol64 a1, CSymbol64 a2, C4Vector a3) { CDeferredMethodQueue::SFunctor4<void, CModelCS, SCompactPoolHandle, CSymbol64, CSymbol64, C4Vector>::QueueMethod(__MethodQueue(), this, &CModelCS::SetMaterialProperty, a0, a1, a2, a3); }
    void DeferredSetPropertyOnMaterials(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float);
    void DeferredSetPropertyOnMaterials(SCompactPoolHandle a0, CSymbol64 a1, C4Vector a2) {
        CDeferredMethodQueue::SFunctor3<void, CModelCS, SCompactPoolHandle, CSymbol64, C4Vector>::QueueMethod(__MethodQueue(), this, &CModelCS::SetPropertyOnMaterials, a0, a1, a2);
    }
};
}
static_assert(sizeof(::NRadEngine::CModelCS) == 296, "sizeof NRadEngine::CModelCS");
static_assert(offsetof(::NRadEngine::CModelCS, data) == 168, "offsetof NRadEngine::CModelCS::data");
static_assert(offsetof(::NRadEngine::CModelCS, properties) == 176, "offsetof NRadEngine::CModelCS::properties");
static_assert(offsetof(::NRadEngine::CModelCS, components) == 184, "offsetof NRadEngine::CModelCS::components");
struct NRadEngine::CModelCS::MT : public ::NRadEngine::CModelCS {
public:
};
static_assert(sizeof(::NRadEngine::CModelCS::MT) == 296, "sizeof NRadEngine::CModelCS::MT");
#include "threading/cdeferredmethodqueue.h"
#include "game/cncagamespace.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline CModelCS *CModelCS::GetST() { return GetSTInternal<CModelCS>(); }
}
namespace NRadEngine {
}
namespace NRadEngine {

}
namespace NRadEngine {
}
namespace NRadEngine {
}
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SModelCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, init, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags.flags[0], 0x2u, RAD_INSPECT_NAME("StartVisible")));
    RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags.flags[0], 0x4u, RAD_INSPECT_NAME("Unpickable")));
    return 0;
}
}

namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline CSymbol64 SModelCD::SProperties::ComponentType() { return RAD_SYM("ncaModel"); }
}

namespace NRadEngine {
}

inline __int64 NRadEngine::SModelCD::SSceneSetConfig::Compare(const ::NRadEngine::SModelCD::SSceneSetConfig &config, const ::NRadEngine::CSymbol64 &name) { return ::NRadEngine::CSymbol64::Compare(config.radscnname, name); }

namespace NRadEngine {
}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
inline unsigned int SModelCD::SProperties::StartVisible() const { return flags.True(2); }
inline unsigned int SModelCD::SProperties::Unpickable() const { return flags.True(4); }
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SModelCD::SProperties::DefaultName() { return ::NRadEngine::SModelCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
