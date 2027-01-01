#pragma once

#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/halfvectors.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayerHistoryState; }}
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayerStateMsg; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14NetGameMT; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayerPausedMsg; }}
namespace NRadEngine { template <class T0> class CSpring; }
namespace NRadEngine { class CSpringBlend; }
namespace NRadEngine { namespace NRadGame { struct SR14RemotePlayerCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPhysicsPredictStep; }}
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14RemotePlayerCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayerState; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerState {
public:
    ::NRadEngine::CQuaternion ori;
    ::NRadEngine::C3HVector lefthandoffset;
    ::NRadEngine::C3HVector righthandoffset;
    ::NRadEngine::CQuaternion lefthandori;
    ::NRadEngine::CQuaternion righthandori;
    ::NRadEngine::CHalf lefthandtriggerblend;
    ::NRadEngine::CHalf righthandtriggerblend;
    unsigned char stunned : 1;
    unsigned char ltriggerdown : 1;
    unsigned char rtriggerdown : 1;
    unsigned char invulnerable : 1;
    unsigned char usingtouch : 1;
    unsigned char lattached : 1;
    unsigned char rattached : 1;
    unsigned char grabbing : 1;
    unsigned char boosting : 1;
    unsigned char braking : 1;
    unsigned char lthrusting : 1;
    unsigned char rthrusting : 1;
    unsigned char headblocking : 1;
    unsigned char righthandblocking : 1;
    unsigned char lefthandblocking : 1;
    unsigned char leftthumbup : 1;
    unsigned char leftindexfingerpoint : 1;
    unsigned char rightthumbup : 1;
    unsigned char rightindexfingerpoint : 1;
    unsigned char unused : 5;
    unsigned char collisiontime : 8;
    ::NRadEngine::NRadGame::SR14NetUserId holdingontouserid[2];
    SR14NetPlayerState()
        : lefthandtriggerblend(0.0f), righthandtriggerblend(0.0f), stunned(0), ltriggerdown(0), rtriggerdown(0), invulnerable(0), boosting(0), braking(0), lthrusting(0), rthrusting(0), headblocking(0), righthandblocking(0), lefthandblocking(0), leftthumbup(0), leftindexfingerpoint(0), rightthumbup(0), rightindexfingerpoint(0), collisiontime(0) {}
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerState) == 76, "sizeof NRadEngine::NRadGame::SR14NetPlayerState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, ori) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::ori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, lefthandoffset) == 16, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::lefthandoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, righthandoffset) == 22, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::righthandoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, lefthandori) == 28, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::lefthandori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, righthandori) == 44, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::righthandori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, lefthandtriggerblend) == 60, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::lefthandtriggerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, righthandtriggerblend) == 62, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::righthandtriggerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerState, holdingontouserid) == 68, "offsetof NRadEngine::NRadGame::SR14NetPlayerState::holdingontouserid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerHistoryState : public ::NRadEngine::CLinkedNode<::NRadEngine::NRadGame::SR14NetPlayerHistoryState> {
public:
    unsigned __int64 sendtime;
    ::NRadEngine::CQuaternion ori;
    ::NRadEngine::CTransfQ lhandtrans;
    ::NRadEngine::CTransfQ rhandtrans;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerHistoryState) == 120, "sizeof NRadEngine::NRadGame::SR14NetPlayerHistoryState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerHistoryState, sendtime) == 32, "offsetof NRadEngine::NRadGame::SR14NetPlayerHistoryState::sendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerHistoryState, ori) == 40, "offsetof NRadEngine::NRadGame::SR14NetPlayerHistoryState::ori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerHistoryState, lhandtrans) == 56, "offsetof NRadEngine::NRadGame::SR14NetPlayerHistoryState::lhandtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerHistoryState, rhandtrans) == 88, "offsetof NRadEngine::NRadGame::SR14NetPlayerHistoryState::rhandtrans");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerStateMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetPlayerStateMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    ::NRadEngine::NRadGame::SR14NetPlayerState playerstate;
    unsigned __int64 sendtime;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerStateMsg) == 88, "sizeof NRadEngine::NRadGame::SR14NetPlayerStateMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerStateMsg, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerStateMsg::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerStateMsg, playerstate) == 4, "offsetof NRadEngine::NRadGame::SR14NetPlayerStateMsg::playerstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerStateMsg, sendtime) == 80, "offsetof NRadEngine::NRadGame::SR14NetPlayerStateMsg::sendtime");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerPausedMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetPlayerPausedMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    unsigned int paused;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerPausedMsg) == 8, "sizeof NRadEngine::NRadGame::SR14NetPlayerPausedMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerPausedMsg, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerPausedMsg::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerPausedMsg, paused) == 4, "offsetof NRadEngine::NRadGame::SR14NetPlayerPausedMsg::paused");
namespace NRadEngine { namespace NRadGame {
struct SR14RemotePlayerCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RemotePlayerCD) == 1, "sizeof NRadEngine::NRadGame::SR14RemotePlayerCD");
struct NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14RemotePlayerCI {
public:
    unsigned short dataidx;
    ::NRadEngine::SPad<2> pad0;
    ::NRadEngine::SCompactPoolHandle hxf;
    ::NRadEngine::SCompactPoolHandle hmodel;
    ::NRadEngine::SCompactPoolHandle hph;
    ::NRadEngine::SCompactPoolHandle hbody;
    ::NRadEngine::SCompactPoolHandle lefthandanim;
    ::NRadEngine::SCompactPoolHandle righthandanim;
    ::NRadEngine::SCompactPoolHandle hnetph;
    float distancetofrisbee;
    unsigned int posessesfrisbee;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    ::NRadEngine::NRadGame::SR14NetPlayerState playerstate;
    ::NRadEngine::CSpring<float> * leftthumbupspring;
    ::NRadEngine::CSpring<float> * leftindexfingerspring;
    ::NRadEngine::CSpring<float> * lefthandtriggerspring;
    ::NRadEngine::CSpring<float> * leftfacebuttonspring;
    ::NRadEngine::CSpring<float> * lefthandoverridespring;
    ::NRadEngine::CSpring<float> * lefthandoverrideselectspring;
    ::NRadEngine::CSpringBlend * leftthumbblend;
    ::NRadEngine::CSpringBlend * leftindexfingerblend;
    ::NRadEngine::CSpringBlend * lefthandtriggerblend;
    ::NRadEngine::CSpringBlend * leftfacebuttonblend;
    ::NRadEngine::CSpringBlend * lefthandoverrideblend;
    ::NRadEngine::CSpringBlend * lefthandoverrideselectblend;
    ::NRadEngine::CSpring<float> * rightthumbupspring;
    ::NRadEngine::CSpring<float> * rightindexfingerspring;
    ::NRadEngine::CSpring<float> * righthandtriggerspring;
    ::NRadEngine::CSpring<float> * rightfacebuttonspring;
    ::NRadEngine::CSpring<float> * righthandoverridespring;
    ::NRadEngine::CSpring<float> * righthandoverrideselectspring;
    ::NRadEngine::CSpringBlend * rightthumbblend;
    ::NRadEngine::CSpringBlend * rightindexfingerblend;
    ::NRadEngine::CSpringBlend * righthandtriggerblend;
    ::NRadEngine::CSpringBlend * rightfacebuttonblend;
    ::NRadEngine::CSpringBlend * righthandoverrideblend;
    ::NRadEngine::CSpringBlend * righthandoverrideselectblend;
    ::NRadEngine::CLinkedList<::NRadEngine::NRadGame::SR14NetPlayerHistoryState> * statehistory;
    unsigned __int64 historysize;
    unsigned __int64 remotetimestamp;
    unsigned __int64 localtimestamp;
    unsigned __int64 lastrecvtime;
    unsigned __int64 lastsendtime;
    unsigned int paused;
    unsigned int gotfirstupdate;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RemotePlayerCI) == 368, "sizeof NRadEngine::NRadGame::SR14RemotePlayerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, pad0) == 2, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::pad0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, hxf) == 4, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::hxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, hmodel) == 8, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, hph) == 12, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::hph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, hbody) == 16, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::hbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lefthandanim) == 20, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lefthandanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, righthandanim) == 24, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::righthandanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, hnetph) == 28, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::hnetph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, distancetofrisbee) == 32, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::distancetofrisbee");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, posessesfrisbee) == 36, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::posessesfrisbee");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, userid) == 40, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, playerstate) == 44, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::playerstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, leftthumbupspring) == 120, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::leftthumbupspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, leftindexfingerspring) == 128, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::leftindexfingerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lefthandtriggerspring) == 136, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lefthandtriggerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, leftfacebuttonspring) == 144, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::leftfacebuttonspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lefthandoverridespring) == 152, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lefthandoverridespring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lefthandoverrideselectspring) == 160, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lefthandoverrideselectspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, leftthumbblend) == 168, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::leftthumbblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, leftindexfingerblend) == 176, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::leftindexfingerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lefthandtriggerblend) == 184, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lefthandtriggerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, leftfacebuttonblend) == 192, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::leftfacebuttonblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lefthandoverrideblend) == 200, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lefthandoverrideblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lefthandoverrideselectblend) == 208, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lefthandoverrideselectblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, rightthumbupspring) == 216, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::rightthumbupspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, rightindexfingerspring) == 224, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::rightindexfingerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, righthandtriggerspring) == 232, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::righthandtriggerspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, rightfacebuttonspring) == 240, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::rightfacebuttonspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, righthandoverridespring) == 248, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::righthandoverridespring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, righthandoverrideselectspring) == 256, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::righthandoverrideselectspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, rightthumbblend) == 264, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::rightthumbblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, rightindexfingerblend) == 272, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::rightindexfingerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, righthandtriggerblend) == 280, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::righthandtriggerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, rightfacebuttonblend) == 288, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::rightfacebuttonblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, righthandoverrideblend) == 296, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::righthandoverrideblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, righthandoverrideselectblend) == 304, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::righthandoverrideselectblend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, statehistory) == 312, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::statehistory");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, historysize) == 320, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::historysize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, remotetimestamp) == 328, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::remotetimestamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, localtimestamp) == 336, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::localtimestamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lastrecvtime) == 344, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lastrecvtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, lastsendtime) == 352, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::lastsendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, paused) == 360, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::paused");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RemotePlayerCI, gotfirstupdate) == 364, "offsetof NRadEngine::NRadGame::SR14RemotePlayerCI::gotfirstupdate");
namespace NRadEngine { namespace NRadGame {
class CR14RemotePlayerCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14RemotePlayerCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CPhysicsCS::MT * physics;
    ::NRadEngine::CTransformCS::MT * xf;
    ::NRadEngine::CModelCS::MT * model;
    ::NRadEngine::NRadGame::CR14BodyCS::MT * body;
    ::NRadEngine::NRadGame::CR14NetPhysicsCS::MT * netphysics;
    ::NRadEngine::NRadGame::CR14PlayerNavCS::MT * navcs;
    ::NRadEngine::SCompactPoolHandle navhandle;
    float updatedt;
    unsigned __int64 updateidt;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPlayerHistoryState> historyalloctable;
    ::NRadEngine::CLinkedList<::NRadEngine::NRadGame::SR14NetPlayerHistoryState> freehistorylist;
protected:
    int InitRemotePlayerCI(::NRadEngine::NRadGame::SR14RemotePlayerCI &, const ::NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void PredictFutureState(::NRadEngine::NRadGame::SR14NetPhysicsPredictStep &);
    ::NRadEngine::NRadGame::SR14NetPlayerHistoryState * AddHistoryState(::NRadEngine::NRadGame::SR14RemotePlayerCI &);
    void RemoveHistoryState(::NRadEngine::NRadGame::SR14RemotePlayerCI &, ::NRadEngine::NRadGame::SR14NetPlayerHistoryState *);
    void InterpolateState(const ::NRadEngine::NRadGame::SR14NetPlayerHistoryState &, unsigned __int64, ::NRadEngine::NRadGame::SR14NetPlayerHistoryState &);
    void PlayerStateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetPlayerStateMsg> &);
    void PlayerPausedCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetPlayerPausedMsg> &);
    void ComputeDistanceToFrisbee(unsigned short);
    void SetRefVelBasedOnHeldPlayer(::NRadEngine::NRadGame::EArm);
    void CalculateTimeOffset(::NRadEngine::SCompactPoolHandle, float &, float &, float &, float &);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14RemotePlayerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RemotePlayerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RemotePlayerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14RemotePlayerCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RemotePlayerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RemotePlayerCS * GetST();
    const ::NRadEngine::NRadGame::CR14RemotePlayerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RemotePlayerCS *> &);
    ::NRadEngine::NRadGame::CR14RemotePlayerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RemotePlayerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RemotePlayerCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14RemotePlayerCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RemotePlayerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RemotePlayerCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RemotePlayerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RemotePlayerCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RemotePlayerCD, 0>::SaveLoadData(data, s); }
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
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14RemotePlayerCD>(*(CTableXT<SR14RemotePlayerCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RemotePlayerCD>(*(CTableXT<SR14RemotePlayerCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties> * p) { datatable = p; }
    CR14RemotePlayerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RemotePlayerCS();
    void Connect(::NRadEngine::SActor, ::NRadEngine::NRadGame::SR14NetUserId);
    void Disconnect(::NRadEngine::SActor);
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void UpdateBeforeScripts();
    void UpdatePoseForPhysics();
    void UpdateCachePoseForPhysics();
    void UpdateBody();
    void UpdateRemoteBody(unsigned int, unsigned int);
    void UpdateLODPhysics();
    ::NRadEngine::CTransfQ Transform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ SmoothTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector Position(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector SmoothPosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector Velocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LeftHandPos(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector RightHandPos(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::SR14NetUserId UserId(::NRadEngine::SCompactPoolHandle) const;
    unsigned short TeamId(::NRadEngine::SCompactPoolHandle) const;
    const char * Name(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LeftPunchHeld(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RightPunchHeld(::NRadEngine::SCompactPoolHandle) const;
    unsigned int HeadBlocking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LeftHandBlocking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RightHandBlocking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LeftHandAttached(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RightHandAttached(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::SR14NetUserId HoldingOnto(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::SCompactPoolHandle HeldRemotePlayer(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::SCompactPoolHandle Closest(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float &, unsigned short) const;
    ::NRadEngine::SCompactPoolHandle HandleFromUserId(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int Boosting(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Braking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LeftThrusting(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RightThrusting(::NRadEngine::SCompactPoolHandle) const;
    unsigned int NewStateThisFrame(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::SR14NetPlayerState CurrentState(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 CurrentStateSendTime(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemotePlayerCS) == 432, "sizeof NRadEngine::NRadGame::CR14RemotePlayerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, physics) == 288, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::physics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, xf) == 296, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::xf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, model) == 304, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::model");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, body) == 312, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::body");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, netphysics) == 320, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::netphysics");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, navcs) == 328, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::navcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, navhandle) == 336, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::navhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, updatedt) == 340, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::updatedt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, updateidt) == 344, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::updateidt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, historyalloctable) == 352, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::historyalloctable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RemotePlayerCS, freehistorylist) == 408, "offsetof NRadEngine::NRadGame::CR14RemotePlayerCS::freehistorylist");
struct NRadEngine::NRadGame::CR14RemotePlayerCS::MT : public ::NRadEngine::NRadGame::CR14RemotePlayerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RemotePlayerCS::MT) == 432, "sizeof NRadEngine::NRadGame::CR14RemotePlayerCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SCompactPoolHandle CR14RemotePlayerCS::HandleFromUserId(NRadGame::SR14NetUserId userid) const {
    for (unsigned short i = 0; i < components.numenabled; ++i)
    {
        const NRadGame::SR14RemotePlayerCI &ci = components.entries[i];
        if (ci.userid == userid)
            return components.HandleFromCompactIndex(i);
    }
    return SCompactPoolHandle();
}
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetPlayerStateMsg::TypeId() { return RAD_SYM("SR14NetPlayerStateMsg"); }
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetPlayerPausedMsg::TypeId() { return RAD_SYM("SR14NetPlayerPausedMsg"); }
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetPlayerStateMsg> { enum { value = 2 }; };
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetPlayerStateMsg> { enum { value = 0 }; };
}

#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
inline CTransfQ CR14RemotePlayerCS::Transform(SCompactPoolHandle hcomp) const { return xf->ComputeLocalToWorldTransfQ(components.Get(hcomp).hxf); }
inline CTransfQ CR14RemotePlayerCS::SmoothTransform(SCompactPoolHandle hcomp) const { return model->ComputeLocalToWorldTransfQ(components.Get(hcomp).hmodel); }
inline C3Vector CR14RemotePlayerCS::Position(SCompactPoolHandle hcomp) const { return Transform(hcomp).T(); }
inline SR14NetUserId CR14RemotePlayerCS::HoldingOnto(SCompactPoolHandle hcomp, EArm arm) const {
    RAD_ASSERT(arm < eArmCount);
    return components.Get(hcomp).playerstate.holdingontouserid[arm];
}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetUserId CR14RemotePlayerCS::UserId(SCompactPoolHandle hcomp) const { return components.Get(hcomp).userid; }
inline unsigned int CR14RemotePlayerCS::HeadBlocking(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.headblocking; }
inline unsigned int CR14RemotePlayerCS::LeftHandBlocking(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.lefthandblocking; }
inline unsigned int CR14RemotePlayerCS::RightHandBlocking(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.righthandblocking; }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14RemotePlayerCS::LeftPunchHeld(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.ltriggerdown; }
inline unsigned int CR14RemotePlayerCS::RightPunchHeld(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.rtriggerdown; }
inline unsigned int CR14RemotePlayerCS::LeftHandAttached(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.lattached; }
inline unsigned int CR14RemotePlayerCS::RightHandAttached(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.rattached; }
inline unsigned int CR14RemotePlayerCS::Boosting(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.boosting; }
inline unsigned int CR14RemotePlayerCS::Braking(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.braking; }
inline unsigned int CR14RemotePlayerCS::LeftThrusting(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.lthrusting; }
inline unsigned int CR14RemotePlayerCS::RightThrusting(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playerstate.rthrusting; }
}}

#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
inline CR14RemotePlayerCS::CR14RemotePlayerCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(0), physics(0), xf(0), body(0), historyalloctable(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())) {}
}}

namespace NRadEngine { namespace NRadGame {
inline C3Vector CR14RemotePlayerCS::LeftHandPos(SCompactPoolHandle component) const { return Transform(component).T() + components.Get(component).playerstate.lefthandoffset; }
}}

namespace NRadEngine { namespace NRadGame {
inline C3Vector CR14RemotePlayerCS::RightHandPos(SCompactPoolHandle component) const { return Transform(component).T() + components.Get(component).playerstate.righthandoffset; }
}}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14NetPlayerStateMsg::TypeName() { return "SR14NetPlayerStateMsg"; }
inline const SMsgReg<NRadGame::SR14NetPlayerStateMsg> &NRadGame::SR14NetPlayerStateMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetPlayerStateMsg>::inst; }
inline const char *NRadGame::SR14NetPlayerPausedMsg::TypeName() { return "SR14NetPlayerPausedMsg"; }
inline const SMsgReg<NRadGame::SR14NetPlayerPausedMsg> &NRadGame::SR14NetPlayerPausedMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetPlayerPausedMsg>::inst; }
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned __int64 NRadEngine::NRadGame::SR14NetPlayerPausedMsg::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetPlayerStateMsg::TypeSize() { return 88; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties::ComponentType() { return RAD_SYM("R14RemotePlayer"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14RemotePlayerCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14RemotePlayerCS::~CR14RemotePlayerCS() {}
}}
