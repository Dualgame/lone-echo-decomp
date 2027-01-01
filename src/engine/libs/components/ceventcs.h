#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CEventNode; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SEventCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { struct SPhRegionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CEventCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SEventCD {
public:
    struct SResource;
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SEventCD) == 1, "sizeof NRadEngine::SEventCD");
struct NRadEngine::SEventCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::COBB> boxes;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spheres;
    ::NRadEngine::CSymbol64 enterevent;
    ::NRadEngine::CSymbol64 exitevent;
    SProperties()
    {
        flags.Set(2);
    }
    unsigned int PlayerCollision() const;
    unsigned int CameraCollision() const;
    unsigned int AnyCollision() const;
    unsigned int GlobalEnter() const;
    unsigned int GlobalExit() const;
    unsigned int FollowActorTransform() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT_TABLE(boxes, "boxes");
        RAD_INSPECT_TABLE(spheres, "spheres");
        RAD_INSPECT(enterevent);
        RAD_INSPECT(exitevent);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "PlayerCollision");
        RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "CameraCollision");
        RAD_INSPECT_FLAG(flags.flags[0], 0x8u, "AnyCollision");
        RAD_INSPECT_FLAG(flags.flags[0], 0x10u, "GlobalEnter");
        RAD_INSPECT_FLAG(flags.flags[0], 0x20u, "GlobalExit");
        RAD_INSPECT_FLAG(flags.flags[0], 0x40u, "FollowActorTransform");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SEventCD::SProperties) == 160, "sizeof NRadEngine::SEventCD::SProperties");
static_assert(offsetof(::NRadEngine::SEventCD::SProperties, boxes) == 32, "offsetof NRadEngine::SEventCD::SProperties::boxes");
static_assert(offsetof(::NRadEngine::SEventCD::SProperties, spheres) == 88, "offsetof NRadEngine::SEventCD::SProperties::spheres");
static_assert(offsetof(::NRadEngine::SEventCD::SProperties, enterevent) == 144, "offsetof NRadEngine::SEventCD::SProperties::enterevent");
static_assert(offsetof(::NRadEngine::SEventCD::SProperties, exitevent) == 152, "offsetof NRadEngine::SEventCD::SProperties::exitevent");
struct NRadEngine::SEventCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::SEventCD::SProperties> eventdatatable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        eventdatatable.Grow(entry);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(eventdatatable, "eventdatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SEventCD::SResource) == 152, "sizeof NRadEngine::SEventCD::SResource");
static_assert(offsetof(::NRadEngine::SEventCD::SResource, eventdatatable) == 96, "offsetof NRadEngine::SEventCD::SResource::eventdatatable");
namespace NRadEngine {
struct SEventCI {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> transformcshandle;
    ::NRadEngine::CEventNode * node;
    ::NRadEngine::CPhTarget phtarget;
    unsigned __int64 phcallback = (unsigned __int64)-1;
    unsigned __int64 dataidx;
    SEventCI();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SEventCI) == 64, "sizeof NRadEngine::SEventCI");
static_assert(offsetof(::NRadEngine::SEventCI, transformcshandle) == 0, "offsetof NRadEngine::SEventCI::transformcshandle");
static_assert(offsetof(::NRadEngine::SEventCI, node) == 16, "offsetof NRadEngine::SEventCI::node");
static_assert(offsetof(::NRadEngine::SEventCI, phtarget) == 24, "offsetof NRadEngine::SEventCI::phtarget");
static_assert(offsetof(::NRadEngine::SEventCI, phcallback) == 48, "offsetof NRadEngine::SEventCI::phcallback");
static_assert(offsetof(::NRadEngine::SEventCI, dataidx) == 56, "offsetof NRadEngine::SEventCI::dataidx");
namespace NRadEngine {
class CEventCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::SEventCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::SEventCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::SEventCI,::NRadEngine::SComponentID> components;
protected:
    int InitEventCI(::NRadEngine::SEventCI &, const ::NRadEngine::SEventCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    unsigned int PhysicsInside(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> &);
    void SetPhysicsActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    static unsigned int PhysEventCB(const ::NRadEngine::SPhRegionEventRecord &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SEventCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CEventCS::Category_() && a1 == ::NRadEngine::CEventCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CEventCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CEventCS::MT *> &);
    ::NRadEngine::CEventCS * GetST();
    const ::NRadEngine::CEventCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CEventCS *> &);
    ::NRadEngine::CEventCS * UnsafeGetST();
    const ::NRadEngine::CEventCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CEventCS, SEventCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SEventCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SEventCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SEventCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SEventCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SEventCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SEventCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SEventCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SEventCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SEventCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SEventCD, 2>::SaveLoadData(data, s); }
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
    virtual ::NRadEngine::SComponentID ComponentID(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h); }
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SEventCD>(*(SncaComponentData::SCombinedData<SEventCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SEventCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorResourceDataT<SEventCD>(*(SncaComponentData::SCombinedData<SEventCD> *)dest, actor); }
    void SetData(const SEventCD::SResource *p) { data = p; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::SEventCD::SProperties> *a0) { properties = a0; }
    CEventCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CEventCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void OnEnter(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SPhRegionEventRecord &);
    virtual void OnExit(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SPhRegionEventRecord &);
    void EmitOnEnter(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnEnter"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitOnExit(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnExit"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    friend class CActorInEventExpression;
};
}
static_assert(sizeof(::NRadEngine::CEventCS) == 296, "sizeof NRadEngine::CEventCS");
static_assert(offsetof(::NRadEngine::CEventCS, data) == 168, "offsetof NRadEngine::CEventCS::data");
static_assert(offsetof(::NRadEngine::CEventCS, properties) == 176, "offsetof NRadEngine::CEventCS::properties");
static_assert(offsetof(::NRadEngine::CEventCS, components) == 184, "offsetof NRadEngine::CEventCS::components");
struct NRadEngine::CEventCS::MT : public ::NRadEngine::CEventCS {
public:
};
static_assert(sizeof(::NRadEngine::CEventCS::MT) == 296, "sizeof NRadEngine::CEventCS::MT");
inline NRadEngine::SEventCI::SEventCI() : dataidx((unsigned __int64)-1) {}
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

#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void SEventCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

#include "engine/libs/containers/ccompactpool.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int SEventCD::SProperties::PlayerCollision() const { return flags.True(0x2); }
inline unsigned int SEventCD::SProperties::CameraCollision() const { return flags.True(0x4); }
inline unsigned int SEventCD::SProperties::AnyCollision() const { return flags.True(0x8); }
inline unsigned int SEventCD::SProperties::FollowActorTransform() const { return flags.True(0x40); }
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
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

#include "components/ctransformcs.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SEventCD::SProperties::ComponentType() { return RAD_SYM("ncaEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SEventCD::SProperties::DefaultName() { return ::NRadEngine::SEventCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
