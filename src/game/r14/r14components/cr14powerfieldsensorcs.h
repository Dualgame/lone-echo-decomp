#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/cspheretree.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/csphere.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14PowerFieldSensorCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { class CncaGame; }
namespace NRadEngine { namespace NRadGame { struct SR14PowerFieldSensorCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { namespace NRadGame { struct SR14PowerUpdate; }}
namespace NRadEngine { namespace NRadGame {
struct SR14PowerFieldSensorCD {
public:
    struct SResource;
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD) == 1, "sizeof NRadEngine::NRadGame::SR14PowerFieldSensorCD");
struct NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 activeevent;
    ::NRadEngine::CSymbol64 inactiveevent;
    ::NRadEngine::CSymbol64 reportsto;
    unsigned int useshape;
    ::NRadEngine::CSphere sphere;
    ::NRadEngine::SPad<4> paddleball_;
    SProperties();
    unsigned int IsCreep() const;
    unsigned int IsCyst() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(activeevent);
        RAD_INSPECT(inactiveevent);
        RAD_INSPECT(reportsto);
        RAD_INSPECT(useshape);
        RAD_INSPECT(sphere);
        RAD_INSPECT(paddleball_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties) == 80, "sizeof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties, activeevent) == 32, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::activeevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties, inactiveevent) == 40, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::inactiveevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties, reportsto) == 48, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::reportsto");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties, useshape) == 56, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::useshape");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties, sphere) == 60, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::sphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties, paddleball_) == 76, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::paddleball_");
struct NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach() {
        CContainerDetachInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSphereTree cysttree;
    ::NRadEngine::CSphereTree creeptree;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> creepactorset;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties> datatable;
    unsigned int cystcount = 0;
    unsigned int creepcount = 0;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        datatable.Grow(entry);
        if (entry.IsCreep())
        {
            ++creepcount;
            creepactorset.Add(entry.lookup.actornodeid);
        }
        else if (entry.IsCyst())
            ++cystcount;
        else
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\game\\r14\\r14components/cr14powerfieldsensorcs.h", 0x9e, RAD_SYM("RAD:DATA ERROR"), "Invalid 'type' specified for PowerSensor: %s", entry.reportsto.String());
        return 0;
    }
    int Finalize()
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Finalize());
        CTable<unsigned int> cystuids(CMemParmsT<unsigned __int64>(cystcount, 0, CMemoryContext::CurrentPtr()));
        CTable<CSphere> cystspheres(CMemParmsT<unsigned __int64>(cystcount, 0, CMemoryContext::CurrentPtr()));
        CTable<unsigned int> creepuids(CMemParmsT<unsigned __int64>(creepcount, 0, CMemoryContext::CurrentPtr()));
        CTable<CSphere> creepspheres(CMemParmsT<unsigned __int64>(creepcount, 0, CMemoryContext::CurrentPtr()));
        const unsigned __int64 used = datatable.Used();
        for (unsigned __int64 i = 0; i < used; ++i)
        {
            const unsigned int iscyst = datatable[i].IsCyst();
            CTable<unsigned int> &uids = iscyst ? cystuids : creepuids;
            CTable<CSphere> &spheres = iscyst ? cystspheres : creepspheres;
            uids.Grow((unsigned int)uids.Used());
            spheres.Grow(datatable[i].sphere);
        }
        RAD_RETURN_ON_ERROR(cysttree.Build(cystuids, cystspheres));
        RAD_RETURN_ON_ERROR(creeptree.Build(creepuids, creepspheres));
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT(cysttree);
        RAD_INSPECT(creeptree);
        RAD_INSPECT(creepactorset);
        RAD_INSPECT_TABLE(datatable, "datatable");
        RAD_INSPECT(cystcount);
        RAD_INSPECT(creepcount);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource) == 328, "sizeof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource, cysttree) == 96, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource::cysttree");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource, creeptree) == 152, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource::creeptree");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource, creepactorset) == 208, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource::creepactorset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource, datatable) == 264, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource, cystcount) == 320, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource::cystcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource, creepcount) == 324, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource::creepcount");
namespace NRadEngine { namespace NRadGame {
struct SR14PowerFieldSensorCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 rtdataidx;
    unsigned __int64 refcountidx;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerFieldSensorCS> hself;
    ::NRadEngine::SActor actor;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerFieldSensorCI) == 80, "sizeof NRadEngine::NRadGame::SR14PowerFieldSensorCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCI, rtdataidx) == 8, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCI::rtdataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCI, refcountidx) == 16, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCI::refcountidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCI, hself) == 24, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerFieldSensorCI, actor) == 72, "offsetof NRadEngine::NRadGame::SR14PowerFieldSensorCI::actor");
namespace NRadEngine { namespace NRadGame {
class CR14PowerFieldSensorCS : public ::NRadEngine::CComponentSystem {
public:
    enum ESensorEvent : int { eActiveEvent = 0, eInactiveEvent = 1, eNumSensorEvents = 2 };
    struct MT;
    struct SSensorRuntimeData;
    const ::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PowerFieldSensorCI,::NRadEngine::SComponentID> components;
    struct SSensorRuntimeData {
    public:
        ::NRadEngine::CTable<::NRadEngine::C3Vector> levelspacepositions;
        ::NRadEngine::CTable<float> dynamics;
        ::NRadEngine::CTable<float> statics;
        ::NRadEngine::CTable<float> oldpower;
        ::NRadEngine::CTable<float> closestdistsqd;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> closestlevelpositions;
        ::NRadEngine::CTable<::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> > closestdynamics;
        ::NRadEngine::CBitMap triggernear;
        void Initialize(unsigned __int64);
        void ClearStatics();
        void ClearDynamics();
        void SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CncaGame &);
    };
    ::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData rtdata[2];
    ::NRadEngine::CTable<::NRadEngine::CPair<float,::NRadEngine::C3Vector> > nearplayer[3];
    ::NRadEngine::CSimpleMap<::NRadEngine::CSymbol64,unsigned __int64> poweredcreeprefcounts;
protected:
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    int InitSensorCI(::NRadEngine::NRadGame::SR14PowerFieldSensorCI &, const ::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void UpdatePlayerChecks();
public:
    static const ::NRadEngine::CSymbol64 kSensorEvents[2];
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PowerFieldSensorCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PowerFieldSensorCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PowerFieldSensorCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PowerFieldSensorCS * GetST();
    const ::NRadEngine::NRadGame::CR14PowerFieldSensorCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PowerFieldSensorCS *> &);
    ::NRadEngine::NRadGame::CR14PowerFieldSensorCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PowerFieldSensorCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14PowerFieldSensorCS, SR14PowerFieldSensorCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14PowerFieldSensorCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PowerFieldSensorCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PowerFieldSensorCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PowerFieldSensorCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PowerFieldSensorCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PowerFieldSensorCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PowerFieldSensorCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PowerFieldSensorCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PowerFieldSensorCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PowerFieldSensorCD, 2>::SaveLoadData(data, s); }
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
        return GetComponentResourceDataT<SR14PowerFieldSensorCD>(*(SncaComponentData::SCombinedData<SR14PowerFieldSensorCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14PowerFieldSensorCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14PowerFieldSensorCD>(*(SncaComponentData::SCombinedData<SR14PowerFieldSensorCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties> *a0) { properties = a0; }
    CR14PowerFieldSensorCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14PowerFieldSensorCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    ::NRadEngine::CSymbol64 ActorName(::NRadEngine::SCompactPoolHandle) const;
    const char * ActorDisplayName(::NRadEngine::SCompactPoolHandle) const;
    unsigned int HasPower(::NRadEngine::SCompactPoolHandle) const;
    unsigned int CanTrigger(::NRadEngine::SCompactPoolHandle) const;
    float Power(::NRadEngine::SCompactPoolHandle) const;
    float ClosestDynamicObjectDistSqd(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> & ClosestDynamicObject(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::C3Vector & ClosestDynamicObjectLevelPos(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::C3Vector & LevelPosition(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 CreepPoweredCount(::NRadEngine::CSymbol64) const;
    void FireEvent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14PowerFieldSensorCS::ESensorEvent) const;
    const ::NRadEngine::CSphere & GetSphereData(const ::NRadEngine::SCompactPoolHandle &) const;
    unsigned int UseShape(const ::NRadEngine::SCompactPoolHandle &) const;
    const ::NRadEngine::CTable<::NRadEngine::CPair<float,::NRadEngine::C3Vector> > & CreepPlayerInteractions(unsigned int) const;
    static const ::NRadEngine::CTable<::NRadEngine::CPair<float,::NRadEngine::C3Vector> > * GlobalCreepPlayerInteractions(unsigned int);
    void RecalculateStaticPower(const ::NRadEngine::NRadGame::SR14PowerUpdate &);
    void AddDynamicPower(const ::NRadEngine::NRadGame::SR14PowerUpdate &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS) == 1368, "sizeof NRadEngine::NRadGame::CR14PowerFieldSensorCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS, rtdata) == 296, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::rtdata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS, nearplayer) == 1160, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::nearplayer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS, poweredcreeprefcounts) == 1328, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::poweredcreeprefcounts");
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData) == 432, "sizeof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, levelspacepositions) == 0, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::levelspacepositions");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, dynamics) == 56, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::dynamics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, statics) == 112, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::statics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, oldpower) == 168, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::oldpower");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, closestdistsqd) == 224, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::closestdistsqd");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, closestlevelpositions) == 280, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::closestlevelpositions");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, closestdynamics) == 336, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::closestdynamics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData, triggernear) == 392, "offsetof NRadEngine::NRadGame::CR14PowerFieldSensorCS::SSensorRuntimeData::triggernear");
struct NRadEngine::NRadGame::CR14PowerFieldSensorCS::MT : public ::NRadEngine::NRadGame::CR14PowerFieldSensorCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerFieldSensorCS::MT) == 1368, "sizeof NRadEngine::NRadGame::CR14PowerFieldSensorCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
namespace NRadGame {

inline CR14PowerFieldSensorCS::CR14PowerFieldSensorCS(const CComponentSystemInit &init)
    : CComponentSystem(init)
    , data(nullptr)
{
}

}
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14PowerFieldSensorCD::SProperties::IsCreep() const { return reportsto == RAD_SYM("creep"); }
inline unsigned int CR14PowerFieldSensorCS::CanTrigger(SCompactPoolHandle hcomp) const {
    SR14PowerFieldSensorCI &ci = components.Get(hcomp);
    const SR14PowerFieldSensorCD::SProperties &cd = data->datatable[ci.dataidx];
    const SSensorRuntimeData &powerdata = cd.IsCreep() ? rtdata[1] : rtdata[0];
    return powerdata.triggernear.True(ci.rtdataidx);
}
inline float CR14PowerFieldSensorCS::ClosestDynamicObjectDistSqd(SCompactPoolHandle hcomp) const {
    SR14PowerFieldSensorCI &ci = components.Get(hcomp);
    const SR14PowerFieldSensorCD::SProperties &cd = data->datatable[ci.dataidx];
    const SSensorRuntimeData &powerdata = cd.IsCreep() ? rtdata[1] : rtdata[0];
    return powerdata.closestdistsqd[ci.rtdataidx];
}
inline CComponentHandle<CR14PowerCS> &CR14PowerFieldSensorCS::ClosestDynamicObject(SCompactPoolHandle hcomp) const {
    SR14PowerFieldSensorCI &ci = components.Get(hcomp);
    const SR14PowerFieldSensorCD::SProperties &cd = data->datatable[ci.dataidx];
    const SSensorRuntimeData &powerdata = cd.IsCreep() ? rtdata[1] : rtdata[0];
    return powerdata.closestdynamics[ci.rtdataidx];
}
inline const C3Vector &CR14PowerFieldSensorCS::ClosestDynamicObjectLevelPos(SCompactPoolHandle hcomp) const {
    SR14PowerFieldSensorCI &ci = components.Get(hcomp);
    const SR14PowerFieldSensorCD::SProperties &cd = data->datatable[ci.dataidx];
    const SSensorRuntimeData &powerdata = cd.IsCreep() ? rtdata[1] : rtdata[0];
    return powerdata.closestlevelpositions[ci.rtdataidx];
}
}}

namespace NRadEngine { namespace NRadGame {
inline const CTable<CPair<float, C3Vector> > &CR14PowerFieldSensorCS::CreepPlayerInteractions(unsigned int appendage) const {
    RAD_ASSERT(appendage < 3);
    return nearplayer[appendage];
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PowerFieldSensorCS::HasPower(SCompactPoolHandle h) const
{
    const SR14PowerFieldSensorCI &ci = components.Get(h);
    const SR14PowerFieldSensorCD::SProperties &cd = data->datatable[ci.dataidx];
    const SSensorRuntimeData &powerdata = cd.IsCreep() ? rtdata[1] : rtdata[0];
    return powerdata.dynamics[ci.rtdataidx] > 0.0f || powerdata.statics[ci.rtdataidx] > 0.0f;
}
}}

#include "engine/libs/error/cerrordb.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14PowerFieldSensorCD::SProperties::IsCyst() const { return reportsto == RAD_SYM("cyst"); }
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14PowerFieldSensorCS::~CR14PowerFieldSensorCS() {}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14PowerFieldSensorCS::CreepPoweredCount(CSymbol64 actornodeid) const { return poweredcreeprefcounts.GetValue(poweredcreeprefcounts.FindKey(actornodeid)); }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14powercs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::SProperties() : activeevent(::NRadEngine::kEmptySymbol), inactiveevent(::NRadEngine::kEmptySymbol), reportsto(::NRadEngine::kEmptySymbol), useshape(0) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PowerFieldSensorCD::SProperties::ComponentType() { return RAD_SYM("R14PowerFieldSensor"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
