#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include "game/r14/r14components/sr14graboffset.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14HoloRingsInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HoloRingsInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14HoloRingsInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
    struct SHoloRingData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14HoloRingsInteractCD");
struct NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection ringactor;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> refpoints;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData) == 72, "sizeof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData, ringactor) == 0, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData::ringactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData, refpoints) == 16, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData::refpoints");
struct NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SHoloRingData> rings;
    ::NRadEngine::CRange randomangleoffset;
    SInitData() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData) == 64, "sizeof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData, rings) == 0, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData::rings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData, randomangleoffset) == 56, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData::randomangleoffset");
struct NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    float activateradius;
    float deactivateradius;
    float interactradius;
    float maxpulldistance;
    float maxpushdistance;
    float ringdistancethreshold;
    float ringanglethreshold;
    ::NRadEngine::SPad<4> pad_;
    SRuntimeData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData) == 32, "sizeof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, activateradius) == 0, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::activateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, deactivateradius) == 4, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::deactivateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, interactradius) == 8, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::interactradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, maxpulldistance) == 12, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::maxpulldistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, maxpushdistance) == 16, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::maxpushdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, ringdistancethreshold) == 20, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::ringdistancethreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, ringanglethreshold) == 24, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::ringanglethreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData, pad_) == 28, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData::pad_");
struct NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData initdata;
    ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData runtimedata;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties) == 128, "sizeof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties, initdata) == 32, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties::initdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties, runtimedata) == 96, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties::runtimedata");
struct NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        SInitData id;
        for (unsigned __int64 i = 0; i < entry.initdata.rings.Used(); ++i)
            id.rings.Grow(entry.initdata.rings[i]);
        id.randomangleoffset.l = entry.initdata.randomangleoffset.l * 0.0174532924f;
        id.randomangleoffset.h = entry.initdata.randomangleoffset.h * 0.0174532924f;
        initdatatable.Grow(id);
        SRuntimeData rd;
        rd.activateradius = entry.runtimedata.activateradius;
        rd.deactivateradius = entry.runtimedata.deactivateradius;
        rd.interactradius = entry.runtimedata.interactradius;
        rd.maxpulldistance = entry.runtimedata.maxpulldistance;
        rd.maxpushdistance = entry.runtimedata.maxpushdistance;
        rd.ringdistancethreshold = entry.runtimedata.ringdistancethreshold;
        rd.ringanglethreshold = entry.runtimedata.ringanglethreshold * 0.0174532924f;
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
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloRing {
public:
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle model;
    ::NRadEngine::CFixedTable<unsigned __int64,4> refpoints;
    ::NRadEngine::CTransfQ initialtrans;
    float roll;
    float curzoffset;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRing) == 88, "sizeof NRadEngine::NRadGame::SR14HoloRing");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRing, transform) == 0, "offsetof NRadEngine::NRadGame::SR14HoloRing::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRing, model) == 4, "offsetof NRadEngine::NRadGame::SR14HoloRing::model");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRing, refpoints) == 8, "offsetof NRadEngine::NRadGame::SR14HoloRing::refpoints");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRing, initialtrans) == 48, "offsetof NRadEngine::NRadGame::SR14HoloRing::initialtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRing, roll) == 80, "offsetof NRadEngine::NRadGame::SR14HoloRing::roll");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRing, curzoffset) == 84, "offsetof NRadEngine::NRadGame::SR14HoloRing::curzoffset");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloRingsInteractCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 curring;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14HoloRing,4> rings;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle interactoutput;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CTransfQ initialtrans;
    ::NRadEngine::CTransfQ initialtransinverse;
    ::NRadEngine::CQuaternion prevoutputori;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI) == 536, "sizeof NRadEngine::NRadGame::SR14HoloRingsInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, curring) == 8, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::curring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, rings) == 16, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::rings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, transform) == 376, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, touchinteract) == 380, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, interactoutput) == 384, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, flags) == 388, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, initialtrans) == 392, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::initialtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, initialtransinverse) == 424, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::initialtransinverse");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, prevoutputori) == 456, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::prevoutputori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloRingsInteractCI, graboffset) == 472, "offsetof NRadEngine::NRadGame::SR14HoloRingsInteractCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14HoloRingsInteractCS : public ::NRadEngine::CComponentSystem {
public:
    enum { eHologramActive = 1, eRingInvalid = 2, eComplete = 4, eWasHeld = 8 };
    enum ERingState : int { eRingNeutral = 0, eRingFailed = 1, eRingSuccess = 2 };
    struct MT;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    const ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HoloRingsInteractCI,::NRadEngine::SComponentID> components;
protected:
    unsigned int InteractComplete(::NRadEngine::NRadGame::SR14HoloRingsInteractCI &);
    void SetHologramActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CalcOutOfRange(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, const ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SRuntimeData &) const;
    void SetRingState(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14HoloRingsInteractCS::ERingState);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitHoloRingsInteractCI(::NRadEngine::NRadGame::SR14HoloRingsInteractCI &, const ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloRingsInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloRingsInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HoloRingsInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloRingsInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HoloRingsInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14HoloRingsInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloRingsInteractCS *> &);
    ::NRadEngine::NRadGame::CR14HoloRingsInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HoloRingsInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14HoloRingsInteractCS, SR14HoloRingsInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HoloRingsInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HoloRingsInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloRingsInteractCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HoloRingsInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloRingsInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloRingsInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HoloRingsInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloRingsInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloRingsInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HoloRingsInteractCD, 2>::SaveLoadData(data, s); }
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
        return GetComponentResourceDataT<SR14HoloRingsInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloRingsInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14HoloRingsInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14HoloRingsInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloRingsInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties> *a0) { properties = a0; }
    CR14HoloRingsInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HoloRingsInteractCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void Reset(::NRadEngine::SCompactPoolHandle);
    void UpdateAfterPlayer();
    void DeferredReset(::NRadEngine::SCompactPoolHandle h) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14HoloRingsInteractCS, ::NRadEngine::SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14HoloRingsInteractCS::Reset, h);
    }
    void EmitActivated(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Activated"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitDeactivated(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Deactivated"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitCompleted(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Completed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitReset(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Reset"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitRingNeutral(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_RingNeutral"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitRingFailed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_RingFailed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitRingSuccess(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_RingSuccess"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitGrabbed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Grabbed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitReleased(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Released"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloRingsInteractCS) == 392, "sizeof NRadEngine::NRadGame::CR14HoloRingsInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloRingsInteractCS, playernav) == 168, "offsetof NRadEngine::NRadGame::CR14HoloRingsInteractCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloRingsInteractCS, inputhandle) == 216, "offsetof NRadEngine::NRadGame::CR14HoloRingsInteractCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloRingsInteractCS, data) == 264, "offsetof NRadEngine::NRadGame::CR14HoloRingsInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloRingsInteractCS, properties) == 272, "offsetof NRadEngine::NRadGame::CR14HoloRingsInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloRingsInteractCS, components) == 280, "offsetof NRadEngine::NRadGame::CR14HoloRingsInteractCS::components");
struct NRadEngine::NRadGame::CR14HoloRingsInteractCS::MT : public ::NRadEngine::NRadGame::CR14HoloRingsInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloRingsInteractCS::MT) == 392, "sizeof NRadEngine::NRadGame::CR14HoloRingsInteractCS::MT");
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
template <class I> int SR14HoloRingsInteractCD::SRuntimeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(activateradius);
    RAD_INSPECT(deactivateradius);
    RAD_INSPECT(interactradius);
    RAD_INSPECT(maxpulldistance);
    RAD_INSPECT(maxpushdistance);
    RAD_INSPECT(ringdistancethreshold);
    RAD_INSPECT(ringanglethreshold);
    RAD_INSPECT(pad_);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14HoloRingsInteractCD::SRuntimeData::SRuntimeData() { activateradius = 0.0f; deactivateradius = 0.0f; interactradius = 0.0f; maxpulldistance = 0.0f; maxpushdistance = 0.0f; ringdistancethreshold = 0.0f; ringanglethreshold = 0.0f; }
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloRingsInteractCD::SHoloRingData::Inspect(I &inspector) {
    RAD_INSPECT(ringactor);
    RAD_INSPECT_TABLE(refpoints, "refpoints");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloRingsInteractCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT_TABLE(rings, "rings");
    RAD_INSPECT(randomangleoffset);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloRingsInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(initdata);
    RAD_INSPECT(runtimedata);
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14HoloRingsInteractCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14HoloRingsInteractCS::InteractComplete(SR14HoloRingsInteractCI &ci) { return ci.curring == ci.rings.Used() - 1; }
}}

namespace NRadEngine { namespace NRadGame {
inline CR14HoloRingsInteractCS::CR14HoloRingsInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), playernav(), inputhandle(), data(nullptr), components() {}
} }

#include "engine/libs/error/errormacros.h"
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
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties::ComponentType() { return RAD_SYM("R14HoloRingsInteract"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14HoloRingsInteractCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14HoloRingsInteractCS::~CR14HoloRingsInteractCS() {}
}}
