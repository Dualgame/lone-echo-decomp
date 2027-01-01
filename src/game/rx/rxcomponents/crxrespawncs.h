#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { struct SActorComponentPair; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CRxRespawnCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SRxRespawnCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CRxRespawnTargetCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C3Vector; }
#include "engine/libs/containers/ccallback.h"
namespace NRadEngine { namespace NRadGame {
struct SRxRespawnCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxRespawnCD) == 1, "sizeof NRadEngine::NRadGame::SRxRespawnCD");
struct NRadEngine::NRadGame::SRxRespawnCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned __int64 limit;
    float timeoffscreen;
    float distance;
    ::NRadEngine::CTable<::NRadEngine::SActorComponentPair> targets;
    ::NRadEngine::CTransfQ originaltf;
    SProperties() : limit(0), timeoffscreen(3.0f), distance(3.0f) {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SRxRespawnCD::SProperties) == 136, "sizeof NRadEngine::NRadGame::SRxRespawnCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCD::SProperties, limit) == 32, "offsetof NRadEngine::NRadGame::SRxRespawnCD::SProperties::limit");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCD::SProperties, timeoffscreen) == 40, "offsetof NRadEngine::NRadGame::SRxRespawnCD::SProperties::timeoffscreen");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCD::SProperties, distance) == 44, "offsetof NRadEngine::NRadGame::SRxRespawnCD::SProperties::distance");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCD::SProperties, targets) == 48, "offsetof NRadEngine::NRadGame::SRxRespawnCD::SProperties::targets");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCD::SProperties, originaltf) == 104, "offsetof NRadEngine::NRadGame::SRxRespawnCD::SProperties::originaltf");
namespace NRadEngine { namespace NRadGame {
struct SRxRespawnCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 current = 0xffffffffffffffff;
    unsigned __int64 respawnsremaining;
    ::NRadEngine::C3Vector lastlsrespawn;
    float timeoffscreen = 0.0f;
    float playerdist = 0.0f;
    ::NRadEngine::SPad<4> pad_;
    unsigned int ready = 0;
    unsigned int respawning = 0;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CRxRespawnCS> hself;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxRespawnCI) == 120, "sizeof NRadEngine::NRadGame::SRxRespawnCI");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SRxRespawnCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, current) == 8, "offsetof NRadEngine::NRadGame::SRxRespawnCI::current");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, respawnsremaining) == 16, "offsetof NRadEngine::NRadGame::SRxRespawnCI::respawnsremaining");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, lastlsrespawn) == 24, "offsetof NRadEngine::NRadGame::SRxRespawnCI::lastlsrespawn");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, timeoffscreen) == 36, "offsetof NRadEngine::NRadGame::SRxRespawnCI::timeoffscreen");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, playerdist) == 40, "offsetof NRadEngine::NRadGame::SRxRespawnCI::playerdist");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, pad_) == 44, "offsetof NRadEngine::NRadGame::SRxRespawnCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, ready) == 48, "offsetof NRadEngine::NRadGame::SRxRespawnCI::ready");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, respawning) == 52, "offsetof NRadEngine::NRadGame::SRxRespawnCI::respawning");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, hself) == 56, "offsetof NRadEngine::NRadGame::SRxRespawnCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnCI, htransform) == 104, "offsetof NRadEngine::NRadGame::SRxRespawnCI::htransform");
namespace NRadEngine { namespace NRadGame {
class CRxRespawnCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SListener;
    struct SRespawnParams;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SRxRespawnCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SRxRespawnCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTransfQ cameratrans;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CRxRespawnCS::SListener> callbacks;
    unsigned __int64 lastcallbackhandle;
    ::NRadEngine::CTableXT<::NRadEngine::CTableXT<::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CRxRespawnTargetCS> > > respawntargets;
protected:
    int InitRespawnCI(::NRadEngine::NRadGame::SRxRespawnCI &, const ::NRadEngine::NRadGame::SRxRespawnCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SRxRespawnCD::SProperties::ComponentType(); }
    template <class T, void (T::*M)(const SRespawnParams &)> unsigned __int64 RegisterRespawnListener(T *);
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CRxRespawnCS::Category_() && a1 == ::NRadEngine::NRadGame::CRxRespawnCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CRxRespawnCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CRxRespawnCS::MT *> &);
    ::NRadEngine::NRadGame::CRxRespawnCS * GetST();
    const ::NRadEngine::NRadGame::CRxRespawnCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CRxRespawnCS *> &);
    ::NRadEngine::NRadGame::CRxRespawnCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CRxRespawnCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SRxRespawnCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SRxRespawnCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SRxRespawnCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SRxRespawnCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SRxRespawnCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SRxRespawnCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SRxRespawnCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SRxRespawnCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SRxRespawnCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SRxRespawnCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SRxRespawnCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SRxRespawnCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SRxRespawnCD>(*(CTableXT<SRxRespawnCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SRxRespawnCD>(*(CTableXT<SRxRespawnCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SRxRespawnCD::SProperties> *a0) { datatable = a0; }
    CRxRespawnCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CRxRespawnCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    unsigned __int64 RespawnsRemaining(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::C3Vector LastRespawnWorldSpace(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Respawn(::NRadEngine::SCompactPoolHandle, unsigned int);
    void Reset(::NRadEngine::SCompactPoolHandle);
    void DeferredReset(::NRadEngine::SCompactPoolHandle);
    void SetCameraTransform(::NRadEngine::CTransfQ);
    void DeferredSetCameraTransform(CTransfQ xf) { CDeferredMethodQueue::SFunctor1<void, CRxRespawnCS, CTransfQ>::QueueMethod(__MethodQueue(), this, &CRxRespawnCS::SetCameraTransform, xf); }
    void EmitOnRespawn(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnRespawn"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    template <class T0> void UnregisterRespawnListener(unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnCS) == 440, "sizeof NRadEngine::NRadGame::CRxRespawnCS");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CRxRespawnCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS, components) == 176, "offsetof NRadEngine::NRadGame::CRxRespawnCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS, cameratrans) == 288, "offsetof NRadEngine::NRadGame::CRxRespawnCS::cameratrans");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS, callbacks) == 320, "offsetof NRadEngine::NRadGame::CRxRespawnCS::callbacks");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS, lastcallbackhandle) == 376, "offsetof NRadEngine::NRadGame::CRxRespawnCS::lastcallbackhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS, respawntargets) == 384, "offsetof NRadEngine::NRadGame::CRxRespawnCS::respawntargets");
struct NRadEngine::NRadGame::CRxRespawnCS::SRespawnParams {
public:
    const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CRxRespawnCS> & hrespawn;
    const ::NRadEngine::CTransfQ & worldtf;
};
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnCS::SRespawnParams) == 16, "sizeof NRadEngine::NRadGame::CRxRespawnCS::SRespawnParams");
struct NRadEngine::NRadGame::CRxRespawnCS::SListener {
public:
    unsigned __int64 handle;
    ::NRadEngine::CCallback<::NRadEngine::NRadGame::CRxRespawnCS::SRespawnParams const &,void> callback;
    static __int64 Compare(const ::NRadEngine::NRadGame::CRxRespawnCS::SListener &, const ::NRadEngine::NRadGame::CRxRespawnCS::SListener &);
    static __int64 Compare(const ::NRadEngine::NRadGame::CRxRespawnCS::SListener &, unsigned __int64);
};
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnCS::SListener) == 24, "sizeof NRadEngine::NRadGame::CRxRespawnCS::SListener");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS::SListener, handle) == 0, "offsetof NRadEngine::NRadGame::CRxRespawnCS::SListener::handle");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnCS::SListener, callback) == 8, "offsetof NRadEngine::NRadGame::CRxRespawnCS::SListener::callback");
struct NRadEngine::NRadGame::CRxRespawnCS::MT : public ::NRadEngine::NRadGame::CRxRespawnCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnCS::MT) == 440, "sizeof NRadEngine::NRadGame::CRxRespawnCS::MT");
#include "threading/cdeferredmethodqueue.h"
#include "game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline const ::NRadEngine::C3Vector CRxRespawnCS::LastRespawnWorldSpace(::NRadEngine::SCompactPoolHandle hcomp) const {
    ::NRadEngine::CTransfQ leveltoworld;
    gamespace->ComputeLevelToWorld(leveltoworld);
    return components.Get(hcomp).lastlsrespawn * leveltoworld;
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SRxRespawnCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(limit);
    RAD_INSPECT(timeoffscreen);
    RAD_INSPECT(distance);
    RAD_INSPECT_TABLE(targets, "targets");
    RAD_INSPECT(originaltf);
    return 0;
}
}}
#include "engine/libs/runtime/data/sactorcomponentpair.h"

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SRxRespawnCD::SProperties::ComponentType() { return RAD_SYM("RxRespawn"); }
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
inline __int64 CRxRespawnCS::SListener::Compare(const SListener &a, unsigned __int64 b) { return a.handle == b ? 0 : (a.handle < b ? -1 : 1); }

template <class T, void (T::*M)(const CRxRespawnCS::SRespawnParams &)> unsigned __int64 CRxRespawnCS::RegisterRespawnListener(T *object) {
    if (callbacks.Full()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Component trying to register a respawn callback but table is full."); } while (0);
        return (unsigned __int64)-1;
    }
    CCallback<const SRespawnParams &, void> callback = CCallback<const SRespawnParams &, void>::template Create<T, M>(object);
    SListener listener = { ++lastcallbackhandle, callback };
    unsigned __int64 index = (unsigned __int64)-1;
    callbacks.template BinarySearch<SListener>(lastcallbackhandle, index);
    callbacks.Insert(index, listener, 1);
    return lastcallbackhandle;
}

template <class T> void CRxRespawnCS::UnregisterRespawnListener(unsigned __int64) {
    unsigned __int64 index = (unsigned __int64)-1;
    callbacks.template BinarySearch<SListener>(lastcallbackhandle, index);
    if (index != (unsigned __int64)-1)
        callbacks.Remove(index, 1);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ctransformcs.h"
#include "game/rx/rxcomponents/crxrespawntargetcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SRxRespawnCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SRxRespawnCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
