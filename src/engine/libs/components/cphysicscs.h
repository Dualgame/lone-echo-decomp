#pragma once
#include <functional>

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine { class CPhysicsFeature; }
namespace NRadEngine { class CPhysicsResourceInstance; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SPhysicsCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { class CGMaterialFX; }
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhSkeleton; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
struct SPhysicsCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SPhysicsCD) == 1, "sizeof NRadEngine::SPhysicsCD");
struct NRadEngine::SPhysicsCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int useinstancemodel = 0;
    ::NRadEngine::SPad<4> padding;
    unsigned int NeverPullFromPhysics() const;
    unsigned int NoWarpDuringTranslate() const;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SPhysicsCD::SProperties) == 40, "sizeof NRadEngine::SPhysicsCD::SProperties");
static_assert(offsetof(::NRadEngine::SPhysicsCD::SProperties, useinstancemodel) == 32, "offsetof NRadEngine::SPhysicsCD::SProperties::useinstancemodel");
static_assert(offsetof(::NRadEngine::SPhysicsCD::SProperties, padding) == 36, "offsetof NRadEngine::SPhysicsCD::SProperties::padding");
namespace NRadEngine {
struct SPhysicsCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::C3Vector inheritedvelocity;
    unsigned short integrationdisabled;
    unsigned char isactive = 0;
    ::NRadEngine::SPad<1> pad;
    unsigned __int64 warpedonframe;
    ::NRadEngine::CPhysicsNode * physnode;
    ::NRadEngine::CPhysicsFeature * physfeature;
    ::NRadEngine::CPhysicsResourceInstance *physresource = nullptr;
    ::NRadEngine::CPhTarget primarybody;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SPhysicsCI) == 80, "sizeof NRadEngine::SPhysicsCI");
static_assert(offsetof(::NRadEngine::SPhysicsCI, dataidx) == 0, "offsetof NRadEngine::SPhysicsCI::dataidx");
static_assert(offsetof(::NRadEngine::SPhysicsCI, inheritedvelocity) == 8, "offsetof NRadEngine::SPhysicsCI::inheritedvelocity");
static_assert(offsetof(::NRadEngine::SPhysicsCI, integrationdisabled) == 20, "offsetof NRadEngine::SPhysicsCI::integrationdisabled");
static_assert(offsetof(::NRadEngine::SPhysicsCI, isactive) == 22, "offsetof NRadEngine::SPhysicsCI::isactive");
static_assert(offsetof(::NRadEngine::SPhysicsCI, pad) == 23, "offsetof NRadEngine::SPhysicsCI::pad");
static_assert(offsetof(::NRadEngine::SPhysicsCI, warpedonframe) == 24, "offsetof NRadEngine::SPhysicsCI::warpedonframe");
static_assert(offsetof(::NRadEngine::SPhysicsCI, physnode) == 32, "offsetof NRadEngine::SPhysicsCI::physnode");
static_assert(offsetof(::NRadEngine::SPhysicsCI, physfeature) == 40, "offsetof NRadEngine::SPhysicsCI::physfeature");
static_assert(offsetof(::NRadEngine::SPhysicsCI, physresource) == 48, "offsetof NRadEngine::SPhysicsCI::physresource");
static_assert(offsetof(::NRadEngine::SPhysicsCI, primarybody) == 56, "offsetof NRadEngine::SPhysicsCI::primarybody");
namespace NRadEngine {
class CPhysicsCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SEnableCollisionOpts {
    public:
        unsigned char enable : 1;
        unsigned char allbodies : 1;
        unsigned char affectstatics : 1;
        unsigned char affectdynamics : 1;
        unsigned char affectqueries : 1;
        unsigned char warp : 1;
        unsigned char unused : 2;
        SEnableCollisionOpts(unsigned int = 0);
    };
    const ::NRadEngine::CTableXT<::NRadEngine::SPhysicsCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SPhysicsCI,::NRadEngine::SComponentID> components;
    unsigned int warpinginplace;
    unsigned short warpidx;
    ::NRadEngine::SPad<2> pad_;
    ::NRadEngine::CTable<unsigned short> skeletonstoupdate;
protected:
    int InitPhysicsCI(::NRadEngine::SPhysicsCI &, const ::NRadEngine::SPhysicsCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    void SetBodyContexts(::NRadEngine::SCompactPoolHandle);
    void ClearBodyContexts(::NRadEngine::SCompactPoolHandle);
    static unsigned int IsClothBody(const ::NRadEngine::CPhBody *);
public:
    unsigned int IsClothBody(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
protected:
    unsigned int EnableCollision(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CPhBody &, const ::NRadEngine::CPhysicsCS::SEnableCollisionOpts &);
public:
    void EnableCollision(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CPhysicsCS::SEnableCollisionOpts, ::NRadEngine::CSymbol64);
protected:
    void EnableIntegration_(::NRadEngine::SPhysicsCI &, unsigned int);
    void DisablePrimaryCandidates(::NRadEngine::SPhysicsCI &);
public:
    static CSymbol64 Category_() { return CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SPhysicsCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CPhysicsCS::Category_() && a1 == ::NRadEngine::CPhysicsCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CPhysicsCS::MT *> &);
    ::NRadEngine::CPhysicsCS * GetST();
    const ::NRadEngine::CPhysicsCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CPhysicsCS *> &);
    ::NRadEngine::CPhysicsCS * UnsafeGetST();
    const ::NRadEngine::CPhysicsCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SPhysicsCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SPhysicsCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SPhysicsCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SPhysicsCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SPhysicsCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SPhysicsCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SPhysicsCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SPhysicsCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SPhysicsCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SPhysicsCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SPhysicsCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SPhysicsCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SPhysicsCD>(*(CTableXT<SPhysicsCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SPhysicsCD>(*(CTableXT<SPhysicsCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SPhysicsCD::SProperties> *a0) { datatable = a0; }
    CPhysicsCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CPhysicsCS();
    virtual int Initialize();
    int InitializeBodyTransform();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void BindFeature(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CPhysicsNode *, ::NRadEngine::CPhysicsFeature *);
    const ::NRadEngine::SPhysicsCD::SProperties & Data(unsigned __int64) const;
    void UpdatePhysicsPosesMT(unsigned int, unsigned int);
    void UpdatePhysics();
    void ExclusiveUpdateWarpInPlace();
    static ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> ComponentFromBody(const ::NRadEngine::CPhBody *);
    static ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> LocalComponentFromBody(const ::NRadEngine::CPhBody *);
    static ::NRadEngine::SActorGUID ActorFromBody(const ::NRadEngine::CPhBody *);
    ::NRadEngine::CSymbol64 ActorName(::NRadEngine::SCompactPoolHandle) const;
    static const ::NRadEngine::CGMaterialFX * MaterialFXFromBody(const ::NRadEngine::CPhBody *, const ::NRadEngine::CPhSamplePoint *);
    unsigned int ShouldPullFromPhysics(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LocalVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LocalAngularVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector InheritedLocalVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector WorldVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector WorldAngularVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSphere LocalBoundingSphere(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSphere WorldBoundingSphere(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CBox LocalBoundingBox(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CBox WorldBoundingBox(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CPhysicsFeature * Feature(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::CPhTarget PrimaryBody(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CPhTarget PrimaryBody_(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> * Bodies(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> * Bodies_(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CPhTarget FindBody(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    float Priority(::NRadEngine::SCompactPoolHandle) const;
    float Mass(::NRadEngine::SCompactPoolHandle) const;
    float InverseMass(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IntegrationEnabled(::NRadEngine::SCompactPoolHandle) const;
    unsigned short IntegrationDisabledCount(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UsePhysicsBounds(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Static(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Dynamic(::NRadEngine::SCompactPoolHandle) const;
    unsigned int StaticOnInit(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CPhSkeleton * Skeleton(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    const ::NRadEngine::CPhSkeleton * Skeleton(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    unsigned int Collides(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int BodyTypeExclusionFlags(::NRadEngine::SCompactPoolHandle) const;
    void SetLocalVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetLocalAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetLocalAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, float);
    void SetInheritedLocalVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void ClearVelocity(::NRadEngine::SCompactPoolHandle);
    void SetWorldVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetWorldAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetWorldAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, float);
    void SetPrimaryBody(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, std::function<void()>);
    void SetStaticMode(::NRadEngine::SCompactPoolHandle);
    void SetDynamicMode(::NRadEngine::SCompactPoolHandle);
    void SetPriority(::NRadEngine::SCompactPoolHandle, float);
    void SetLocallyActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetCollides(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void SetBodyType(::NRadEngine::SCompactPoolHandle, unsigned int);
    void ClearBodyType(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetBodyTypeExclusionFlags(::NRadEngine::SCompactPoolHandle, unsigned int);
    void EnableIntegration(::NRadEngine::SCompactPoolHandle, unsigned int);
    void ForceIntegration(::NRadEngine::SCompactPoolHandle, unsigned int);
    void EnableAllSkeletons(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetVisibleToQueries(::NRadEngine::SCompactPoolHandle, unsigned int);
    void ApplyRigidImpulse(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    void AddCollisionExclusionRecord(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>, unsigned int, float);
    void RemoveCollisionExclusionRecord(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>);
    void SetForceWarp(::NRadEngine::SCompactPoolHandle, unsigned int);
    void WarpPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, unsigned int);
    void WarpAllPhysics(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, unsigned int);
    void WarpAllPhysics(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CTransfQ, unsigned int);
    void WarpInPlace(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned __int64 WarpedOnFrame(::NRadEngine::SCompactPoolHandle) const;
    unsigned int WarpPending() const;
    static unsigned int AnyWarpPending(::NRadEngine::CncaGameSpace::MT *);
    virtual void Translate(const ::NRadEngine::C3Vector &);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void WakeDescendants(::NRadEngine::SCompactPoolHandle);
    unsigned int PullsFromPhysics(::NRadEngine::SCompactPoolHandle) const;
    void SetPullsFromPhysics(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetPullsFromPhysics(SCompactPoolHandle handle, unsigned int pulls) {
        CDeferredMethodQueue::SFunctor2<void,CPhysicsCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetPullsFromPhysics, handle, pulls);
    }
    void DeferredSetLocalVelocity(SCompactPoolHandle h, C3Vector vel) {
        CDeferredMethodQueue::SFunctor2<void, CPhysicsCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetLocalVelocity, h, vel);
    }
    void DeferredSetLocalAngularVelocity(SCompactPoolHandle a0, C3Vector a1) {
        CDeferredMethodQueue::SFunctor2<void, CPhysicsCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetLocalAngularVelocity, a0, a1);
    }
    void DeferredSetLocalAngularVelocity(SCompactPoolHandle h, C3Vector velocity, float strength) {
        CDeferredMethodQueue::SFunctor3<void, CPhysicsCS, SCompactPoolHandle, C3Vector, float>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetLocalAngularVelocity, h, velocity, strength);
    }
    void DeferredSetInheritedLocalVelocity(SCompactPoolHandle h, C3Vector vel) {
        CDeferredMethodQueue::SFunctor2<void, CPhysicsCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetInheritedLocalVelocity, h, vel);
    }
    void DeferredSetWorldVelocity(SCompactPoolHandle h, C3Vector velocity)
    {
        CDeferredMethodQueue::SFunctor2<void, CPhysicsCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetWorldVelocity, h, velocity);
    }
    void DeferredSetWorldAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void DeferredSetWorldAngularVelocity(SCompactPoolHandle a0, C3Vector a1, float a2) {
        CDeferredMethodQueue::SFunctor3<void, CPhysicsCS, SCompactPoolHandle, C3Vector, float>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetWorldAngularVelocity, a0, a1, a2);
    }
    void DeferredSetStaticMode(SCompactPoolHandle handle) {
        CDeferredMethodQueue::SFunctor1<void,CPhysicsCS,SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetStaticMode, handle);
    }
    void DeferredSetDynamicMode(SCompactPoolHandle handle) {
        CDeferredMethodQueue::SFunctor1<void,CPhysicsCS,SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetDynamicMode, handle);
    }
    void DeferredSetPriority(SCompactPoolHandle component, float priority) {
        CDeferredMethodQueue::SFunctor2<void,CPhysicsCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetPriority, component, priority);
    }
    void DeferredSetLocallyActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetCollides(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void DeferredSetBodyType(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredClearBodyType(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetBodyTypeExclusionFlags(SCompactPoolHandle hcomp, unsigned int mask) {
        CDeferredMethodQueue::SFunctor2<void,CPhysicsCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetBodyTypeExclusionFlags, hcomp, mask);
    }
    void DeferredEnableIntegration(SCompactPoolHandle h, unsigned int enable) {
        CDeferredMethodQueue::SFunctor2<void, CPhysicsCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::EnableIntegration, h, enable);
    }
    void DeferredEnableCollision(SCompactPoolHandle h, SEnableCollisionOpts opts, CSymbol64 bodyname) {
        CDeferredMethodQueue::SFunctor3<void, CPhysicsCS, SCompactPoolHandle, SEnableCollisionOpts, CSymbol64>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::EnableCollision, h, opts, bodyname);
    }
    void DeferredSetVisibleToQueries(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredApplyRigidImpulse(SCompactPoolHandle handle, C3Vector vector, C3Vector vector2) {
        CDeferredMethodQueue::SFunctor3<void,CPhysicsCS,SCompactPoolHandle,C3Vector,C3Vector>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::ApplyRigidImpulse, handle, vector, vector2);
    }
    void DeferredAddCollisionExclusionRecord(SCompactPoolHandle comp, CComponentHandle<CPhysicsCS> other, unsigned int recoverable, float distance) {
        CDeferredMethodQueue::SFunctor4<void,CPhysicsCS,SCompactPoolHandle,CComponentHandle<CPhysicsCS>,unsigned int,float>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::AddCollisionExclusionRecord, comp, other, recoverable, distance);
    }
    void DeferredRemoveCollisionExclusionRecord(SCompactPoolHandle a1, CComponentHandle<CPhysicsCS> a2) { CDeferredMethodQueue::SFunctor2<void, CPhysicsCS, SCompactPoolHandle, CComponentHandle<CPhysicsCS>>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::RemoveCollisionExclusionRecord, a1, a2); }
    void DeferredSetForceWarp(SCompactPoolHandle h, unsigned int warp) {
        CDeferredMethodQueue::SFunctor2<void, CPhysicsCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetForceWarp, h, warp);
    }
    void DeferredWarpPosition(SCompactPoolHandle h, C3Vector position, unsigned int arg) {
        CDeferredMethodQueue::SFunctor3<void, CPhysicsCS, SCompactPoolHandle, C3Vector, unsigned int>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::WarpPosition, h, position, arg);
    }
    void DeferredWarpAllPhysics(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, unsigned int);
    void DeferredWarpAllPhysics(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CTransfQ, unsigned int);
    void DeferredWarpInPlace(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetPrimaryBody(SCompactPoolHandle a0, CSymbol64 a1, std::function<void()> a2) {
        CDeferredMethodQueue::SFunctor3<void, CPhysicsCS, SCompactPoolHandle, CSymbol64, std::function<void()>>::QueueMethod(__MethodQueue(), this, &CPhysicsCS::SetPrimaryBody, a0, a1, a2);
    }
    void DeferredWakeDescendants(::NRadEngine::SCompactPoolHandle);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CPhysicsCS) == 352, "sizeof NRadEngine::CPhysicsCS");
static_assert(offsetof(::NRadEngine::CPhysicsCS, datatable) == 168, "offsetof NRadEngine::CPhysicsCS::datatable");
static_assert(offsetof(::NRadEngine::CPhysicsCS, components) == 176, "offsetof NRadEngine::CPhysicsCS::components");
static_assert(offsetof(::NRadEngine::CPhysicsCS, warpinginplace) == 288, "offsetof NRadEngine::CPhysicsCS::warpinginplace");
static_assert(offsetof(::NRadEngine::CPhysicsCS, warpidx) == 292, "offsetof NRadEngine::CPhysicsCS::warpidx");
static_assert(offsetof(::NRadEngine::CPhysicsCS, pad_) == 294, "offsetof NRadEngine::CPhysicsCS::pad_");
static_assert(offsetof(::NRadEngine::CPhysicsCS, skeletonstoupdate) == 296, "offsetof NRadEngine::CPhysicsCS::skeletonstoupdate");
static_assert(sizeof(::NRadEngine::CPhysicsCS::SEnableCollisionOpts) == 1, "sizeof NRadEngine::CPhysicsCS::SEnableCollisionOpts");
struct NRadEngine::CPhysicsCS::MT : public ::NRadEngine::CPhysicsCS {
public:
};
static_assert(sizeof(::NRadEngine::CPhysicsCS::MT) == 352, "sizeof NRadEngine::CPhysicsCS::MT");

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
template <class I> int SPhysicsCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(useinstancemodel);
    RAD_INSPECT(padding);
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "NeverPullFromPhysics");
    RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "NoWarpDuringTranslate");
    return 0;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CPhysicsCS::SEnableCollisionOpts::SEnableCollisionOpts(unsigned int enabled) {
    enable = enabled ? 1 : 0;
    allbodies = 1;
    affectstatics = 1;
    affectdynamics = 1;
    affectqueries = 1;
    warp = 1;
}
inline unsigned int CPhysicsCS::WarpPending() const { return warpinginplace; }
inline unsigned int SPhysicsCD::SProperties::NoWarpDuringTranslate() const { return flags.True(4); }
}

namespace NRadEngine { inline CPhysicsCS *CPhysicsCS::GetST() { return GetSTInternal<CPhysicsCS>(); } }

#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
inline CSymbol64 CPhysicsCS::ActorName(SCompactPoolHandle component) const {
    const SPhysicsCI &ci = components.Get(component);
    const SPhysicsCD::SProperties &cd = (*datatable)[ci.dataidx];
    return gamespace->ActorName(cd.lookup.actorid);
}
}

namespace NRadEngine {
inline CPhysicsCS *CPhysicsCS::UnsafeGetST() { return this; }
inline const CPhysicsCS *CPhysicsCS::UnsafeGetST() const { return this; }
}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/containers/ctablext.h"
inline const NRadEngine::SPhysicsCD::SProperties &NRadEngine::CPhysicsCS::Data(unsigned __int64 idx) const { return (*datatable)[idx]; }

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponenthandle.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

inline ::NRadEngine::CSymbol64 NRadEngine::SPhysicsCD::SProperties::ComponentType() { return RAD_SYM("ncaPhysics"); }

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

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SPhysicsCD::SProperties::DefaultName() { return ::NRadEngine::SPhysicsCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
