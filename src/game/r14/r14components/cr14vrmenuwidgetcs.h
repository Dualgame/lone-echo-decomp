#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/numerics/cobb.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14VRMenuWidgetCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14VRMenuWidgetCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14VRMenuWidgetCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14VRMenuWidgetCD) == 1, "sizeof NRadEngine::NRadGame::SR14VRMenuWidgetCD");
struct NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::COBB box;
    ::NRadEngine::CSymbol64 startlookevent;
    ::NRadEngine::CSymbol64 stoplookevent;
    ::NRadEngine::CSymbol64 activateevent;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(box);
        RAD_INSPECT(startlookevent);
        RAD_INSPECT(stoplookevent);
        RAD_INSPECT(activateevent);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties) == 96, "sizeof NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties, box) == 32, "offsetof NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties::box");
static_assert(offsetof(::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties, startlookevent) == 72, "offsetof NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties::startlookevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties, stoplookevent) == 80, "offsetof NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties::stoplookevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties, activateevent) == 88, "offsetof NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties::activateevent");
namespace NRadEngine { namespace NRadGame {
struct SR14VRMenuWidgetCI {
public:
    unsigned __int64 dataidx;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14VRMenuWidgetCI) == 8, "sizeof NRadEngine::NRadGame::SR14VRMenuWidgetCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14VRMenuWidgetCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14VRMenuWidgetCI::dataidx");
namespace NRadEngine { namespace NRadGame {
class CR14VRMenuWidgetCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CSymbol64 kEventNames[14];
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14VRMenuWidgetCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::SCompactPoolHandle activewidget;
    float pausetimer;
    ::NRadEngine::CInputListener input;
    unsigned __int64 eventcbhandle;
    __int64 pendingevent;
protected:
    int InitVRMenuWidgetCI(::NRadEngine::NRadGame::SR14VRMenuWidgetCI &, const ::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void BindInput();
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14VRMenuWidgetCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14VRMenuWidgetCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14VRMenuWidgetCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14VRMenuWidgetCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14VRMenuWidgetCS::MT *> &);
    ::NRadEngine::NRadGame::CR14VRMenuWidgetCS * GetST();
    const ::NRadEngine::NRadGame::CR14VRMenuWidgetCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14VRMenuWidgetCS *> &);
    ::NRadEngine::NRadGame::CR14VRMenuWidgetCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14VRMenuWidgetCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14VRMenuWidgetCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14VRMenuWidgetCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14VRMenuWidgetCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14VRMenuWidgetCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14VRMenuWidgetCD>(*(CTableXT<SR14VRMenuWidgetCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14VRMenuWidgetCD>(*(CTableXT<SR14VRMenuWidgetCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties> * p) { datatable = p; }
    CR14VRMenuWidgetCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14VRMenuWidgetCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void OnEnabledAfterComponents();
    void Update();
    void UpdateExclusive();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS) == 568, "sizeof NRadEngine::NRadGame::CR14VRMenuWidgetCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, kEventNames) == 168, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::kEventNames");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, datatable) == 280, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, components) == 288, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, activewidget) == 400, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::activewidget");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, pausetimer) == 404, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::pausetimer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, input) == 408, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::input");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, eventcbhandle) == 552, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::eventcbhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS, pendingevent) == 560, "offsetof NRadEngine::NRadGame::CR14VRMenuWidgetCS::pendingevent");
struct NRadEngine::NRadGame::CR14VRMenuWidgetCS::MT : public ::NRadEngine::NRadGame::CR14VRMenuWidgetCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14VRMenuWidgetCS::MT) == 568, "sizeof NRadEngine::NRadGame::CR14VRMenuWidgetCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14VRMenuWidgetCD::SProperties::SProperties() { startlookevent = ::NRadEngine::kEmptySymbol; stoplookevent = ::NRadEngine::kEmptySymbol; activateevent = ::NRadEngine::kEmptySymbol; }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14VRMenuWidgetCS::InitVRMenuWidgetCI(::NRadEngine::NRadGame::SR14VRMenuWidgetCI & ci, const ::NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14VRMenuWidgetCD::SProperties::ComponentType() { return RAD_SYM("R14VRMenuWidget"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
