#pragma once
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/input/cinputlistener.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { enum EToolAbilityResources : int; } }
namespace NRadEngine { namespace NRadGame { struct SToolResourceSet; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { template <class T0, __int64 N1> class CFixedQueue; }
namespace NRadEngine { namespace NRadGame { struct SToolActivation; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14ToolAbilityManagerCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { enum EToolAbilities : int; } }
namespace NRadEngine { namespace NRadGame { struct SR14ToolAbility; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityManagerCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
enum EToolAbilityResources : int { eToolResourceRightArm = 0, eToolResourceLeftArm = 1, eToolResourceFaceButton3 = 2, eToolResourceFaceButton4 = 3, eToolResourceLeftStickButton = 4, eToolResourceLeftAnalog = 5, eToolResourceRightAnalog = 6, eToolResourceLeftShoulder1 = 7, eToolResourceRightShoulder1 = 8, eToolResourceDPadUp = 9, eToolResourceDPadDown = 10, eToolAbilityResourcesCount = 11 };
}}
namespace NRadEngine { namespace NRadGame {
enum EToolAbilities : int { eNoTool = 0, eHolomapHUD = 1, eHolomapOverlay = 2, eBatteryPack = 3, eCutter = 4, eScanningTool = 5, eSnapshotTool = 6, eToolAbilitiesCount = 7 };
}}
namespace NRadEngine { namespace NRadGame {
struct SToolAbilityResource {
public:
    ::NRadEngine::NRadGame::EToolAbilities toolusing;
    ::NRadEngine::SPad<4> help_;
    unsigned int inuse;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SToolAbilityResource) == 12, "sizeof NRadEngine::NRadGame::SToolAbilityResource");
static_assert(offsetof(::NRadEngine::NRadGame::SToolAbilityResource, toolusing) == 0, "offsetof NRadEngine::NRadGame::SToolAbilityResource::toolusing");
static_assert(offsetof(::NRadEngine::NRadGame::SToolAbilityResource, help_) == 4, "offsetof NRadEngine::NRadGame::SToolAbilityResource::help_");
static_assert(offsetof(::NRadEngine::NRadGame::SToolAbilityResource, inuse) == 8, "offsetof NRadEngine::NRadGame::SToolAbilityResource::inuse");
namespace NRadEngine { namespace NRadGame {
struct SToolResourceSet {
public:
    unsigned int bits;
    unsigned int True(::NRadEngine::NRadGame::EToolAbilityResources) const;
    void Set(::NRadEngine::NRadGame::EToolAbilityResources);
    void Clear(::NRadEngine::NRadGame::EToolAbilityResources);
    unsigned int All(const ::NRadEngine::NRadGame::SToolResourceSet &) const;
    unsigned int Any(const ::NRadEngine::NRadGame::SToolResourceSet &) const;
    void ClearAll();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SToolResourceSet) == 4, "sizeof NRadEngine::NRadGame::SToolResourceSet");
static_assert(offsetof(::NRadEngine::NRadGame::SToolResourceSet, bits) == 0, "offsetof NRadEngine::NRadGame::SToolResourceSet::bits");
namespace NRadEngine { namespace NRadGame {
struct SR14ToolAbility {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14ToolAbilityCS> tool;
    ::NRadEngine::NRadGame::SToolResourceSet targetresources;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 requiredmask;
    int SaveLoad(::NRadEngine::CGameSaveStream &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbility) == 64, "sizeof NRadEngine::NRadGame::SR14ToolAbility");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbility, tool) == 0, "offsetof NRadEngine::NRadGame::SR14ToolAbility::tool");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbility, targetresources) == 48, "offsetof NRadEngine::NRadGame::SR14ToolAbility::targetresources");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbility, pad_) == 52, "offsetof NRadEngine::NRadGame::SR14ToolAbility::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbility, requiredmask) == 56, "offsetof NRadEngine::NRadGame::SR14ToolAbility::requiredmask");
namespace NRadEngine { namespace NRadGame {
struct SToolActivation {
public:
    ::NRadEngine::NRadGame::EToolAbilities tool;
    ::NRadEngine::NRadGame::SToolResourceSet resources;
    ::NRadEngine::CSymbol64 state;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SToolActivation) == 16, "sizeof NRadEngine::NRadGame::SToolActivation");
static_assert(offsetof(::NRadEngine::NRadGame::SToolActivation, tool) == 0, "offsetof NRadEngine::NRadGame::SToolActivation::tool");
static_assert(offsetof(::NRadEngine::NRadGame::SToolActivation, resources) == 4, "offsetof NRadEngine::NRadGame::SToolActivation::resources");
static_assert(offsetof(::NRadEngine::NRadGame::SToolActivation, state) == 8, "offsetof NRadEngine::NRadGame::SToolActivation::state");
namespace NRadEngine { namespace NRadGame {
struct SR14ToolAbilityManagerCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCD) == 1, "sizeof NRadEngine::NRadGame::SR14ToolAbilityManagerCD");
struct NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SIterTool {
public:
    ::NRadEngine::NRadGame::EToolAbilities tool;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 state;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SIterTool) == 16, "sizeof NRadEngine::NRadGame::SIterTool");
static_assert(offsetof(::NRadEngine::NRadGame::SIterTool, tool) == 0, "offsetof NRadEngine::NRadGame::SIterTool::tool");
static_assert(offsetof(::NRadEngine::NRadGame::SIterTool, pad_) == 4, "offsetof NRadEngine::NRadGame::SIterTool::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SIterTool, state) == 8, "offsetof NRadEngine::NRadGame::SIterTool::state");
typedef ::NRadEngine::CFixedQueue<::NRadEngine::NRadGame::SToolActivation,7> NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7;
namespace NRadEngine {
template <> class CFixedQueue<::NRadEngine::NRadGame::SToolActivation,7> {
public:
    ::NRadEngine::NRadGame::SToolActivation data[7];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const ::NRadEngine::NRadGame::SToolActivation &);
    unsigned int Dequeue();
    unsigned int Dequeue(::NRadEngine::NRadGame::SToolActivation &);
    void Reset();
    ::NRadEngine::NRadGame::SToolActivation & GetFirst();
    const ::NRadEngine::NRadGame::SToolActivation & GetFirst() const;
    ::NRadEngine::NRadGame::SToolActivation & GetLast();
    const ::NRadEngine::NRadGame::SToolActivation & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const ::NRadEngine::NRadGame::SToolActivation & GetEntry(unsigned int) const;
    ::NRadEngine::NRadGame::SToolActivation & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7) == 128, "sizeof NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7, data) == 0, "offsetof NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7, current) == 112, "offsetof NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7, end) == 116, "offsetof NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7, count) == 120, "offsetof NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7, pad) == 124, "offsetof NRadEngine_CFixedQueue_NRadEngine_NRadGame_SToolActivation_7::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14ToolAbilityManagerCI {
public:
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SToolAbilityResource,11> resources;
    unsigned int nexttoolpending;
    unsigned __int64 nexttoolpendingindex;
    unsigned __int64 cutteridx;
    unsigned __int64 scanneridx;
    unsigned __int64 snapshotidx;
    unsigned __int64 notoolidx;
    ::NRadEngine::CFixedQueue<::NRadEngine::NRadGame::SToolActivation,7> newactivationsthisframe;
    ::NRadEngine::CFixedQueue<::NRadEngine::NRadGame::SToolActivation,7> pendingactivations;
    unsigned __int64 itertoolindex;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SIterTool,7> itertools;
    unsigned __int64 abilitymask;
    ::NRadEngine::CSymbol64 nodeid;
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI) == 608, "sizeof NRadEngine::NRadGame::SR14ToolAbilityManagerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, resources) == 0, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::resources");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, nexttoolpending) == 140, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::nexttoolpending");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, nexttoolpendingindex) == 144, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::nexttoolpendingindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, cutteridx) == 152, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::cutteridx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, scanneridx) == 160, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::scanneridx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, snapshotidx) == 168, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::snapshotidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, notoolidx) == 176, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::notoolidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, newactivationsthisframe) == 184, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::newactivationsthisframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, pendingactivations) == 312, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::pendingactivations");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, itertoolindex) == 440, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::itertoolindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, itertools) == 448, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::itertools");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, abilitymask) == 568, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::abilitymask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, nodeid) == 576, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::nodeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, dataidx) == 584, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI, hplayernav) == 592, "offsetof NRadEngine::NRadGame::SR14ToolAbilityManagerCI::hplayernav");
namespace NRadEngine { namespace NRadGame {
class CR14ToolAbilityManagerCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ToolAbilityManagerCI,::NRadEngine::SComponentID> cis;
    ::NRadEngine::NRadGame::SR14ToolAbility & ToolAbilityFromID(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EToolAbilities);
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties> * datatable;
    ::NRadEngine::CInputListener input;
    ::NRadEngine::CTableXT<::NRadEngine::CSimpleMap<::NRadEngine::NRadGame::EToolAbilities,::NRadEngine::NRadGame::SR14ToolAbility> > citoolabilities;
protected:
    int InitManagerCI(::NRadEngine::NRadGame::SR14ToolAbilityManagerCI &, const ::NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void ActivateToolAbility();
    void ClearToolToActivate();
    unsigned int QueueIterToolActivation(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void SetResourceInUse(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EToolAbilityResources, unsigned int, ::NRadEngine::NRadGame::EToolAbilities);
    unsigned int IsAbilityAllowed(unsigned __int64, unsigned __int64);
    void FlushPendingActivation(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::NRadGame::SToolActivation &);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    ::NRadEngine::CSimpleMap<::NRadEngine::NRadGame::EToolAbilities,::NRadEngine::NRadGame::SR14ToolAbility> & ToolAbilities(unsigned __int64) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ToolAbilityManagerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS * GetST();
    const ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ToolAbilityManagerCS *> &);
    ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ToolAbilityManagerCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ToolAbilityManagerCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(cis, actor, id))
            return cis.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14ToolAbilityManagerCD>(*(CTableXT<SR14ToolAbilityManagerCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ToolAbilityManagerCD>(*(CTableXT<SR14ToolAbilityManagerCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties> * p) { datatable = p; }
    CR14ToolAbilityManagerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void HandleInput(::NRadEngine::SCompactPoolHandle);
    void NextToolAbility(::NRadEngine::SCompactPoolHandle);
    void PrevToolAbility(::NRadEngine::SCompactPoolHandle);
    void AddToolAbility(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EToolAbilities, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14ToolAbilityCS>);
    const ::NRadEngine::NRadGame::SToolResourceSet & TargetResources(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EToolAbilities);
    void QueueToolActivation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EToolAbilities, ::NRadEngine::CSymbol64);
    void SetAbilityMask(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void DeferredQueueToolActivation(SCompactPoolHandle cihandle, EToolAbilities abilityid, CSymbol64 state) {
        CDeferredMethodQueue::SFunctor3<void,CR14ToolAbilityManagerCS,SCompactPoolHandle,EToolAbilities,CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14ToolAbilityManagerCS::QueueToolActivation, cihandle, abilityid, state);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCS) == 488, "sizeof NRadEngine::NRadGame::CR14ToolAbilityManagerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCS, cis) == 168, "offsetof NRadEngine::NRadGame::CR14ToolAbilityManagerCS::cis");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCS, datatable) == 280, "offsetof NRadEngine::NRadGame::CR14ToolAbilityManagerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCS, input) == 288, "offsetof NRadEngine::NRadGame::CR14ToolAbilityManagerCS::input");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCS, citoolabilities) == 432, "offsetof NRadEngine::NRadGame::CR14ToolAbilityManagerCS::citoolabilities");
struct NRadEngine::NRadGame::CR14ToolAbilityManagerCS::MT : public ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ToolAbilityManagerCS::MT) == 488, "sizeof NRadEngine::NRadGame::CR14ToolAbilityManagerCS::MT");

namespace NRadEngine { inline CFixedQueue<NRadGame::SToolActivation, 7>::CFixedQueue() : current(0), end(0), count(0), pad(0) {} }
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ToolAbilityManagerCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ToolAbilityManagerCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

namespace NRadEngine {
inline void NRadGame::SToolResourceSet::Set(EToolAbilityResources resource) { RAD_ASSERT(resource < eToolAbilityResourcesCount); bits |= 1 << (unsigned char)resource; }
inline void NRadGame::SToolResourceSet::ClearAll() { bits = 0; }
inline void NRadGame::SToolResourceSet::Clear(EToolAbilityResources resource) { RAD_ASSERT(resource < eToolAbilityResourcesCount); bits &= 0 << (unsigned char)resource; }
}

#include "engine/libs/game/cgamesavestream.h"
namespace NRadEngine {
inline unsigned int NRadGame::SToolResourceSet::True(EToolAbilityResources resource) const { RAD_ASSERT(resource < eToolAbilityResourcesCount); return bits & (1 << resource); }
inline void CFixedQueue<NRadGame::SToolActivation,7>::Enqueue(const NRadGame::SToolActivation &val) {
    RAD_ASSERT_LOG(count != 7);
    data[end] = val;
    if (++end == 7)
        end = 0;
    ++count;
}
namespace NRadGame {
inline int SR14ToolAbility::SaveLoad(CGameSaveStream &s) {
    s.Copy(targetresources);
    return 0;
}
inline CSimpleMap<EToolAbilities, SR14ToolAbility> &CR14ToolAbilityManagerCS::ToolAbilities(unsigned __int64 dataidx) const {
    RAD_ASSERT(dataidx < citoolabilities.Used());
    return citoolabilities[dataidx];
}
inline SR14ToolAbility &CR14ToolAbilityManagerCS::ToolAbilityFromID(SCompactPoolHandle cihandle, EToolAbilities abilityid) {
    SR14ToolAbilityManagerCI &ci = cis.Get(cihandle);
    CSimpleMap<EToolAbilities, SR14ToolAbility> &toolabilities = ToolAbilities(ci.dataidx);
    unsigned __int64 idx = toolabilities.FindKey(abilityid);
    RAD_ASSERT(idx != (unsigned __int64)-1);
    return toolabilities.GetValue(idx);
}
inline unsigned int CR14ToolAbilityManagerCS::IsAbilityAllowed(unsigned __int64 mask, unsigned __int64 requiredmask) { return (requiredmask & mask) || mask == 0; }
}
}

#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine {
inline unsigned int NRadGame::SToolResourceSet::All(const SToolResourceSet &other) const { return (bits & other.bits) == other.bits ? 1 : 0; }
inline unsigned int NRadGame::SToolResourceSet::Any(const SToolResourceSet &other) const { return (bits & other.bits) ? 1 : 0; }
inline unsigned __int64 CFixedQueue<NRadGame::SToolActivation,7>::Used() const { return count; }
inline unsigned int CFixedQueue<NRadGame::SToolActivation,7>::IsEmpty() const { return count == 0; }
inline NRadGame::SToolActivation &CFixedQueue<NRadGame::SToolActivation,7>::GetFirst() { RAD_ASSERT(IsEmpty() == false); return data[current]; }
inline NRadGame::SToolActivation &CFixedQueue<NRadGame::SToolActivation,7>::GetEntry(unsigned int i) { RAD_ASSERT(i < 7); return data[i]; }
inline unsigned int CFixedQueue<NRadGame::SToolActivation,7>::Dequeue() {
    if (IsEmpty())
        return 0;
    if (++current == 7)
        current = 0;
    --count;
    return 1;
}
inline unsigned int CFixedQueue<NRadGame::SToolActivation,7>::GetNextIndex(unsigned int curridx) const {
    RAD_ASSERT(curridx < 7);
    if (++curridx == 7)
        curridx = 0;
    if (curridx == end)
        return 0xffffffff;
    else
        return curridx;
}
inline void CFixedQueue<NRadGame::SToolActivation,7>::Remove(unsigned int i) {
    RAD_ASSERT(i < 7);
    RAD_ASSERT(IsEmpty() == false);
    unsigned int curindex = i;
    unsigned int nextindex = GetNextIndex(curindex);
    while (nextindex != 0xffffffff) {
        CMemory::Copy(&data[curindex], &data[nextindex], sizeof(NRadGame::SToolActivation));
        curindex = nextindex;
        nextindex = GetNextIndex(curindex);
    }
    --count;
    if (end > 0)
        --end;
    else
        end = 6;
}
}

inline ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS *NRadEngine::NRadGame::CR14ToolAbilityManagerCS::GetST() { return GetSTInternal<CR14ToolAbilityManagerCS>(); }

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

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
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ToolAbilityManagerCD::SProperties::ComponentType() { return RAD_SYM("R14ToolAbilityManager"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
