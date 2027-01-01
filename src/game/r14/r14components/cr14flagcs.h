#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14FlagCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14FlagCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { namespace NRadGame {
struct SR14FlagCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FlagCD) == 1, "sizeof NRadEngine::NRadGame::SR14FlagCD");
struct NRadEngine::NRadGame::SR14FlagCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned short teamid;
    ::NRadEngine::SPad<6> pad;
    ::NRadEngine::CncaConnection homebaseactor;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14FlagCD::SProperties) == 56, "sizeof NRadEngine::NRadGame::SR14FlagCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCD::SProperties, teamid) == 32, "offsetof NRadEngine::NRadGame::SR14FlagCD::SProperties::teamid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCD::SProperties, pad) == 34, "offsetof NRadEngine::NRadGame::SR14FlagCD::SProperties::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCD::SProperties, homebaseactor) == 40, "offsetof NRadEngine::NRadGame::SR14FlagCD::SProperties::homebaseactor");
namespace NRadEngine { namespace NRadGame {
struct SR14FlagCI {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> touchinteracthandle;
    ::NRadEngine::SCompactPoolHandle xfhandle;
    ::NRadEngine::SCompactPoolHandle phhandle;
    ::NRadEngine::SCompactPoolHandle basehandle;
    float disttoclosestbase;
    float disttohomebase;
    unsigned int closestbasecompidx;
    ::NRadEngine::C3Vector initialpos;
    ::NRadEngine::C3Vector lastattachedposition;
    ::NRadEngine::C3Vector lastpos;
    ::NRadEngine::C3Vector positionscored;
    ::NRadEngine::C3Vector pointzonebarrierintersectionpt;
    ::NRadEngine::CQuaternion pointzonebarrierintersectionrotation;
    unsigned short pointzonebarrierintersectionteamid;
    ::NRadEngine::SPad<2> pad;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int dataidx;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FlagCI) == 128, "sizeof NRadEngine::NRadGame::SR14FlagCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, touchinteracthandle) == 0, "offsetof NRadEngine::NRadGame::SR14FlagCI::touchinteracthandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, xfhandle) == 16, "offsetof NRadEngine::NRadGame::SR14FlagCI::xfhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, phhandle) == 20, "offsetof NRadEngine::NRadGame::SR14FlagCI::phhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, basehandle) == 24, "offsetof NRadEngine::NRadGame::SR14FlagCI::basehandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, disttoclosestbase) == 28, "offsetof NRadEngine::NRadGame::SR14FlagCI::disttoclosestbase");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, disttohomebase) == 32, "offsetof NRadEngine::NRadGame::SR14FlagCI::disttohomebase");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, closestbasecompidx) == 36, "offsetof NRadEngine::NRadGame::SR14FlagCI::closestbasecompidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, initialpos) == 40, "offsetof NRadEngine::NRadGame::SR14FlagCI::initialpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, lastattachedposition) == 52, "offsetof NRadEngine::NRadGame::SR14FlagCI::lastattachedposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, lastpos) == 64, "offsetof NRadEngine::NRadGame::SR14FlagCI::lastpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, positionscored) == 76, "offsetof NRadEngine::NRadGame::SR14FlagCI::positionscored");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, pointzonebarrierintersectionpt) == 88, "offsetof NRadEngine::NRadGame::SR14FlagCI::pointzonebarrierintersectionpt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, pointzonebarrierintersectionrotation) == 100, "offsetof NRadEngine::NRadGame::SR14FlagCI::pointzonebarrierintersectionrotation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, pointzonebarrierintersectionteamid) == 116, "offsetof NRadEngine::NRadGame::SR14FlagCI::pointzonebarrierintersectionteamid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, pad) == 118, "offsetof NRadEngine::NRadGame::SR14FlagCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, flags) == 120, "offsetof NRadEngine::NRadGame::SR14FlagCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FlagCI, dataidx) == 124, "offsetof NRadEngine::NRadGame::SR14FlagCI::dataidx");
namespace NRadEngine { namespace NRadGame {
class CR14FlagCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FlagCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14FlagCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::CTransformCS * xfcs;
    ::NRadEngine::CPhysicsCS * phcs;
protected:
    int InitNetFlagCI(::NRadEngine::NRadGame::SR14FlagCI &, const ::NRadEngine::NRadGame::SR14FlagCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14FlagCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14FlagCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14FlagCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FlagCS::MT *> &);
    ::NRadEngine::NRadGame::CR14FlagCS * GetST();
    const ::NRadEngine::NRadGame::CR14FlagCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FlagCS *> &);
    ::NRadEngine::NRadGame::CR14FlagCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14FlagCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14FlagCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14FlagCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14FlagCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14FlagCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14FlagCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FlagCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14FlagCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14FlagCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14FlagCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14FlagCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14FlagCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14FlagCD>(*(CTableXT<SR14FlagCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14FlagCD>(*(CTableXT<SR14FlagCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14FlagCD::SProperties> * p) { datatable = p; }
    CR14FlagCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14FlagCS();
    virtual int Initialize();
    int InitializeNetFlagCIBaseData();
    virtual int Shutdown();
    void Update();
    void GetFlagsWithHomeBase(::NRadEngine::CSimpleTable<::NRadEngine::SCompactPoolHandle> &, unsigned short);
    void GetFlagsInEnemyBase(::NRadEngine::CSimpleTable<::NRadEngine::SCompactPoolHandle> &, unsigned short, unsigned int);
    ::NRadEngine::SCompactPoolHandle Flag(unsigned short) const;
    unsigned __int64 FlagCount() const;
    unsigned short TeamID(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LocalPosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LastAttachedPosition(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Held(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SCompactPoolHandle HomeBaseHandle(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SCompactPoolHandle PhysicsComp(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> TouchInteract(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector HomeBasePosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector PositionScored(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector PointZoneBarrierIntersectionPt(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CQuaternion PointZoneBarrierIntersectionRotation(::NRadEngine::SCompactPoolHandle) const;
    unsigned short PointZoneBarrierIntersectionTeamId(::NRadEngine::SCompactPoolHandle) const;
    void SetHome(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int Home(::NRadEngine::SCompactPoolHandle) const;
    void SetStolen(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int Stolen(::NRadEngine::SCompactPoolHandle) const;
    void EnableScoring(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredEnableScoring(SCompactPoolHandle handle, unsigned int value) {
        CDeferredMethodQueue::SFunctor2<void,CR14FlagCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14FlagCS::EnableScoring, handle, value);
    }
    void EmitOnPointScoreZoneChanged(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnPointScoreZoneChanged"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagCS) == 312, "sizeof NRadEngine::NRadGame::CR14FlagCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14FlagCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14FlagCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagCS, tics) == 288, "offsetof NRadEngine::NRadGame::CR14FlagCS::tics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagCS, xfcs) == 296, "offsetof NRadEngine::NRadGame::CR14FlagCS::xfcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FlagCS, phcs) == 304, "offsetof NRadEngine::NRadGame::CR14FlagCS::phcs");
struct NRadEngine::NRadGame::CR14FlagCS::MT : public ::NRadEngine::NRadGame::CR14FlagCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14FlagCS::MT) == 312, "sizeof NRadEngine::NRadGame::CR14FlagCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14FlagCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14FlagCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(teamid);
    RAD_INSPECT(pad);
    RAD_INSPECT(homebaseactor);
    return 0;
}
}}

#include "engine/libs/containers/ccompactpool.h"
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
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14FlagCD::SProperties::ComponentType() { return RAD_SYM("R14Flag"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
