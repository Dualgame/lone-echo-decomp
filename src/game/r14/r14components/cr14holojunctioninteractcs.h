#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CncaConnection; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14HoloJunctionActor; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14HoloJunctionInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HoloJunctionInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14HoloJunctionInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14HoloJunctionInteractCD");
struct NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::CncaConnection> targetactors;
    ::NRadEngine::CTableXT<::NRadEngine::CncaConnection> cableactors;
    ::NRadEngine::CTableXT<::NRadEngine::CncaConnection> baseactors;
    ::NRadEngine::CncaConnection sphereactor;
    unsigned __int64 defaulttarget;
    SInitData() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData) == 192, "sizeof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData, targetactors) == 0, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData::targetactors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData, cableactors) == 56, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData::cableactors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData, baseactors) == 112, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData::baseactors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData, sphereactor) == 168, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData::sphereactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData, defaulttarget) == 184, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData::defaulttarget");
struct NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    float activateradius;
    float deactivateradius;
    float interactradius;
    float maxzoffset;
    float distancethreshold;
    float ringrotationspeed;
    SRuntimeData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData) == 24, "sizeof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData, activateradius) == 0, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData::activateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData, deactivateradius) == 4, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData::deactivateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData, interactradius) == 8, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData::interactradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData, maxzoffset) == 12, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData::maxzoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData, distancethreshold) == 16, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData::distancethreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData, ringrotationspeed) == 20, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData::ringrotationspeed");
struct NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData initdata;
    ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData runtimedata;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties) == 248, "sizeof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties, initdata) == 32, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties::initdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties, runtimedata) == 224, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties::runtimedata");
struct NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry) {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        SInitData id;
        for (unsigned __int64 i = 0; i < entry.initdata.targetactors.Used(); ++i)
            id.targetactors.Grow(entry.initdata.targetactors[i]);
        for (unsigned __int64 i = 0; i < entry.initdata.cableactors.Used(); ++i)
            id.cableactors.Grow(entry.initdata.cableactors[i]);
        for (unsigned __int64 i = 0; i < entry.initdata.baseactors.Used(); ++i)
            id.baseactors.Grow(entry.initdata.baseactors[i]);
        id.sphereactor = entry.initdata.sphereactor;
        id.defaulttarget = entry.initdata.defaulttarget;
        initdatatable.Grow(id);
        SRuntimeData rd;
        rd.activateradius = entry.runtimedata.activateradius;
        rd.deactivateradius = entry.runtimedata.deactivateradius;
        rd.interactradius = entry.runtimedata.interactradius;
        rd.maxzoffset = entry.runtimedata.maxzoffset;
        rd.distancethreshold = entry.runtimedata.distancethreshold;
        rd.ringrotationspeed = entry.runtimedata.ringrotationspeed;
        runtimedatatable.Grow(rd);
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
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloJunctionActor {
public:
    ::NRadEngine::CTransfQ localinittrans;
    ::NRadEngine::SCompactPoolHandle trans;
    float roll;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloJunctionActor) == 40, "sizeof NRadEngine::NRadGame::SR14HoloJunctionActor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionActor, localinittrans) == 0, "offsetof NRadEngine::NRadGame::SR14HoloJunctionActor::localinittrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionActor, trans) == 32, "offsetof NRadEngine::NRadGame::SR14HoloJunctionActor::trans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionActor, roll) == 36, "offsetof NRadEngine::NRadGame::SR14HoloJunctionActor::roll");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloJunctionInteractCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 curtarget;
    unsigned __int64 activetarget;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloJunctionActor> targets;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloJunctionActor> cables;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloJunctionActor> bases;
    ::NRadEngine::CTransfQ localinittrans;
    ::NRadEngine::CTransfQ initialspheretrans;
    ::NRadEngine::CTransfQ initialspheretransinverse;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle interactoutput;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI) == 304, "sizeof NRadEngine::NRadGame::SR14HoloJunctionInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, curtarget) == 8, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::curtarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, activetarget) == 16, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::activetarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, targets) == 24, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::targets");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, cables) == 80, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::cables");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, bases) == 136, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::bases");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, localinittrans) == 192, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::localinittrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, initialspheretrans) == 224, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::initialspheretrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, initialspheretransinverse) == 256, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::initialspheretransinverse");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, transform) == 288, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, touchinteract) == 292, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, interactoutput) == 296, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI, flags) == 300, "offsetof NRadEngine::NRadGame::SR14HoloJunctionInteractCI::flags");
namespace NRadEngine { namespace NRadGame {
class CR14HoloJunctionInteractCS : public ::NRadEngine::CComponentSystem {
public:
    enum { eHologramActive = 1, eComplete = 2, eWasHeld = 4 };
    struct MT;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    const ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HoloJunctionInteractCI,::NRadEngine::SComponentID> components;
protected:
    void SetHologramActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CalcOutOfRange(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, const ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SRuntimeData &) const;
    void SetActiveTarget(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void Complete(::NRadEngine::SCompactPoolHandle);
    unsigned int ValidCurTarget(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI &) const;
    unsigned int ValidActiveTarget(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI &) const;
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitHoloJunctionInteractCI(::NRadEngine::NRadGame::SR14HoloJunctionInteractCI &, const ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloJunctionInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloJunctionInteractCS *> &);
    ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14HoloJunctionInteractCS, SR14HoloJunctionInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HoloJunctionInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HoloJunctionInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HoloJunctionInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloJunctionInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HoloJunctionInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloJunctionInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HoloJunctionInteractCD, 2>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14HoloJunctionInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloJunctionInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14HoloJunctionInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14HoloJunctionInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloJunctionInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties> *a0) { properties = a0; }
    CR14HoloJunctionInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HoloJunctionInteractCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void Reset(::NRadEngine::SCompactPoolHandle);
    void UpdateAfterPlayer();
    unsigned __int64 NumTargets(::NRadEngine::SCompactPoolHandle) const;
    void DeferredReset(::NRadEngine::SCompactPoolHandle h) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14HoloJunctionInteractCS, ::NRadEngine::SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14HoloJunctionInteractCS::Reset, h);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCS) == 392, "sizeof NRadEngine::NRadGame::CR14HoloJunctionInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCS, playernav) == 168, "offsetof NRadEngine::NRadGame::CR14HoloJunctionInteractCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCS, inputhandle) == 216, "offsetof NRadEngine::NRadGame::CR14HoloJunctionInteractCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCS, data) == 264, "offsetof NRadEngine::NRadGame::CR14HoloJunctionInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCS, properties) == 272, "offsetof NRadEngine::NRadGame::CR14HoloJunctionInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCS, components) == 280, "offsetof NRadEngine::NRadGame::CR14HoloJunctionInteractCS::components");
struct NRadEngine::NRadGame::CR14HoloJunctionInteractCS::MT : public ::NRadEngine::NRadGame::CR14HoloJunctionInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloJunctionInteractCS::MT) == 392, "sizeof NRadEngine::NRadGame::CR14HoloJunctionInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloJunctionInteractCD::SRuntimeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(activateradius);
    RAD_INSPECT(deactivateradius);
    RAD_INSPECT(interactradius);
    RAD_INSPECT(maxzoffset);
    RAD_INSPECT(distancethreshold);
    RAD_INSPECT(ringrotationspeed);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14HoloJunctionInteractCD::SRuntimeData::SRuntimeData() : activateradius(0.0f), deactivateradius(0.0f), interactradius(0.0f), maxzoffset(0.0f), distancethreshold(0.0f), ringrotationspeed(0.0f) {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloJunctionInteractCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT_TABLE(targetactors, "targetactors");
    RAD_INSPECT_TABLE(cableactors, "cableactors");
    RAD_INSPECT_TABLE(baseactors, "baseactors");
    RAD_INSPECT(sphereactor);
    RAD_INSPECT(defaulttarget);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloJunctionInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, initdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, runtimedata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14HoloJunctionInteractCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14HoloJunctionInteractCS::ValidCurTarget(SR14HoloJunctionInteractCI &ci) const { return ci.curtarget < ci.targets.Used(); }
inline unsigned int CR14HoloJunctionInteractCS::ValidActiveTarget(SR14HoloJunctionInteractCI &ci) const { return ci.activetarget < ci.targets.Used(); }
}}

namespace NRadEngine { namespace NRadGame {
inline CR14HoloJunctionInteractCS::CR14HoloJunctionInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), data(nullptr) {}
} }

#include "engine/libs/error/errormacros.h"
#include "engine/libs/components/sncacomponentdata.h"
namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14HoloJunctionInteractCS::NumTargets(SCompactPoolHandle h) const { return components.Get(h).targets.iused; }
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/runtime/data/cncaconnection.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties::ComponentType() { return RAD_SYM("R14HoloJunctionInteract"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14HoloJunctionInteractCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14HoloJunctionInteractCS::~CR14HoloJunctionInteractCS() {}
}}
