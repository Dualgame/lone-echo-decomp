#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14ForcePushPlayer; }}
namespace NRadEngine { namespace NRadGame { struct SR14PlayerBroadcasterCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetPunchCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetPunchableCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchAnimBlendersCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HandGestureOverrideCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerBroadcasterCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerBroadcasterCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerBroadcasterCD) == 1, "sizeof NRadEngine::NRadGame::SR14PlayerBroadcasterCD");
struct NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14ForcePushPlayer {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14ForcePushPlayer> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::C3Vector velocity;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ForcePushPlayer) == 16, "sizeof NRadEngine::NRadGame::SR14ForcePushPlayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForcePushPlayer, velocity) == 0, "offsetof NRadEngine::NRadGame::SR14ForcePushPlayer::velocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ForcePushPlayer, userid) == 12, "offsetof NRadEngine::NRadGame::SR14ForcePushPlayer::userid");
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerBroadcasterCI {
public:
    unsigned short dataidx;
    unsigned char collisiontime;
    ::NRadEngine::SPad<1> pad;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerBroadcasterCI) == 8, "sizeof NRadEngine::NRadGame::SR14PlayerBroadcasterCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerBroadcasterCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerBroadcasterCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerBroadcasterCI, collisiontime) == 2, "offsetof NRadEngine::NRadGame::SR14PlayerBroadcasterCI::collisiontime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerBroadcasterCI, pad) == 3, "offsetof NRadEngine::NRadGame::SR14PlayerBroadcasterCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerBroadcasterCI, userid) == 4, "offsetof NRadEngine::NRadGame::SR14PlayerBroadcasterCI::userid");
namespace NRadEngine { namespace NRadGame {
class CR14PlayerBroadcasterCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PlayerBroadcasterCI,::NRadEngine::SComponentID> components;
    unsigned __int64 plrmailboxid;
    unsigned __int64 lastsendtime;
    unsigned __int64 lastsendoverflow;
    unsigned __int64 sendintervalhigh;
    unsigned __int64 sendintervallow;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14NetPunchCS> punch;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14NetPunchableCS> punchable;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchAnimBlendersCS> touchanimblenders;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14HandGestureOverrideCS> handgestureoverride;
    ::NRadEngine::NRadGame::CR14RemotePlayerCS::MT * rpcs;
protected:
    int InitPlayerBroadcasterCI(::NRadEngine::NRadGame::SR14PlayerBroadcasterCI &, const ::NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void DetachHoldingRemotePlayer();
    void ForcePushPlayerListener(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14ForcePushPlayer> &);
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PlayerBroadcasterCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS * GetST();
    const ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PlayerBroadcasterCS *> &);
    ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14PlayerBroadcasterCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PlayerBroadcasterCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PlayerBroadcasterCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PlayerBroadcasterCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PlayerBroadcasterCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PlayerBroadcasterCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PlayerBroadcasterCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SR14PlayerBroadcasterCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14PlayerBroadcasterCD>(*(CTableXT<SR14PlayerBroadcasterCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14PlayerBroadcasterCD>(*(CTableXT<SR14PlayerBroadcasterCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties> * p) { datatable = p; }
    CR14PlayerBroadcasterCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14PlayerBroadcasterCS();
    void Connect(::NRadEngine::SActor, ::NRadEngine::NRadGame::SR14NetUserId);
    void Disconnect(::NRadEngine::SActor);
    virtual int Initialize();
    virtual int Finalize();
    virtual int Shutdown();
    void UpdateCollisionPrediction();
    void UpdateAfterPhysics();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS) == 416, "sizeof NRadEngine::NRadGame::CR14PlayerBroadcasterCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, plrmailboxid) == 288, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::plrmailboxid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, lastsendtime) == 296, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::lastsendtime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, lastsendoverflow) == 304, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::lastsendoverflow");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, sendintervalhigh) == 312, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::sendintervalhigh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, sendintervallow) == 320, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::sendintervallow");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, playernav) == 328, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, punch) == 344, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::punch");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, punchable) == 360, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::punchable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, touchanimblenders) == 376, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::touchanimblenders");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, handgestureoverride) == 392, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::handgestureoverride");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS, rpcs) == 408, "offsetof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::rpcs");
struct NRadEngine::NRadGame::CR14PlayerBroadcasterCS::MT : public ::NRadEngine::NRadGame::CR14PlayerBroadcasterCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerBroadcasterCS::MT) == 416, "sizeof NRadEngine::NRadGame::CR14PlayerBroadcasterCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14ForcePushPlayer::TypeId() { return RAD_SYM("SR14ForcePushPlayer"); }
}}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14ForcePushPlayer::TypeName() { return "SR14ForcePushPlayer"; }
inline const SMsgReg<NRadGame::SR14ForcePushPlayer> &NRadGame::SR14ForcePushPlayer::MsgReg() { return SMsgReg<NRadGame::SR14ForcePushPlayer>::inst; }
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned __int64 NRadEngine::NRadGame::SR14ForcePushPlayer::TypeSize() { return 16; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PlayerBroadcasterCD::SProperties::ComponentType() { return RAD_SYM("R14PlayerBroadcaster"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
