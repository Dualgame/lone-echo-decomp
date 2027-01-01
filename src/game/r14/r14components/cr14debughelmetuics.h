#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14DebugHelmetUICI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14DebugHelmetUICS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14DebugHelmetUICD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DebugHelmetUICD) == 1, "sizeof NRadEngine::NRadGame::SR14DebugHelmetUICD");
struct NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::CSymbol64> helmets;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties) == 88, "sizeof NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties, helmets) == 32, "offsetof NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties::helmets");
namespace NRadEngine { namespace NRadGame {
struct SR14DebugHelmetUICI {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DebugHelmetUICI) == 1, "sizeof NRadEngine::NRadGame::SR14DebugHelmetUICI");
namespace NRadEngine { namespace NRadGame {
class CR14DebugHelmetUICS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14DebugHelmetUICI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hmodel;
    unsigned __int64 currentlyactive;
protected:
    int InitHelmetCI(::NRadEngine::NRadGame::SR14DebugHelmetUICI &, const ::NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void SetHelmetToActive(unsigned __int64, unsigned int);
    void SetHelmetToActive(unsigned __int64);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DebugHelmetUICS::Category_() && a1 == ::NRadEngine::NRadGame::CR14DebugHelmetUICS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14DebugHelmetUICS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14DebugHelmetUICS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DebugHelmetUICS::MT *> &);
    ::NRadEngine::NRadGame::CR14DebugHelmetUICS * GetST();
    const ::NRadEngine::NRadGame::CR14DebugHelmetUICS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DebugHelmetUICS *> &);
    ::NRadEngine::NRadGame::CR14DebugHelmetUICS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14DebugHelmetUICS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14DebugHelmetUICD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14DebugHelmetUICD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14DebugHelmetUICD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DebugHelmetUICD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14DebugHelmetUICD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DebugHelmetUICD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DebugHelmetUICD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14DebugHelmetUICD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DebugHelmetUICD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DebugHelmetUICD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14DebugHelmetUICD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14DebugHelmetUICD>(*(CTableXT<SR14DebugHelmetUICD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14DebugHelmetUICD>(*(CTableXT<SR14DebugHelmetUICD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties> * p) { datatable = p; }
    CR14DebugHelmetUICS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14DebugHelmetUICS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    unsigned int IsUsingInteract(::NRadEngine::SCompactPoolHandle);
    unsigned int IsSyncing(::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DebugHelmetUICS) == 312, "sizeof NRadEngine::NRadGame::CR14DebugHelmetUICS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DebugHelmetUICS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14DebugHelmetUICS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DebugHelmetUICS, components) == 176, "offsetof NRadEngine::NRadGame::CR14DebugHelmetUICS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DebugHelmetUICS, hmodel) == 288, "offsetof NRadEngine::NRadGame::CR14DebugHelmetUICS::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DebugHelmetUICS, currentlyactive) == 304, "offsetof NRadEngine::NRadGame::CR14DebugHelmetUICS::currentlyactive");
struct NRadEngine::NRadGame::CR14DebugHelmetUICS::MT : public ::NRadEngine::NRadGame::CR14DebugHelmetUICS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14DebugHelmetUICS::MT) == 312, "sizeof NRadEngine::NRadGame::CR14DebugHelmetUICS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14DebugHelmetUICD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(helmets, "helmets");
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
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cmodelcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties::ComponentType() { return RAD_SYM("R14DebugHelmetUI"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SR14DebugHelmetUICD::SProperties::SProperties() {}
