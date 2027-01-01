#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ceventcs.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14KillVolCS; }}
namespace NRadEngine { struct SPhRegionEventRecord; }
namespace NRadEngine { namespace NRadGame {
struct SR14KillVolCD {
public:
    struct SResource;
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14KillVolCD) == 1, "sizeof NRadEngine::NRadGame::SR14KillVolCD");
struct NRadEngine::NRadGame::SR14KillVolCD::SProperties : public ::NRadEngine::SEventCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float dps;
    unsigned int damageapplied;
    unsigned int damagetype;
    unsigned int limb;
    SProperties();
    unsigned int PropCollision() const;
    unsigned int Instant();
    unsigned int DamageOnEnter();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SEventCD::SProperties::Inspect(inspector));
        RAD_INSPECT(dps);
        RAD_INSPECT(damageapplied);
        RAD_INSPECT(damagetype);
        RAD_INSPECT(limb);
        RAD_INSPECT_FLAG(flags.flags[0], 0x80u, "PropCollision");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14KillVolCD::SProperties) == 176, "sizeof NRadEngine::NRadGame::SR14KillVolCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillVolCD::SProperties, dps) == 160, "offsetof NRadEngine::NRadGame::SR14KillVolCD::SProperties::dps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillVolCD::SProperties, damageapplied) == 164, "offsetof NRadEngine::NRadGame::SR14KillVolCD::SProperties::damageapplied");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillVolCD::SProperties, damagetype) == 168, "offsetof NRadEngine::NRadGame::SR14KillVolCD::SProperties::damagetype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillVolCD::SProperties, limb) == 172, "offsetof NRadEngine::NRadGame::SR14KillVolCD::SProperties::limb");
struct NRadEngine::NRadGame::SR14KillVolCD::SResource : public ::NRadEngine::SEventCD::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14KillVolCD::SProperties> killeventdatatable;
    int Grow(const ::NRadEngine::NRadGame::SR14KillVolCD::SProperties &);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SEventCD::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(killeventdatatable, "killeventdatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14KillVolCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14KillVolCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillVolCD::SResource, killeventdatatable) == 152, "offsetof NRadEngine::NRadGame::SR14KillVolCD::SResource::killeventdatatable");
namespace NRadEngine { namespace NRadGame {
class CR14KillVolCS : public ::NRadEngine::CEventCS {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14KillVolCD::SProperties> * killdatatable;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::SActorGUID> > targettables;
    ::NRadEngine::CBitMap killdisabled;
protected:
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    ::NRadEngine::CTable<::NRadEngine::SActorGUID> & Targets(unsigned __int64) const;
    void AddTarget(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>);
    void RemoveTarget(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>);
    void DeferredAddTarget(SCompactPoolHandle a1, CComponentHandle<CPhysicsCS> a2) { CDeferredMethodQueue::SFunctor2<void, CR14KillVolCS, SCompactPoolHandle, CComponentHandle<CPhysicsCS>>::QueueMethod(__MethodQueue(), this, &CR14KillVolCS::AddTarget, a1, a2); }
    void DeferredRemoveTarget(SCompactPoolHandle a1, CComponentHandle<CPhysicsCS> a2) { CDeferredMethodQueue::SFunctor2<void, CR14KillVolCS, SCompactPoolHandle, CComponentHandle<CPhysicsCS>>::QueueMethod(__MethodQueue(), this, &CR14KillVolCS::RemoveTarget, a1, a2); }
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::NRadGame::CR14KillVolCS::Category_() && type == ::NRadEngine::NRadGame::CR14KillVolCS::Identity_())
            return 1;
        return ::NRadEngine::CEventCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CR14KillVolCS::StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14KillVolCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14KillVolCS::MT *> &);
    ::NRadEngine::NRadGame::CR14KillVolCS * GetST();
    const ::NRadEngine::NRadGame::CR14KillVolCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14KillVolCS *> &);
    ::NRadEngine::NRadGame::CR14KillVolCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14KillVolCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { CEventCS::data = (const SEventCD::SResource *)p; killdatatable = (const CTableXT<SR14KillVolCD::SProperties> *)((const char *)p + 0x98); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14KillVolCD, 2>::CreateData(); }
    virtual void *CreateData() const;
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14KillVolCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14KillVolCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14KillVolCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14KillVolCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14KillVolCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14KillVolCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14KillVolCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14KillVolCD, 2>::SaveLoadData(data, s); }
    CR14KillVolCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14KillVolCS();
    void SetData(const ::NRadEngine::NRadGame::SR14KillVolCD::SResource *);
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14KillVolCD::SProperties> *);
    void Update();
    void EnableKill(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int KillEnabled(::NRadEngine::SCompactPoolHandle) const;
    virtual void OnEnter(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SPhRegionEventRecord &);
    virtual void OnExit(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SPhRegionEventRecord &);
    virtual int Initialize();
    virtual int Shutdown();
    void DeferredEnableKill(SCompactPoolHandle component, unsigned int enable) { CDeferredMethodQueue::SFunctor2<void, CR14KillVolCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14KillVolCS::EnableKill, component, enable); }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillVolCS) == 400, "sizeof NRadEngine::NRadGame::CR14KillVolCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14KillVolCS, killdatatable) == 296, "offsetof NRadEngine::NRadGame::CR14KillVolCS::killdatatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14KillVolCS, targettables) == 304, "offsetof NRadEngine::NRadGame::CR14KillVolCS::targettables");
static_assert(offsetof(::NRadEngine::NRadGame::CR14KillVolCS, killdisabled) == 360, "offsetof NRadEngine::NRadGame::CR14KillVolCS::killdisabled");
struct NRadEngine::NRadGame::CR14KillVolCS::MT : public ::NRadEngine::NRadGame::CR14KillVolCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillVolCS::MT) == 400, "sizeof NRadEngine::NRadGame::CR14KillVolCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline ::NRadEngine::CSymbol64 CR14KillVolCS::Identity_() { return SR14KillVolCD::SProperties::ComponentType(); }
}}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14KillVolCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14KillVolCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14KillVolCD::SProperties::Instant() { return damageapplied == 0; }
inline unsigned int SR14KillVolCD::SProperties::DamageOnEnter() { return damageapplied == 2; }
}}

#include "engine/libs/components/ceventcs.h"

namespace NRadEngine { namespace NRadGame {
inline void CR14KillVolCS::OnComponentEnabled(SCompactPoolHandle hpool) {
    CEventCS::OnComponentEnabled(hpool);
    const unsigned short index = components.GetEntryIndex(hpool);
    killdisabled.Clear(index);
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14KillVolCS::OnComponentDisabled(SCompactPoolHandle hpool) {
    CEventCS::OnComponentDisabled(hpool);
    const unsigned short index = components.GetEntryIndex(hpool);
    killdisabled.Set(index);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14KillVolCS::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline void *CR14KillVolCS::CreateData() const { return CComponentSystem::SDataFactory<SR14KillVolCD, 2>::CreateData(); }
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline int SR14KillVolCD::SResource::Grow(const SProperties &entry) {
    RAD_RETURN_ON_ERROR(SEventCD::SResource::Grow(entry));
    killeventdatatable.Grow(entry);
    return 0;
}
}}

inline NRadEngine::NRadGame::CR14KillVolCS::~CR14KillVolCS() {}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14KillVolCS::Category_() { return ::NRadEngine::CEventCS::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14KillVolCD::SProperties::ComponentType() { return RAD_SYM("R14KillVol"); }
