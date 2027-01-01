#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14HandGestureOverrideCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14HandGestureOverrideCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { namespace NRadGame {
struct SR14HandGestureOverrideCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HandGestureOverrideCD) == 1, "sizeof NRadEngine::NRadGame::SR14HandGestureOverrideCD");
struct NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14HandGestureOverrideCI {
public:
    unsigned __int64 dataidx;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HandGestureOverrideCI) == 8, "sizeof NRadEngine::NRadGame::SR14HandGestureOverrideCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HandGestureOverrideCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14HandGestureOverrideCI::dataidx");
namespace NRadEngine { namespace NRadGame {
class CR14HandGestureOverrideCS : public ::NRadEngine::CComponentSystem {
public:
    enum EGestureInputState : int { eWave = 0, eFist = 1, eGun = 2, eThumbsup = 3, eThumbsdown = 4, ePointing = 5, eBird = 6, ePeace = 7, eNone = 8 };
    struct MT;
    ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::EGestureInputState currentrightinputstate;
    ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::EGestureInputState currentleftinputstate;
    ::NRadEngine::CFixedTable<float,2> elapsedtimegesturing;
    ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,3> mostrecentgesturetargets;
    unsigned int righthandgesturing;
    unsigned int lefthandgesturing;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    unsigned int handsclose;
    ::NRadEngine::SPad<4> pad_;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HandGestureOverrideCI,::NRadEngine::SComponentID> components;
protected:
    int InitHandGestureOverrideCI(::NRadEngine::NRadGame::SR14HandGestureOverrideCI &, const ::NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HandGestureOverrideCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HandGestureOverrideCS * GetST();
    const ::NRadEngine::NRadGame::CR14HandGestureOverrideCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HandGestureOverrideCS *> &);
    ::NRadEngine::NRadGame::CR14HandGestureOverrideCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HandGestureOverrideCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14HandGestureOverrideCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HandGestureOverrideCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14HandGestureOverrideCD>(*(CTableXT<SR14HandGestureOverrideCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14HandGestureOverrideCD>(*(CTableXT<SR14HandGestureOverrideCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties> * p) { datatable = p; }
    CR14HandGestureOverrideCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HandGestureOverrideCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void SendEvent(::NRadEngine::CSymbol64);
    void SendEvent(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    unsigned int ThumbUpState(::NRadEngine::NRadGame::EArm);
    unsigned int IndexTriggerState(::NRadEngine::NRadGame::EArm);
    unsigned int IndexPointingState(::NRadEngine::NRadGame::EArm);
    unsigned int TriggerState(::NRadEngine::NRadGame::EArm);
    float HandBirdBlenderValue(::NRadEngine::NRadGame::EArm);
    float HandPeaceBlenderValue(::NRadEngine::NRadGame::EArm);
    unsigned int HandPalmFacingAwayFromActor(::NRadEngine::NRadGame::EArm);
    unsigned int BirdGesture(::NRadEngine::NRadGame::EArm);
    unsigned int RockGesture(::NRadEngine::NRadGame::EArm);
    unsigned int PaperGesture(::NRadEngine::NRadGame::EArm);
    unsigned int ScissorsGesture(::NRadEngine::NRadGame::EArm);
    unsigned int PeaceGesture(::NRadEngine::NRadGame::EArm);
    unsigned int WaveGesture(::NRadEngine::NRadGame::EArm);
    unsigned int FistGesture(::NRadEngine::NRadGame::EArm);
    unsigned int ThumbsUpGesture(::NRadEngine::NRadGame::EArm);
    unsigned int PointingGesture(::NRadEngine::NRadGame::EArm);
    unsigned int FingerGunGesture(::NRadEngine::NRadGame::EArm);
    unsigned int IsHandGrabbing(::NRadEngine::NRadGame::EArm);
    unsigned int IsAnyHandGesturingInput(::NRadEngine::NRadGame::EArm);
    ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::EGestureInputState GestureInputState(::NRadEngine::NRadGame::EArm);
    unsigned int PlayerAndActorLookingAtEachOther();
    unsigned int HandPalmFacingActor(::NRadEngine::NRadGame::EArm);
    unsigned int HandFingersPointingAtActor(::NRadEngine::NRadGame::EArm);
    unsigned int HandThumbPointingUp(::NRadEngine::NRadGame::EArm);
    unsigned int HandFingersPointingUp(::NRadEngine::NRadGame::EArm);
    unsigned int HandPalmPointingUp(::NRadEngine::NRadGame::EArm);
    float HandPalmAngleDotToUp(::NRadEngine::NRadGame::EArm);
    unsigned int HandThumbPointingDown(::NRadEngine::NRadGame::EArm);
    unsigned int ToolActive();
    void StowTools();
    void DisableToolButtons();
    void EnableToolButtons();
    unsigned int ActorIsTargetedByGesture(::NRadEngine::CSymbol64);
    unsigned int ValidHandOrientationForGesture(::NRadEngine::NRadGame::EArm, ::NRadEngine::NRadGame::CR14HandGestureOverrideCS::EGestureInputState);
    void RespondToGestureInputState(::NRadEngine::NRadGame::CR14HandGestureOverrideCS::EGestureInputState, ::NRadEngine::NRadGame::EArm);
    void SetHandGestureOverrideContextToNormal();
    void SetHandGestureOverrideContextToRoshambo();
    float HandGestureOverrideContext();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS) == 408, "sizeof NRadEngine::NRadGame::CR14HandGestureOverrideCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, currentrightinputstate) == 168, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::currentrightinputstate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, currentleftinputstate) == 172, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::currentleftinputstate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, elapsedtimegesturing) == 176, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::elapsedtimegesturing");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, mostrecentgesturetargets) == 192, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::mostrecentgesturetargets");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, righthandgesturing) == 224, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::righthandgesturing");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, lefthandgesturing) == 228, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::lefthandgesturing");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, hplayernav) == 232, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, handsclose) == 280, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::handsclose");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, pad_) == 284, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, datatable) == 288, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS, components) == 296, "offsetof NRadEngine::NRadGame::CR14HandGestureOverrideCS::components");
struct NRadEngine::NRadGame::CR14HandGestureOverrideCS::MT : public ::NRadEngine::NRadGame::CR14HandGestureOverrideCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HandGestureOverrideCS::MT) == 408, "sizeof NRadEngine::NRadGame::CR14HandGestureOverrideCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline void CR14HandGestureOverrideCS::SendEvent(CSymbol64 eventname) { gamespace->SendComponentEventGlobal(eventname,SActor(),kEmptySymbol); }
inline void CR14HandGestureOverrideCS::SendEvent(CSymbol64 eventname, CSymbol64 actorid) {
    SActor actor((unsigned short)0xffff);
    CncaGameSpace::MT *gs = nullptr;
    gamespace->ActorMT(actorid, gs, actor);
    gamespace->SendComponentEventGlobal(eventname, actor, kEmptySymbol);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14HandGestureOverrideCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14HandGestureOverrideCD::SProperties::Inspect(I &inspector) {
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

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14HandGestureOverrideCS::InitHandGestureOverrideCI(::NRadEngine::NRadGame::SR14HandGestureOverrideCI & ci, const ::NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}
}}

#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HandGestureOverrideCD::SProperties::ComponentType() { return RAD_SYM("R14HandGestureOverride"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
