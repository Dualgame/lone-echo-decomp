#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cnurbscurve.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/sactorcomponentpair.h"
#include "engine/libs/runtime/data/ssplinedata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14PlatformCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14PlatformCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14PlatformCD {
public:
    struct SResource;
    struct SProperties;
    struct SUpdateData;
    struct SInitData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlatformCD) == 1, "sizeof NRadEngine::NRadGame::SR14PlatformCD");
struct NRadEngine::NRadGame::SR14PlatformCD::SInitData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SSplineData spline;
    ::NRadEngine::CSymbol64 initialdirection;
    float initialpercent;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SActorComponentPair outputactor;
    SInitData() : initialdirection(::NRadEngine::CSymbol64((__int64)-1)), initialpercent(0.0f), flags(0) {}
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(spline);
        RAD_INSPECT(initialdirection);
        RAD_INSPECT(initialpercent);
        RAD_INSPECT(flags);
        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags.flags[0], 0x1u, RAD_INSPECT_NAME("ApplyStartPosition")));
        RAD_INSPECT(outputactor);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlatformCD::SInitData) == 272, "sizeof NRadEngine::NRadGame::SR14PlatformCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SInitData, spline) == 0, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SInitData::spline");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SInitData, initialdirection) == 232, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SInitData::initialdirection");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SInitData, initialpercent) == 240, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SInitData::initialpercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SInitData, flags) == 244, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SInitData::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SInitData, outputactor) == 248, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SInitData::outputactor");
struct NRadEngine::NRadGame::SR14PlatformCD::SUpdateData {
    static const unsigned __int64 kDataVersion;
    float speed;
    float rotationx;
    float rotationy;
    float rotationz;
    ::NRadEngine::C3Vector maxrotation;
    unsigned int disableonend;
    ::NRadEngine::CSymbol64 onendevent;
    ::NRadEngine::CSymbol64 pathtype;
    ::NRadEngine::CSymbol64 cyclemode;
    ::NRadEngine::C3Vector beginpoint;
    ::NRadEngine::C3Vector endpoint;
    float delaystart;
    unsigned int useoutput;
    SUpdateData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(speed);
        RAD_INSPECT(rotationx);
        RAD_INSPECT(rotationy);
        RAD_INSPECT(rotationz);
        RAD_INSPECT(maxrotation);
        RAD_INSPECT(disableonend);
        RAD_INSPECT(onendevent);
        RAD_INSPECT(pathtype);
        RAD_INSPECT(cyclemode);
        RAD_INSPECT(beginpoint);
        RAD_INSPECT(endpoint);
        RAD_INSPECT(delaystart);
        RAD_INSPECT(useoutput);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData) == 88, "sizeof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, speed) == 0, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::speed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, rotationx) == 4, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::rotationx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, rotationy) == 8, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::rotationy");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, rotationz) == 12, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::rotationz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, maxrotation) == 16, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::maxrotation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, disableonend) == 28, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::disableonend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, onendevent) == 32, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::onendevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, pathtype) == 40, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::pathtype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, cyclemode) == 48, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::cyclemode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, beginpoint) == 56, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::beginpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, endpoint) == 68, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::endpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, delaystart) == 80, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::delaystart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData, useoutput) == 84, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SUpdateData::useoutput");
struct NRadEngine::NRadGame::SR14PlatformCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14PlatformCD::SInitData init;
    ::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData update;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlatformCD::SProperties) == 392, "sizeof NRadEngine::NRadGame::SR14PlatformCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SProperties, init) == 32, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SProperties::init");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SProperties, update) == 304, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SProperties::update");
struct NRadEngine::NRadGame::SR14PlatformCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlatformCD::SInitData> inittable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData> updatetable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        inittable.Grow(entry.init);
        updatetable.Grow(entry.update);
        updatetable.GetLast().maxrotation *= 0.0174532924f;
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(inittable, "inittable");
        RAD_INSPECT_TABLE(updatetable, "updatetable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlatformCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14PlatformCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SResource, inittable) == 96, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SResource::inittable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCD::SResource, updatetable) == 152, "offsetof NRadEngine::NRadGame::SR14PlatformCD::SResource::updatetable");
namespace NRadEngine { namespace NRadGame {
struct SR14PlatformCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CNurbsCurve curve;
    ::NRadEngine::CTransfQ starttransf;
    ::NRadEngine::CTransfQ prevtransf;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14InteractOutputCS> io;
    ::NRadEngine::SCompactPoolHandle xfhandle;
    float t;
    float d;
    float currdelay;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlatformCI) == 208, "sizeof NRadEngine::NRadGame::SR14PlatformCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PlatformCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, curve) == 8, "offsetof NRadEngine::NRadGame::SR14PlatformCI::curve");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, starttransf) == 80, "offsetof NRadEngine::NRadGame::SR14PlatformCI::starttransf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, prevtransf) == 112, "offsetof NRadEngine::NRadGame::SR14PlatformCI::prevtransf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, io) == 144, "offsetof NRadEngine::NRadGame::SR14PlatformCI::io");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, xfhandle) == 192, "offsetof NRadEngine::NRadGame::SR14PlatformCI::xfhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, t) == 196, "offsetof NRadEngine::NRadGame::SR14PlatformCI::t");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, d) == 200, "offsetof NRadEngine::NRadGame::SR14PlatformCI::d");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlatformCI, currdelay) == 204, "offsetof NRadEngine::NRadGame::SR14PlatformCI::currdelay");
namespace NRadEngine { namespace NRadGame {
class CR14PlatformCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::NRadGame::SR14PlatformCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlatformCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PlatformCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playercshandle;
protected:
    int InitPlatformCI(::NRadEngine::NRadGame::SR14PlatformCI &, const ::NRadEngine::NRadGame::SR14PlatformCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void UpdatePlatformPosition(::NRadEngine::NRadGame::SR14PlatformCI &, const ::NRadEngine::NRadGame::SR14PlatformCD::SUpdateData &, float, float, float);
    void ApplyLocalPosition(::NRadEngine::CTransformCS::MT *, ::NRadEngine::NRadGame::SR14PlatformCI &, ::NRadEngine::C3Vector);
    void ApplyLocalRotation(::NRadEngine::CTransformCS::MT *, ::NRadEngine::NRadGame::SR14PlatformCI &, ::NRadEngine::CQuaternion);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14PlatformCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PlatformCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PlatformCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14PlatformCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14PlatformCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PlatformCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PlatformCS * GetST();
    const ::NRadEngine::NRadGame::CR14PlatformCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PlatformCS *> &);
    ::NRadEngine::NRadGame::CR14PlatformCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PlatformCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14PlatformCS, SR14PlatformCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14PlatformCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PlatformCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PlatformCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PlatformCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PlatformCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PlatformCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PlatformCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PlatformCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PlatformCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PlatformCD, 2>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, id))
            return components.HandleFromOwner(id);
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14PlatformCD>(*(SncaComponentData::SCombinedData<SR14PlatformCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14PlatformCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorResourceDataT<SR14PlatformCD>(*(SncaComponentData::SCombinedData<SR14PlatformCD> *)dest, actor); }
    void SetData(const ::NRadEngine::NRadGame::SR14PlatformCD::SResource * p) { data = p; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlatformCD::SProperties> *a0) { properties = a0; }
    CR14PlatformCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14PlatformCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlatformCS) == 344, "sizeof NRadEngine::NRadGame::CR14PlatformCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlatformCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14PlatformCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlatformCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14PlatformCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlatformCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14PlatformCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlatformCS, playercshandle) == 296, "offsetof NRadEngine::NRadGame::CR14PlatformCS::playercshandle");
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
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PlatformCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, init, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, update, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14PlatformCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine { namespace NRadGame {
inline SR14PlatformCD::SUpdateData::SUpdateData()
    : speed(1.0f), rotationx(0.0f), rotationy(0.0f), rotationz(0.0f), maxrotation(0.0f), pathtype(RAD_SYM("Point")), cyclemode(RAD_SYM("Bounce Back")),
      beginpoint(0.0f), endpoint(0.0f), delaystart(0.0f) {}
} }

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PlatformCD::SProperties::ComponentType() { return RAD_SYM("R14Platform"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
