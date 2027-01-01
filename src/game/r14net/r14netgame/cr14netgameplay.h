#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetGameplayTeleportPlayerRequest; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetGameplayTeleportPlayer; }}
namespace NRadEngine { namespace NRadGame { class CR14FrisbeeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14FlagCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetPhysicsCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14BounceCS; }}
namespace NRadEngine { namespace NRadGame { class CR14FlagBaseCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetGame; }}
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { class CDeferredMethodQueue; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetGameplayMT; }}
namespace NRadEngine { namespace NRadGame { class CR14NetGameplay; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { namespace NRadGame { class CR14NetTeleportGroupCS; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetGameplayTeleportPlayerRequest {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId netuserid;
    ::NRadEngine::CTransfQ xf;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest) == 36, "sizeof NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest, netuserid) == 0, "offsetof NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest::netuserid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest, xf) == 4, "offsetof NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest::xf");
namespace NRadEngine { namespace NRadGame {
struct SR14NetGameplayTeleportPlayer {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId netuserid;
    ::NRadEngine::CTransfQ xf;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer) == 36, "sizeof NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer, netuserid) == 0, "offsetof NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer::netuserid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer, xf) == 4, "offsetof NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer::xf");
namespace NRadEngine { namespace NRadGame {
class CR14NetGameplay {
public:
    enum EGoalType : int { eNone = 0, eDunk = 1, e2Point = 2, e3Point = 3, e2PointBounce = 4, e3PointBounce = 5 };
    unsigned __int64 teampoints[3];
    enum ETrackingStates : int { eRoundStarted = 0, eWaitingToLaunch = 1, eInGame = 2, eScored = 3, eRoundEnded = 4 };
    ::NRadEngine::NRadGame::CR14NetGameplay::ETrackingStates trackingstate;
    ::NRadEngine::CFlagsT<unsigned short,1> trackingflags;
    unsigned short lastscorepoints;
    ::NRadEngine::NRadGame::CR14NetGameplay::EGoalType lastgoaltype;
    float discspeed;
    float distancethrown;
    float goaltimestart;
    float goaltime;
    ::NRadEngine::NRadGame::SR14NetUserId ownerid;
    ::NRadEngine::NRadGame::SR14NetUserId lastownerid;
    ::NRadEngine::NRadGame::SR14NetUserId lastvalidownerid;
    ::NRadEngine::NRadGame::SR14NetUserId assistuserid;
    ::NRadEngine::NRadGame::SR14NetUserId lastpersontoscore;
    float possesiontime;
    float airtime;
    ::NRadEngine::C3Vector base0pos;
    ::NRadEngine::C3Vector base1pos;
    ::NRadEngine::C3Vector lastheldworldpos;
    ::NRadEngine::SPad<4> pad4;
    unsigned __int64 onscorecb;
    unsigned __int64 roundstartcb;
    unsigned __int64 roundovercb;
    unsigned __int64 prelaunchentercb;
    unsigned __int64 mainloopentercb;
    unsigned __int64 roundoverentercb;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14FrisbeeCS> gamefrisbee;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14FlagCS> gameflag;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14NetTouchInteractCS> frisbeenettouch;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14NetPhysicsCS> frisbeenetph;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> frisbeexfh;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BounceCS> bounceh;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14FlagBaseCS> team0base;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14FlagBaseCS> team1base;
    unsigned int initialspawnpointset;
    unsigned short lastscoreteam;
    ::NRadEngine::CFlagsT<unsigned short,1> flags;
    ::NRadEngine::NRadGame::CR14NetGame & net;
protected:
    void SetSpawnPoint(unsigned short, unsigned short);
    ::NRadEngine::CTransfQ SpawnPointTransformWorld(unsigned short, unsigned short);
    unsigned int OnScoreCB(const ::NRadEngine::SComponentEvent &);
    unsigned int RoundStartCB(const ::NRadEngine::SComponentEvent &);
    unsigned int RoundOverCB(const ::NRadEngine::SComponentEvent &);
    unsigned int PreLaunchEnterCB(const ::NRadEngine::SComponentEvent &);
    unsigned int MainLoopEnterCB(const ::NRadEngine::SComponentEvent &);
    unsigned int RoundOverEnterCB(const ::NRadEngine::SComponentEvent &);
    void Invalidate();
    void UpdateTrackingStats();
    void TeleportPlayerRequestCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest> &);
    void TeleportPlayerCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer> &);
public:
    ::NRadEngine::CDeferredMethodQueue & MethodQueue();
    const ::NRadEngine::CDeferredMethodQueue & MethodQueue() const;
    ::NRadEngine::CDeferredMethodQueue & __MethodQueue() { return MethodQueue(); }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    unsigned int CanAccessST() const;
    ::NRadEngine::NRadGame::CR14NetGameplayMT * GetMT();
    const ::NRadEngine::NRadGame::CR14NetGameplayMT * GetMT() const;
    ::NRadEngine::NRadGame::CR14NetGameplay * GetST();
    const ::NRadEngine::NRadGame::CR14NetGameplay * GetST() const;
    CR14NetGameplay(::NRadEngine::NRadGame::CR14NetGame &);
    void RegisterEvents();
    void Shutdown();
    void Update();
    void UpdateAfter();
    void ResetGame();
    void RestartSession();
    void IncrementScore(unsigned short, unsigned short);
    void Stun(::NRadEngine::NRadGame::SR14NetUserId, ::NRadEngine::NRadGame::SR14NetUserId);
    void Block(::NRadEngine::NRadGame::SR14NetUserId);
    void RequestTeleport(::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14NetPhysicsCS>, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14NetTeleportGroupCS>, unsigned int);
    void RequestTeleportLocalPlayer(::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14NetTeleportGroupCS>, unsigned int);
    unsigned __int64 LastScorePointAmount() const;
    unsigned short LastScoreTeam() const;
    float DiscSpeed() const;
    float DistanceThrown() const;
    float GoalTime() const;
    ::NRadEngine::NRadGame::SR14NetUserId OwnerId() const;
    ::NRadEngine::NRadGame::SR14NetUserId LastPersonToScore() const;
    ::NRadEngine::NRadGame::SR14NetUserId AssistUserId() const;
    ::NRadEngine::NRadGame::CR14NetGameplay::EGoalType GoalType() const;
    unsigned int InitialSpawnPointSet() const;
    void DeferredIncrementScore(unsigned short a1, unsigned short a2)
    {
        CDeferredMethodQueue::SFunctor2<void, CR14NetGameplay, unsigned short, unsigned short>::QueueMethod(__MethodQueue(), this, &CR14NetGameplay::IncrementScore, a1, a2);
    }
    void DeferredResetGame() { CDeferredMethodQueue::SFunctor0<void, CR14NetGameplay>::QueueMethod(__MethodQueue(), this, &CR14NetGameplay::ResetGame); }
    void DeferredRequestTeleport(CComponentHandle<CR14NetPhysicsCS> hphysics, CComponentHandle<CR14NetTeleportGroupCS> htg, unsigned int teleportopts) { CDeferredMethodQueue::SFunctor3<void, CR14NetGameplay, CComponentHandle<CR14NetPhysicsCS>, CComponentHandle<CR14NetTeleportGroupCS>, unsigned int>::QueueMethod(MethodQueue(), this, &CR14NetGameplay::RequestTeleport, hphysics, htg, teleportopts); }
    void DeferredRequestTeleportLocalPlayer(CComponentHandle<CR14NetTeleportGroupCS> htg, unsigned int teleportopts) {
        CDeferredMethodQueue::SFunctor2<void,CR14NetGameplay,CComponentHandle<CR14NetTeleportGroupCS>,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGameplay::RequestTeleportLocalPlayer, htg, teleportopts);
    }
    void DeferredStun(SR14NetUserId userid, SR14NetUserId victimid) {
        CDeferredMethodQueue::SFunctor2<void,CR14NetGameplay,SR14NetUserId,SR14NetUserId>::QueueMethod(__MethodQueue(), this, &CR14NetGameplay::Stun, userid, victimid);
    }
    void DeferredBlock(SR14NetUserId userid) {
        CDeferredMethodQueue::SFunctor1<void,CR14NetGameplay,SR14NetUserId>::QueueMethod(__MethodQueue(), this, &CR14NetGameplay::Block, userid);
    }
    friend class CR14NetGame;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetGameplay) == 312, "sizeof NRadEngine::NRadGame::CR14NetGameplay");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, teampoints) == 0, "offsetof NRadEngine::NRadGame::CR14NetGameplay::teampoints");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, trackingstate) == 24, "offsetof NRadEngine::NRadGame::CR14NetGameplay::trackingstate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, trackingflags) == 28, "offsetof NRadEngine::NRadGame::CR14NetGameplay::trackingflags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, lastscorepoints) == 30, "offsetof NRadEngine::NRadGame::CR14NetGameplay::lastscorepoints");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, lastgoaltype) == 32, "offsetof NRadEngine::NRadGame::CR14NetGameplay::lastgoaltype");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, discspeed) == 36, "offsetof NRadEngine::NRadGame::CR14NetGameplay::discspeed");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, distancethrown) == 40, "offsetof NRadEngine::NRadGame::CR14NetGameplay::distancethrown");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, goaltimestart) == 44, "offsetof NRadEngine::NRadGame::CR14NetGameplay::goaltimestart");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, goaltime) == 48, "offsetof NRadEngine::NRadGame::CR14NetGameplay::goaltime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, ownerid) == 52, "offsetof NRadEngine::NRadGame::CR14NetGameplay::ownerid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, lastownerid) == 56, "offsetof NRadEngine::NRadGame::CR14NetGameplay::lastownerid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, lastvalidownerid) == 60, "offsetof NRadEngine::NRadGame::CR14NetGameplay::lastvalidownerid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, assistuserid) == 64, "offsetof NRadEngine::NRadGame::CR14NetGameplay::assistuserid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, lastpersontoscore) == 68, "offsetof NRadEngine::NRadGame::CR14NetGameplay::lastpersontoscore");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, possesiontime) == 72, "offsetof NRadEngine::NRadGame::CR14NetGameplay::possesiontime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, airtime) == 76, "offsetof NRadEngine::NRadGame::CR14NetGameplay::airtime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, base0pos) == 80, "offsetof NRadEngine::NRadGame::CR14NetGameplay::base0pos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, base1pos) == 92, "offsetof NRadEngine::NRadGame::CR14NetGameplay::base1pos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, lastheldworldpos) == 104, "offsetof NRadEngine::NRadGame::CR14NetGameplay::lastheldworldpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, pad4) == 116, "offsetof NRadEngine::NRadGame::CR14NetGameplay::pad4");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, onscorecb) == 120, "offsetof NRadEngine::NRadGame::CR14NetGameplay::onscorecb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, roundstartcb) == 128, "offsetof NRadEngine::NRadGame::CR14NetGameplay::roundstartcb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, roundovercb) == 136, "offsetof NRadEngine::NRadGame::CR14NetGameplay::roundovercb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, prelaunchentercb) == 144, "offsetof NRadEngine::NRadGame::CR14NetGameplay::prelaunchentercb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, mainloopentercb) == 152, "offsetof NRadEngine::NRadGame::CR14NetGameplay::mainloopentercb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, roundoverentercb) == 160, "offsetof NRadEngine::NRadGame::CR14NetGameplay::roundoverentercb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, gamefrisbee) == 168, "offsetof NRadEngine::NRadGame::CR14NetGameplay::gamefrisbee");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, gameflag) == 184, "offsetof NRadEngine::NRadGame::CR14NetGameplay::gameflag");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, frisbeenettouch) == 200, "offsetof NRadEngine::NRadGame::CR14NetGameplay::frisbeenettouch");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, frisbeenetph) == 216, "offsetof NRadEngine::NRadGame::CR14NetGameplay::frisbeenetph");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, frisbeexfh) == 232, "offsetof NRadEngine::NRadGame::CR14NetGameplay::frisbeexfh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, bounceh) == 248, "offsetof NRadEngine::NRadGame::CR14NetGameplay::bounceh");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, team0base) == 264, "offsetof NRadEngine::NRadGame::CR14NetGameplay::team0base");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, team1base) == 280, "offsetof NRadEngine::NRadGame::CR14NetGameplay::team1base");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, initialspawnpointset) == 296, "offsetof NRadEngine::NRadGame::CR14NetGameplay::initialspawnpointset");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, lastscoreteam) == 300, "offsetof NRadEngine::NRadGame::CR14NetGameplay::lastscoreteam");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetGameplay, flags) == 302, "offsetof NRadEngine::NRadGame::CR14NetGameplay::flags");
namespace NRadEngine { namespace NRadGame {
class CR14NetGameplayMT : public ::NRadEngine::NRadGame::CR14NetGameplay {
public:
private:
    CR14NetGameplayMT();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetGameplayMT) == 312, "sizeof NRadEngine::NRadGame::CR14NetGameplayMT");
namespace NRadEngine { namespace NRadGame {
inline CR14NetGameplayMT *CR14NetGameplay::GetMT() { return static_cast<CR14NetGameplayMT *>(this); }
}}
namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetGameplayTeleportPlayer::TypeId() { return RAD_SYM("SR14NetGameplayTeleportPlayer"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetGameplayTeleportPlayerRequest::TypeId() { return RAD_SYM("SR14NetGameplayTeleportPlayerRequest"); }
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "game/r14net/r14netgame/sr14netuserid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14NetGameplayTeleportPlayerRequest::TypeName() { return "SR14NetGameplayTeleportPlayerRequest"; }
inline const SMsgReg<NRadGame::SR14NetGameplayTeleportPlayerRequest> &NRadGame::SR14NetGameplayTeleportPlayerRequest::MsgReg() { return SMsgReg<NRadGame::SR14NetGameplayTeleportPlayerRequest>::inst; }
inline const char *NRadGame::SR14NetGameplayTeleportPlayer::TypeName() { return "SR14NetGameplayTeleportPlayer"; }
inline const SMsgReg<NRadGame::SR14NetGameplayTeleportPlayer> &NRadGame::SR14NetGameplayTeleportPlayer::MsgReg() { return SMsgReg<NRadGame::SR14NetGameplayTeleportPlayer>::inst; }
}

inline unsigned __int64 NRadEngine::NRadGame::SR14NetGameplayTeleportPlayer::TypeSize() { return 36; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetGameplayTeleportPlayerRequest::TypeSize() { return 36; }
