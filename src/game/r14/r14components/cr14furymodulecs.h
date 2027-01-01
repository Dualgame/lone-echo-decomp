#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14FuryModuleCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14FuryModuleCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14FuryModuleCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryModuleCD) == 1, "sizeof NRadEngine::NRadGame::SR14FuryModuleCD");
struct NRadEngine::NRadGame::SR14FuryModuleCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryModuleCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14FuryModuleCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14FuryModuleCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> trans;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> phys;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryModuleCI) == 40, "sizeof NRadEngine::NRadGame::SR14FuryModuleCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryModuleCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14FuryModuleCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryModuleCI, trans) == 8, "offsetof NRadEngine::NRadGame::SR14FuryModuleCI::trans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryModuleCI, phys) == 24, "offsetof NRadEngine::NRadGame::SR14FuryModuleCI::phys");
namespace NRadEngine { namespace NRadGame {
class CR14FuryModuleCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> player;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FuryModuleCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14FuryModuleCI,::NRadEngine::SComponentID> components;
protected:
    int InitFuryModuleCI(::NRadEngine::NRadGame::SR14FuryModuleCI &, const ::NRadEngine::NRadGame::SR14FuryModuleCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14FuryModuleCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FuryModuleCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14FuryModuleCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14FuryModuleCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14FuryModuleCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryModuleCS::MT *> &);
    ::NRadEngine::NRadGame::CR14FuryModuleCS * GetST();
    const ::NRadEngine::NRadGame::CR14FuryModuleCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryModuleCS *> &);
    ::NRadEngine::NRadGame::CR14FuryModuleCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14FuryModuleCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14FuryModuleCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14FuryModuleCD, 0>::SaveLoadData(data, s); }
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const {
        return SComponentGUID(gamespace->LevelName(), components.Owner(handle));
    }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14FuryModuleCD>(*(CTableXT<SR14FuryModuleCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14FuryModuleCD>(*(CTableXT<SR14FuryModuleCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FuryModuleCD::SProperties> * p) { datatable = p; }
    CR14FuryModuleCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14FuryModuleCS();
    virtual int Initialize();
    virtual int Shutdown();
    void UpdateGlobal();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryModuleCS) == 336, "sizeof NRadEngine::NRadGame::CR14FuryModuleCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryModuleCS, player) == 168, "offsetof NRadEngine::NRadGame::CR14FuryModuleCS::player");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryModuleCS, datatable) == 216, "offsetof NRadEngine::NRadGame::CR14FuryModuleCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryModuleCS, components) == 224, "offsetof NRadEngine::NRadGame::CR14FuryModuleCS::components");
struct NRadEngine::NRadGame::CR14FuryModuleCS::MT : public ::NRadEngine::NRadGame::CR14FuryModuleCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryModuleCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14FuryModuleCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14FuryModuleCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14FuryModuleCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14FuryModuleCS::GlobalGetST(CTable<CR14FuryModuleCS *> &systems) { return GlobalGetSTInternal<CR14FuryModuleCS>(systems); }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14FuryModuleCD::SProperties::ComponentType() { return RAD_SYM("R14FuryModule"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
