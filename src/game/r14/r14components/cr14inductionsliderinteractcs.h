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
#include "game/r14/r14components/sr14graboffset.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14InductionSliderInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14InductionSliderInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14InductionSliderInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14InductionSliderInteractCD");
struct NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection trackactor;
    ::NRadEngine::CncaConnection ringactor;
    SInitData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData) == 32, "sizeof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData, trackactor) == 0, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData::trackactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData, ringactor) == 16, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData::ringactor");
struct NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    float activateradius;
    float deactivateradius;
    float interactradius;
    float tracklength;
    float maxpulldistance;
    float maxpushdistance;
    SRuntimeData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData) == 24, "sizeof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData, activateradius) == 0, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData::activateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData, deactivateradius) == 4, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData::deactivateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData, interactradius) == 8, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData::interactradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData, tracklength) == 12, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData::tracklength");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData, maxpulldistance) == 16, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData::maxpulldistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData, maxpushdistance) == 20, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData::maxpushdistance");
struct NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData initdata;
    ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData runtimedata;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties) == 88, "sizeof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties, initdata) == 32, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties::initdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties, runtimedata) == 64, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties::runtimedata");
struct NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset();
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        SInitData id;
        id.trackactor = entry.initdata.trackactor;
        id.ringactor = entry.initdata.ringactor;
        initdatatable.Grow(id);
        SRuntimeData rd;
        rd.activateradius = entry.runtimedata.activateradius;
        rd.deactivateradius = entry.runtimedata.deactivateradius;
        rd.interactradius = entry.runtimedata.interactradius;
        rd.tracklength = entry.runtimedata.tracklength;
        rd.maxpulldistance = entry.runtimedata.maxpulldistance;
        rd.maxpushdistance = entry.runtimedata.maxpushdistance;
        runtimedatatable.Grow(rd);
        return 0;
    }
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14InductionSliderInteractCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle interactoutput;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle tracktransform;
    ::NRadEngine::SCompactPoolHandle ringtransform;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CTransfQ initialtrans;
    ::NRadEngine::CTransfQ locinitringtrans;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI) == 160, "sizeof NRadEngine::NRadGame::SR14InductionSliderInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, touchinteract) == 8, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, interactoutput) == 12, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, transform) == 16, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, tracktransform) == 20, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::tracktransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, ringtransform) == 24, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::ringtransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, flags) == 28, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, initialtrans) == 32, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::initialtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, locinitringtrans) == 64, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::locinitringtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionSliderInteractCI, graboffset) == 96, "offsetof NRadEngine::NRadGame::SR14InductionSliderInteractCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14InductionSliderInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    enum { eHologramActive = 1, eWasHeld = 2, eHandInProx = 4 };
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    const ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14InductionSliderInteractCI,::NRadEngine::SComponentID> components;
protected:
    void SetHologramActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CalcOutOfRange(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, const ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SRuntimeData &, float &) const;
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitInductionSliderInteractCI(::NRadEngine::NRadGame::SR14InductionSliderInteractCI &, const ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InductionSliderInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14InductionSliderInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14InductionSliderInteractCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14InductionSliderInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14InductionSliderInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14InductionSliderInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14InductionSliderInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14InductionSliderInteractCS *> &);
    ::NRadEngine::NRadGame::CR14InductionSliderInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14InductionSliderInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14InductionSliderInteractCS, SR14InductionSliderInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14InductionSliderInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14InductionSliderInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14InductionSliderInteractCD, 2>::SaveLoadData(data, s); }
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
    virtual ::NRadEngine::SCompactPoolHandle AnyComponent(::NRadEngine::SActor) const;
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const {
        return SComponentGUID(gamespace->LevelName(), components.Owner(handle));
    }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14InductionSliderInteractCD>(*(SncaComponentData::SCombinedData<SR14InductionSliderInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14InductionSliderInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14InductionSliderInteractCD>(*(SncaComponentData::SCombinedData<SR14InductionSliderInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties> *a0) { properties = a0; }
    CR14InductionSliderInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14InductionSliderInteractCS();
    virtual int Initialize();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void UpdateAfterPlayer();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionSliderInteractCS) == 344, "sizeof NRadEngine::NRadGame::CR14InductionSliderInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InductionSliderInteractCS, playernav) == 168, "offsetof NRadEngine::NRadGame::CR14InductionSliderInteractCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InductionSliderInteractCS, data) == 216, "offsetof NRadEngine::NRadGame::CR14InductionSliderInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InductionSliderInteractCS, properties) == 224, "offsetof NRadEngine::NRadGame::CR14InductionSliderInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InductionSliderInteractCS, components) == 232, "offsetof NRadEngine::NRadGame::CR14InductionSliderInteractCS::components");
struct NRadEngine::NRadGame::CR14InductionSliderInteractCS::MT : public ::NRadEngine::NRadGame::CR14InductionSliderInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionSliderInteractCS::MT) == 344, "sizeof NRadEngine::NRadGame::CR14InductionSliderInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InductionSliderInteractCD::SRuntimeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(activateradius);
    RAD_INSPECT(deactivateradius);
    RAD_INSPECT(interactradius);
    RAD_INSPECT(tracklength);
    RAD_INSPECT(maxpulldistance);
    RAD_INSPECT(maxpushdistance);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InductionSliderInteractCD::SResource::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
    RAD_INSPECT_TABLE(initdatatable, "initdatatable");
    RAD_INSPECT_TABLE(runtimedatatable, "runtimedatatable");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14InductionSliderInteractCD::SInitData::SInitData() {}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14InductionSliderInteractCD::SRuntimeData::SRuntimeData() : activateradius(0.0f), deactivateradius(0.0f), interactradius(0.0f), tracklength(0.0f), maxpulldistance(0.0f), maxpushdistance(0.0f) {}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14InductionSliderInteractCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InductionSliderInteractCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT(trackactor);
    RAD_INSPECT(ringactor);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InductionSliderInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(initdata);
    RAD_INSPECT(runtimedata);
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14InductionSliderInteractCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
inline void NRadGame::SR14InductionSliderInteractCD::SResource::Reset() {
    CContainerResetInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14InductionSliderInteractCS::CR14InductionSliderInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), data(nullptr) {}
} }

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties::ComponentType() { return RAD_SYM("R14InductionSliderInteract"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14InductionSliderInteractCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14InductionSliderInteractCS::~CR14InductionSliderInteractCS() {}
}}
