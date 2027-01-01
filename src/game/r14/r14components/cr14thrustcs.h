#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14ThrustCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ThrustCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14ThrustCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ThrustCD) == 1, "sizeof NRadEngine::NRadGame::SR14ThrustCD");
struct NRadEngine::NRadGame::SR14ThrustCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTransfQ refpoint;
    float maxspeed;
    float accel;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(refpoint);
        RAD_INSPECT(maxspeed);
        RAD_INSPECT(accel);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ThrustCD::SProperties) == 72, "sizeof NRadEngine::NRadGame::SR14ThrustCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCD::SProperties, refpoint) == 32, "offsetof NRadEngine::NRadGame::SR14ThrustCD::SProperties::refpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCD::SProperties, maxspeed) == 64, "offsetof NRadEngine::NRadGame::SR14ThrustCD::SProperties::maxspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCD::SProperties, accel) == 68, "offsetof NRadEngine::NRadGame::SR14ThrustCD::SProperties::accel");
namespace NRadEngine { namespace NRadGame {
struct SR14ThrustCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle physics;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle transform;
    unsigned int washeld;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ThrustCI) == 24, "sizeof NRadEngine::NRadGame::SR14ThrustCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14ThrustCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCI, physics) == 8, "offsetof NRadEngine::NRadGame::SR14ThrustCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCI, touchinteract) == 12, "offsetof NRadEngine::NRadGame::SR14ThrustCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCI, transform) == 16, "offsetof NRadEngine::NRadGame::SR14ThrustCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrustCI, washeld) == 20, "offsetof NRadEngine::NRadGame::SR14ThrustCI::washeld");
namespace NRadEngine { namespace NRadGame {
class CR14ThrustCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ThrustCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ThrustCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
protected:
    int InitThrustCI(::NRadEngine::NRadGame::SR14ThrustCI &, const ::NRadEngine::NRadGame::SR14ThrustCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ThrustCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ThrustCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ThrustCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14ThrustCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14ThrustCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ThrustCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ThrustCS * GetST();
    const ::NRadEngine::NRadGame::CR14ThrustCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ThrustCS *> &);
    ::NRadEngine::NRadGame::CR14ThrustCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ThrustCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ThrustCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ThrustCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ThrustCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ThrustCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ThrustCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ThrustCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ThrustCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ThrustCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ThrustCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ThrustCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ThrustCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14ThrustCD>(*(CTableXT<SR14ThrustCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ThrustCD>(*(CTableXT<SR14ThrustCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ThrustCD::SProperties> *a0) { datatable = a0; }
    CR14ThrustCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ThrustCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ThrustCS) == 336, "sizeof NRadEngine::NRadGame::CR14ThrustCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrustCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14ThrustCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrustCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14ThrustCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ThrustCS, playernav) == 288, "offsetof NRadEngine::NRadGame::CR14ThrustCS::playernav");
struct NRadEngine::NRadGame::CR14ThrustCS::MT : public ::NRadEngine::NRadGame::CR14ThrustCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ThrustCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14ThrustCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14ThrustCS::CR14ThrustCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(nullptr), components(), playernav() {}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14ThrustCD::SProperties::SProperties() : accel(0.0f) { maxspeed = 0.0f; }

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ThrustCD::SProperties::ComponentType() { return RAD_SYM("R14Thrust"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14ThrustCS::~CR14ThrustCS() {}
}}
