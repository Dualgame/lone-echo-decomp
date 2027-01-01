#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include "game/r14/r14components/sr14graboffset.h"
#include <stddef.h>
namespace NRadEngine { class CncaConnection; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SSimpleBlender; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14HoloHoldInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HoloHoldInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14HoloHoldInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14HoloHoldInteractCD");
struct NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection trackactor;
    ::NRadEngine::CncaConnection targetactor;
    ::NRadEngine::CncaConnection gripactor;
    ::NRadEngine::CncaConnection sphereactor;
    ::NRadEngine::CTableXT<::NRadEngine::CncaConnection> animatedactors;
    unsigned __int64 numanimframes;
    ::NRadEngine::CSymbol64 refpoint;
    ::NRadEngine::CSymbol64 blendername;
    SInitData() { numanimframes = 0; refpoint = ::NRadEngine::kEmptySymbol; blendername = ::NRadEngine::kEmptySymbol; }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(trackactor);
        RAD_INSPECT(targetactor);
        RAD_INSPECT(gripactor);
        RAD_INSPECT(sphereactor);
        RAD_INSPECT_TABLE(animatedactors, "animatedactors");
        RAD_INSPECT(numanimframes);
        RAD_INSPECT(refpoint);
        RAD_INSPECT(blendername);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData) == 144, "sizeof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, trackactor) == 0, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::trackactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, targetactor) == 16, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::targetactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, gripactor) == 32, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::gripactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, sphereactor) == 48, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::sphereactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, animatedactors) == 64, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::animatedactors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, numanimframes) == 120, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::numanimframes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, refpoint) == 128, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::refpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData, blendername) == 136, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData::blendername");
struct NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    float activateradius;
    float deactivateradius;
    float interactradius;
    float tracklength;
    float maxpushdistance;
    float maxpulldistance;
    float rotationspeed;
    ::NRadEngine::SPad<4> pad_;
    SRuntimeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(activateradius);
        RAD_INSPECT(deactivateradius);
        RAD_INSPECT(interactradius);
        RAD_INSPECT(tracklength);
        RAD_INSPECT(maxpushdistance);
        RAD_INSPECT(maxpulldistance);
        RAD_INSPECT(rotationspeed);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData) == 32, "sizeof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, activateradius) == 0, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::activateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, deactivateradius) == 4, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::deactivateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, interactradius) == 8, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::interactradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, tracklength) == 12, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::tracklength");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, maxpushdistance) == 16, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::maxpushdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, maxpulldistance) == 20, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::maxpulldistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, rotationspeed) == 24, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::rotationspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData, pad_) == 28, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData::pad_");
struct NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData initdata;
    ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData runtimedata;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties) == 208, "sizeof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties, initdata) == 32, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties::initdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties, runtimedata) == 176, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties::runtimedata");
struct NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        SInitData id;
        id.trackactor = entry.initdata.trackactor;
        id.targetactor = entry.initdata.targetactor;
        id.gripactor = entry.initdata.gripactor;
        id.sphereactor = entry.initdata.sphereactor;
        for (unsigned __int64 i = 0; i < entry.initdata.animatedactors.Used(); ++i)
            id.animatedactors.Grow(entry.initdata.animatedactors[i]);
        id.numanimframes = entry.initdata.numanimframes;
        id.refpoint = entry.initdata.refpoint;
        id.blendername = entry.initdata.blendername;
        initdatatable.Grow(id);
        SRuntimeData rd;
        rd.activateradius = entry.runtimedata.activateradius;
        rd.deactivateradius = entry.runtimedata.deactivateradius;
        rd.interactradius = entry.runtimedata.interactradius;
        rd.tracklength = entry.runtimedata.tracklength;
        rd.maxpushdistance = entry.runtimedata.maxpushdistance;
        rd.maxpulldistance = entry.runtimedata.maxpulldistance;
        rd.rotationspeed = entry.runtimedata.rotationspeed;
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
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloHoldInteractCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle interactoutput;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle tracktransform;
    ::NRadEngine::SCompactPoolHandle targettransform;
    ::NRadEngine::SCompactPoolHandle griptransform;
    ::NRadEngine::SCompactPoolHandle spheretransform;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CTransfQ initialtrans;
    ::NRadEngine::CTransfQ initialspheretrans;
    ::NRadEngine::CTransfQ localtrans;
    ::NRadEngine::CTransfQ tracklocaltrans;
    ::NRadEngine::CTransfQ targetlocaltrans;
    ::NRadEngine::SSimpleBlender * blender;
    float blenderscale;
    float roll;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI) == 280, "sizeof NRadEngine::NRadGame::SR14HoloHoldInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, touchinteract) == 8, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, interactoutput) == 12, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, transform) == 16, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, tracktransform) == 20, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::tracktransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, targettransform) == 24, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::targettransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, griptransform) == 28, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::griptransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, spheretransform) == 32, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::spheretransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, flags) == 36, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, initialtrans) == 40, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::initialtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, initialspheretrans) == 72, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::initialspheretrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, localtrans) == 104, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::localtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, tracklocaltrans) == 136, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::tracklocaltrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, targetlocaltrans) == 168, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::targetlocaltrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, blender) == 200, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::blender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, blenderscale) == 208, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::blenderscale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, roll) == 212, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::roll");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloHoldInteractCI, graboffset) == 216, "offsetof NRadEngine::NRadGame::SR14HoloHoldInteractCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14HoloHoldInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    enum { eHologramActive = 1, eComplete = 4, eWasHeld = 8, eCanProgress = 16 };
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    const ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HoloHoldInteractCI,::NRadEngine::SComponentID> components;
protected:
    void SetHologramActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CalcOutOfRange(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, const ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SRuntimeData &, float &) const;
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitHoloHoldInteractCI(::NRadEngine::NRadGame::SR14HoloHoldInteractCI &, const ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloHoldInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloHoldInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HoloHoldInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloHoldInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HoloHoldInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14HoloHoldInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloHoldInteractCS *> &);
    ::NRadEngine::NRadGame::CR14HoloHoldInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HoloHoldInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14HoloHoldInteractCS, SR14HoloHoldInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HoloHoldInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HoloHoldInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloHoldInteractCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HoloHoldInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloHoldInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloHoldInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HoloHoldInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloHoldInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloHoldInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HoloHoldInteractCD, 2>::SaveLoadData(data, s); }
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
        return GetComponentResourceDataT<SR14HoloHoldInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloHoldInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14HoloHoldInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14HoloHoldInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloHoldInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties> *a0) { properties = a0; }
    CR14HoloHoldInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HoloHoldInteractCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void UpdateAfterPlayer();
    float BlenderValue(::NRadEngine::SCompactPoolHandle) const;
    void SetBlenderValue(::NRadEngine::SCompactPoolHandle, float);
    void SetCanProgress(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CanProgress(::NRadEngine::SCompactPoolHandle) const;
    void DeferredSetBlenderValue(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void, CR14HoloHoldInteractCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14HoloHoldInteractCS::SetBlenderValue, handle, value);
    }
    void DeferredSetCanProgress(SCompactPoolHandle handle, unsigned int value) {
        CDeferredMethodQueue::SFunctor2<void, CR14HoloHoldInteractCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14HoloHoldInteractCS::SetCanProgress, handle, value);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloHoldInteractCS) == 392, "sizeof NRadEngine::NRadGame::CR14HoloHoldInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloHoldInteractCS, playernav) == 168, "offsetof NRadEngine::NRadGame::CR14HoloHoldInteractCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloHoldInteractCS, inputhandle) == 216, "offsetof NRadEngine::NRadGame::CR14HoloHoldInteractCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloHoldInteractCS, data) == 264, "offsetof NRadEngine::NRadGame::CR14HoloHoldInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloHoldInteractCS, properties) == 272, "offsetof NRadEngine::NRadGame::CR14HoloHoldInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloHoldInteractCS, components) == 280, "offsetof NRadEngine::NRadGame::CR14HoloHoldInteractCS::components");
struct NRadEngine::NRadGame::CR14HoloHoldInteractCS::MT : public ::NRadEngine::NRadGame::CR14HoloHoldInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloHoldInteractCS::MT) == 392, "sizeof NRadEngine::NRadGame::CR14HoloHoldInteractCS::MT");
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
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloHoldInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(initdata);
    RAD_INSPECT(runtimedata);
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14HoloHoldInteractCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14HoloHoldInteractCS::CR14HoloHoldInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), playernav(), inputhandle(), data(nullptr), components() {}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"

#include "engine/libs/animation/blenderutils.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14HoloHoldInteractCS::SetBlenderValue(SCompactPoolHandle handle, float value) { components.Get(handle).blender->cur = value; }
inline void CR14HoloHoldInteractCS::SetCanProgress(SCompactPoolHandle handle, unsigned int value) { components.Get(handle).flags.SetTo(16, value); }
} }

namespace NRadEngine { namespace NRadGame {
} }

namespace NRadEngine { namespace NRadGame {
} }

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14HoloHoldInteractCD::SRuntimeData::SRuntimeData() : pad_(0)
{
    activateradius = 0.0f;
    deactivateradius = 0.0f;
    interactradius = 0.0f;
    tracklength = 0.0f;
    maxpushdistance = 0.0f;
    maxpulldistance = 0.0f;
    rotationspeed = 0.0f;
}
}}

namespace NRadEngine {
namespace NRadGame {
inline float CR14HoloHoldInteractCS::BlenderValue(SCompactPoolHandle hcomp) const { return components.Get(hcomp).blender->cur; }
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14HoloHoldInteractCS::CanProgress(SCompactPoolHandle h) const { return (components.Get(h).flags.flags[0] >> 4) & 1; }
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/runtime/data/cncaconnection.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties::ComponentType() { return RAD_SYM("R14HoloHoldInteract"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14HoloHoldInteractCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14HoloHoldInteractCS::~CR14HoloHoldInteractCS() {}
}}
