#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14StunMsg; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14StunPlayerMsg; }}
namespace NRadEngine { class CSphere; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPunchableCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetPunchableCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CCapsule; }
namespace NRadEngine { namespace NRadGame {
struct SR14StunMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14StunMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::SCompactPoolHandle hcomp;
    ::NRadEngine::SPad<4> pad;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StunMsg) == 16, "sizeof NRadEngine::NRadGame::SR14StunMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StunMsg, gamespace) == 0, "offsetof NRadEngine::NRadGame::SR14StunMsg::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StunMsg, hcomp) == 8, "offsetof NRadEngine::NRadGame::SR14StunMsg::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StunMsg, pad) == 12, "offsetof NRadEngine::NRadGame::SR14StunMsg::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14StunPlayerMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14StunPlayerMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId stunneduserid;
    ::NRadEngine::NRadGame::SR14NetUserId stunneruserid;
    unsigned int stunnedfromblock;
    ::NRadEngine::SPad<4> pad;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StunPlayerMsg) == 16, "sizeof NRadEngine::NRadGame::SR14StunPlayerMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StunPlayerMsg, stunneduserid) == 0, "offsetof NRadEngine::NRadGame::SR14StunPlayerMsg::stunneduserid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StunPlayerMsg, stunneruserid) == 4, "offsetof NRadEngine::NRadGame::SR14StunPlayerMsg::stunneruserid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StunPlayerMsg, stunnedfromblock) == 8, "offsetof NRadEngine::NRadGame::SR14StunPlayerMsg::stunnedfromblock");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StunPlayerMsg, pad) == 12, "offsetof NRadEngine::NRadGame::SR14StunPlayerMsg::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPunchableCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPunchableCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetPunchableCD");
struct NRadEngine::NRadGame::SR14NetPunchableCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float stuncooldown;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spheres;
    SProperties() : stuncooldown(3.0f) {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPunchableCD::SProperties) == 96, "sizeof NRadEngine::NRadGame::SR14NetPunchableCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCD::SProperties, stuncooldown) == 32, "offsetof NRadEngine::NRadGame::SR14NetPunchableCD::SProperties::stuncooldown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCD::SProperties, pad) == 36, "offsetof NRadEngine::NRadGame::SR14NetPunchableCD::SProperties::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCD::SProperties, spheres) == 40, "offsetof NRadEngine::NRadGame::SR14NetPunchableCD::SProperties::spheres");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPunchableCI {
public:
    unsigned short dataidx;
    ::NRadEngine::SPad<2> pad;
    unsigned int hit : 1;
    unsigned int stunned : 1;
    unsigned int invulnerable : 1;
    unsigned int punchedfromleft : 1;
    unsigned int punchedfromright : 1;
    unsigned int occluded : 1;
    unsigned int headblocking : 1;
    unsigned int lefthandblocking : 1;
    unsigned int righthandblocking : 1;
    unsigned int unusued : 23;
    float stuntimer;
    float invltimer;
    float stuncooldown;
    float distancetoplayer;
    float blocktimer;
    float timesincelastblockedpunch;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPunchableCI) == 32, "sizeof NRadEngine::NRadGame::SR14NetPunchableCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, pad) == 2, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, stuntimer) == 8, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::stuntimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, invltimer) == 12, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::invltimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, stuncooldown) == 16, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::stuncooldown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, distancetoplayer) == 20, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::distancetoplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, blocktimer) == 24, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::blocktimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPunchableCI, timesincelastblockedpunch) == 28, "offsetof NRadEngine::NRadGame::SR14NetPunchableCI::timesincelastblockedpunch");
namespace NRadEngine { namespace NRadGame {
class CR14NetPunchableCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPunchableCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetPunchableCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad;
protected:
    int InitNetPunchableCI(::NRadEngine::NRadGame::SR14NetPunchableCI &, const ::NRadEngine::NRadGame::SR14NetPunchableCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    void StunCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14StunMsg> &);
    void StunPlayerCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14StunPlayerMsg> &);
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
    void Stun(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, unsigned int, ::NRadEngine::NRadGame::SR14NetUserId);
    void UpdateBlocking(::NRadEngine::NRadGame::SR14NetPunchableCI &, ::NRadEngine::SComponentID, float);
    void GetHeadSphere(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSphere &, ::NRadEngine::CTransfQ &);
    void GetHeadBlockSphere(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSphere &, ::NRadEngine::CTransfQ &);
public:
    enum EPunchResult : int { ePunchResultMiss = 0, ePunchResultHit = 1, ePunchResultBlocked = 2 };
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14NetPunchableCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetPunchableCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetPunchableCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14NetPunchableCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetPunchableCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetPunchableCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetPunchableCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetPunchableCS *> &);
    ::NRadEngine::NRadGame::CR14NetPunchableCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetPunchableCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetPunchableCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetPunchableCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetPunchableCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetPunchableCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetPunchableCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetPunchableCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetPunchableCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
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
    virtual ::NRadEngine::SComponentID ComponentID(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14NetPunchableCD>(*(CTableXT<SR14NetPunchableCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NetPunchableCD>(*(CTableXT<SR14NetPunchableCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPunchableCD::SProperties> * p) { datatable = p; }
    CR14NetPunchableCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetPunchableCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void UpdateBeforeScripts();
    void Update();
    unsigned int Hit(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Stunned(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Invulnerable(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Blocking(::NRadEngine::SCompactPoolHandle) const;
    float BlockProgressPercent(::NRadEngine::SCompactPoolHandle) const;
    unsigned int PunchedFromLeftHand(::NRadEngine::SCompactPoolHandle) const;
    unsigned int PunchedFromRightHand(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Occluded(::NRadEngine::SCompactPoolHandle) const;
    float TimeStunned(::NRadEngine::SCompactPoolHandle) const;
    float TimeInvulnerable(::NRadEngine::SCompactPoolHandle) const;
    float DistanceToPlayer(::NRadEngine::SCompactPoolHandle) const;
    float TimeSinceLastBlockedPunch(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::CR14NetPunchableCS::EPunchResult PunchNearbyPlayer(::NRadEngine::NRadGame::EArm, ::NRadEngine::CCapsule);
    void SetHeadBlocking(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetLeftHandBlocking(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetRightHandBlocking(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetBlockTime(::NRadEngine::SCompactPoolHandle, float);
    ::NRadEngine::CFuture<::NRadEngine::NRadGame::CR14NetPunchableCS::EPunchResult> DeferredPunchNearbyPlayer(::NRadEngine::NRadGame::EArm, ::NRadEngine::CCapsule);
    void DeferredSetHeadBlocking(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPunchableCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetPunchableCS::SetHeadBlocking, a0, a1);
    }
    void DeferredSetLeftHandBlocking(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPunchableCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetPunchableCS::SetLeftHandBlocking, a0, a1);
    }
    void DeferredSetRightHandBlocking(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPunchableCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetPunchableCS::SetRightHandBlocking, a0, a1);
    }
    void DeferredSetBlockTime(SCompactPoolHandle a0, float a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14NetPunchableCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14NetPunchableCS::SetBlockTime, a0, a1);
    }
    void EmitOnHit(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnHit"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnStun(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnStun"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnReboot(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnReboot"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchableCS) == 296, "sizeof NRadEngine::NRadGame::CR14NetPunchableCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchableCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetPunchableCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchableCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetPunchableCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchableCS, flags) == 288, "offsetof NRadEngine::NRadGame::CR14NetPunchableCS::flags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetPunchableCS, pad) == 292, "offsetof NRadEngine::NRadGame::CR14NetPunchableCS::pad");
struct NRadEngine::NRadGame::CR14NetPunchableCS::MT : public ::NRadEngine::NRadGame::CR14NetPunchableCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetPunchableCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14NetPunchableCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14StunMsg::TypeId() { return RAD_SYM("SR14StunMsg"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14StunPlayerMsg::TypeId() { return RAD_SYM("SR14StunPlayerMsg"); }
}}

#include "engine/libs/numerics/ccapsule.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetPunchableCS *CR14NetPunchableCS::UnsafeGetST() { return this; }
inline unsigned int CR14NetPunchableCS::Hit(SCompactPoolHandle component) const { return components.Get(component).hit; }
inline unsigned int CR14NetPunchableCS::Stunned(SCompactPoolHandle component) const { return components.Get(component).stunned; }
inline unsigned int CR14NetPunchableCS::Invulnerable(SCompactPoolHandle component) const { return components.Get(component).invulnerable; }
inline float CR14NetPunchableCS::TimeStunned(SCompactPoolHandle component) const { return components.Get(component).stuntimer; }
inline float CR14NetPunchableCS::TimeInvulnerable(SCompactPoolHandle component) const { return components.Get(component).invltimer; }
inline float CR14NetPunchableCS::DistanceToPlayer(SCompactPoolHandle component) const { return components.Get(component).distancetoplayer; }
inline float CR14NetPunchableCS::TimeSinceLastBlockedPunch(SCompactPoolHandle component) const { return components.Get(component).timesincelastblockedpunch; }
inline unsigned int CR14NetPunchableCS::PunchedFromLeftHand(SCompactPoolHandle component) const { return components.Get(component).punchedfromleft; }
inline unsigned int CR14NetPunchableCS::PunchedFromRightHand(SCompactPoolHandle component) const { return components.Get(component).punchedfromright; }
inline unsigned int CR14NetPunchableCS::Occluded(SCompactPoolHandle component) const { return components.Get(component).occluded; }
inline CFuture<CR14NetPunchableCS::EPunchResult> CR14NetPunchableCS::DeferredPunchNearbyPlayer(EArm a0, CCapsule a1) {
    return CDeferredMethodQueue::SFunctor2<EPunchResult, CR14NetPunchableCS, EArm, CCapsule>::QueueMethod(__MethodQueue(), this, &CR14NetPunchableCS::PunchNearbyPlayer, a0, a1);
}
}}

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
template <class I> int SR14NetPunchableCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(stuncooldown);
    RAD_INSPECT(pad);
    RAD_INSPECT_TABLE(spheres, "spheres");
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetPunchableCS::Blocking(SCompactPoolHandle component) const {
    return components.Get(component).headblocking || components.Get(component).lefthandblocking || components.Get(component).righthandblocking;
}
}}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14StunMsg::TypeName() { return "SR14StunMsg"; }
inline const SMsgReg<NRadGame::SR14StunMsg> &NRadGame::SR14StunMsg::MsgReg() { return SMsgReg<NRadGame::SR14StunMsg>::inst; }
inline const char *NRadGame::SR14StunPlayerMsg::TypeName() { return "SR14StunPlayerMsg"; }
inline const SMsgReg<NRadGame::SR14StunPlayerMsg> &NRadGame::SR14StunPlayerMsg::MsgReg() { return SMsgReg<NRadGame::SR14StunPlayerMsg>::inst; }
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14NetPunchableCS::CR14NetPunchableCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0), flags(0) {
}
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/csphere.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetPunchableCD::SProperties::ComponentType() { return RAD_SYM("R14NetPunchable"); }
inline unsigned __int64 NRadEngine::NRadGame::SR14StunMsg::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::NRadGame::SR14StunPlayerMsg::TypeSize() { return 16; }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetPunchableCS::~CR14NetPunchableCS() {}
}}
