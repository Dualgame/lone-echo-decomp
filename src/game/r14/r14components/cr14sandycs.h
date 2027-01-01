#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CCharacterAnimationCS; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14SandyCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class CCapsule; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14SandyCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14SandyCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SandyCD) == 1, "sizeof NRadEngine::NRadGame::SR14SandyCD");
struct NRadEngine::NRadGame::SR14SandyCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 eventdemolaunched;
    ::NRadEngine::CSymbol64 eventstartpressed;
    ::NRadEngine::CSymbol64 eventenablecamerafade;
    ::NRadEngine::CSymbol64 eventdisablecamerafade;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SandyCD::SProperties) == 64, "sizeof NRadEngine::NRadGame::SR14SandyCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SandyCD::SProperties, eventdemolaunched) == 32, "offsetof NRadEngine::NRadGame::SR14SandyCD::SProperties::eventdemolaunched");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SandyCD::SProperties, eventstartpressed) == 40, "offsetof NRadEngine::NRadGame::SR14SandyCD::SProperties::eventstartpressed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SandyCD::SProperties, eventenablecamerafade) == 48, "offsetof NRadEngine::NRadGame::SR14SandyCD::SProperties::eventenablecamerafade");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SandyCD::SProperties, eventdisablecamerafade) == 56, "offsetof NRadEngine::NRadGame::SR14SandyCD::SProperties::eventdisablecamerafade");
namespace NRadEngine { namespace NRadGame {
struct SR14SandyCI {
public:
    unsigned __int64 dataidx;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SandyCI) == 8, "sizeof NRadEngine::NRadGame::SR14SandyCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SandyCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14SandyCI::dataidx");
namespace NRadEngine { namespace NRadGame {
class CR14SandyCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hheadmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CCharacterAnimationCS> hcharanim;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    unsigned __int64 eventcbhandle;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> jointboundingsphereexclusions;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> jointsboundingcapsuleadditions;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SandyCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SandyCI,::NRadEngine::SComponentID> components;
protected:
    int InitSandyCI(::NRadEngine::NRadGame::SR14SandyCI &, const ::NRadEngine::NRadGame::SR14SandyCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    void SendEvent(::NRadEngine::CSymbol64);
    void FadeOnProximityToJoint();
    unsigned int JointInExclusionTable(::NRadEngine::CSymbol64);
    ::NRadEngine::CCapsule GenerateCapsuleBetweenJoints(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float);
    void CreateJointExclusionTable();
    void CreateCapsuleInclusionTable();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14SandyCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SandyCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SandyCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14SandyCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14SandyCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SandyCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SandyCS * GetST();
    const ::NRadEngine::NRadGame::CR14SandyCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SandyCS *> &);
    ::NRadEngine::NRadGame::CR14SandyCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SandyCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14SandyCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SandyCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SandyCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14SandyCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SandyCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SandyCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SandyCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SandyCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SandyCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SandyCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SandyCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14SandyCD>(*(CTableXT<SR14SandyCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14SandyCD>(*(CTableXT<SR14SandyCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SandyCD::SProperties> * p) { datatable = p; }
    CR14SandyCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SandyCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SandyCS) == 520, "sizeof NRadEngine::NRadGame::CR14SandyCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, hmodel) == 168, "offsetof NRadEngine::NRadGame::CR14SandyCS::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, hheadmodel) == 184, "offsetof NRadEngine::NRadGame::CR14SandyCS::hheadmodel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, hphysics) == 200, "offsetof NRadEngine::NRadGame::CR14SandyCS::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, hcharanim) == 216, "offsetof NRadEngine::NRadGame::CR14SandyCS::hcharanim");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, hplayernav) == 232, "offsetof NRadEngine::NRadGame::CR14SandyCS::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, eventcbhandle) == 280, "offsetof NRadEngine::NRadGame::CR14SandyCS::eventcbhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, jointboundingsphereexclusions) == 288, "offsetof NRadEngine::NRadGame::CR14SandyCS::jointboundingsphereexclusions");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, jointsboundingcapsuleadditions) == 344, "offsetof NRadEngine::NRadGame::CR14SandyCS::jointsboundingcapsuleadditions");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, datatable) == 400, "offsetof NRadEngine::NRadGame::CR14SandyCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SandyCS, components) == 408, "offsetof NRadEngine::NRadGame::CR14SandyCS::components");
struct NRadEngine::NRadGame::CR14SandyCS::MT : public ::NRadEngine::NRadGame::CR14SandyCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SandyCS::MT) == 520, "sizeof NRadEngine::NRadGame::CR14SandyCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SandyCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(eventdemolaunched);
    RAD_INSPECT(eventstartpressed);
    RAD_INSPECT(eventenablecamerafade);
    RAD_INSPECT(eventdisablecamerafade);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14SandyCD::SProperties::SProperties() {}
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
inline int CR14SandyCS::InitSandyCI(::NRadEngine::NRadGame::SR14SandyCI & ci, const ::NRadEngine::NRadGame::SR14SandyCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}
}}

#include "components/ccharacteranimationcs.h"
#include "components/cmodelcs.h"
#include "components/cphysicscs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SandyCD::SProperties::ComponentType() { return RAD_SYM("R14Sandy"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
