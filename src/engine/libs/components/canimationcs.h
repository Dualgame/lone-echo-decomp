#pragma once

#include "engine/libs/animation/canimcontroller.h"
#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/data/sanimiddata.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/components/canimtreehandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimationFeature; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { class CAnimTreeHandle; }
namespace NRadEngine { struct SManualBlender; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SAnimationCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CAnimTreeTarget; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine { class CAttachment; }
namespace NRadEngine { struct SRealAnimatorUpdate; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CAnimTrigger; }
namespace NRadEngine { struct SAnimTrigger; }
namespace NRadEngine { enum EAnimChannelUsage : int; }
namespace NRadEngine { class CRootEvaluator; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine {
struct SAnimationCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
    struct SBlenderData;
};
}
static_assert(sizeof(::NRadEngine::SAnimationCD) == 1, "sizeof NRadEngine::SAnimationCD");
struct NRadEngine::SAnimationCD::SBlenderData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    float defaultvalue;
    ::NRadEngine::SPad<4> pad_;
    SBlenderData();
    static __int64 Compare(const ::NRadEngine::SAnimationCD::SBlenderData &, const ::NRadEngine::CSymbol64 &);
    static __int64 Compare(const ::NRadEngine::SAnimationCD::SBlenderData &, const ::NRadEngine::SAnimationCD::SBlenderData &);
    unsigned int operator==(const ::NRadEngine::SAnimationCD::SBlenderData &) const;
    unsigned int operator!=(const ::NRadEngine::SAnimationCD::SBlenderData &) const;
    unsigned int operator>(const ::NRadEngine::SAnimationCD::SBlenderData &) const;
    unsigned int operator>=(const ::NRadEngine::SAnimationCD::SBlenderData &) const;
    unsigned int operator<(const ::NRadEngine::SAnimationCD::SBlenderData &) const;
    unsigned int operator<=(const ::NRadEngine::SAnimationCD::SBlenderData &) const;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SAnimationCD::SBlenderData) == 16, "sizeof NRadEngine::SAnimationCD::SBlenderData");
static_assert(offsetof(::NRadEngine::SAnimationCD::SBlenderData, name) == 0, "offsetof NRadEngine::SAnimationCD::SBlenderData::name");
static_assert(offsetof(::NRadEngine::SAnimationCD::SBlenderData, defaultvalue) == 8, "offsetof NRadEngine::SAnimationCD::SBlenderData::defaultvalue");
static_assert(offsetof(::NRadEngine::SAnimationCD::SBlenderData, pad_) == 12, "offsetof NRadEngine::SAnimationCD::SBlenderData::pad_");
struct NRadEngine::SAnimationCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SAnimIdData baseanim;
    ::NRadEngine::SAnimIdData setupanim;
    unsigned int maxblenders;
    unsigned int maxanimtriggers;
    unsigned int maxrealanimators;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSet<::NRadEngine::SAnimationCD::SBlenderData,::NRadEngine::CTable> blenders;
    ::NRadEngine::CSymbol64 defaultnode;
    SInitData() : maxblenders(32), maxanimtriggers(32), maxrealanimators(32), defaultnode(::NRadEngine::CSymbol64((__int64)-1)) {}
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_AS(baseanim, "BaseAnimId");
        RAD_INSPECT_AS(setupanim, "SetupAnimId");
        RAD_INSPECT(maxblenders);
        RAD_INSPECT(maxanimtriggers);
        RAD_INSPECT(maxrealanimators);
        RAD_INSPECT(pad_);
        RAD_INSPECT(blenders);
        RAD_INSPECT(defaultnode);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SAnimationCD::SInitData) == 112, "sizeof NRadEngine::SAnimationCD::SInitData");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, baseanim) == 0, "offsetof NRadEngine::SAnimationCD::SInitData::baseanim");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, setupanim) == 16, "offsetof NRadEngine::SAnimationCD::SInitData::setupanim");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, maxblenders) == 32, "offsetof NRadEngine::SAnimationCD::SInitData::maxblenders");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, maxanimtriggers) == 36, "offsetof NRadEngine::SAnimationCD::SInitData::maxanimtriggers");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, maxrealanimators) == 40, "offsetof NRadEngine::SAnimationCD::SInitData::maxrealanimators");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, pad_) == 44, "offsetof NRadEngine::SAnimationCD::SInitData::pad_");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, blenders) == 48, "offsetof NRadEngine::SAnimationCD::SInitData::blenders");
static_assert(offsetof(::NRadEngine::SAnimationCD::SInitData, defaultnode) == 104, "offsetof NRadEngine::SAnimationCD::SInitData::defaultnode");
struct NRadEngine::SAnimationCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    unsigned int useanimdelta;
    ::NRadEngine::SPad<4> pad_;
    SRuntimeData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SAnimationCD::SRuntimeData) == 8, "sizeof NRadEngine::SAnimationCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::SAnimationCD::SRuntimeData, useanimdelta) == 0, "offsetof NRadEngine::SAnimationCD::SRuntimeData::useanimdelta");
static_assert(offsetof(::NRadEngine::SAnimationCD::SRuntimeData, pad_) == 4, "offsetof NRadEngine::SAnimationCD::SRuntimeData::pad_");
struct NRadEngine::SAnimationCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SAnimationCD::SInitData initdata;
    ::NRadEngine::SAnimationCD::SRuntimeData runtimedata;
    SProperties() {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, initdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
        RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, runtimedata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SAnimationCD::SProperties) == 152, "sizeof NRadEngine::SAnimationCD::SProperties");
static_assert(offsetof(::NRadEngine::SAnimationCD::SProperties, initdata) == 32, "offsetof NRadEngine::SAnimationCD::SProperties::initdata");
static_assert(offsetof(::NRadEngine::SAnimationCD::SProperties, runtimedata) == 144, "offsetof NRadEngine::SAnimationCD::SProperties::runtimedata");
struct NRadEngine::SAnimationCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SAnimationCD::SInitData> initdatatable;
    ::NRadEngine::CTable<::NRadEngine::SAnimationCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry) {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        initdatatable.Grow(entry.initdata);
        runtimedatatable.Grow(entry.runtimedata);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(initdatatable, "initdatatable");
        RAD_INSPECT_TABLE(runtimedatatable, "runtimedatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SAnimationCD::SResource) == 208, "sizeof NRadEngine::SAnimationCD::SResource");
static_assert(offsetof(::NRadEngine::SAnimationCD::SResource, initdatatable) == 96, "offsetof NRadEngine::SAnimationCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::SAnimationCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::SAnimationCD::SResource::runtimedatatable");
namespace NRadEngine {
struct SAnimationCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CAnimationFeature * animfeature;
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTree> roottree;
    ::NRadEngine::CAnimSampleMask * earlyupdatemask;
    ::NRadEngine::CAnimSampleMask * scriptmask;
    ::NRadEngine::CTable<::NRadEngine::CAnimTreeHandle *> animtreehandles;
    ::NRadEngine::CTable<::NRadEngine::CAnimTreeHandle *> animtreehandlestokill;
    ::NRadEngine::CSymbol64 rootnode;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::SCompactPoolHandle phys;
    ::NRadEngine::SCompactPoolHandle trans;
    ::NRadEngine::CTableXT<::NRadEngine::SManualBlender> * blenders;
    SAnimationCI();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SAnimationCI) == 192, "sizeof NRadEngine::SAnimationCI");
static_assert(offsetof(::NRadEngine::SAnimationCI, dataidx) == 0, "offsetof NRadEngine::SAnimationCI::dataidx");
static_assert(offsetof(::NRadEngine::SAnimationCI, animfeature) == 8, "offsetof NRadEngine::SAnimationCI::animfeature");
static_assert(offsetof(::NRadEngine::SAnimationCI, roottree) == 16, "offsetof NRadEngine::SAnimationCI::roottree");
static_assert(offsetof(::NRadEngine::SAnimationCI, earlyupdatemask) == 32, "offsetof NRadEngine::SAnimationCI::earlyupdatemask");
static_assert(offsetof(::NRadEngine::SAnimationCI, scriptmask) == 40, "offsetof NRadEngine::SAnimationCI::scriptmask");
static_assert(offsetof(::NRadEngine::SAnimationCI, animtreehandles) == 48, "offsetof NRadEngine::SAnimationCI::animtreehandles");
static_assert(offsetof(::NRadEngine::SAnimationCI, animtreehandlestokill) == 104, "offsetof NRadEngine::SAnimationCI::animtreehandlestokill");
static_assert(offsetof(::NRadEngine::SAnimationCI, rootnode) == 160, "offsetof NRadEngine::SAnimationCI::rootnode");
static_assert(offsetof(::NRadEngine::SAnimationCI, flags) == 168, "offsetof NRadEngine::SAnimationCI::flags");
static_assert(offsetof(::NRadEngine::SAnimationCI, pad_) == 172, "offsetof NRadEngine::SAnimationCI::pad_");
static_assert(offsetof(::NRadEngine::SAnimationCI, phys) == 176, "offsetof NRadEngine::SAnimationCI::phys");
static_assert(offsetof(::NRadEngine::SAnimationCI, trans) == 180, "offsetof NRadEngine::SAnimationCI::trans");
static_assert(offsetof(::NRadEngine::SAnimationCI, blenders) == 184, "offsetof NRadEngine::SAnimationCI::blenders");
namespace NRadEngine {
struct SRealAnimatorUpdate {
public:
    unsigned __int64 handle;
    ::NRadEngine::SCompactPoolHandle component;
    float newvalue;
    float newblend;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SRealAnimatorUpdate) == 24, "sizeof NRadEngine::SRealAnimatorUpdate");
static_assert(offsetof(::NRadEngine::SRealAnimatorUpdate, handle) == 0, "offsetof NRadEngine::SRealAnimatorUpdate::handle");
static_assert(offsetof(::NRadEngine::SRealAnimatorUpdate, component) == 8, "offsetof NRadEngine::SRealAnimatorUpdate::component");
static_assert(offsetof(::NRadEngine::SRealAnimatorUpdate, newvalue) == 12, "offsetof NRadEngine::SRealAnimatorUpdate::newvalue");
static_assert(offsetof(::NRadEngine::SRealAnimatorUpdate, newblend) == 16, "offsetof NRadEngine::SRealAnimatorUpdate::newblend");
static_assert(offsetof(::NRadEngine::SRealAnimatorUpdate, pad_) == 20, "offsetof NRadEngine::SRealAnimatorUpdate::pad_");
namespace NRadEngine {
class CAnimationCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    union TUpdateItr;
protected:
    static volatile __int64 mtupdateitr;
public:
    const ::NRadEngine::SAnimationCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::SAnimationCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::SAnimationCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSimplePool<::NRadEngine::CAnimTreeHandle,unsigned __int64> animtreehandlepool;
protected:
    int InitAnimCI(::NRadEngine::SAnimationCI &, const ::NRadEngine::SAnimationCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::CAnimTree * AddAnimTreeHandle(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CAnimTreeTarget *, ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CAnimTree *);
    void DestroyAnimTreeHandles(::NRadEngine::CTable<::NRadEngine::CAnimTreeHandle *> &);
    ::NRadEngine::CAnimTree * PlayAnimationInternal(::NRadEngine::SAnimationCI &, ::NRadEngine::SPlayAnimSpec &);
    unsigned int CanPlayAnimation(::NRadEngine::SPlayAnimSpec, ::NRadEngine::CSymbol64);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SAnimationCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CAnimationCS::Category_() && a1 == ::NRadEngine::CAnimationCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const { return GameSpaceMT()->MethodQueue().GetMarker(); }
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CAnimationCS::MT *> &);
    ::NRadEngine::CAnimationCS * GetST();
    const ::NRadEngine::CAnimationCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CAnimationCS *> &);
    ::NRadEngine::CAnimationCS * UnsafeGetST();
    const ::NRadEngine::CAnimationCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CAnimationCS, SAnimationCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SAnimationCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SAnimationCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SAnimationCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SAnimationCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SAnimationCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SAnimationCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SAnimationCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SAnimationCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SAnimationCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SAnimationCD, 2>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SAnimationCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle hcomp) const {
        return SComponentGUID(gamespace->LevelName(), components.Owner(hcomp));
    }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SAnimationCD>(*(SncaComponentData::SCombinedData<SAnimationCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SAnimationCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorResourceDataT<SAnimationCD>(*(SncaComponentData::SCombinedData<SAnimationCD> *)dest, actor); }
    void SetData(const ::NRadEngine::SAnimationCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::SAnimationCD::SProperties> *a0) { properties = a0; }
    CAnimationCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CAnimationCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnArchiveUnload(::NRadEngine::CArchiveResource &);
    void BindFeature(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CAnimationFeature *);
    void UpdateEarly();
    void UpdateAnimDelta();
    void UpdateAnimationsGlobal();
    void UpdateIKGlobal();
    void UpdateAnimationsGlobalMT(unsigned int, unsigned int);
    void UpdateIKGlobalMT(unsigned int, unsigned int);
    virtual ::NRadEngine::CAnimTree * PlayAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SPlayAnimSpec, ::NRadEngine::CSymbol64, ::NRadEngine::CAnimTreeTarget *);
    virtual ::NRadEngine::CAnimTree * PlayAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SPlayAnimSpec, ::NRadEngine::CSymbol64, ::NRadEngine::CAnimTreeTarget *, ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,4>);
    void KillAnimationRoot(::NRadEngine::SCompactPoolHandle);
    void KillAnim(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void CondemnAnimTreeHandle(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CAnimTreeHandle::SKey);
    void RestoreAnimTreeHandle(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CAnimTreeHandle *);
    void UpdateAnimTreeHandle(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CAnimTree *);
    void UpdateResumeCache(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CAttachment &, ::NRadEngine::CSymbol64);
    unsigned __int64 GenerateRealAnimator(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CAnimController::EAnimatorType, float, float, unsigned int);
    void UpdateRealAnimator(::NRadEngine::SCompactPoolHandle, unsigned __int64, float, float);
    void UpdateRealAnimators(const ::NRadEngine::CTable<::NRadEngine::SRealAnimatorUpdate> *);
    void TerminateRealAnimator(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int);
    ::NRadEngine::CTransfQ Joint(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQ Joint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CTransfQS JointTransfQS(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQS JointTransfQS(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    void SetJoint(::NRadEngine::SCompactPoolHandle, unsigned int, ::NRadEngine::CTransfQ);
    void SetJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CTransfQ);
    void SetJointAndChildren(::NRadEngine::SCompactPoolHandle, unsigned int, ::NRadEngine::CTransfQ);
    void SetJointAndChildren(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CTransfQ);
    unsigned int JointIndex(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 JointName(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int SimpleRealIndex(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 SimpleRealNode(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CSymbol64 SimpleRealAttribute(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    float SimpleReal(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    float SimpleReal(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    void RegisterBlender(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CBlender *);
    void UnregisterBlender(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    ::NRadEngine::CBlender * FindBlender(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    unsigned int BlenderExists(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CAnimTrigger * FindAnimTrigger(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    unsigned __int64 FindAllAnimTriggers(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::SAnimTrigger *> &, ::NRadEngine::CSymbol64);
    const ::NRadEngine::CAnimSampleMask * EarlyUpdateMask(::NRadEngine::SCompactPoolHandle) const;
    void SetEarlyUpdateJoint(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, unsigned int, unsigned int);
    void SetEarlyUpdateReal(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EAnimChannelUsage, unsigned int, unsigned int);
    void SetUpdateDeltaTransform(::NRadEngine::SCompactPoolHandle, unsigned int);
    ::NRadEngine::CAnimTree * SetIKChain(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CAnimTreeTarget *);
    ::NRadEngine::CAnimationFeature * Feature(::NRadEngine::SCompactPoolHandle);
    const ::NRadEngine::CTransfQ & AnimationDelta(::NRadEngine::SCompactPoolHandle) const;
    void ClearAnimDelta(::NRadEngine::SCompactPoolHandle);
    void SetRootNode(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    ::NRadEngine::CAnimTree * RootTree(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CRootEvaluator * RootEvaluator(::NRadEngine::SCompactPoolHandle) const;
    virtual void SetLayerPaused(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int);
    virtual void SetLayerPaused(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    float GetLayerProgress(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CSkeletonData & Skeleton(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CAnimPose & CurrentPose(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CAnimPose & WritableCurrentPose(::NRadEngine::SCompactPoolHandle);
    void SetAnimPoseDirty(::NRadEngine::SCompactPoolHandle);
    void SetIKPoseDirty(::NRadEngine::SCompactPoolHandle);
    virtual float LayerBlend(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    virtual float LayerBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    virtual void SetLayerBlend(::NRadEngine::SCompactPoolHandle, unsigned __int64, float);
    virtual void SetLayerBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float);
    virtual void ClearLayer(::NRadEngine::SCompactPoolHandle, unsigned __int64, float, float, float);
    virtual void ClearLayer(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float, float, float);
    unsigned int HasChannelID(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    float BlenderValue(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    void SetBlenderValue(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    virtual CFuture<CAnimTree *> DeferredPlayAnimation(SCompactPoolHandle component, SPlayAnimSpec value, CSymbol64 value2, CAnimTreeTarget * value3)
    {
        return CDeferredMethodQueue::SFunctor4<CAnimTree *,CAnimationCS,SCompactPoolHandle,SPlayAnimSpec,CSymbol64,CAnimTreeTarget *>::QueueMethod(__MethodQueue(), this, &CAnimationCS::PlayAnimation, component, value, value2, value3);
    }
    virtual CFuture<CAnimTree *> DeferredPlayAnimation(SCompactPoolHandle component, SPlayAnimSpec value, CSymbol64 value2, CAnimTreeTarget *value3, CFixedTable<CSymbol64, 4> value4) {
        return CDeferredMethodQueue::SFunctor5<CAnimTree *, CAnimationCS, SCompactPoolHandle, SPlayAnimSpec, CSymbol64, CAnimTreeTarget *, CFixedTable<CSymbol64, 4>>::QueueMethod(__MethodQueue(), this, &CAnimationCS::PlayAnimation, component, value, value2, value3, value4);
    }
    void DeferredKillAnimationRoot(SCompactPoolHandle h) {
        CDeferredMethodQueue::SFunctor1<void, CAnimationCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CAnimationCS::KillAnimationRoot, h);
    }
    void DeferredCondemnAnimTreeHandle(SCompactPoolHandle handle, CAnimTreeHandle::SKey key) {
        CDeferredMethodQueue::SFunctor2<void, CAnimationCS, SCompactPoolHandle, CAnimTreeHandle::SKey>::QueueMethod(__MethodQueue(), this, &CAnimationCS::CondemnAnimTreeHandle, handle, key);
    }
    void DeferredRestoreAnimTreeHandle(SCompactPoolHandle a1, CAnimTreeHandle *a2) { CDeferredMethodQueue::SFunctor2<void, CAnimationCS, SCompactPoolHandle, CAnimTreeHandle *>::QueueMethod(__MethodQueue(), this, &CAnimationCS::RestoreAnimTreeHandle, a1, a2); }
    void DeferredSetJoint(SCompactPoolHandle component, CSymbol64 joint, CTransfQ transform) { CDeferredMethodQueue::SFunctor3<void, CAnimationCS, SCompactPoolHandle, CSymbol64, CTransfQ>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetJoint, component, joint, transform); }
    void DeferredSetJoint(SCompactPoolHandle component, unsigned int name, CTransfQ transform) {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,unsigned int,CTransfQ>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetJoint, component, name, transform);
    }
    void DeferredSetJointAndChildren(SCompactPoolHandle component, CSymbol64 joint, CTransfQ transform) {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,CSymbol64,CTransfQ>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetJointAndChildren, component, joint, transform);
    }
    void DeferredSetJointAndChildren(::NRadEngine::SCompactPoolHandle, unsigned int, ::NRadEngine::CTransfQ);
    void DeferredRegisterBlender(SCompactPoolHandle component, CSymbol64 name, CBlender * blender) {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,CSymbol64,CBlender *>::QueueMethod(__MethodQueue(), this, &CAnimationCS::RegisterBlender, component, name, blender);
    }
    void DeferredUnregisterBlender(SCompactPoolHandle h, CSymbol64 name) {
        CDeferredMethodQueue::SFunctor2<void, CAnimationCS, SCompactPoolHandle, CSymbol64>::QueueMethod(__MethodQueue(), this, &CAnimationCS::UnregisterBlender, h, name);
    }
    void DeferredSetEarlyUpdateJoint(SCompactPoolHandle h, unsigned int joint, unsigned int t, unsigned int r, unsigned int s) {
        CDeferredMethodQueue::SFunctor5<void, CAnimationCS, SCompactPoolHandle, unsigned int, unsigned int, unsigned int, unsigned int>::QueueMethod(
            __MethodQueue(), this, &CAnimationCS::SetEarlyUpdateJoint, h, joint, t, r, s);
    }
    void DeferredSetEarlyUpdateReal(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EAnimChannelUsage, unsigned int, unsigned int);
    void DeferredClearAnimDelta(::NRadEngine::SCompactPoolHandle);
    virtual void DeferredSetLayerPaused(SCompactPoolHandle component, CSymbol64 value, unsigned int value2)
    {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,CSymbol64,unsigned int>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetLayerPaused, component, value, value2);
    }
    virtual void DeferredSetLayerPaused(SCompactPoolHandle component, unsigned __int64 value, unsigned int value2)
    {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,unsigned __int64,unsigned int>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetLayerPaused, component, value, value2);
    }
    virtual void DeferredSetLayerBlend(SCompactPoolHandle component, unsigned __int64 value, float value2)
    {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,unsigned __int64,float>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetLayerBlend, component, value, value2);
    }
    virtual void DeferredSetLayerBlend(SCompactPoolHandle component, CSymbol64 value, float value2)
    {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,CSymbol64,float>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetLayerBlend, component, value, value2);
    }
    virtual void DeferredClearLayer(SCompactPoolHandle component, unsigned __int64 value, float value2, float value3, float value4)
    {
        CDeferredMethodQueue::SFunctor5<void,CAnimationCS,SCompactPoolHandle,unsigned __int64,float,float,float>::QueueMethod(__MethodQueue(), this, &CAnimationCS::ClearLayer, component, value, value2, value3, value4);
    }
    virtual void DeferredClearLayer(SCompactPoolHandle component, CSymbol64 value, float value2, float value3, float value4)
    {
        CDeferredMethodQueue::SFunctor5<void,CAnimationCS,SCompactPoolHandle,CSymbol64,float,float,float>::QueueMethod(__MethodQueue(), this, &CAnimationCS::ClearLayer, component, value, value2, value3, value4);
    }
    void DeferredSetBlenderValue(SCompactPoolHandle h, CSymbol64 name, float val) {
        CDeferredMethodQueue::SFunctor3<void,CAnimationCS,SCompactPoolHandle,CSymbol64,float>::QueueMethod(__MethodQueue(), this, &CAnimationCS::SetBlenderValue, h, name, val);
    }
};
}
static_assert(sizeof(::NRadEngine::CAnimationCS) == 416, "sizeof NRadEngine::CAnimationCS");
static_assert(offsetof(::NRadEngine::CAnimationCS, data) == 168, "offsetof NRadEngine::CAnimationCS::data");
static_assert(offsetof(::NRadEngine::CAnimationCS, properties) == 176, "offsetof NRadEngine::CAnimationCS::properties");
static_assert(offsetof(::NRadEngine::CAnimationCS, components) == 184, "offsetof NRadEngine::CAnimationCS::components");
static_assert(offsetof(::NRadEngine::CAnimationCS, animtreehandlepool) == 296, "offsetof NRadEngine::CAnimationCS::animtreehandlepool");
union NRadEngine::CAnimationCS::TUpdateItr {
public:
    struct {
    public:
        unsigned int csitr;
        unsigned int ciitr;
    } itr;
    unsigned __int64 val;
};
static_assert(sizeof(::NRadEngine::CAnimationCS::TUpdateItr) == 8, "sizeof NRadEngine::CAnimationCS::TUpdateItr");
struct NRadEngine::CAnimationCS::MT : public ::NRadEngine::CAnimationCS {
public:
};
static_assert(sizeof(::NRadEngine::CAnimationCS::MT) == 416, "sizeof NRadEngine::CAnimationCS::MT");
namespace NRadEngine { extern const unsigned __int64 kMaxAnimTreeCount; }

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SAnimationCD::SBlenderData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(defaultvalue);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
}
namespace NRadEngine {
inline SAnimationCD::SRuntimeData::SRuntimeData() : useanimdelta(0) {}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SAnimationCD::SRuntimeData::Inspect(I &inspector) {
    RAD_INSPECT(useanimdelta);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
}
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void SAnimationCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine {
inline CSymbol64 SAnimationCD::SProperties::ComponentType() { return RAD_SYM("ncaAnimation"); }
inline CAnimationCS *CAnimationCS::GetST() { return GetSTInternal<CAnimationCS>(); }
inline unsigned int CAnimationCS::GlobalGetST(CTable<CAnimationCS *> &systems) { return GlobalGetSTInternal(systems); }
}

namespace NRadEngine {
inline void CAnimationCS::SetUpdateDeltaTransform(SCompactPoolHandle component, unsigned int update) { components.Get(component).flags.SetTo(0x4, update); }
}

#include "engine/libs/animation/canimsamplemask.h"
namespace NRadEngine {
inline const CAnimSampleMask *CAnimationCS::EarlyUpdateMask(SCompactPoolHandle h) const {
    SAnimationCI &ci = components.Get(h);
    return ci.earlyupdatemask->Enabled() ? ci.earlyupdatemask : 0;
}
}

namespace NRadEngine {
}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/ctransf.h"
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
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
inline unsigned int CAnimationCS::BlenderExists(SCompactPoolHandle component, CSymbol64 name) const { return FindBlender(component, name) != nullptr; }
}
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "animation/blenderutils.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SAnimationCD::SProperties::DefaultName() { return ::NRadEngine::SAnimationCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
