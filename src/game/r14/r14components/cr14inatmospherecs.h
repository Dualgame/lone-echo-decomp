#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14InAtmosphereCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14InAtmosphereCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14InAtmosphereCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14InAtmosphereCD) == 1, "sizeof NRadEngine::NRadGame::SR14InAtmosphereCD");
struct NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int startinatmosphere;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties, startinatmosphere) == 32, "offsetof NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties::startinatmosphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14InAtmosphereCI {
public:
    unsigned int inatmosphere;
    ::NRadEngine::SPad<4> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14InAtmosphereCI) == 8, "sizeof NRadEngine::NRadGame::SR14InAtmosphereCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InAtmosphereCI, inatmosphere) == 0, "offsetof NRadEngine::NRadGame::SR14InAtmosphereCI::inatmosphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InAtmosphereCI, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14InAtmosphereCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14InAtmosphereCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14InAtmosphereCI,::NRadEngine::SComponentID> components;
protected:
    int InitInAtmosphereCI(::NRadEngine::NRadGame::SR14InAtmosphereCI &, const ::NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InAtmosphereCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14InAtmosphereCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14InAtmosphereCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14InAtmosphereCS::MT *> &);
    ::NRadEngine::NRadGame::CR14InAtmosphereCS * GetST();
    const ::NRadEngine::NRadGame::CR14InAtmosphereCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14InAtmosphereCS *> &);
    ::NRadEngine::NRadGame::CR14InAtmosphereCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14InAtmosphereCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14InAtmosphereCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14InAtmosphereCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14InAtmosphereCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14InAtmosphereCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14InAtmosphereCD>(*(CTableXT<SR14InAtmosphereCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14InAtmosphereCD>(*(CTableXT<SR14InAtmosphereCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties> *a0) { datatable = a0; }
    CR14InAtmosphereCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14InAtmosphereCS();
    virtual int Initialize();
    virtual int Shutdown();
    unsigned int InAtmosphere(::NRadEngine::SCompactPoolHandle) const;
    void SetInAtmosphere(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetInAtmosphere(SCompactPoolHandle h, unsigned int f) {
        CDeferredMethodQueue::SFunctor2<void,CR14InAtmosphereCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14InAtmosphereCS::SetInAtmosphere, h, f);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InAtmosphereCS) == 288, "sizeof NRadEngine::NRadGame::CR14InAtmosphereCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InAtmosphereCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14InAtmosphereCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InAtmosphereCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14InAtmosphereCS::components");
struct NRadEngine::NRadGame::CR14InAtmosphereCS::MT : public ::NRadEngine::NRadGame::CR14InAtmosphereCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14InAtmosphereCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14InAtmosphereCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14InAtmosphereCS::CR14InAtmosphereCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14InAtmosphereCD::SProperties::SProperties() { startinatmosphere = 1; }
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InAtmosphereCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(startinatmosphere);
    RAD_INSPECT(pad_);
    return 0;
}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14InAtmosphereCS::InAtmosphere(SCompactPoolHandle h) const { return components.Get(h).inatmosphere; }
inline void CR14InAtmosphereCS::SetInAtmosphere(SCompactPoolHandle h, unsigned int f) { components.Get(h).inatmosphere = f; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14InAtmosphereCD::SProperties::ComponentType() { return RAD_SYM("R14InAtmosphere"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14InAtmosphereCS::~CR14InAtmosphereCS() {}
}}
