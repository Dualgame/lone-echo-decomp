#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include "game/r14/r14components/sr14graboffset.h"
#include <stddef.h>
namespace NRadEngine { class CncaConnection; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14HoloCPRing; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14HoloControlPanelInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HoloControlPanelInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14HoloControlPanelInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD");
struct NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::CncaConnection> pointactors;
    ::NRadEngine::CTableXT<::NRadEngine::CncaConnection> ringactors;
    ::NRadEngine::CncaConnection sphereactor;
    SInitData() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData) == 128, "sizeof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData, pointactors) == 0, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData::pointactors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData, ringactors) == 56, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData::ringactors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData, sphereactor) == 112, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData::sphereactor");
struct NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData {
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
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData) == 24, "sizeof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData, activateradius) == 0, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData::activateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData, deactivateradius) == 4, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData::deactivateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData, interactradius) == 8, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData::interactradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData, maxzoffset) == 12, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData::maxzoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData, distancethreshold) == 16, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData::distancethreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData, ringrotationspeed) == 20, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData::ringrotationspeed");
struct NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData initdata;
    ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData runtimedata;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties) == 184, "sizeof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties, initdata) == 32, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties::initdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties, runtimedata) == 160, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties::runtimedata");
struct NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &properties)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(properties));
        SInitData initdata;
        for (unsigned __int64 i = 0; i < properties.initdata.pointactors.Used(); ++i)
            initdata.pointactors.Grow(properties.initdata.pointactors[i]);
        for (unsigned __int64 i = 0; i < properties.initdata.ringactors.Used(); ++i)
            initdata.ringactors.Grow(properties.initdata.ringactors[i]);
        initdata.sphereactor = properties.initdata.sphereactor;
        initdatatable.Grow(initdata);
        SRuntimeData runtimedata;
        runtimedata.activateradius = properties.runtimedata.activateradius;
        runtimedata.deactivateradius = properties.runtimedata.deactivateradius;
        runtimedata.interactradius = properties.runtimedata.interactradius;
        runtimedata.maxzoffset = properties.runtimedata.maxzoffset;
        runtimedata.distancethreshold = properties.runtimedata.distancethreshold;
        runtimedata.ringrotationspeed = properties.runtimedata.ringrotationspeed;
        runtimedatatable.Grow(runtimedata);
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
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloCPRing {
public:
    ::NRadEngine::SCompactPoolHandle trans;
    float roll;
    ::NRadEngine::SPad<4> pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloCPRing) == 12, "sizeof NRadEngine::NRadGame::SR14HoloCPRing");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloCPRing, trans) == 0, "offsetof NRadEngine::NRadGame::SR14HoloCPRing::trans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloCPRing, roll) == 4, "offsetof NRadEngine::NRadGame::SR14HoloCPRing::roll");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloCPRing, pad_) == 8, "offsetof NRadEngine::NRadGame::SR14HoloCPRing::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloControlPanelInteractCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 lasttouchedpoint;
    unsigned __int64 targetstate;
    ::NRadEngine::CTableXT<::NRadEngine::CTransfQ> localpointtrans;
    ::NRadEngine::CTableXT<::NRadEngine::SCompactPoolHandle> pointtransforms;
    ::NRadEngine::CTable<unsigned __int64> pointindices;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle interactoutput;
    ::NRadEngine::C3Vector initialpos;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloCPRing> rings;
    ::NRadEngine::CTransfQ initialspheretrans;
    ::NRadEngine::CTransfQ initialspheretransinverse;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI) == 408, "sizeof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, lasttouchedpoint) == 8, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::lasttouchedpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, targetstate) == 16, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::targetstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, localpointtrans) == 24, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::localpointtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, pointtransforms) == 80, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::pointtransforms");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, pointindices) == 136, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::pointindices");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, transform) == 192, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, touchinteract) == 196, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, interactoutput) == 200, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, initialpos) == 204, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::initialpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, rings) == 216, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::rings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, initialspheretrans) == 272, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::initialspheretrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, initialspheretransinverse) == 304, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::initialspheretransinverse");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, flags) == 336, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, pad_) == 340, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI, graboffset) == 344, "offsetof NRadEngine::NRadGame::SR14HoloControlPanelInteractCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14HoloControlPanelInteractCS : public ::NRadEngine::CComponentSystem {
public:
    enum { eHologramActive = 1, eComplete = 2, eWasHeld = 4 };
    struct MT;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    const ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI,::NRadEngine::SComponentID> components;
protected:
    void SetHologramActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CalcOutOfRange(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, const ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SRuntimeData &) const;
    void Advance(::NRadEngine::SCompactPoolHandle);
    unsigned int InteractStarted(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI &) const;
    unsigned int InteractComplete(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI &) const;
    void ResetPointIndices(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI &) const;
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitHoloControlPanelInteractCI(::NRadEngine::NRadGame::SR14HoloControlPanelInteractCI &, const ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS *> &);
    ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14HoloControlPanelInteractCS, SR14HoloControlPanelInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HoloControlPanelInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HoloControlPanelInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HoloControlPanelInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloControlPanelInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HoloControlPanelInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloControlPanelInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HoloControlPanelInteractCD, 2>::SaveLoadData(data, s); }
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
        return GetComponentResourceDataT<SR14HoloControlPanelInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloControlPanelInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14HoloControlPanelInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14HoloControlPanelInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloControlPanelInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties> *a0) { properties = a0; }
    CR14HoloControlPanelInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HoloControlPanelInteractCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void Reset(::NRadEngine::SCompactPoolHandle, unsigned int);
    void UpdateAfterPlayer();
    unsigned __int64 Target(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 LastTouchedPoint(::NRadEngine::SCompactPoolHandle) const;
    void DeferredReset(::NRadEngine::SCompactPoolHandle h, unsigned int fliptarget) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor2<void, CR14HoloControlPanelInteractCS, ::NRadEngine::SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14HoloControlPanelInteractCS::Reset, h, fliptarget);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS) == 392, "sizeof NRadEngine::NRadGame::CR14HoloControlPanelInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS, playernav) == 168, "offsetof NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS, inputhandle) == 216, "offsetof NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS, data) == 264, "offsetof NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS, properties) == 272, "offsetof NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS, components) == 280, "offsetof NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::components");
struct NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::MT : public ::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::MT) == 392, "sizeof NRadEngine::NRadGame::CR14HoloControlPanelInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {

namespace NRadGame {

inline CR14HoloControlPanelInteractCS::CR14HoloControlPanelInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), playernav(), inputhandle(), data(nullptr), components() {}

}
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloControlPanelInteractCD::SRuntimeData::Inspect(I &inspector) {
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
inline SR14HoloControlPanelInteractCD::SRuntimeData::SRuntimeData() : activateradius(0.0f), deactivateradius(0.0f), interactradius(0.0f), maxzoffset(0.0f), distancethreshold(0.0f), ringrotationspeed(0.0f) {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloControlPanelInteractCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT_TABLE(pointactors, "pointactors");
    RAD_INSPECT_TABLE(ringactors, "ringactors");
    RAD_INSPECT(sphereactor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloControlPanelInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, initdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, runtimedata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14HoloControlPanelInteractCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14HoloControlPanelInteractCS::InteractStarted(SR14HoloControlPanelInteractCI &ci) const { return ci.lasttouchedpoint != (unsigned __int64)-1; }
inline unsigned int CR14HoloControlPanelInteractCS::InteractComplete(SR14HoloControlPanelInteractCI &ci) const { return ci.pointindices.Used() == 0; }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14HoloControlPanelInteractCS::Target(SCompactPoolHandle h) const { return components.Get(h).targetstate; }
inline unsigned __int64 CR14HoloControlPanelInteractCS::LastTouchedPoint(SCompactPoolHandle h) const { return components.Get(h).lasttouchedpoint; }
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/runtime/data/cncaconnection.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties::ComponentType() { return RAD_SYM("R14HoloControlPanelInteract"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14HoloControlPanelInteractCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14HoloControlPanelInteractCS::~CR14HoloControlPanelInteractCS() {}
}}
