#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityResourceState; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityManagerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityResourceStateMachine; }}
namespace NRadEngine { namespace NRadGame { struct SToolResourceSet; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14ToolAbilityCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { enum EToolAbilities : int; } }
namespace NRadEngine { namespace NRadGame { class CR14CutterToolActiveState; }}
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityResourceStateMachine {
public:
    ::NRadEngine::CSimpleMap<::NRadEngine::CSymbol64,::NRadEngine::NRadGame::CR14ToolAbilityResourceState *> toolresourcestates;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14ToolAbilityManagerCS> toolabilitymanager;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14ToolAbilityCS> toolability;
    ::NRadEngine::NRadGame::EToolAbilities toolid;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::NRadGame::CR14ToolAbilityResourceState * cur;
    void AddState(::NRadEngine::CSymbol64, ::NRadEngine::NRadGame::CR14ToolAbilityResourceState *);
    template <class... T> void AddState(::NRadEngine::CSymbol64, ::NRadEngine::NRadGame::CR14ToolAbilityResourceState *, T...);
    void SwitchToState(::NRadEngine::CSymbol64);
    void UpdateShutdownState();
    void Update(float);
    ::NRadEngine::NRadGame::CR14ToolAbilityResourceState * FindState(::NRadEngine::CSymbol64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine) == 152, "sizeof NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine, toolresourcestates) == 0, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine::toolresourcestates");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine, toolabilitymanager) == 40, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine::toolabilitymanager");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine, toolability) == 88, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine::toolability");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine, toolid) == 136, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine::toolid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine, pad_) == 140, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine, cur) == 144, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine::cur");
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityResourceState {
public:
    ::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine * sm;
    ::NRadEngine::NRadGame::SToolResourceSet resources;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 uiidx;
    virtual void Enter();
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet) = 0;
    virtual void Update(float);
    virtual void Exit();
    CR14ToolAbilityResourceState();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityResourceState) == 32, "sizeof NRadEngine::NRadGame::CR14ToolAbilityResourceState");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceState, sm) == 8, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceState::sm");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceState, resources) == 16, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceState::resources");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceState, pad_) == 20, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceState::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityResourceState, uiidx) == 24, "offsetof NRadEngine::NRadGame::CR14ToolAbilityResourceState::uiidx");
namespace NRadEngine { namespace NRadGame {
struct SR14ToolAbilityCD {
public:
    struct SResource;
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbilityCD) == 1, "sizeof NRadEngine::NRadGame::SR14ToolAbilityCD");
struct NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties");
struct NRadEngine::NRadGame::SR14ToolAbilityCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach() {
        CContainerDetachInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Optimize();
    static const unsigned __int64 kDataVersion;
    int Grow(const ::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties &);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource) == 96, "sizeof NRadEngine::NRadGame::SR14ToolAbilityCD::SResource");
namespace NRadEngine { namespace NRadGame {
struct SR14ToolAbilityCI {
public:
    ::NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine sm;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbilityCI) == 152, "sizeof NRadEngine::NRadGame::SR14ToolAbilityCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityCI, sm) == 0, "offsetof NRadEngine::NRadGame::SR14ToolAbilityCI::sm");
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ToolAbilityCI,::NRadEngine::SComponentID> cis;
protected:
    int InitToolCI(::NRadEngine::NRadGame::SR14ToolAbilityCI &, const ::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned __int64 AddToolStateUI(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ToolAbilityCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ToolAbilityCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ToolAbilityCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ToolAbilityCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ToolAbilityCS * GetST();
    const ::NRadEngine::NRadGame::CR14ToolAbilityCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ToolAbilityCS *> &);
    ::NRadEngine::NRadGame::CR14ToolAbilityCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ToolAbilityCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14ToolAbilityCS, SR14ToolAbilityCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ToolAbilityCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ToolAbilityCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ToolAbilityCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ToolAbilityCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ToolAbilityCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ToolAbilityCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ToolAbilityCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ToolAbilityCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ToolAbilityCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ToolAbilityCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return cis.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return cis.disabled[cis.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(cis, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(cis, hcomp, category); }
    virtual void Enable() { EnableT(cis); }
    virtual void Disable() { DisableT(cis); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(cis, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(cis, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(cis); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, cis); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, cis, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(cis, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(cis, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return cis.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(cis, actor, id)) return cis.HandleFromOwner(id); return SCompactPoolHandle(); }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(cis, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return cis.HandleFromOwner(compid);
        while (NextActorComponentT(cis, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return cis.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), cis.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return cis.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return cis.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return cis.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14ToolAbilityCD>(*(SncaComponentData::SCombinedData<SR14ToolAbilityCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14ToolAbilityCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14ToolAbilityCD>(*(SncaComponentData::SCombinedData<SR14ToolAbilityCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties> *a0) { properties = a0; }
    CR14ToolAbilityCS(const ::NRadEngine::CComponentSystemInit &);
    virtual int Initialize();
    virtual int Finalize();
    virtual void InitUI();
    ::NRadEngine::NRadGame::SToolResourceSet ResourcesForState(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::NRadGame::SToolResourceSet ResourcesForCurrentState(::NRadEngine::SCompactPoolHandle) const;
    void SwitchToState(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void OnSwitchedState(const ::NRadEngine::NRadGame::CR14ToolAbilityResourceState *);
    void Update(::NRadEngine::SCompactPoolHandle);
    void UpdateShutdownState(::NRadEngine::SCompactPoolHandle);
    virtual unsigned int Active(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned __int64 ActiveArm(::NRadEngine::SCompactPoolHandle) const;
    virtual void SetActiveArm(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    virtual void DeferredSetActiveArm(SCompactPoolHandle a1, unsigned __int64 a2) { CDeferredMethodQueue::SFunctor2<void, CR14ToolAbilityCS, SCompactPoolHandle, unsigned __int64>::QueueMethod(__MethodQueue(), this, &CR14ToolAbilityCS::SetActiveArm, a1, a2); }
protected:
    template <class T0, class T1> int InitializeToolData(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EToolAbilities, ::NRadEngine::CSymbol64, ::NRadEngine::NRadGame::CR14ToolAbilityResourceState *, T0, T1);
    template <class T0, class T1, class T2, class T3> int InitializeToolData(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EToolAbilities, ::NRadEngine::CSymbol64, ::NRadEngine::NRadGame::CR14ToolAbilityResourceState *, T0, T1, T2, T3);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityCS) == 296, "sizeof NRadEngine::NRadGame::CR14ToolAbilityCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14ToolAbilityCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14ToolAbilityCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityCS, cis) == 184, "offsetof NRadEngine::NRadGame::CR14ToolAbilityCS::cis");
struct NRadEngine::NRadGame::CR14ToolAbilityCS::MT : public ::NRadEngine::NRadGame::CR14ToolAbilityCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14ToolAbilityCS::MT");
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
inline SR14ToolAbilityCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ToolAbilityCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline int NRadGame::SR14ToolAbilityCD::SResource::Grow(const SProperties &properties) { return SncaComponentData::SResource::Grow(properties); }
}

inline NRadEngine::NRadGame::CR14ToolAbilityResourceState::CR14ToolAbilityResourceState() : uiidx((unsigned __int64)-1) { resources.ClearAll(); }
inline ::NRadEngine::NRadGame::CR14ToolAbilityResourceState *NRadEngine::NRadGame::CR14ToolAbilityResourceStateMachine::FindState(::NRadEngine::CSymbol64 name) {
    const unsigned __int64 idx = toolresourcestates.FindKey(name);
    if (idx != (unsigned __int64)-1)
        return toolresourcestates.GetValue(idx);
    return 0;
}
namespace NRadEngine { namespace NRadGame {
inline void CR14ToolAbilityResourceState::Exit() {}
}}

namespace NRadEngine { namespace NRadGame {
inline CR14ToolAbilityCS *CR14ToolAbilityCS::GetST() { return GetSTInternal<CR14ToolAbilityCS>(); }
}}

#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
namespace NRadEngine { namespace NRadGame {
template <class... T> void CR14ToolAbilityResourceStateMachine::AddState(CSymbol64 name, CR14ToolAbilityResourceState *state, T... states)
{
    AddState(name, state);
    AddState(states...);
}
template <class T0, class T1> int CR14ToolAbilityCS::InitializeToolData(SCompactPoolHandle cihandle, EToolAbilities toolid, CSymbol64 defaultstatename, CR14ToolAbilityResourceState *defaultstate, T0 states_0, T1 states_1)
{
    SR14ToolAbilityCI &ci = cis.Get(cihandle);
    ci.sm.toolresourcestates.Init(2, 0, CMemoryContext::CurrentPtr());
    ci.sm.toolid = toolid;
    ci.sm.AddState(defaultstatename, defaultstate, states_0, states_1);
    ci.sm.cur = defaultstate;
    CR14ToolAbilityManagerCS::MT *manager = gamespace->FindComponentSystemMT<CR14ToolAbilityManagerCS>();
    manager->GetST()->AddToolAbility(ci.sm.toolabilitymanager.Component(), toolid, ci.sm.toolability);
    return 0;
}
template <class T0, class T1, class T2, class T3> int CR14ToolAbilityCS::InitializeToolData(SCompactPoolHandle cihandle, EToolAbilities toolid, CSymbol64 defaultstatename, CR14ToolAbilityResourceState *defaultstate, T0 states_0, T1 states_1, T2 states_2, T3 states_3)
{
    SR14ToolAbilityCI &ci = cis.Get(cihandle);
    ci.sm.toolresourcestates.Init(3, 0, CMemoryContext::CurrentPtr());
    ci.sm.toolid = toolid;
    ci.sm.AddState(defaultstatename, defaultstate, states_0, states_1, states_2, states_3);
    ci.sm.cur = defaultstate;
    CR14ToolAbilityManagerCS::MT *manager = gamespace->FindComponentSystemMT<CR14ToolAbilityManagerCS>();
    manager->GetST()->AddToolAbility(ci.sm.toolabilitymanager.Component(), toolid, ci.sm.toolability);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14ToolAbilityResourceStateMachine::Update(float dt) { if (cur) cur->Update(dt); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14ToolAbilityCS::Active(::NRadEngine::SCompactPoolHandle) const { return 0; }
inline void CR14ToolAbilityResourceState::Enter() {}
inline void CR14ToolAbilityCS::InitUI() {}
inline void CR14ToolAbilityCS::SetActiveArm(::NRadEngine::SCompactPoolHandle, unsigned __int64) {}
inline void CR14ToolAbilityResourceState::Update(float) {}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14ToolAbilityCS::ActiveArm(SCompactPoolHandle) const { return (unsigned __int64)-1; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned __int64 NRadEngine::NRadGame::CR14ToolAbilityCS::AddToolStateUI(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *) { return 18446744073709551615; }
inline void NRadEngine::NRadGame::CR14ToolAbilityCS::OnSwitchedState(const ::NRadEngine::NRadGame::CR14ToolAbilityResourceState *) {}
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties::ComponentType() { return RAD_SYM("R14ToolAbility"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
