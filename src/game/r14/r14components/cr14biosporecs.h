#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cpriorityq.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/resource/cassetname.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14BioSporeSpawnerCS; }}
namespace NRadEngine { class CSimpleFullBodyCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CInstanceModelCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14BioSporeCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationShieldsCS; }}
namespace NRadEngine { class CSoundCS; }
namespace NRadEngine { namespace NRadGame { struct SSporeUpdateContext; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14BioSporeCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { namespace NRadGame {
struct SR14BioSporeCD : public ::NRadEngine::SncaComponentData {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BioSporeCD) == 1, "sizeof NRadEngine::NRadGame::SR14BioSporeCD");
struct NRadEngine::NRadGame::SR14BioSporeCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName modelasset;
    ::NRadEngine::CAssetName deathpfx;
    ::NRadEngine::CSymbol64 eventcutter;
    float bodyradius;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(modelasset);
        RAD_INSPECT(deathpfx);
        RAD_INSPECT(eventcutter);
        RAD_INSPECT(bodyradius);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14BioSporeCD::SProperties) == 64, "sizeof NRadEngine::NRadGame::SR14BioSporeCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCD::SProperties, modelasset) == 32, "offsetof NRadEngine::NRadGame::SR14BioSporeCD::SProperties::modelasset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCD::SProperties, deathpfx) == 40, "offsetof NRadEngine::NRadGame::SR14BioSporeCD::SProperties::deathpfx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCD::SProperties, eventcutter) == 48, "offsetof NRadEngine::NRadGame::SR14BioSporeCD::SProperties::eventcutter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCD::SProperties, bodyradius) == 56, "offsetof NRadEngine::NRadGame::SR14BioSporeCD::SProperties::bodyradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCD::SProperties, pad_) == 60, "offsetof NRadEngine::NRadGame::SR14BioSporeCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14BioSporeCI {
public:
    unsigned __int64 dataidx;
    float timetolive = 0.0f;
    unsigned int condemned = 0;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14BioSporeSpawnerCS> hspawner;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CSimpleFullBodyCS> hbody;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> hxf;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInstanceModelCS> hinstancemodel;
    float damage = 0.0f;
    float radius;
    unsigned int usesimplemovement;
    float timetodest;
    ::NRadEngine::C3Vector velocity;
    ::NRadEngine::C3Vector angularvelocity;
    ::NRadEngine::C3Vector destpos;
    ::NRadEngine::C3Vector destvel;
    float blendamt;
    float playerdistsqd;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BioSporeCI) == 184, "sizeof NRadEngine::NRadGame::SR14BioSporeCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, timetolive) == 8, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::timetolive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, condemned) == 12, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::condemned");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, hspawner) == 16, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::hspawner");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, hbody) == 64, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::hbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, hxf) == 80, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::hxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, hinstancemodel) == 96, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::hinstancemodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, damage) == 112, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::damage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, radius) == 116, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::radius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, usesimplemovement) == 120, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::usesimplemovement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, timetodest) == 124, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::timetodest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, velocity) == 128, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::velocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, angularvelocity) == 140, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::angularvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, destpos) == 152, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::destpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, destvel) == 164, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::destvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, blendamt) == 176, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::blendamt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeCI, playerdistsqd) == 180, "offsetof NRadEngine::NRadGame::SR14BioSporeCI::playerdistsqd");
namespace NRadEngine { namespace NRadGame {
class CR14BioSporeCS : public ::NRadEngine::CComponentSystem {
public:
    enum ER14SporeDeathMethod : int { eDeathByExpiration = 0, eDeathBySplat = 1, eDeathByTouch = 2, eDeathByCutter = 3, eDeathMethodCount = 4 };
    struct MT;
    struct SUpdateRecord {
    public:
        enum EUpdateType : int { eEndSimple = 0, eBeginSimple = 1, eUpdateSimple = 2 };
        ::NRadEngine::SCompactPoolHandle hpool;
        ::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord::EUpdateType type;
        ::NRadEngine::C3Vector position;
        ::NRadEngine::C3Vector velocity;
        ::NRadEngine::C3Vector angularvelocity;
        ::NRadEngine::SPad<4> pad;
    };
    struct SKillEntry {
    public:
        ::NRadEngine::SCompactPoolHandle handle;
        float remaining;
        SKillEntry(::NRadEngine::SCompactPoolHandle, float);
        static unsigned int HasHigherPriority(const ::NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry &, const ::NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry &);
    };
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BioSporeCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14BioSporeCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSimpleQueue<::NRadEngine::CParticleEffectNodeHandle> effects;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord> simpleupdates;
    ::NRadEngine::CPriorityQ<::NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry,::NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry> killqueue;
    unsigned __int64 collcallback;
    unsigned int condemnedspores;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RadiationShieldsCS> hplayershields;
    ::NRadEngine::CComponentHandle<::NRadEngine::CSoundCS> hsound;
    ::NRadEngine::NRadGame::SSporeUpdateContext * context;
protected:
    int InitBioSporeCI(::NRadEngine::NRadGame::SR14BioSporeCI &, const ::NRadEngine::NRadGame::SR14BioSporeCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    unsigned int ResolveCollisionComponents(const ::NRadEngine::CPhBody *, ::NRadEngine::CComponentHandle<::NRadEngine::CSimpleFullBodyCS> &, ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, ::NRadEngine::SCompactPoolHandle &);
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    void BeginSimpleMovement(::NRadEngine::NRadGame::SR14BioSporeCI &);
    void EndSimpleMovement(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord &, ::NRadEngine::NRadGame::SR14BioSporeCI &);
    void SetupSimpleMovement(::NRadEngine::NRadGame::SR14BioSporeCI &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void UpdateSimpleMovement();
    void UpdatePlayerDamage();
    void UpdateMovementMode();
    void ExclusiveUpdateCondemnedSpores();
    void SubmitDeferredCalls();
    void DeferredSubmitDeferredCalls() {
        CDeferredMethodQueue::SFunctor0<void, CR14BioSporeCS>::QueueMethod(__MethodQueue(), this, &CR14BioSporeCS::SubmitDeferredCalls);
    }
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14BioSporeCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BioSporeCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14BioSporeCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14BioSporeCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BioSporeCS::MT *> &);
    ::NRadEngine::NRadGame::CR14BioSporeCS * GetST();
    const ::NRadEngine::NRadGame::CR14BioSporeCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BioSporeCS *> &);
    ::NRadEngine::NRadGame::CR14BioSporeCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14BioSporeCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14BioSporeCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BioSporeCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BioSporeCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14BioSporeCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14BioSporeCD>(*(CTableXT<SR14BioSporeCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14BioSporeCD>(*(CTableXT<SR14BioSporeCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BioSporeCD::SProperties> *a0) { datatable = a0; }
    CR14BioSporeCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14BioSporeCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void SetSpawner(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14BioSporeSpawnerCS> &);
    float BodyRadius(::NRadEngine::SCompactPoolHandle) const;
    void DestroyOldest(unsigned __int64);
    void DestroyBioSpore(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14BioSporeCS::ER14SporeDeathMethod, unsigned int);
    void DeferredDestroyBioSpore(SCompactPoolHandle a1, CR14BioSporeCS::ER14SporeDeathMethod a2, unsigned int a3) { CDeferredMethodQueue::SFunctor3<void, CR14BioSporeCS, SCompactPoolHandle, CR14BioSporeCS::ER14SporeDeathMethod, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14BioSporeCS::DestroyBioSpore, a1, a2, a3); }
    void SetLocalVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void DeferredSetLocalVelocity(SCompactPoolHandle hpool, C3Vector vel_) {
        CDeferredMethodQueue::SFunctor2<void,CR14BioSporeCS,SCompactPoolHandle,C3Vector>::QueueMethod(__MethodQueue(), this, &CR14BioSporeCS::SetLocalVelocity, hpool, vel_);
    }
    void SetLocalAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, float);
    void DeferredSetLocalAngularVelocity(SCompactPoolHandle hpool, C3Vector axis, float mag) {
        CDeferredMethodQueue::SFunctor3<void,CR14BioSporeCS,SCompactPoolHandle,C3Vector,float>::QueueMethod(__MethodQueue(), this, &CR14BioSporeCS::SetLocalAngularVelocity, hpool, axis, mag);
    }
    static void GlobalEnableRegion(::NRadEngine::CncaGameSpace::MT *, const ::NRadEngine::COBB &, unsigned int);
    void EnableRegion(::NRadEngine::COBB, unsigned int);
    void DeferredEnableRegion(COBB a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14BioSporeCS, COBB, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14BioSporeCS::EnableRegion, a0, a1);
    }
    void SetDamage(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSetDamage(SCompactPoolHandle h, float v) {
        CDeferredMethodQueue::SFunctor2<void,CR14BioSporeCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CR14BioSporeCS::SetDamage, h, v);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeCS) == 608, "sizeof NRadEngine::NRadGame::CR14BioSporeCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, effects) == 288, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::effects");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, simpleupdates) == 328, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::simpleupdates");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, killqueue) == 384, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::killqueue");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, collcallback) == 440, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, condemnedspores) == 448, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::condemnedspores");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, pad_) == 452, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, hplayernav) == 456, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, hplayershields) == 504, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::hplayershields");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, hsound) == 552, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::hsound");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS, context) == 600, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::context");
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry) == 8, "sizeof NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry, handle) == 0, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry::handle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry, remaining) == 4, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SKillEntry::remaining");
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord) == 48, "sizeof NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord, hpool) == 0, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord::hpool");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord, type) == 4, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord::type");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord, position) == 8, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord::position");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord, velocity) == 20, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord::velocity");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord, angularvelocity) == 32, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord::angularvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord, pad) == 44, "offsetof NRadEngine::NRadGame::CR14BioSporeCS::SUpdateRecord::pad");
struct NRadEngine::NRadGame::CR14BioSporeCS::MT : public ::NRadEngine::NRadGame::CR14BioSporeCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeCS::MT) == 608, "sizeof NRadEngine::NRadGame::CR14BioSporeCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/numerics/cobb.h"
namespace NRadEngine { namespace NRadGame {
inline CR14BioSporeCS::SKillEntry::SKillEntry(SCompactPoolHandle handle_, float remaining_) : handle(handle_), remaining(remaining_) {}
inline unsigned int CR14BioSporeCS::SKillEntry::HasHigherPriority(const SKillEntry &a, const SKillEntry &b) {
    if (a.remaining == -1.0f && b.remaining == -1.0f)
        return SCompactPoolHandle::Compare(a.handle, b.handle) < 0;
    else
        return a.remaining <= b.remaining;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14BioSporeCD::SProperties::SProperties() {}
}}

namespace NRadEngine { inline float NRadGame::CR14BioSporeCS::BodyRadius(SCompactPoolHandle handle) const { return (*datatable)[components.Get(handle).dataidx].bodyradius; } }

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14BioSporeCS::~CR14BioSporeCS() {}
} }

#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/components/csoundcs.h"
namespace NRadEngine { namespace NRadGame {
inline CR14BioSporeCS::CR14BioSporeCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), killqueue(CMemParmsT<unsigned __int64>(0x20, 0x20, CMemoryContext::CurrentPtr())), collcallback((unsigned __int64)-1),
      pad_(0), context(nullptr)
{
    collcallback = (unsigned __int64)-1;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinstancemodelcs.h"
#include "components/csimplefullbodycs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14BioSporeCD::SProperties::ComponentType() { return RAD_SYM("R14BioSpore"); }

inline void ::NRadEngine::NRadGame::CR14BioSporeCS::SetDamage(::NRadEngine::SCompactPoolHandle h, float v) { components.Get(h).damage = v; }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
