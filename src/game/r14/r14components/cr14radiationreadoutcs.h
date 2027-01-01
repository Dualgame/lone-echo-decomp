#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14RadiationReadoutCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14RadiationReadoutCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SR14RadiationReadoutCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationReadoutCD) == 1, "sizeof NRadEngine::NRadGame::SR14RadiationReadoutCD");
struct NRadEngine::NRadGame::SR14RadiationReadoutCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationReadoutCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14RadiationReadoutCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14RadiationReadoutCI {
public:
    unsigned __int64 dataidx = 0xffffffffffffffff;
    ::NRadEngine::CSymbol64 gamespace = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::C3Vector posws = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hparenttf;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RadiationReadoutCS> hself;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    void Reset();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationReadoutCI) == 144, "sizeof NRadEngine::NRadGame::SR14RadiationReadoutCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationReadoutCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationReadoutCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationReadoutCI, gamespace) == 8, "offsetof NRadEngine::NRadGame::SR14RadiationReadoutCI::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationReadoutCI, posws) == 16, "offsetof NRadEngine::NRadGame::SR14RadiationReadoutCI::posws");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationReadoutCI, pad_) == 28, "offsetof NRadEngine::NRadGame::SR14RadiationReadoutCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationReadoutCI, htf) == 32, "offsetof NRadEngine::NRadGame::SR14RadiationReadoutCI::htf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationReadoutCI, hparenttf) == 48, "offsetof NRadEngine::NRadGame::SR14RadiationReadoutCI::hparenttf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationReadoutCI, hself) == 96, "offsetof NRadEngine::NRadGame::SR14RadiationReadoutCI::hself");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationReadoutCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RadiationReadoutCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14RadiationReadoutCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSimpleQueue<::NRadEngine::SCompactPoolHandle> active;
    ::NRadEngine::CSimpleQueue<::NRadEngine::SCompactPoolHandle> inactive;
protected:
    int InitRadiationReadoutCI(::NRadEngine::NRadGame::SR14RadiationReadoutCI &, const ::NRadEngine::NRadGame::SR14RadiationReadoutCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnGamespaceUnload(::NRadEngine::CncaGameSpace *);
    virtual void OnGamespaceDisabled(::NRadEngine::CncaGameSpace *);
    ::NRadEngine::SCompactPoolHandle SpawnInternal();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14RadiationReadoutCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RadiationReadoutCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RadiationReadoutCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14RadiationReadoutCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationReadoutCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RadiationReadoutCS * GetST();
    const ::NRadEngine::NRadGame::CR14RadiationReadoutCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationReadoutCS *> &);
    ::NRadEngine::NRadGame::CR14RadiationReadoutCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RadiationReadoutCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RadiationReadoutCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RadiationReadoutCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14RadiationReadoutCD>(*(CTableXT<SR14RadiationReadoutCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RadiationReadoutCD>(*(CTableXT<SR14RadiationReadoutCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RadiationReadoutCD::SProperties> * p) { datatable = p; }
    CR14RadiationReadoutCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RadiationReadoutCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Spawn(::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS>, ::NRadEngine::C3Vector);
    void Spawn(::NRadEngine::C3Vector);
    void DeferredSpawn(CComponentHandle<CTransformCS> a1, C3Vector a2) { CDeferredMethodQueue::SFunctor2<void, CR14RadiationReadoutCS, CComponentHandle<CTransformCS>, C3Vector>::QueueMethod(__MethodQueue(), this, &CR14RadiationReadoutCS::Spawn, a1, a2); }
    void DeferredSpawn(::NRadEngine::C3Vector posws) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14RadiationReadoutCS, ::NRadEngine::C3Vector>::QueueMethod(__MethodQueue(), this, &CR14RadiationReadoutCS::Spawn, posws);
    }
    void Remove(::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RadiationReadoutCS>);
    void DeferredRemove(CComponentHandle<CR14RadiationReadoutCS> readout) { CDeferredMethodQueue::SFunctor1<void, CR14RadiationReadoutCS, CComponentHandle<CR14RadiationReadoutCS>>::QueueMethod(__MethodQueue(), this, &CR14RadiationReadoutCS::Remove, readout); }
    void RemoveAll();
    void DeferredRemoveAll() {
        ::NRadEngine::CDeferredMethodQueue::SFunctor0<void, CR14RadiationReadoutCS>::QueueMethod(__MethodQueue(), this, &CR14RadiationReadoutCS::RemoveAll);
    }
    void EmitSpawned(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Spawned"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitEnabled(::NRadEngine::SCompactPoolHandle) const;
    void EmitDisabled(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Disabled"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitDestroyed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Destroyed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationReadoutCS) == 368, "sizeof NRadEngine::NRadGame::CR14RadiationReadoutCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationReadoutCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14RadiationReadoutCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationReadoutCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14RadiationReadoutCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationReadoutCS, active) == 288, "offsetof NRadEngine::NRadGame::CR14RadiationReadoutCS::active");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationReadoutCS, inactive) == 328, "offsetof NRadEngine::NRadGame::CR14RadiationReadoutCS::inactive");
struct NRadEngine::NRadGame::CR14RadiationReadoutCS::MT : public ::NRadEngine::NRadGame::CR14RadiationReadoutCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationReadoutCS::MT) == 368, "sizeof NRadEngine::NRadGame::CR14RadiationReadoutCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RadiationReadoutCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationReadoutCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/components/ccomponenthandle.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RadiationReadoutCD::SProperties::ComponentType() { return RAD_SYM("R14RadiationReadout"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
