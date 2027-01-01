#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14NetVoipBroadcasterCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetVoipBroadcasterCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetVoipBroadcasterCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetVoipBroadcasterCD");
struct NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties) == 88, "sizeof NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties::inputs");
namespace NRadEngine { namespace NRadGame {
struct SR14NetVoipBroadcasterCI {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> input;
    unsigned short dataidx;
    unsigned short voipframe : 10;
    unsigned short unused : 6;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    float *micscrapsbuf;
    unsigned __int64 micscrapsused;
    unsigned __int64 inputbinding;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI) == 48, "sizeof NRadEngine::NRadGame::SR14NetVoipBroadcasterCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI, input) == 0, "offsetof NRadEngine::NRadGame::SR14NetVoipBroadcasterCI::input");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI, dataidx) == 16, "offsetof NRadEngine::NRadGame::SR14NetVoipBroadcasterCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI, userid) == 20, "offsetof NRadEngine::NRadGame::SR14NetVoipBroadcasterCI::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI, micscrapsbuf) == 24, "offsetof NRadEngine::NRadGame::SR14NetVoipBroadcasterCI::micscrapsbuf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI, micscrapsused) == 32, "offsetof NRadEngine::NRadGame::SR14NetVoipBroadcasterCI::micscrapsused");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI, inputbinding) == 40, "offsetof NRadEngine::NRadGame::SR14NetVoipBroadcasterCI::inputbinding");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipBroadcasterCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CInputCS::MT * inputcs;
    unsigned __int64 voipmailboxid;
    unsigned int hadmic;
    unsigned int waswearingheadset;
protected:
    int InitCI(::NRadEngine::NRadGame::SR14NetVoipBroadcasterCI &, const ::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS *> &);
    ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetVoipBroadcasterCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetVoipBroadcasterCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetVoipBroadcasterCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetVoipBroadcasterCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetVoipBroadcasterCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetVoipBroadcasterCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetVoipBroadcasterCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SR14NetVoipBroadcasterCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14NetVoipBroadcasterCD>(*(CTableXT<SR14NetVoipBroadcasterCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NetVoipBroadcasterCD>(*(CTableXT<SR14NetVoipBroadcasterCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties> * p) { datatable = p; }
    CR14NetVoipBroadcasterCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetVoipBroadcasterCS();
    void Connect(::NRadEngine::SActor, ::NRadEngine::NRadGame::SR14NetUserId);
    void Disconnect(::NRadEngine::SActor);
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void UpdateEncode();
    void OutputSystemUI();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS) == 312, "sizeof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS, inputcs) == 288, "offsetof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::inputcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS, voipmailboxid) == 296, "offsetof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::voipmailboxid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS, hadmic) == 304, "offsetof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::hadmic");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS, waswearingheadset) == 308, "offsetof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::waswearingheadset");
struct NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::MT : public ::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::MT) == 312, "sizeof NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/input/data/sinputdata.h"

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetVoipBroadcasterCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(inputs, "inputs");
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14NetVoipBroadcasterCS::RemoveReferences() { return CComponentSystem::RemoveReferences(); }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties::ComponentType() { return RAD_SYM("R14NetVoipBroadcaster"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
