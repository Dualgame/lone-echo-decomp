#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "game/r14/r14components/cr14flagcs.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14FlagBaseCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14FlagBaseCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { namespace NRadGame {
struct SR14FlagBaseCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FlagBaseCD) == 1, "sizeof NRadEngine::NRadGame::SR14FlagBaseCD");
struct NRadEngine::NRadGame::SR14FlagBaseCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned __int64 teamid;
    ::NRadEngine::COBB respawnbox;
    ::NRadEngine::CSphere respawnsphere;
    ::NRadEngine::CSphere goalsphere;
    ::NRadEngine::CSphere shotongoalsphere;
    ::NRadEngine::COBB goalbox;
    ::NRadEngine::CSphere scorezone0;
    ::NRadEngine::CSphere scorezone1;
    ::NRadEngine::CSphere scorezone2;
    SProperties() {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(teamid);
        RAD_INSPECT(respawnbox);
        RAD_INSPECT(respawnsphere);
        RAD_INSPECT(goalsphere);
        RAD_INSPECT(shotongoalsphere);
        RAD_INSPECT(goalbox);
        RAD_INSPECT(scorezone0);
        RAD_INSPECT(scorezone1);
        RAD_INSPECT(scorezone2);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties) == 216, "sizeof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, teamid) == 32, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::teamid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, respawnbox) == 40, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::respawnbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, respawnsphere) == 80, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::respawnsphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, goalsphere) == 96, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::goalsphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, shotongoalsphere) == 112, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::shotongoalsphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, goalbox) == 128, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::goalbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, scorezone0) == 168, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::scorezone0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, scorezone1) == 184, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::scorezone1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties, scorezone2) == 200, "offsetof NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::scorezone2");
namespace NRadEngine { namespace NRadGame {
struct SR14FlagBaseCI {
public:
    enum ERespawnRangeRule : int { eUseBox = 0, eUseSphere = 1, eUseDistance = 2 };
    ::NRadEngine::SCompactPoolHandle xfhandle;
    unsigned short lastscorepointvalue;
    unsigned short lastscoreteamid;
    unsigned int dataidx;
    ::NRadEngine::NRadGame::SR14FlagBaseCI::ERespawnRangeRule respawnrule;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FlagBaseCI) == 16, "sizeof NRadEngine::NRadGame::SR14FlagBaseCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCI, xfhandle) == 0, "offsetof NRadEngine::NRadGame::SR14FlagBaseCI::xfhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCI, lastscorepointvalue) == 4, "offsetof NRadEngine::NRadGame::SR14FlagBaseCI::lastscorepointvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCI, lastscoreteamid) == 6, "offsetof NRadEngine::NRadGame::SR14FlagBaseCI::lastscoreteamid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCI, dataidx) == 8, "offsetof NRadEngine::NRadGame::SR14FlagBaseCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagBaseCI, respawnrule) == 12, "offsetof NRadEngine::NRadGame::SR14FlagBaseCI::respawnrule");
namespace NRadEngine { namespace NRadGame {
class CR14FlagBaseCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14FlagBaseCI,::NRadEngine::SComponentID> components;
protected:
    int InitNetFlagBaseCI(::NRadEngine::NRadGame::SR14FlagBaseCI &, const ::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    ::NRadEngine::CTransformCS::MT * xfcs;
    ::NRadEngine::CPhysicsCS::MT * phcs;
    ::NRadEngine::NRadGame::CR14FlagCS::MT * flagcs;
protected:
    static unsigned __int64 zone0pointvalue;
    static unsigned __int64 zone1pointvalue;
    static unsigned __int64 zone2pointvalue;
    unsigned int IsFlagOutOfBounds(const ::NRadEngine::C3Vector &, unsigned short);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14FlagBaseCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FlagBaseCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14FlagBaseCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FlagBaseCS::MT *> &);
    ::NRadEngine::NRadGame::CR14FlagBaseCS * GetST();
    const ::NRadEngine::NRadGame::CR14FlagBaseCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FlagBaseCS *> &);
    ::NRadEngine::NRadGame::CR14FlagBaseCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14FlagBaseCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14FlagBaseCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14FlagBaseCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14FlagBaseCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14FlagBaseCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14FlagBaseCD>(*(CTableXT<SR14FlagBaseCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14FlagBaseCD>(*(CTableXT<SR14FlagBaseCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties> * p) { datatable = p; }
    CR14FlagBaseCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14FlagBaseCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    unsigned short ComponentIndex(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 BaseCount() const;
    ::NRadEngine::C3Vector Position(unsigned short) const;
    ::NRadEngine::CSphere BaseSphere(unsigned short) const;
    ::NRadEngine::CSphere ShotOnGoalSphere(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::COBB BaseOBB(unsigned short) const;
    unsigned int TeamID(unsigned short) const;
    unsigned short LastScoreTeam(::NRadEngine::SCompactPoolHandle) const;
    unsigned short LastScorePointAmount(::NRadEngine::SCompactPoolHandle) const;
    unsigned short ScoreZoneIndex(unsigned short, ::NRadEngine::C3Vector) const;
    unsigned short ScoreZoneIndex(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector) const;
    void GetScoreZones(unsigned short, ::NRadEngine::CSphere &, ::NRadEngine::CSphere &, ::NRadEngine::CSphere &) const;
    static void SetScoreValues(unsigned __int64, unsigned __int64, unsigned __int64);
    void EmitOnScore(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnScore"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagBaseCS) == 312, "sizeof NRadEngine::NRadGame::CR14FlagBaseCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14FlagBaseCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14FlagBaseCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseCS, xfcs) == 288, "offsetof NRadEngine::NRadGame::CR14FlagBaseCS::xfcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseCS, phcs) == 296, "offsetof NRadEngine::NRadGame::CR14FlagBaseCS::phcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagBaseCS, flagcs) == 304, "offsetof NRadEngine::NRadGame::CR14FlagBaseCS::flagcs");
struct NRadEngine::NRadGame::CR14FlagBaseCS::MT : public ::NRadEngine::NRadGame::CR14FlagBaseCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagBaseCS::MT) == 312, "sizeof NRadEngine::NRadGame::CR14FlagBaseCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

inline void NRadEngine::NRadGame::CR14FlagBaseCS::SetScoreValues(unsigned __int64 zone0, unsigned __int64 zone1, unsigned __int64 zone2) {
    zone0pointvalue = zone0;
    zone1pointvalue = zone1;
    zone2pointvalue = zone2;
}

inline unsigned __int64 NRadEngine::NRadGame::CR14FlagBaseCS::BaseCount() const { return components.numenabled; }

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

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline unsigned short NRadEngine::NRadGame::CR14FlagBaseCS::ComponentIndex(::NRadEngine::SCompactPoolHandle a0) const { return components.GetEntryIndex(a0); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::ComponentType() { return RAD_SYM("R14FlagBase"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14FlagBaseCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
