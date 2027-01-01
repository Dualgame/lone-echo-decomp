#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14ContactTrackerCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ContactTrackerCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SR14ContactTrackerCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ContactTrackerCD) == 1, "sizeof NRadEngine::NRadGame::SR14ContactTrackerCD");
struct NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14ContactTrackerCI {
public:
    unsigned __int64 dataidx;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ContactTrackerCI) == 8, "sizeof NRadEngine::NRadGame::SR14ContactTrackerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14ContactTrackerCI::dataidx");
namespace NRadEngine { namespace NRadGame {
struct SR14ContactTrackerContactData {
public:
    ::NRadEngine::CSymbol64 actornamebodyzero;
    ::NRadEngine::CSymbol64 actornamebodyone;
    ::NRadEngine::CSymbol64 actornodeidzero;
    ::NRadEngine::CSymbol64 actornodeidone;
    ::NRadEngine::CSymbol64 gszero;
    ::NRadEngine::CSymbol64 gsone;
    ::NRadEngine::C3Vector contactpoint;
    ::NRadEngine::C3Vector contactnormal;
    ::NRadEngine::C3Vector impactvelocity;
    ::NRadEngine::C3Vector closingvelocity;
    unsigned int isdynamicbodyzero;
    unsigned int isdynamicbodyone;
    float impactspeed;
    ::NRadEngine::SPad<4> pad_;
    SR14ContactTrackerContactData() : actornamebodyzero(kEmptySymbol),
          actornamebodyone(kEmptySymbol),
          actornodeidzero(kEmptySymbol),
          actornodeidone(kEmptySymbol),
          gszero(kEmptySymbol),
          gsone(kEmptySymbol),
          contactpoint(C3Vector::zero),
          contactnormal(C3Vector::zero),
          impactvelocity(C3Vector::zero),
          closingvelocity(C3Vector::zero),
          isdynamicbodyzero(0),
          isdynamicbodyone(0),
          impactspeed(0.0f),
          pad_(0)
    {
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ContactTrackerContactData) == 112, "sizeof NRadEngine::NRadGame::SR14ContactTrackerContactData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, actornamebodyzero) == 0, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::actornamebodyzero");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, actornamebodyone) == 8, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::actornamebodyone");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, actornodeidzero) == 16, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::actornodeidzero");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, actornodeidone) == 24, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::actornodeidone");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, gszero) == 32, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::gszero");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, gsone) == 40, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::gsone");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, contactpoint) == 48, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::contactpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, contactnormal) == 60, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::contactnormal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, impactvelocity) == 72, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::impactvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, closingvelocity) == 84, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::closingvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, isdynamicbodyzero) == 96, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::isdynamicbodyzero");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, isdynamicbodyone) == 100, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::isdynamicbodyone");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, impactspeed) == 104, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::impactspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ContactTrackerContactData, pad_) == 108, "offsetof NRadEngine::NRadGame::SR14ContactTrackerContactData::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14ThrownObjectTrackerData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 actornodeid;
    ::NRadEngine::CSymbol64 actorgs;
    unsigned int hascontacted;
    ::NRadEngine::SPad<4> pad_;
    SR14ThrownObjectTrackerData();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ThrownObjectTrackerData) == 32, "sizeof NRadEngine::NRadGame::SR14ThrownObjectTrackerData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrownObjectTrackerData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14ThrownObjectTrackerData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrownObjectTrackerData, actornodeid) == 8, "offsetof NRadEngine::NRadGame::SR14ThrownObjectTrackerData::actornodeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrownObjectTrackerData, actorgs) == 16, "offsetof NRadEngine::NRadGame::SR14ThrownObjectTrackerData::actorgs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrownObjectTrackerData, hascontacted) == 24, "offsetof NRadEngine::NRadGame::SR14ThrownObjectTrackerData::hascontacted");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ThrownObjectTrackerData, pad_) == 28, "offsetof NRadEngine::NRadGame::SR14ThrownObjectTrackerData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14ContactTrackerCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    ::NRadEngine::NRadGame::SR14ThrownObjectTrackerData prevgrabbedactorleft;
    ::NRadEngine::NRadGame::SR14ThrownObjectTrackerData prevgrabbedactorright;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14ThrownObjectTrackerData,8> thrownactors;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14ContactTrackerContactData,32> contacts;
    unsigned __int64 collcallback;
    ::NRadEngine::NRadGame::SR14ThrownObjectTrackerData thrownwideproximityactordata;
    ::NRadEngine::NRadGame::SR14ThrownObjectTrackerData thrownproximityactordata;
    ::NRadEngine::NRadGame::SR14ContactTrackerContactData mostrecentthrowncontactdata;
    ::NRadEngine::NRadGame::SR14ContactTrackerContactData mostrecentcontactdata;
protected:
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
public:
    ::NRadEngine::CSimpleQueue<::NRadEngine::CParticleEffectNodeHandle> effects;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ContactTrackerCI,::NRadEngine::SComponentID> components;
protected:
    int InitContactTrackerCI(::NRadEngine::NRadGame::SR14ContactTrackerCI &, const ::NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ContactTrackerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ContactTrackerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ContactTrackerCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ContactTrackerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ContactTrackerCS * GetST();
    const ::NRadEngine::NRadGame::CR14ContactTrackerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ContactTrackerCS *> &);
    ::NRadEngine::NRadGame::CR14ContactTrackerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ContactTrackerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ContactTrackerCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ContactTrackerCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14ContactTrackerCD>(*(CTableXT<SR14ContactTrackerCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ContactTrackerCD>(*(CTableXT<SR14ContactTrackerCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties> * p) { datatable = p; }
    CR14ContactTrackerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ContactTrackerCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    unsigned int ObjectThrownNearActor(::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    unsigned int ObjectThrownAtActor(::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    unsigned int ObjectContactedActor(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int, unsigned int, unsigned int);
    ::NRadEngine::CSymbol64 GetThrownActorsGamespaceName(::NRadEngine::CSymbol64);
    ::NRadEngine::CSymbol64 MostRecentContactFirstActorName(unsigned int);
    ::NRadEngine::CSymbol64 MostRecentContactFirstActorID(unsigned int);
    ::NRadEngine::CSymbol64 MostRecentContactFirstActorGamespace(unsigned int);
    ::NRadEngine::CSymbol64 MostRecentContactSecondActorName(unsigned int);
    ::NRadEngine::CSymbol64 MostRecentContactSecondActorID(unsigned int);
    ::NRadEngine::CSymbol64 MostRecentContactSecondActorGamespace(unsigned int);
    ::NRadEngine::C3Vector MostRecentContactContactPoint(unsigned int);
    ::NRadEngine::C3Vector MostRecentContactContactNormal(unsigned int);
    ::NRadEngine::C3Vector MostRecentContactImpactVelocity(unsigned int);
    ::NRadEngine::C3Vector MostRecentContactClosingVelocity(unsigned int);
    float MostRecentContactImpactSpeed(unsigned int);
    unsigned int MostRecentContactInvolvedActor(::NRadEngine::CSymbol64, unsigned int);
    ::NRadEngine::CSymbol64 GetThrownWideProximityActorName();
    ::NRadEngine::CSymbol64 GetThrownWideProximityActorNodeID();
    ::NRadEngine::CSymbol64 GetThrownWideProximityActorGamespace();
    unsigned int GetThrownWideProximityHasContacted();
    ::NRadEngine::CSymbol64 GetThrownProximityActorName();
    ::NRadEngine::CSymbol64 GetThrownProximityActorNodeID();
    ::NRadEngine::CSymbol64 GetThrownProximityActorGamespace();
    unsigned int GetThrownProximityHasContacted();
    ::NRadEngine::C3Vector GetContactPoint(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    ::NRadEngine::C3Vector GetContactNormal(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ContactTrackerCS) == 4544, "sizeof NRadEngine::NRadGame::CR14ContactTrackerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, prevgrabbedactorleft) == 168, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::prevgrabbedactorleft");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, prevgrabbedactorright) == 200, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::prevgrabbedactorright");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, thrownactors) == 232, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::thrownactors");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, contacts) == 496, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::contacts");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, collcallback) == 4088, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, thrownwideproximityactordata) == 4096, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::thrownwideproximityactordata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, thrownproximityactordata) == 4128, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::thrownproximityactordata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, mostrecentthrowncontactdata) == 4160, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::mostrecentthrowncontactdata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, mostrecentcontactdata) == 4272, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::mostrecentcontactdata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, effects) == 4384, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::effects");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, datatable) == 4424, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ContactTrackerCS, components) == 4432, "offsetof NRadEngine::NRadGame::CR14ContactTrackerCS::components");
struct NRadEngine::NRadGame::CR14ContactTrackerCS::MT : public ::NRadEngine::NRadGame::CR14ContactTrackerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ContactTrackerCS::MT) == 4544, "sizeof NRadEngine::NRadGame::CR14ContactTrackerCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ContactTrackerCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ContactTrackerCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 CR14ContactTrackerCS::GetThrownWideProximityActorName() { return thrownwideproximityactordata.actorname; }
inline CSymbol64 CR14ContactTrackerCS::GetThrownWideProximityActorNodeID() { return thrownwideproximityactordata.actornodeid; }
inline CSymbol64 CR14ContactTrackerCS::GetThrownWideProximityActorGamespace() { return thrownwideproximityactordata.actorgs; }
inline CSymbol64 CR14ContactTrackerCS::GetThrownProximityActorName() { return thrownproximityactordata.actorname; }
inline CSymbol64 CR14ContactTrackerCS::GetThrownProximityActorNodeID() { return thrownproximityactordata.actornodeid; }
inline CSymbol64 CR14ContactTrackerCS::GetThrownProximityActorGamespace() { return thrownproximityactordata.actorgs; }
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 CR14ContactTrackerCS::MostRecentContactFirstActorName(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.actornamebodyzero : mostrecentcontactdata.actornamebodyzero; }
inline CSymbol64 CR14ContactTrackerCS::MostRecentContactFirstActorID(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.actornodeidzero : mostrecentcontactdata.actornodeidzero; }
inline CSymbol64 CR14ContactTrackerCS::MostRecentContactFirstActorGamespace(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.gszero : mostrecentcontactdata.gszero; }
inline CSymbol64 CR14ContactTrackerCS::MostRecentContactSecondActorName(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.actornamebodyone : mostrecentcontactdata.actornamebodyone; }
inline CSymbol64 CR14ContactTrackerCS::MostRecentContactSecondActorID(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.actornodeidone : mostrecentcontactdata.actornodeidone; }
inline CSymbol64 CR14ContactTrackerCS::MostRecentContactSecondActorGamespace(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.gsone : mostrecentcontactdata.gsone; }
inline C3Vector CR14ContactTrackerCS::MostRecentContactContactPoint(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.contactpoint : mostrecentcontactdata.contactpoint; }
inline C3Vector CR14ContactTrackerCS::MostRecentContactContactNormal(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.contactnormal : mostrecentcontactdata.contactnormal; }
inline C3Vector CR14ContactTrackerCS::MostRecentContactImpactVelocity(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.impactvelocity : mostrecentcontactdata.impactvelocity; }
inline C3Vector CR14ContactTrackerCS::MostRecentContactClosingVelocity(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.closingvelocity : mostrecentcontactdata.closingvelocity; }
inline float CR14ContactTrackerCS::MostRecentContactImpactSpeed(unsigned int thrown) { return thrown ? mostrecentthrowncontactdata.impactspeed : mostrecentcontactdata.impactspeed; }
inline unsigned int CR14ContactTrackerCS::MostRecentContactInvolvedActor(CSymbol64 actorid, unsigned int thrown) {
    if (thrown)
        return actorid == mostrecentthrowncontactdata.actornamebodyzero || actorid == mostrecentthrowncontactdata.actornamebodyone || actorid == mostrecentthrowncontactdata.actornodeidzero || actorid == mostrecentthrowncontactdata.actornodeidone;
    return actorid == mostrecentcontactdata.actornamebodyzero || actorid == mostrecentcontactdata.actornamebodyone || actorid == mostrecentcontactdata.actornodeidzero || actorid == mostrecentcontactdata.actornodeidone;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ContactTrackerCD::SProperties::ComponentType() { return RAD_SYM("R14ContactTracker"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
