#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include <stddef.h>
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPunchCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CRay; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetPunchCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { class CR14NetGameMT; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPunchCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPunchCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetPunchCD");
struct NRadEngine::NRadGame::SR14NetPunchCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPunchCD::SProperties) == 88, "sizeof NRadEngine::NRadGame::SR14NetPunchCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14NetPunchCD::SProperties::inputs");
namespace NRadEngine { namespace NRadGame {
struct SR14PunchInputMapping {
    SR14PunchInputMapping();
    SR14PunchInputMapping(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    ::NRadEngine::CSymbol64 name[2];
    unsigned __int64 binding[2];
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PunchInputMapping) == 32, "sizeof NRadEngine::NRadGame::SR14PunchInputMapping");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PunchInputMapping, name) == 0, "offsetof NRadEngine::NRadGame::SR14PunchInputMapping::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PunchInputMapping, binding) == 16, "offsetof NRadEngine::NRadGame::SR14PunchInputMapping::binding");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPunchCI {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> input;
    unsigned __int64 dataidx;
    float timingwidow[2];
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14PunchInputMapping,8> inputs[5];
    unsigned int useandscheme[5];
    unsigned int heldlastframe[2];
    unsigned int blocking;
    unsigned int lefthandblocking;
    unsigned int righthandblocking;
    unsigned int headblocking;
    unsigned int blockattemptfailed;
    float maximumblocktime;
    float blockcooldowntimer;
    float blockpunchcooldowntimer;
    float blockedpunchcooldowntimer;
    ::NRadEngine::CFuture<::NRadEngine::NRadGame::CR14NetPunchableCS::EPunchResult> hitfuture[2];
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPunchCI) == 1512, "sizeof NRadEngine::NRadGame::SR14NetPunchCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, input) == 0, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::input");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, dataidx) == 16, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, timingwidow) == 24, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::timingwidow");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, useandscheme) == 1352, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::useandscheme");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, heldlastframe) == 1372, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::heldlastframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, blocking) == 1380, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::blocking");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, lefthandblocking) == 1384, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::lefthandblocking");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, righthandblocking) == 1388, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::righthandblocking");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, headblocking) == 1392, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::headblocking");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, blockattemptfailed) == 1396, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::blockattemptfailed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, maximumblocktime) == 1400, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::maximumblocktime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, blockcooldowntimer) == 1404, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::blockcooldowntimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, blockpunchcooldowntimer) == 1408, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::blockpunchcooldowntimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, blockedpunchcooldowntimer) == 1412, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::blockedpunchcooldowntimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchCI, hitfuture) == 1416, "offsetof NRadEngine::NRadGame::SR14NetPunchCI::hitfuture");
namespace NRadEngine { namespace NRadGame {
class CR14NetPunchCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPunchCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetPunchCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CInputCS::MT * inputcs;
    ::NRadEngine::C3Vector handprev[2];
protected:
    int InitNetPunchCSCI(::NRadEngine::NRadGame::SR14NetPunchCI &, const ::NRadEngine::NRadGame::SR14NetPunchCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned int CanPunch(::NRadEngine::SCompactPoolHandle) const;
    void PunchPlayers(::NRadEngine::NRadGame::SR14NetPunchCI &, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, const ::NRadEngine::CRay &, float, float);
    unsigned int InputDown(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    unsigned int HoldingObjectThatDisablesPunch(const ::NRadEngine::NRadGame::CR14PlayerNavCS::MT *, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14NetPunchCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetPunchCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetPunchCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14NetPunchCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetPunchCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetPunchCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetPunchCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetPunchCS *> &);
    ::NRadEngine::NRadGame::CR14NetPunchCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetPunchCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetPunchCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetPunchCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetPunchCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetPunchCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetPunchCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetPunchCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetPunchCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SR14NetPunchCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14NetPunchCD>(*(CTableXT<SR14NetPunchCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NetPunchCD>(*(CTableXT<SR14NetPunchCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPunchCD::SProperties> * p) { datatable = p; }
    CR14NetPunchCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetPunchCS();
    virtual int Initialize();
    virtual int Shutdown();
    static void Disconnect(::NRadEngine::NRadGame::CR14NetGameMT &, const ::NRadEngine::NRadGame::SR14NetUserId &);
    void Update();
    unsigned int PunchHeld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    unsigned int PunchPressed(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    unsigned int PunchReleased(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    unsigned int Blocking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int HeadBlocking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LeftHandBlocking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RightHandBlocking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int BlockCooldownActive(::NRadEngine::SCompactPoolHandle) const;
    float BlockCooldownProgressPercent(::NRadEngine::SCompactPoolHandle) const;
    unsigned int BlockAttemptFailed(::NRadEngine::SCompactPoolHandle) const;
    void EmitOnLeftPunchHit(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLeftPunchHit"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnRightPunchHit(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnRightPunchHit"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLeftPunchPressed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLeftPunchPressed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnLeftPunchReleased(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnLeftPunchReleased"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnRightPunchPressed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnRightPunchPressed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnRightPunchReleased(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnRightPunchReleased"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchCS) == 336, "sizeof NRadEngine::NRadGame::CR14NetPunchCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetPunchCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetPunchCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchCS, playernav) == 288, "offsetof NRadEngine::NRadGame::CR14NetPunchCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchCS, inputcs) == 304, "offsetof NRadEngine::NRadGame::CR14NetPunchCS::inputcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchCS, handprev) == 312, "offsetof NRadEngine::NRadGame::CR14NetPunchCS::handprev");
struct NRadEngine::NRadGame::CR14NetPunchCS::MT : public ::NRadEngine::NRadGame::CR14NetPunchCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14NetPunchCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14PunchInputMapping::SR14PunchInputMapping() {}
inline SR14PunchInputMapping::SR14PunchInputMapping(CSymbol64 ln, CSymbol64 rn) { name[0] = ln; name[1] = rn; }
}}
#include "engine/libs/input/data/sinputdata.h"

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetPunchCD::SProperties::Inspect(I &inspector) {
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
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetPunchCD::SProperties::ComponentType() { return RAD_SYM("R14NetPunch"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
