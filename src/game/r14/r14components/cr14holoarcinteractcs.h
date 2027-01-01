#pragma once
#include "animation/blenderutils.h"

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
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include "game/r14/r14components/sr14graboffset.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SSimpleBlender; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14HoloArcInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HoloArcInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14HoloArcInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SInitData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloArcInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14HoloArcInteractCD");
struct NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection animatedactor;
    ::NRadEngine::CncaConnection trackactor;
    ::NRadEngine::CSymbol64 blendername;
    SInitData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData) == 40, "sizeof NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData, animatedactor) == 0, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData::animatedactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData, trackactor) == 16, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData::trackactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData, blendername) == 32, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData::blendername");
struct NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData {
    static const unsigned __int64 kDataVersion;
    float activateradius;
    float deactivateradius;
    float interactradius;
    float arcradius;
    float progressionradius;
    float maxzoffset;
    float angletolerance;
    float sphereinactiveblenderval;
    float sphereactiveblenderval;
    ::NRadEngine::SPad<4> pad_;
    SRuntimeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(activateradius);
        RAD_INSPECT(deactivateradius);
        RAD_INSPECT(interactradius);
        RAD_INSPECT(arcradius);
        RAD_INSPECT(progressionradius);
        RAD_INSPECT(maxzoffset);
        RAD_INSPECT(angletolerance);
        RAD_INSPECT(sphereinactiveblenderval);
        RAD_INSPECT(sphereactiveblenderval);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData) == 40, "sizeof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, activateradius) == 0, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::activateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, deactivateradius) == 4, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::deactivateradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, interactradius) == 8, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::interactradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, arcradius) == 12, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::arcradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, progressionradius) == 16, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::progressionradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, maxzoffset) == 20, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::maxzoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, angletolerance) == 24, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::angletolerance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, sphereinactiveblenderval) == 28, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::sphereinactiveblenderval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, sphereactiveblenderval) == 32, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::sphereactiveblenderval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData::pad_");
struct NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData initdata;
    ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData runtimedata;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties) == 112, "sizeof NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties, initdata) == 32, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties::initdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties, runtimedata) == 72, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties::runtimedata");
struct NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset();
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloArcInteractCD::SInitData> initdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        SInitData id;
        id.animatedactor = entry.initdata.animatedactor;
        id.trackactor = entry.initdata.trackactor;
        id.blendername = entry.initdata.blendername;
        initdatatable.Grow(id);
        SRuntimeData rd;
        rd.activateradius = entry.runtimedata.activateradius;
        rd.deactivateradius = entry.runtimedata.deactivateradius;
        rd.interactradius = entry.runtimedata.interactradius;
        rd.arcradius = entry.runtimedata.arcradius;
        rd.progressionradius = entry.runtimedata.progressionradius;
        rd.maxzoffset = entry.runtimedata.maxzoffset;
        rd.angletolerance = entry.runtimedata.angletolerance * 0.0174532924f;
        rd.sphereinactiveblenderval = entry.runtimedata.sphereinactiveblenderval;
        rd.sphereactiveblenderval = entry.runtimedata.sphereactiveblenderval;
        runtimedatatable.Grow(rd);
        return 0;
    }
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource::initdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource, runtimedatatable) == 152, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14HoloArcInteractCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle interactoutput;
    ::NRadEngine::SCompactPoolHandle tracktransform;
    ::NRadEngine::CTransfQ initialtracktrans;
    ::NRadEngine::C3Vector initialpos;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SSimpleBlender * blender;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HoloArcInteractCI) == 144, "sizeof NRadEngine::NRadGame::SR14HoloArcInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, transform) == 8, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, touchinteract) == 12, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, interactoutput) == 16, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, tracktransform) == 20, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::tracktransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, initialtracktrans) == 24, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::initialtracktrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, initialpos) == 56, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::initialpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, flags) == 68, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, blender) == 72, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::blender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HoloArcInteractCI, graboffset) == 80, "offsetof NRadEngine::NRadGame::SR14HoloArcInteractCI::graboffset");
namespace NRadEngine { namespace NRadGame {
class CR14HoloArcInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    enum { eHologramActive = 1, eWasHeld = 2, eSphereActive = 4 };
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    const ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HoloArcInteractCI,::NRadEngine::SComponentID> components;
protected:
    void SendHoloEvent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void SetHologramActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CalcOutOfRange(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, const ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SRuntimeData &, unsigned int &) const;
    ::NRadEngine::C3Vector CalcArcPoint(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, float, float) const;
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitHoloArcInteractCI(::NRadEngine::NRadGame::SR14HoloArcInteractCI &, const ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HoloArcInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HoloArcInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HoloArcInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloArcInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HoloArcInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14HoloArcInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HoloArcInteractCS *> &);
    ::NRadEngine::NRadGame::CR14HoloArcInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HoloArcInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14HoloArcInteractCS, SR14HoloArcInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloArcInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HoloArcInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HoloArcInteractCD, 2>::SaveLoadData(data, s); }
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
        return GetComponentResourceDataT<SR14HoloArcInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloArcInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14HoloArcInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14HoloArcInteractCD>(*(SncaComponentData::SCombinedData<SR14HoloArcInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties> *a0) { properties = a0; }
    CR14HoloArcInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HoloArcInteractCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void Reset(::NRadEngine::SCompactPoolHandle);
    void UpdateAfterPlayer();
    float BlenderValue(::NRadEngine::SCompactPoolHandle) const;
    void SetBlenderValue(::NRadEngine::SCompactPoolHandle, float);
    void DeferredReset(::NRadEngine::SCompactPoolHandle h) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14HoloArcInteractCS, ::NRadEngine::SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14HoloArcInteractCS::Reset, h);
    }
    void DeferredSetBlenderValue(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void, CR14HoloArcInteractCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14HoloArcInteractCS::SetBlenderValue, handle, value);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloArcInteractCS) == 392, "sizeof NRadEngine::NRadGame::CR14HoloArcInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloArcInteractCS, playernav) == 168, "offsetof NRadEngine::NRadGame::CR14HoloArcInteractCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloArcInteractCS, inputhandle) == 216, "offsetof NRadEngine::NRadGame::CR14HoloArcInteractCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloArcInteractCS, data) == 264, "offsetof NRadEngine::NRadGame::CR14HoloArcInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloArcInteractCS, properties) == 272, "offsetof NRadEngine::NRadGame::CR14HoloArcInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HoloArcInteractCS, components) == 280, "offsetof NRadEngine::NRadGame::CR14HoloArcInteractCS::components");
struct NRadEngine::NRadGame::CR14HoloArcInteractCS::MT : public ::NRadEngine::NRadGame::CR14HoloArcInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HoloArcInteractCS::MT) == 392, "sizeof NRadEngine::NRadGame::CR14HoloArcInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
inline float NRadEngine::NRadGame::CR14HoloArcInteractCS::BlenderValue(NRadEngine::SCompactPoolHandle h) const
{
    return components.Get(h).blender->cur;
}
}

namespace NRadEngine {
inline void NRadGame::SR14HoloArcInteractCD::SResource::Reset() {
    CContainerResetInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloArcInteractCD::SResource::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
    RAD_INSPECT_TABLE(initdatatable, "initdatatable");
    RAD_INSPECT_TABLE(runtimedatatable, "runtimedatatable");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14HoloArcInteractCD::SInitData::SInitData() { blendername = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloArcInteractCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT(animatedactor);
    RAD_INSPECT(trackactor);
    RAD_INSPECT(blendername);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HoloArcInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(initdata);
    RAD_INSPECT(runtimedata);
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14HoloArcInteractCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14HoloArcInteractCS::CR14HoloArcInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), data(nullptr) {}
} }

namespace NRadEngine { namespace NRadGame {
inline void CR14HoloArcInteractCS::SetBlenderValue(SCompactPoolHandle h, float value)
{
    components.Get(h).blender->cur = value;
}
} }

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
} }

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14HoloArcInteractCD::SRuntimeData::SRuntimeData() {
    activateradius = 0.0f;
    deactivateradius = 0.0f;
    interactradius = 0.0f;
    arcradius = 0.0f;
    progressionradius = 0.0f;
    maxzoffset = 0.0f;
    angletolerance = 0.0f;
    sphereinactiveblenderval = 0.0f;
    sphereactiveblenderval = 0.0f;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties::SProperties() {}

namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties::ComponentType() { return RAD_SYM("R14HoloArcInteract"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14HoloArcInteractCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14HoloArcInteractCS::~CR14HoloArcInteractCS() {}
}}
