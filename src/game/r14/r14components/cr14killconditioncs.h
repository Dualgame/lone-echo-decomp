#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14KillConditionCS; }}
namespace NRadEngine { namespace NRadGame { class CRxHealthCS; }}
namespace NRadEngine { namespace NRadGame { class CRxRespawnCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14KillConditionCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14KillConditionCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14KillConditionCD) == 1, "sizeof NRadEngine::NRadGame::SR14KillConditionCD");
struct NRadEngine::NRadGame::SR14KillConditionCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    float mindistfromplayer;
    float mindistfromspawn;
    float minstrain;
    ::NRadEngine::SPad<4> pad_;
    unsigned int Destroy() const;
    unsigned int Respawn() const;
    unsigned int CheckPlayerDist() const;
    unsigned int CheckSpawnDist() const;
    unsigned int CheckCreep() const;
    unsigned int CheckCrush() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(mindistfromplayer);
        RAD_INSPECT(mindistfromspawn);
        RAD_INSPECT(minstrain);
        RAD_INSPECT(pad_);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "Destroy");
        RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "Respawn");
        RAD_INSPECT_FLAG(flags.flags[0], 0x8u, "CheckPlayerDist");
        RAD_INSPECT_FLAG(flags.flags[0], 0x10u, "CheckSpawnDist");
        RAD_INSPECT_FLAG(flags.flags[0], 0x20u, "CheckCreep");
        RAD_INSPECT_FLAG(flags.flags[0], 0x40u, "CheckCrush");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14KillConditionCD::SProperties) == 48, "sizeof NRadEngine::NRadGame::SR14KillConditionCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCD::SProperties, mindistfromplayer) == 32, "offsetof NRadEngine::NRadGame::SR14KillConditionCD::SProperties::mindistfromplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCD::SProperties, mindistfromspawn) == 36, "offsetof NRadEngine::NRadGame::SR14KillConditionCD::SProperties::mindistfromspawn");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCD::SProperties, minstrain) == 40, "offsetof NRadEngine::NRadGame::SR14KillConditionCD::SProperties::minstrain");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCD::SProperties, pad_) == 44, "offsetof NRadEngine::NRadGame::SR14KillConditionCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14KillConditionCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::C3Vector levelpos;
    ::NRadEngine::CTransfQ worldtolevel;
    unsigned int conditionsrequired;
    unsigned int respawning;
    unsigned int conditionsmet = 0;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14KillConditionCS> hself;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CRxHealthCS> hhealth;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CRxRespawnCS> hrespawn;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> hplug;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14KillConditionCI) == 192, "sizeof NRadEngine::NRadGame::SR14KillConditionCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, levelpos) == 8, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::levelpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, worldtolevel) == 20, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::worldtolevel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, conditionsrequired) == 52, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::conditionsrequired");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, respawning) == 56, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::respawning");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, conditionsmet) == 60, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::conditionsmet");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, hself) == 64, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, hhealth) == 112, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::hhealth");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, hrespawn) == 128, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::hrespawn");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, hplug) == 144, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::hplug");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, htransform) == 160, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::htransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14KillConditionCI, hphysics) == 176, "offsetof NRadEngine::NRadGame::SR14KillConditionCI::hphysics");
namespace NRadEngine { namespace NRadGame {
class CR14KillConditionCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14KillConditionCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14KillConditionCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayer;
    unsigned __int64 collcallback;
protected:
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    int InitR14KillConditionCI(::NRadEngine::NRadGame::SR14KillConditionCI &, const ::NRadEngine::NRadGame::SR14KillConditionCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    unsigned int IsSocketed(const ::NRadEngine::NRadGame::SR14KillConditionCI &) const;
    unsigned int IsHeld(const ::NRadEngine::NRadGame::SR14KillConditionCI &) const;
    unsigned int BeyondPlayerDist(const ::NRadEngine::NRadGame::SR14KillConditionCI &) const;
    unsigned int BeyondSpawnDist(const ::NRadEngine::NRadGame::SR14KillConditionCI &) const;
    unsigned int ActorDead(const ::NRadEngine::NRadGame::SR14KillConditionCI &) const;
    unsigned int IsCrushed(const ::NRadEngine::NRadGame::SR14KillConditionCI &) const;
    void PerformActions(::NRadEngine::NRadGame::SR14KillConditionCI &) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14KillConditionCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14KillConditionCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14KillConditionCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14KillConditionCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14KillConditionCS::MT *> &);
    ::NRadEngine::NRadGame::CR14KillConditionCS * GetST();
    const ::NRadEngine::NRadGame::CR14KillConditionCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14KillConditionCS *> &);
    ::NRadEngine::NRadGame::CR14KillConditionCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14KillConditionCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14KillConditionCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14KillConditionCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14KillConditionCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14KillConditionCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14KillConditionCD>(*(CTableXT<SR14KillConditionCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14KillConditionCD>(*(CTableXT<SR14KillConditionCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14KillConditionCD::SProperties> * p) { datatable = p; }
    CR14KillConditionCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14KillConditionCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillConditionCS) == 344, "sizeof NRadEngine::NRadGame::CR14KillConditionCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14KillConditionCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14KillConditionCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14KillConditionCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14KillConditionCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14KillConditionCS, hplayer) == 288, "offsetof NRadEngine::NRadGame::CR14KillConditionCS::hplayer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14KillConditionCS, collcallback) == 336, "offsetof NRadEngine::NRadGame::CR14KillConditionCS::collcallback");
struct NRadEngine::NRadGame::CR14KillConditionCS::MT : public ::NRadEngine::NRadGame::CR14KillConditionCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14KillConditionCS::MT) == 344, "sizeof NRadEngine::NRadGame::CR14KillConditionCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14KillConditionCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14KillConditionCD::SProperties::CheckCreep() const { return flags.True(0x20); }
inline unsigned int SR14KillConditionCD::SProperties::CheckCrush() const { return flags.True(0x40); }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14KillConditionCD::SProperties::ComponentType() { return RAD_SYM("R14KillCondition"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14KillConditionCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14KillConditionCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
