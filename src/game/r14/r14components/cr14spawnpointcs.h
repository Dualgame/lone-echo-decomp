#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { struct SR14SpawnPointCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14SpawnPointCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { namespace NRadGame { class CR14Game; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SpawnPointCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpawnPointCD) == 1, "sizeof NRadEngine::NRadGame::SR14SpawnPointCD");
struct NRadEngine::NRadGame::SR14SpawnPointCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 checkpointevent;
    ::NRadEngine::CTransfQ transform;
    unsigned short id;
    ::NRadEngine::SPad<6> pad_;
    SProperties();
    unsigned int Primary() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(checkpointevent);
        RAD_INSPECT(transform);
        RAD_INSPECT(id);
        RAD_INSPECT(pad_);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "Primary");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties) == 80, "sizeof NRadEngine::NRadGame::SR14SpawnPointCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties, checkpointevent) == 32, "offsetof NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::checkpointevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties, transform) == 40, "offsetof NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties, id) == 72, "offsetof NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::id");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties, pad_) == 74, "offsetof NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14SpawnPointCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 checkpointevtid;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    SR14SpawnPointCI();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpawnPointCI) == 32, "sizeof NRadEngine::NRadGame::SR14SpawnPointCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnPointCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14SpawnPointCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnPointCI, checkpointevtid) == 8, "offsetof NRadEngine::NRadGame::SR14SpawnPointCI::checkpointevtid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpawnPointCI, htransform) == 16, "offsetof NRadEngine::NRadGame::SR14SpawnPointCI::htransform");
namespace NRadEngine { namespace NRadGame {
class CR14SpawnPointCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SpawnPointCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::SCompactPoolHandle primaryspawnhandle;
    ::NRadEngine::SCompactPoolHandle currspawnhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playercshandle;
protected:
    int InitSpawnPointCI(::NRadEngine::NRadGame::SR14SpawnPointCI &, const ::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SpawnPointCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SpawnPointCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14SpawnPointCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SpawnPointCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SpawnPointCS * GetST();
    const ::NRadEngine::NRadGame::CR14SpawnPointCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SpawnPointCS *> &);
    ::NRadEngine::NRadGame::CR14SpawnPointCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SpawnPointCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14SpawnPointCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SpawnPointCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SpawnPointCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SpawnPointCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14SpawnPointCD>(*(CTableXT<SR14SpawnPointCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14SpawnPointCD>(*(CTableXT<SR14SpawnPointCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties> * p) { datatable = p; }
    CR14SpawnPointCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SpawnPointCS();
    virtual int Initialize();
    virtual int Shutdown();
    ::NRadEngine::CTransfQ TransformWorld(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ TransformWorld() const;
    unsigned int ComponentFromIdx(unsigned short, ::NRadEngine::SCompactPoolHandle &) const;
    void ResetPlayer();
    void ResetPlayerLastSpawnPoint();
    void SetCurrent(::NRadEngine::SCompactPoolHandle);
    unsigned int SetCurrent(unsigned short);
    unsigned int CheckpointEvent(const ::NRadEngine::SComponentEvent &);
    static void CycleSpawnPoint(::NRadEngine::NRadGame::CR14Game &, unsigned int);
    unsigned short NumSpawnPoints() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpawnPointCS) == 344, "sizeof NRadEngine::NRadGame::CR14SpawnPointCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpawnPointCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14SpawnPointCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpawnPointCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14SpawnPointCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpawnPointCS, primaryspawnhandle) == 288, "offsetof NRadEngine::NRadGame::CR14SpawnPointCS::primaryspawnhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpawnPointCS, currspawnhandle) == 292, "offsetof NRadEngine::NRadGame::CR14SpawnPointCS::currspawnhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SpawnPointCS, playercshandle) == 296, "offsetof NRadEngine::NRadGame::CR14SpawnPointCS::playercshandle");
struct NRadEngine::NRadGame::CR14SpawnPointCS::MT : public ::NRadEngine::NRadGame::CR14SpawnPointCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SpawnPointCS::MT) == 344, "sizeof NRadEngine::NRadGame::CR14SpawnPointCS::MT");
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
inline unsigned int CR14SpawnPointCS::ComponentFromIdx(unsigned short idx, SCompactPoolHandle &hcomp) const
{
    if (idx < components.numitems) {
        hcomp = components.HandleFromCompactIndex(idx);
        return 1;
    }
    return 0;
}
}}

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
inline CTransfQ CR14SpawnPointCS::TransformWorld(SCompactPoolHandle handle) const {
    SR14SpawnPointCI &ci = components.Get(handle);
    return ci.htransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.htransform.Component());
}
inline CTransfQ CR14SpawnPointCS::TransformWorld() const { return TransformWorld(currspawnhandle); }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::SProperties() : checkpointevent(::NRadEngine::CSymbol64((__int64)-1)) {}
inline NRadEngine::NRadGame::SR14SpawnPointCI::SR14SpawnPointCI() : dataidx(0xffffffffffffffff), checkpointevtid(0xffffffffffffffff) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::ComponentType() { return RAD_SYM("R14SpawnPoint"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14SpawnPointCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
