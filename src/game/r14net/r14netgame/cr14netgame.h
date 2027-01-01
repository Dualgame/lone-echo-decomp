#pragma once
#include "components/ccomponenthandle.h"
#include "components/sactor.h"
#include "containers/cfixedstring.h"
#include "containers/cflags.h"
#include "containers/chashtable.h"
#include "containers/csimpletable.h"
#include "containers/ctable.h"
#include "containers/ctablext.h"
#include "essentials/csymbol64.h"
#include "essentials/padding.h"
#include "game/cncagamespace.h"
#include "json/json.h"
#include "threading/cdeferredmethodqueue.h"
#include "os/csysuuid.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "os/utilities/sysusers_defines.h"
#include "game/r14net/r14netgame/sr14netuser.h"
#include "game/r14net/r14netcommon/r14netleaderboards.h"
#include "game/r14net/r14netcommon/r14netuiswatches.h"
#include "game/r14net/r14netcommon/r14netunlocks.h"
#include "game/r14net/r14netcommon/sr14netloadout.h"
#include "game/r14net/r14netcommon/r14netprofile.h"
#include "game/r14net/r14netcommon/sr14netplayerprofile.h"
#include "game/r14net/r14netcommon/sr14netrewards.h"
#include "game/r14net/r14netcommon/sr14netexpressionutils.h"
#include "game/r14net/r14netgame/sr14userconductsettings.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include "threading/cspinlockptr.h"
#include "numerics/c2ivector.h"
#include "containers/cstring.h"
#include "profile/ctimer.h"
#include "io/chttprequest2.h"
#include "io/cfilesp.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14net/r14netcommon/r14netunlocks.h"
#include "game/r14net/r14netcommon/sr14netloadout.h"
#include "game/r14net/r14netcommon/sr14netprofilestats.h"
#include "game/r14net/r14netgame/sr14netuser.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetRewards; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetScreenStats; }}
namespace NRadEngine { class CJson; }
namespace NRadEngine { template <class T0, __int64 N1> class CFixedQueue; }
namespace NRadEngine { class CCanvasUICS; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetProgression {
public:
    __int64 maxlevel;
    ::NRadEngine::CTable<int> xpprogression;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> levelicons;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetRewards> gamerewards;
    SR14NetProgression();
    int Load();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetProgression) == 176, "sizeof NRadEngine::NRadGame::SR14NetProgression");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProgression, maxlevel) == 0, "offsetof NRadEngine::NRadGame::SR14NetProgression::maxlevel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProgression, xpprogression) == 8, "offsetof NRadEngine::NRadGame::SR14NetProgression::xpprogression");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProgression, levelicons) == 64, "offsetof NRadEngine::NRadGame::SR14NetProgression::levelicons");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetProgression, gamerewards) == 120, "offsetof NRadEngine::NRadGame::SR14NetProgression::gamerewards");
namespace NRadEngine { namespace NRadGame {
struct SR14NetScreenStats {
public:
    ::NRadEngine::CSymbol64 gamemode;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> stats;
    SR14NetScreenStats();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetScreenStats) == 64, "sizeof NRadEngine::NRadGame::SR14NetScreenStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetScreenStats, gamemode) == 0, "offsetof NRadEngine::NRadGame::SR14NetScreenStats::gamemode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetScreenStats, stats) == 8, "offsetof NRadEngine::NRadGame::SR14NetScreenStats::stats");
namespace NRadEngine { namespace NRadGame {
struct SR14NetScreenStatsConfig {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetScreenStats> screens;
    SR14NetScreenStatsConfig();
    int Load();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetScreenStatsConfig) == 56, "sizeof NRadEngine::NRadGame::SR14NetScreenStatsConfig");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetScreenStatsConfig, screens) == 0, "offsetof NRadEngine::NRadGame::SR14NetScreenStatsConfig::screens");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerData {
public:
    ::NRadEngine::NRadGame::SR14NetPlayerProfile profile;
    ::NRadEngine::NRadGame::SR14NetPlayerProfile delta;
    ::NRadEngine::NRadGame::SR14NetProfileStats prevprofilestats;
    ::NRadEngine::NRadGame::SR14NetPlayerUnlocks unlocks;
    ::NRadEngine::NRadGame::SR14NetLoadout loadout;
    unsigned int entrantdataprocessed = 0;
    ::NRadEngine::SPad<4> pad;
    void Reset();
    void AccumulateDeltas();
    void To(::NRadEngine::CJson &);
    void From(const ::NRadEngine::CJson &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerData) == 9080, "sizeof NRadEngine::NRadGame::SR14NetPlayerData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerData, profile) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerData::profile");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerData, delta) == 3368, "offsetof NRadEngine::NRadGame::SR14NetPlayerData::delta");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerData, prevprofilestats) == 6736, "offsetof NRadEngine::NRadGame::SR14NetPlayerData::prevprofilestats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerData, unlocks) == 8952, "offsetof NRadEngine::NRadGame::SR14NetPlayerData::unlocks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerData, loadout) == 9008, "offsetof NRadEngine::NRadGame::SR14NetPlayerData::loadout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerData, entrantdataprocessed) == 9072, "offsetof NRadEngine::NRadGame::SR14NetPlayerData::entrantdataprocessed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerData, pad) == 9076, "offsetof NRadEngine::NRadGame::SR14NetPlayerData::pad");
typedef ::NRadEngine::CFixedQueue<::NRadEngine::CPair<unsigned __int64,unsigned __int64>,450> NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450;
namespace NRadEngine {
template <> class CFixedQueue<::NRadEngine::CPair<unsigned __int64,unsigned __int64>,450> {
public:
    ::NRadEngine::CPair<unsigned __int64,unsigned __int64> data[450];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const ::NRadEngine::CPair<unsigned __int64,unsigned __int64> &);
    unsigned int Dequeue();
    unsigned int Dequeue(::NRadEngine::CPair<unsigned __int64,unsigned __int64> &);
    void Reset();
    ::NRadEngine::CPair<unsigned __int64,unsigned __int64> & GetFirst();
    const ::NRadEngine::CPair<unsigned __int64,unsigned __int64> & GetFirst() const;
    ::NRadEngine::CPair<unsigned __int64,unsigned __int64> & GetLast();
    const ::NRadEngine::CPair<unsigned __int64,unsigned __int64> & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const ::NRadEngine::CPair<unsigned __int64,unsigned __int64> & GetEntry(unsigned int) const;
    ::NRadEngine::CPair<unsigned __int64,unsigned __int64> & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450) == 7216, "sizeof NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450, data) == 0, "offsetof NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450, current) == 7200, "offsetof NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450, end) == 7204, "offsetof NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450, count) == 7208, "offsetof NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450, pad) == 7212, "offsetof NRadEngine_CFixedQueue_NRadEngine_CPair_unsigned___int64_unsigned___int64_450::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14LocalConnStats {
public:
    ::NRadEngine::CFixedQueue<::NRadEngine::CPair<unsigned __int64,unsigned __int64>,450> pinghistory;
    float packetlossratio;
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 predictionoffset;
    unsigned __int64 servertime;
    __int64 pendingserverdelta;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LocalConnStats) == 7248, "sizeof NRadEngine::NRadGame::SR14LocalConnStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LocalConnStats, pinghistory) == 0, "offsetof NRadEngine::NRadGame::SR14LocalConnStats::pinghistory");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LocalConnStats, packetlossratio) == 7216, "offsetof NRadEngine::NRadGame::SR14LocalConnStats::packetlossratio");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LocalConnStats, pad) == 7220, "offsetof NRadEngine::NRadGame::SR14LocalConnStats::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LocalConnStats, predictionoffset) == 7224, "offsetof NRadEngine::NRadGame::SR14LocalConnStats::predictionoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LocalConnStats, servertime) == 7232, "offsetof NRadEngine::NRadGame::SR14LocalConnStats::servertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LocalConnStats, pendingserverdelta) == 7240, "offsetof NRadEngine::NRadGame::SR14LocalConnStats::pendingserverdelta");
typedef ::NRadEngine::CFixedQueue<unsigned __int64,450> NRadEngine_CFixedQueue_unsigned___int64_450;
namespace NRadEngine {
template <> class CFixedQueue<unsigned __int64,450> {
public:
    unsigned __int64 data[450];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const unsigned __int64 &);
    unsigned int Dequeue();
    unsigned int Dequeue(unsigned __int64 &);
    void Reset();
    unsigned __int64 & GetFirst();
    const unsigned __int64 & GetFirst() const;
    unsigned __int64 & GetLast();
    const unsigned __int64 & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const unsigned __int64 & GetEntry(unsigned int) const;
    unsigned __int64 & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_unsigned___int64_450) == 3616, "sizeof NRadEngine_CFixedQueue_unsigned___int64_450");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned___int64_450, data) == 0, "offsetof NRadEngine_CFixedQueue_unsigned___int64_450::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned___int64_450, current) == 3600, "offsetof NRadEngine_CFixedQueue_unsigned___int64_450::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned___int64_450, end) == 3604, "offsetof NRadEngine_CFixedQueue_unsigned___int64_450::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned___int64_450, count) == 3608, "offsetof NRadEngine_CFixedQueue_unsigned___int64_450::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned___int64_450, pad) == 3612, "offsetof NRadEngine_CFixedQueue_unsigned___int64_450::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14ServerPlayerConnStats {
public:
    ::NRadEngine::CFixedQueue<unsigned __int64,450> pinghistory;
    unsigned __int64 clienttime;
    float packetlossratio;
    ::NRadEngine::NRadGame::SR14PingStats pstats;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ServerPlayerConnStats) == 3648, "sizeof NRadEngine::NRadGame::SR14ServerPlayerConnStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ServerPlayerConnStats, pinghistory) == 0, "offsetof NRadEngine::NRadGame::SR14ServerPlayerConnStats::pinghistory");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ServerPlayerConnStats, clienttime) == 3616, "offsetof NRadEngine::NRadGame::SR14ServerPlayerConnStats::clienttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ServerPlayerConnStats, packetlossratio) == 3624, "offsetof NRadEngine::NRadGame::SR14ServerPlayerConnStats::packetlossratio");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ServerPlayerConnStats, pstats) == 3628, "offsetof NRadEngine::NRadGame::SR14ServerPlayerConnStats::pstats");
namespace NRadEngine { namespace NRadGame {
struct SR14ClientPlayerConnStats {
public:
    float packetlossratio;
    ::NRadEngine::NRadGame::SR14PingStats pstats;
    unsigned __int64 peertime;
    __int64 pendingpeerdelta;
    __int64 adjforwardcount;
    __int64 adjbackcount;
    __int64 totalforwardadj;
    __int64 totalbackadj;
    unsigned __int64 lasttimerecvd;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats) == 80, "sizeof NRadEngine::NRadGame::SR14ClientPlayerConnStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, packetlossratio) == 0, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::packetlossratio");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, pstats) == 4, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::pstats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, peertime) == 24, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::peertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, pendingpeerdelta) == 32, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::pendingpeerdelta");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, adjforwardcount) == 40, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::adjforwardcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, adjbackcount) == 48, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::adjbackcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, totalforwardadj) == 56, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::totalforwardadj");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, totalbackadj) == 64, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::totalbackadj");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ClientPlayerConnStats, lasttimerecvd) == 72, "offsetof NRadEngine::NRadGame::SR14ClientPlayerConnStats::lasttimerecvd");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerEmote {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CCanvasUICS> canvas;
    unsigned __int64 unlockidx = 0xffffffffffffffff;
    unsigned __int64 curframe = 0xffffffffffffffff;
    unsigned int loopcount = 0xffffffff;
    float curtime = 0.0f;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerEmote) == 40, "sizeof NRadEngine::NRadGame::SR14NetPlayerEmote");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerEmote, canvas) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerEmote::canvas");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerEmote, unlockidx) == 16, "offsetof NRadEngine::NRadGame::SR14NetPlayerEmote::unlockidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerEmote, curframe) == 24, "offsetof NRadEngine::NRadGame::SR14NetPlayerEmote::curframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerEmote, loopcount) == 32, "offsetof NRadEngine::NRadGame::SR14NetPlayerEmote::loopcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerEmote, curtime) == 36, "offsetof NRadEngine::NRadGame::SR14NetPlayerEmote::curtime");
typedef ::NRadEngine::CFixedQueue<unsigned short,14> NRadEngine_CFixedQueue_unsigned_short_14;
namespace NRadEngine {
template <> class CFixedQueue<unsigned short,14> {
public:
    unsigned short data[14];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const unsigned short &);
    unsigned int Dequeue();
    unsigned int Dequeue(unsigned short &);
    void Reset();
    unsigned short & GetFirst();
    const unsigned short & GetFirst() const;
    unsigned short & GetLast();
    const unsigned short & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const unsigned short & GetEntry(unsigned int) const;
    unsigned short & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_unsigned_short_14) == 44, "sizeof NRadEngine_CFixedQueue_unsigned_short_14");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_14, data) == 0, "offsetof NRadEngine_CFixedQueue_unsigned_short_14::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_14, current) == 28, "offsetof NRadEngine_CFixedQueue_unsigned_short_14::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_14, end) == 32, "offsetof NRadEngine_CFixedQueue_unsigned_short_14::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_14, count) == 36, "offsetof NRadEngine_CFixedQueue_unsigned_short_14::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_14, pad) == 40, "offsetof NRadEngine_CFixedQueue_unsigned_short_14::pad");
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cfreelist.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/netservice/nssocialtypes.h"
#define R14_NETGAME_FIRSTUSER nlocalusers
#define R14_NETGAME_GAME(net) (&(net).Game())
#include "engine/libs/os/network/csysnet.h"
namespace NRadEngine { enum ESocialJoinError : int; enum ESocialStatus : int; enum ENSLobbyType : unsigned char; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserAssignTeamRequest; struct SR14NetReliableTeamStatUpdate; struct SR14NetReliablePostScoreStats; }}
typedef ::NRadEngine::CFixedQueue<unsigned short,15> NRadEngine_CFixedQueue_unsigned_short_15;
namespace NRadEngine {
template <> class CFixedQueue<unsigned short,15> {
public:
    unsigned short data[15];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const unsigned short &);
    unsigned int Dequeue();
    unsigned int Dequeue(unsigned short &);
    void Reset();
    unsigned short & GetFirst();
    const unsigned short & GetFirst() const;
    unsigned short & GetLast();
    const unsigned short & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const unsigned short & GetEntry(unsigned int) const;
    unsigned short & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_unsigned_short_15) == 48, "sizeof NRadEngine_CFixedQueue_unsigned_short_15");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_15, data) == 0, "offsetof NRadEngine_CFixedQueue_unsigned_short_15::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_15, current) == 32, "offsetof NRadEngine_CFixedQueue_unsigned_short_15::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_15, end) == 36, "offsetof NRadEngine_CFixedQueue_unsigned_short_15::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_15, count) == 40, "offsetof NRadEngine_CFixedQueue_unsigned_short_15::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_unsigned_short_15, pad) == 44, "offsetof NRadEngine_CFixedQueue_unsigned_short_15::pad");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine { class CGTexture; struct SPeer; }
namespace NRadEngine { namespace NRadGame { class CR14NetGameMT; } }
namespace NRadEngine { template <class T0> struct SMsg; template <class T0> struct STcpMsg; }
namespace NRadEngine { class CBroadcaster; class CNSISocial; class CNSUser; class CReplicatedVariables; }
namespace NRadEngine { class CTcpBroadcaster; struct SBroadcasterDisconnectEvent; struct SComponentEvent; }
namespace NRadEngine { struct SNSClientVersionResponse; struct SNSLeaderboardResponse; }
namespace NRadEngine { struct SNSLobbyAcceptPlayersSuccessv2; struct SNSLobbyEntrantAdded; }
namespace NRadEngine { struct SNSLobbyEntrantDataChanged; struct SNSLobbyJoinAcceptedv2; struct SNSLobbyJoinRejected; }
namespace NRadEngine { struct SNSLobbyOwnerState; struct SNSLobbyRemovingEntrant; struct SNSLobbySessionFailurev2; }
namespace NRadEngine { struct SNSLobbySessionStarting; struct SNSLoginResult; struct SNSProfileResponse; }
namespace NRadEngine { struct SNSRefreshProfileFromServer; struct SNSRefreshProfileResult; }
namespace NRadEngine { struct STcpConnectionFailedEvent; struct STcpConnectionLostEvent; }
namespace NRadEngine { struct STcpConnectionRestoredEvent; }
namespace NRadEngine { namespace NRadGame { class CR14Game; class CR14NetGameplay; class CR14NetGameplayMT; class CR14NetLobby; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; struct SR14NetClientPingResponseMsg; struct SR14NetComponentEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetCurrentLoadoutRequest; struct SR14NetCurrentLoadoutResult; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetGameBotSpawnRequest; struct SR14NetGameSettingsEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetGameTutorialModeRequest; struct SR14NetItemEquippedMsg; struct SR14NetLeaderboardMsg; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetLoadoutNumberMsg; struct SR14NetMatchSettings; struct SR14NetNewUnlocks; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayEmote; struct SR14NetReliableStatUpdate; struct SR14NetReplicatedDeltaAck; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetReplicatedDeltaUnreliableVars; struct SR14NetSaveLoadoutRequest; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetSaveLoadoutResult; struct SR14NetServerFrameMsg; struct SR14NetServerInfo; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetTierRewardMsg; struct SR14NetTopAwardsMsg; struct SR14NetUnreliableStatUpdate; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserAssignTeamSettings; struct SR14NetUserInputStateEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserParticipateEvent; struct SR14NetUserPingEstMsg; struct SR14NetUserSpawnedEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserSpectateEvent; }}
namespace NRadEngine { namespace NRadGame {
class CR14NetGame {
public:
    enum EState : __int64 { eEntitlementFailed = -100, eNoNetwork = -99, ePortError = -98, eServiceUnavailable = -97, eMatchmakerUnavailable = -96, eLoginFailed = -95, eNeedsUpdate = -94, eLoggedOut = -93, eLoginPrompt = 0, eLoggingIn = 1, eLoadingGlobal = 2, eLobby = 3, eLoadingLevel = 4, eInGame = 5, eIdle = 6, eNoErrState = 7 };
    ::NRadEngine::NRadGame::CR14NetGame::EState state = eLoginPrompt;
    ::NRadEngine::NRadGame::CR14NetGame::EState errstate = eNoErrState;
    const char * usercfgpath;
    ::NRadEngine::NRadGame::NR14Net::SProfile profileview;
    ::NRadEngine::SPad<4> profileviewpad;
    unsigned __int64 nsprovider;
    unsigned __int64 userprovider;
    unsigned __int64 voipprovider;
    ::NRadEngine::CSpinLockPtr bcastlock;
    ::NRadEngine::NRadGame::CR14NetLobby * netlobby = 0;
    ::NRadEngine::SUuid startlobbyid;
    ::NRadEngine::CSymbol64 startlobbyop = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CSysNet::TIpv4Addr startlobbyip;
    ::NRadEngine::CSysNet::TPort startlobbyport;
    unsigned short startlobbyteam = 0xffff;
    ::NRadEngine::CFixedStringT<64> uierrmsg;
    ::NRadEngine::CFixedStringT<32> uipassword;
    ::NRadEngine::CFixedStringT<20> uiprofile;
    ::NRadEngine::SPad<14> uipad;
    unsigned short uiloadoutnumber = 0;
    unsigned short uiteamidx = 0xffff;
    unsigned short nusers = 0;
    unsigned short nlocalusers = 0;
    unsigned short nteammembers[3] = {0};
    unsigned __int64 nextbot = 0;
    ::NRadEngine::NRadGame::SR14NetUser users[15];
    ::NRadEngine::NRadGame::SR14NetUserId useridtoindex[15];
    unsigned int prevvoipchannelmask;
    ::NRadEngine::CTcpBroadcaster * tcpbroadcaster = 0;
    ::NRadEngine::CBroadcaster * broadcaster = 0;
    ::NRadEngine::CNSUser * nsuser = 0;
    ::NRadEngine::CFixedQueue<unsigned short,15> freeteamslots[3];
    ::NRadEngine::NRadGame::CR14NetGameplay * gameplay = 0;
    ::NRadEngine::CSpinLockPtr repllock;
    ::NRadEngine::CReplicatedVariables * replicatedvars = 0;
    unsigned __int64 repldeltamailboxid = 0xffffffffffffffff;
    unsigned __int64 replackmailboxid = 0xffffffffffffffff;
    unsigned int replframenum = 0xfffffffe;
    ::NRadEngine::SPad<4> replpad;
    ::NRadEngine::CFreeListT<unsigned __int64> mailboxids;
    ::NRadEngine::CncaGameSpace * globalgs = 0;
    ::NRadEngine::CncaGameSpace * mapgs = 0;
    ::NRadEngine::CncaGameSpace * menugs = 0;
    ::NRadEngine::NRadGame::CR14Game & game;
    ::NRadEngine::CDeferredMethodQueue methodqueue;
    ::NRadEngine::CFixedTable<unsigned short,2> logincbs;
    ::NRadEngine::CFixedTable<unsigned short,16> usercbs;
    ::NRadEngine::CFixedTable<unsigned short,10> lobbycbs;
    ::NRadEngine::CFixedTable<unsigned short,2> gamecbs;
    ::NRadEngine::CFixedTable<unsigned short,2> servicecbs;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float gamestatrefresh = 0.0f;
    ::NRadEngine::C2iVector prevforcedres;
    float serverping = 0.0f;
    float leaderboardrefresh = 0.0f;
    ::NRadEngine::CTimer nettimer;
    unsigned __int64 frametimestamp = 0;
    ::NRadEngine::CFixedStringT<128> servicestatus;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    ::NRadEngine::CInputListener input;
    ::NRadEngine::NRadGame::SR14NetPlayerEmote dummyemote;
    ::NRadEngine::NRadGame::SR14NetPlayerEmote playeremotes[15];
    ::NRadEngine::NRadGame::SR14NetPlayerData playerdata[15];
    ::NRadEngine::NRadGame::SR14NetMatchStats teammatchstats[2];
    ::NRadEngine::NRadGame::SR14NetLoadout currentloadouts[15];
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> newunlocks;
    ::NRadEngine::NRadGame::SR14LocalConnStats localconnstats;
    ::NRadEngine::NRadGame::SR14ServerPlayerConnStats serverplayerconnstats[15];
    ::NRadEngine::NRadGame::SR14ClientPlayerConnStats clientplayerconnstats[15];
    unsigned __int64 serverframembid = 0xffffffffffffffff;
    unsigned __int64 clientresponsembid = 0xffffffffffffffff;
    unsigned __int64 userpingestmbid = 0xffffffffffffffff;
    ::NRadEngine::NRadGame::SR14NetProgression progression;
    ::NRadEngine::NRadGame::SR14NetPostMatchAwards postmatchawards;
    ::NRadEngine::NRadGame::SR14NetScreenStatsConfig screenconfig;
    ::NRadEngine::NRadGame::SR14NetUnlocks unlocks;
    ::NRadEngine::NRadGame::SR14NetLeaderboardsData leaderboarddata;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLeaderboard> leaderboards;
    ::NRadEngine::NRadGame::SR14NetUISwatches uiswatches;
    ::NRadEngine::CFileSp fspec;
    ::NRadEngine::CJson localcfg;
    ::NRadEngine::CTableXT<::NRadEngine::CGTexture *> customizetextures;
    ::NRadEngine::CTableXT<::NRadEngine::CGTexture *> uiswatchtextures;
    unsigned __int64 onroundstartcb = 0xffffffffffffffff;
    unsigned __int64 onroundendcb = 0xffffffffffffffff;
    ::NRadEngine::NRadGame::SR14ConductSettings conductsettings;
    ::NRadEngine::NRadGame::SR14NetGameInfo gameinfo;
    ::NRadEngine::NRadGame::SR14NetUserInfo userinfo[15];
    ::NRadEngine::NRadGame::SR14NetUserInfo prevuserinfo[15];
    ::NRadEngine::NRadGame::SR14NetPlayerInfo playerinfo[15];
    float statusrefreshtimer = HUGE_VALF;
    unsigned int httpinitialized = 0;
    unsigned int serveravailable = 1;
    unsigned int statusreqinprogress = 0;
    ::NRadEngine::CString servermsg;
    ::NRadEngine::CHttpRequest2 statusreq;
    struct _es_EPutSessionStatus { enum EPutSessionStatus : unsigned int { eIdle = 0, ePending = 1, eFailed = 2 }; };
    typedef _es_EPutSessionStatus::EPutSessionStatus EPutSessionStatus;
    ::NRadEngine::CString sessionalias;
    ::NRadEngine::CJson sessiondata;
    ::NRadEngine::CHttpRequest2 putsessionreq;
    float putsessioninterval = 1.0f;
    float putsessiontimer = HUGE_VALF;
    ::NRadEngine::NRadGame::CR14NetGame::EPutSessionStatus putsessionstatus = ::NRadEngine::NRadGame::CR14NetGame::EPutSessionStatus::eIdle;
    ::NRadEngine::SPad<4> putsessionstatuspad;
    ::NRadEngine::CNSISocial * social = 0;
    ::NRadEngine::SUuid socialfailedsessionid = SUuid::kInvalid;
    ::NRadEngine::CHashTable<::NRadEngine::CJson,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > profilecache;
    unsigned __int64 profilenextid;
    unsigned __int64 profilelastrecvid;
protected:
    int LoadLocalConfig();
    const char * EnvironmentId() const;
    ::NRadEngine::NRadGame::SR14NetUser * User(::NRadEngine::NRadGame::SR14NetUserId);
    const ::NRadEngine::NRadGame::SR14NetUser * User(::NRadEngine::NRadGame::SR14NetUserId) const;
    void UserSwap(unsigned short, unsigned short);
    void UserDisconnect(unsigned short);
    void UserApplyTeamSettings(unsigned short);
    void UserSpectate(unsigned short);
    void UserParticipate(unsigned short);
    void AddLocalUser(unsigned __int64);
    void AddRemoteUser(unsigned __int64);
    void RemoveAllUsers();
    void KickPlayer(::NRadEngine::SPeer);
    void SyncLobbyMemberData(unsigned __int64);
    void SyncPartyMemberData();
    unsigned int InPartyLobby() const;
    unsigned int PartyInLobby() const;
    unsigned int SafeToReturnToSocial() const;
    unsigned int SafeToFollowParty() const;
    void FollowParty();
    void AddCustomizeTexture(::NRadEngine::CSymbol64);
    void LoadCustomizeTextures();
    void UnloadCustomizeTextures();
    void AddSwatchTexture(::NRadEngine::CSymbol64);
    void LoadSwatchTextures();
    void UnloadSwatchTextures();
    void EquipItemForPlayer(unsigned __int64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void ApplyLoadoutItems(unsigned short, ::NRadEngine::CSymbol64, ::NRadEngine::SActor);
    ::NRadEngine::CSymbol64 CurrentLoadout(unsigned short) const;
    void ApplyCurrentLoadout(unsigned short);
    void ExtractLoadout(unsigned __int64, unsigned __int64, const void *, unsigned short);
    void ServerAssignTeam(unsigned short, unsigned short);
    void UpdateEmotes(float);
    void SwitchTo(::NRadEngine::NRadGame::CR14NetGame::EState);
    void EstablishConnections();
    void ServiceConnectionFailedCB(const ::NRadEngine::STcpMsg<::NRadEngine::STcpConnectionFailedEvent> &);
    void ServiceConnectionLostCB(const ::NRadEngine::STcpMsg<::NRadEngine::STcpConnectionLostEvent> &);
    void ServiceConnectionRestoredCB(const ::NRadEngine::STcpMsg<::NRadEngine::STcpConnectionRestoredEvent> &);
    void DisconnectCB(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterDisconnectEvent> &);
    void LoginResultCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLoginResult> &);
    void UserAssignTeamRequestCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetUserAssignTeamRequest> &);
    void UserSpectateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetUserSpectateEvent> &);
    void UserParticipateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetUserParticipateEvent> &);
    void UserInputStateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetUserInputStateEvent> &);
    void UserSpawnedCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetUserSpawnedEvent> &);
    void LobbySessionFailureCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionFailurev2> &);
    void LobbyJoinAcceptedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinAcceptedv2> &);
    void LobbyJoinRejectedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinRejected> &);
    void AcceptPlayersCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyAcceptPlayersSuccessv2> &);
    void SessionStartingCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionStarting> &);
    void EntrantAddedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyEntrantAdded> &);
    void ServerInfoCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetServerInfo> &);
    void RemovingEntrantCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRemovingEntrant> &);
    void EntrantDataChangedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyEntrantDataChanged> &);
    void OwnerDataChangedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyOwnerState> &);
    void SettingsCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetGameSettingsEvent> &);
    void BotSpawnRequestCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetGameBotSpawnRequest> &);
    void TutorialModeRequestCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetGameTutorialModeRequest> &);
    void RefreshProfileFromServerCB(const ::NRadEngine::SMsg<::NRadEngine::SNSRefreshProfileFromServer> &);
    void ComponentEventCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetComponentEvent> &);
    void ReplicatedDeltaUnreliableVarsCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars> &);
    void ReplicatedDeltaAckCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetReplicatedDeltaAck> &);
    void PlayEmoteCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetPlayEmote> &);
    void TierRewardCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTierRewardMsg> &);
    void TopAwardsCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetTopAwardsMsg> &);
    void ReliableStatUpdateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetReliableStatUpdate> &);
    void ReliableTeamStatUpdateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetReliableTeamStatUpdate> &);
    void ReliablePostScoreUpdateCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetReliablePostScoreStats> &);
    void NewUnlocksCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetNewUnlocks> &);
    void SaveLoadoutRequestCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetSaveLoadoutRequest> &);
    void SaveLoadoutResultCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetSaveLoadoutResult> &);
    void CurrentLoadoutRequestCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest> &);
    void CurrentLoadoutResultCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetCurrentLoadoutResult> &);
    void ItemEquippedCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetItemEquippedMsg> &);
    void LoadoutNumberCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetLoadoutNumberMsg> &);
    void ServerLeaderboardCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetLeaderboardMsg> &);
    void RefreshProfileResultHostCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSRefreshProfileResult> &);
    void RefreshProfileResultClientCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSRefreshProfileResult> &);
    void LeaderboardResponseCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLeaderboardResponse> &);
    void ProfileResponseCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSProfileResponse> &);
    void ClientVersionResponseCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSClientVersionResponse> &);
    void ServerFrameClientCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetServerFrameMsg> &);
    void ClientPingResponseCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetClientPingResponseMsg> &);
    void ClientsPingEstCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetUserPingEstMsg> &);
    unsigned int OnRoundStartCB(const ::NRadEngine::SComponentEvent &);
    unsigned int OnRoundEndCB(const ::NRadEngine::SComponentEvent &);
    void PartyJoinErrorCB(::NRadEngine::ESocialJoinError);
    void PartyMemberJoinedCB(::NRadEngine::UserAccountID, const char *);
    void PartyMemberLeftCB(::NRadEngine::UserAccountID, const char *);
    void RegisterLoginCallbacks();
    void UnregisterLoginCallbacks();
    void RegisterUserCallbacks();
    void UnregisterUserCallbacks();
    void RegisterLobbyCallbacks();
    void UnregisterLobbyCallbacks();
    void RegisterGameCallbacks();
    void UnregisterGameCallbacks();
    void RegisterServiceCallbacks();
    void UnregisterServiceCallbacks();
    void RegisterGameEvents();
    void UnregisterGameEvents();
    void BindInputs();
    void UnbindInputs();
    int InitNet();
    void LoadGlobalGamespace();
    void ExclusivePauseOnError();
    void ExclusiveQuitOnError();
    void ExclusiveEnableGamespaces();
    void LoadMap();
    void InitClientMutableData();
    void SetupLocalUserProfile(unsigned __int64);
    void ResetPlayerData();
    unsigned int ValidPlayer(unsigned __int64);
    unsigned int VerifyServerLoginConnection();
    void UploadProfileStats(unsigned __int64);
    void RefreshEntrantProfile(unsigned __int64);
    ::NRadEngine::CSymbol64 LevelIcon(unsigned int) const;
    const ::NRadEngine::NRadGame::SR14NetRewards & CurrentGameRewards() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & CurrentGameScreenStats() const;
    void ProcessPostMatchStats();
    void ProcessProfileUpdates(const ::NRadEngine::CSimpleTable<unsigned __int64> &);
    void ProcessSkillUpdates(const ::NRadEngine::CSimpleTable<unsigned __int64> &, unsigned short);
    void ProcessUnlocks(unsigned __int64, __int64);
    void SendGameStatsToClients();
    void RequestLeaderboards();
    void UpdateLeaderboards(float);
    void ParseLeaderboardJson(const ::NRadEngine::CJson &, ::NRadEngine::CSymbol64);
    void UpdateExpressionInfo();
    void UpdateExpressionGameInfo();
    void UpdateExpressionUserInfo();
    void UpdateExpressionPlayerInfo();
    void StripOwnership();
    void ScheduleStripOwnership();
    void DumpUsers();
    void WriteUserInfo(unsigned short) const;
public:
    ::NRadEngine::CDeferredMethodQueue & MethodQueue();
    const ::NRadEngine::CDeferredMethodQueue & MethodQueue() const;
    ::NRadEngine::CDeferredMethodQueue & __MethodQueue() { return methodqueue; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    ::NRadEngine::NRadGame::CR14NetGameMT * GetMT();
    const ::NRadEngine::NRadGame::CR14NetGameMT * GetMT() const;
    unsigned int CanAccessST() const;
    ::NRadEngine::NRadGame::CR14NetGame * GetST();
    const ::NRadEngine::NRadGame::CR14NetGame * GetST() const;
    ::NRadEngine::NRadGame::CR14Game & Game();
    const ::NRadEngine::NRadGame::CR14Game & Game() const;
    CR14NetGame(::NRadEngine::NRadGame::CR14Game &, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CFlagsT<unsigned int,1>, const char *);
    int Initialize();
    int Initialize(const ::NRadEngine::SUuid &);
    int Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort, unsigned short);
    int Shutdown();
    int InitializeStatusQueries();
    void ShutdownStatusQueries();
    void BeginStatusQueries();
    void EndStatusQueries();
    unsigned int StatusQueriesEnabled() const;
    void RefreshStatusQueries();
    int InitializeSessionPublisher(const char *, float);
    void ShutdownSessionPublisher();
    unsigned int Initialized() const;
    ::NRadEngine::CBroadcaster & Broadcaster();
    const ::NRadEngine::CBroadcaster & Broadcaster() const;
    ::NRadEngine::CNSUser & NSUser();
    const ::NRadEngine::CNSUser & NSUser() const;
    unsigned __int64 NSProvider() const;
    unsigned __int64 UserProvider() const;
    unsigned __int64 VoipProvider() const;
    ::NRadEngine::CNSISocial * Social() const;
    const ::NRadEngine::CJson & Config() const;
    ::NRadEngine::CncaGameSpace::MT * GlobalGameSpaceMT();
    const ::NRadEngine::CncaGameSpace::MT * GlobalGameSpaceMT() const;
    unsigned int IsDedicated() const;
    unsigned int IsServer() const;
    unsigned int IsLocalServer() const;
    ::NRadEngine::SPeer Server() const;
    unsigned int DevFlow() const;
    unsigned int InGame() const;
    unsigned int LoggedIn() const;
    unsigned short NumUsers() const;
    unsigned short NumLocalUsers() const;
    unsigned short NumRemoteUsers() const;
    unsigned short NumBots() const;
    unsigned int MatchIsPrivate() const;
    ::NRadEngine::CSymbol64 MatchGameType() const;
    ::NRadEngine::CSymbol64 MatchLevel() const;
    unsigned int ServerAvailable() const;
    const char * ServerMessage() const;
    unsigned int HasUser(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned short UserIndex(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned short UserIndex(unsigned __int64) const;
    ::NRadEngine::NRadGame::SR14NetUserId UserId() const;
    ::NRadEngine::NRadGame::SR14NetUserId UserId(unsigned short) const;
    ::NRadEngine::NRadGame::SR14NetUserId UserId(::NRadEngine::SPeer) const;
    ::NRadEngine::NRadGame::SR14NetUserId UserId(::NRadEngine::SActorGUID) const;
    ::NRadEngine::NRadGame::SR14NetUserId UserId(unsigned short, unsigned short) const;
    ::NRadEngine::SNSUserID NSUserId(unsigned short) const;
    ::NRadEngine::SNSUserID NSUserId() const;
    ::NRadEngine::SNSUserID NSUserId(::NRadEngine::NRadGame::SR14NetUserId) const;
    const char * UserName(unsigned short) const;
    const char * UserName() const;
    const char * UserName(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned short UserSlot(unsigned short) const;
    unsigned short UserSlot() const;
    unsigned short UserSlot(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned short TeamSlot(unsigned short) const;
    unsigned short TeamSlot() const;
    unsigned short TeamSlot(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned short TeamId(unsigned short) const;
    unsigned short TeamId() const;
    unsigned short TeamId(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned short LoadoutNumber(unsigned short) const;
    unsigned short LoadoutNumber() const;
    unsigned short LoadoutNumber(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned __int64 EntrantSlot(unsigned short) const;
    unsigned __int64 EntrantSlot() const;
    unsigned __int64 EntrantSlot(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int IsCaptain(unsigned short) const;
    unsigned int IsCaptain() const;
    unsigned int IsCaptain(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int IsGhost(unsigned short) const;
    unsigned int IsGhost() const;
    unsigned int IsGhost(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int InVR(unsigned short) const;
    unsigned int InVR() const;
    unsigned int InVR(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int VoipEnabled(unsigned short) const;
    unsigned int VoipEnabled() const;
    unsigned int VoipEnabled(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int VoipChannelMask(unsigned short) const;
    unsigned int VoipChannelMask() const;
    unsigned int VoipChannelMask(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int IsDev(unsigned short) const;
    unsigned int IsDev() const;
    unsigned int IsDev(::NRadEngine::NRadGame::SR14NetUserId) const;
    ::NRadEngine::CSymbol64 Loadout(unsigned short) const;
    ::NRadEngine::CSymbol64 Loadout() const;
    ::NRadEngine::CSymbol64 Loadout(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int IsLocalUser(unsigned short) const;
    unsigned int IsLocalUser() const;
    unsigned int IsLocalUser(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int IsRemoteUser(unsigned short) const;
    unsigned int IsRemoteUser() const;
    unsigned int IsRemoteUser(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int IsPlayerUser(unsigned short) const;
    unsigned int IsPlayerUser() const;
    unsigned int IsPlayerUser(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int IsBot(unsigned short) const;
    unsigned int IsBot() const;
    unsigned int IsBot(::NRadEngine::NRadGame::SR14NetUserId) const;
    ::NRadEngine::SActorGUID UserActor(unsigned short) const;
    ::NRadEngine::SActorGUID UserActor() const;
    ::NRadEngine::SActorGUID UserActor(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int InputEnabled(unsigned short) const;
    unsigned int InputEnabled() const;
    unsigned int InputEnabled(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int InputState(unsigned short) const;
    unsigned int InputState() const;
    unsigned int InputState(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int InParty(unsigned short) const;
    unsigned int InParty() const;
    unsigned int InParty(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned short TeamCount(unsigned short) const;
    unsigned int HasCaptain(unsigned short) const;
    ::NRadEngine::NRadGame::SR14NetUserId TeamCaptain(unsigned short) const;
    unsigned int VoipCanTalk(::NRadEngine::NRadGame::SR14NetUserId, ::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned int ProfileIsCaptain() const;
    ::NRadEngine::NRadGame::CR14NetGameplayMT & GameplayMT();
    const ::NRadEngine::NRadGame::CR14NetGameplayMT & GameplayMT() const;
    const ::NRadEngine::CFixedStringT<128> & ServiceStatus() const;
    const ::NRadEngine::NRadGame::SR14NetGameInfo & NetGameInfo() const;
    const ::NRadEngine::NRadGame::SR14NetUserInfo * NetUserInfo(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
    const ::NRadEngine::NRadGame::SR14NetPlayerInfo * NetPlayerInfo(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
    void SetVoipChannelMask(unsigned int);
    void VoipMuteUser(::NRadEngine::NRadGame::SR14NetUserId, unsigned int);
    void VoipMuteAll();
    void VoipUnmuteAll();
    void SetVoipEnabled(unsigned __int64, unsigned int);
    unsigned int VoipAllMuted(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
    void GhostPlayer(::NRadEngine::NRadGame::SR14NetUserId, unsigned int);
    void SaveConductSettingsLocally();
    void SaveConductSettingsToJson();
    void LoadConductSettingsFromJson();
    void LoadConductSettingsLocally();
    void GetConductSettingsPath(::NRadEngine::CFixedStringT<512> &);
    void BeginLogin();
    void Login();
    void Login(const ::NRadEngine::CFixedStringT<32> &, const ::NRadEngine::CFixedTable<char,32> &, unsigned int);
    void LeaveGame(unsigned int);
    void ReturnToLobby();
    void ScheduleReturnToLobby();
    void LeaveForMatch();
    void ScheduleLeaveForMatch();
    void JoinPartyLobby();
    void ScheduleJoinPartyLobby();
    void Logout();
    void ScheduleLogout();
    void Disconnect();
    void SchedulePauseOnError();
    void ScheduleQuitOnError();
    void SetErrorMessage(const char *);
    void OnLevelLoad(::NRadEngine::CncaGameSpace *);
    void OnLevelUnload(::NRadEngine::CncaGameSpace *);
    ::NRadEngine::SPeer Peer(unsigned short) const;
    ::NRadEngine::SPeer Peer() const;
    ::NRadEngine::SPeer Peer(::NRadEngine::NRadGame::SR14NetUserId) const;
    ::NRadEngine::SPeer Peer(::NRadEngine::SActorGUID) const;
    ::NRadEngine::SPeer NextPeer(::NRadEngine::SPeer) const;
    unsigned short Ping(unsigned short) const;
    unsigned short Ping() const;
    unsigned short Ping(::NRadEngine::NRadGame::SR14NetUserId) const;
    float ServerPing() const;
    float PredictionOffset() const;
    unsigned __int64 PeerTime(::NRadEngine::NRadGame::SR14NetUserId) const;
    unsigned __int64 FrameTimeStampMicroSeconds() const;
    void Unlisten(unsigned short);
    void UnlistenAll(void *);
    unsigned __int64 AllocMailboxId();
    unsigned __int64 AllocMailboxRange(unsigned __int64);
    void FreeMailboxId(unsigned __int64);
    void FreeMailboxRange(unsigned __int64, unsigned __int64);
    float Real(::NRadEngine::CSymbol64) const;
    unsigned int Flag(::NRadEngine::CSymbol64) const;
    int Int(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 Symbol(::NRadEngine::CSymbol64) const;
    void SetReal(::NRadEngine::CSymbol64, float);
    void SetFlag(::NRadEngine::CSymbol64, unsigned int);
    void SetInt(::NRadEngine::CSymbol64, int);
    void SetSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float);
    void RemoveVar(::NRadEngine::CSymbol64);
    void UpdateBefore();
    void Update(unsigned __int64);
    void PausedNotification();
    void UnpausedNotification();
    void ApplyMPSettings();
    void ApplyFullscreenSettings();
    void CreateMatch(::NRadEngine::NRadGame::SR14NetMatchSettings);
    void FindMatch(::NRadEngine::NRadGame::SR14NetMatchSettings);
    void CancelFindMatch();
    unsigned __int64 LobbyStatus() const;
    ::NRadEngine::CSymbol64 MatchType() const;
    void LockLobby(unsigned int);
    const ::NRadEngine::NRadGame::SR14NetXPRewards & CurrentXPRewards() const;
    ::NRadEngine::NRadGame::SR14NetMatchStats * MatchStatsForUser(::NRadEngine::NRadGame::SR14NetUserId);
    const ::NRadEngine::NRadGame::SR14NetMatchStats * MatchStatsForUserMT(::NRadEngine::NRadGame::SR14NetUserId) const;
    ::NRadEngine::NRadGame::SR14NetProfileStats * ProfileStatsForUser(::NRadEngine::NRadGame::SR14NetUserId);
    const ::NRadEngine::NRadGame::SR14NetProfileStats * ProfileStatsForUserMT(::NRadEngine::NRadGame::SR14NetUserId) const;
    ::NRadEngine::NRadGame::SR14NetProfileStats * PrevProfileStatsForUser(::NRadEngine::NRadGame::SR14NetUserId);
    const ::NRadEngine::NRadGame::SR14NetProfileStats * PrevProfileStatsForUserMT(::NRadEngine::NRadGame::SR14NetUserId) const;
    const ::NRadEngine::NRadGame::SR14NetPlayerTierReward * TierRewardForUser(::NRadEngine::NRadGame::SR14NetUserId) const;
    const ::NRadEngine::NRadGame::SR14NetMatchStats & TeamMatchStats(unsigned __int64) const;
    unsigned __int64 TopAwardsCount() const;
    const ::NRadEngine::NRadGame::SR14NetPlayerTopAward & TopAward(unsigned __int64) const;
    __int64 XPToNext(__int64) const;
    void RefreshLocalPlayerProfile();
    void RemoveNewlyUnlockedItem(::NRadEngine::CSymbol64);
    unsigned int IsItemUnlocked(::NRadEngine::CSymbol64) const;
    unsigned int IsItemNewlyUnlocked(::NRadEngine::CSymbol64) const;
    unsigned int IsItemHidden(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 EquippedItem(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    __int64 ItemUnlockLevel(::NRadEngine::CSymbol64) const;
    void ApplyItem(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::SActor, unsigned int);
    void EquipItem(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetLoadoutNumber(unsigned short, unsigned short, ::NRadEngine::SActor);
    void SaveLoadout();
    void ApplyLoadoutToActor(unsigned short, ::NRadEngine::CSymbol64, ::NRadEngine::SActor);
    void PlayEmote(::NRadEngine::NRadGame::SR14NetUserId, ::NRadEngine::CSymbol64);
    void StopEmote(::NRadEngine::NRadGame::SR14NetUserId);
    unsigned int IsEmotePlaying(::NRadEngine::NRadGame::SR14NetUserId) const;
    void SortUISwatches(::NRadEngine::CSymbol64);
    void ApplyUISwatch(::NRadEngine::CComponentHandle<::NRadEngine::CCanvasUICS>, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    void ClearUISwatch(::NRadEngine::CComponentHandle<::NRadEngine::CCanvasUICS>, ::NRadEngine::CSymbol64);
    unsigned __int64 UISwatchCount(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 ItemFromUISwatch(::NRadEngine::CSymbol64, unsigned __int64) const;
    const ::NRadEngine::NRadGame::SR14NetLeaderboard * Leaderboard(unsigned __int64) const;
    const ::NRadEngine::NRadGame::SR14NetLeaderboardData * LeaderboardData(unsigned __int64) const;
    unsigned __int64 NumLeaderboards() const;
    ::NRadEngine::ESocialStatus PartyStatus() const;
    unsigned int PartyIsHost() const;
    unsigned int PartyCount() const;
    unsigned short PartyTeam() const;
    ::NRadEngine::ENSLobbyType PartyLobbyType() const;
    void Party(::NRadEngine::SNSUserID *, unsigned __int64) const;
    void Party(::NRadEngine::CTable<::NRadEngine::SNSUserID> &) const;
    void PartyLeave();
    void DeferredPartyLeave();
    void PartyPassOwnership(unsigned int);
    void DeferredPartyPassOwnership(unsigned int);
    void PartyKick(unsigned int);
    void DeferredPartyKick(unsigned int);
    ::NRadEngine::UserAccountID PartyMemberId(unsigned int) const;
    const char * PartyMemberName(unsigned int) const;
    unsigned int PartyMemberIsHost(unsigned int) const;
    unsigned int PartyMemberIsLocal(unsigned int) const;
    const ::NRadEngine::CJson * PartyMemberData(unsigned int) const;
    unsigned int RefreshingFriends() const;
    void RefreshFriends();
    void DeferredRefreshFriends();
    unsigned int FriendCount() const;
    ::NRadEngine::UserAccountID FriendId(unsigned int) const;
    const char * FriendName(unsigned int) const;
    const char * FriendStatus(unsigned int) const;
    unsigned int PartyRefreshingInvitableUsers() const;
    void PartyRefreshInvitableUsers();
    void DeferredPartyRefreshInvitableUsers();
    unsigned int PartyInvitableUserCount() const;
    ::NRadEngine::UserAccountID PartyInvitableUserId(unsigned int) const;
    const char * PartyInvitableUserName(unsigned int) const;
    const char * PartyInvitableUserStatus(unsigned int) const;
    void PartySendInvite(unsigned int);
    void DeferredPartySendInvite(unsigned int);
    unsigned int PartyInvitableUser(::NRadEngine::UserAccountID) const;
    unsigned int PartyRefreshingInvites() const;
    void PartyRefreshInvites();
    void DeferredPartyRefreshInvites();
    unsigned int PartyInviteCount() const;
    const char * PartyInviteSender(unsigned int) const;
    __int64 PartyInviteSentTime(unsigned int) const;
    void PartyAcceptInvite(unsigned int);
    void DeferredPartyAcceptInvite(unsigned int);
    void PartyDismissInvite(unsigned int);
    void DeferredPartyDismissInvite(unsigned int);
    unsigned __int64 FetchProfile(::NRadEngine::UserAccountID);
    ::NRadEngine::CFuture<unsigned __int64> DeferredFetchProfile(::NRadEngine::UserAccountID);
    unsigned int ProfileReceived(unsigned __int64) const;
    const ::NRadEngine::CJson * Profile(::NRadEngine::UserAccountID) const;
    void ProcessUI();
    void DeferredSetVoipChannelMask(unsigned int);
    void DeferredVoipMuteUser(::NRadEngine::NRadGame::SR14NetUserId, unsigned int);
    void DeferredVoipMuteAll();
    void DeferredVoipUnmuteAll();
    void DeferredGhostPlayer(::NRadEngine::NRadGame::SR14NetUserId, unsigned int);
    void DeferredApplyMPSettings();
    void DeferredCreateMatch(::NRadEngine::NRadGame::SR14NetMatchSettings);
    void DeferredFindMatch(::NRadEngine::NRadGame::SR14NetMatchSettings);
    void DeferredCancelFindMatch();
    void DeferredLockLobby(unsigned int);
    void DeferredResetPlayerData();
    void DeferredProcessPostMatchStats();
    void DeferredRefreshLocalPlayerProfile();
    void DeferredRemoveNewlyUnlockedItem(::NRadEngine::CSymbol64);
    void DeferredApplyItem(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::SActor, unsigned int);
    void DeferredEquipItem(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void DeferredSetLoadoutNumber(unsigned short, unsigned short, ::NRadEngine::SActor);
    void DeferredSaveLoadout();
    void DeferredApplyLoadoutToActor(unsigned short, ::NRadEngine::CSymbol64, ::NRadEngine::SActor);
    void DeferredPlayEmote(::NRadEngine::NRadGame::SR14NetUserId, ::NRadEngine::CSymbol64);
    void DeferredStopEmote(::NRadEngine::NRadGame::SR14NetUserId);
    void DeferredSortUISwatches(::NRadEngine::CSymbol64);
    void DeferredApplyUISwatch(::NRadEngine::CComponentHandle<::NRadEngine::CCanvasUICS>, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    void DeferredClearUISwatch(::NRadEngine::CComponentHandle<::NRadEngine::CCanvasUICS>, ::NRadEngine::CSymbol64);
    void DeferredSetVoipEnabled(unsigned __int64, unsigned int);
    template <class T0> void Broadcast(const T0 &, ::NRadEngine::SPeer, unsigned __int64);
    template <class T0> void Broadcast(const T0 &, const void *, unsigned __int64, ::NRadEngine::SPeer, unsigned __int64);
    template <class T0> void Broadcast(const T0 &, ::NRadEngine::SPeer, ::NRadEngine::SPeer, unsigned __int64);
    template <class T0> void Broadcast(const T0 &, const void *, unsigned __int64, ::NRadEngine::SPeer, ::NRadEngine::SPeer, unsigned __int64);
    template <class T0, class T1> unsigned short Listen(T1 *, void (T1::*)(const ::NRadEngine::SMsg<T0> &));
    friend class CR14NetClientLobby;
    friend class CR14NetLevelIconExpression;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetGame) == 211880, "sizeof NRadEngine::NRadGame::CR14NetGame");
class CR14NetGameMT : public ::NRadEngine::NRadGame::CR14NetGame {
private:
    CR14NetGameMT();
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetGameMT) == 211880, "sizeof NRadEngine::NRadGame::CR14NetGameMT");
inline CR14NetGameMT *CR14NetGame::GetMT() { return static_cast<CR14NetGameMT *>(this); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned short CR14NetGame::UserIndex(SR14NetUserId id) const {
	const unsigned int valid = id.slotidx < 15 && id.genidx != 0xffff;
	if (valid && useridtoindex[id.slotidx].genidx == id.genidx)
		return useridtoindex[id.slotidx].slotidx;
	return 0xffff;
}
inline unsigned short CR14NetGame::UserIndex(unsigned __int64 entrantslot) const {
	for (unsigned short i = 0; i < nusers; ++i)
		if (users[i].entrantslot == entrantslot)
			return i;
	return 0xffff;
}
inline unsigned __int64 CR14NetGame::EntrantSlot(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); return users[useridx].entrantslot; }
inline unsigned __int64 CR14NetGame::EntrantSlot(SR14NetUserId id) const {
	const unsigned short useridx = UserIndex(id);
	return (useridx != 0xffff) ? EntrantSlot(useridx) : (unsigned __int64)-1;
}
inline unsigned short CR14NetGame::UserSlot(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); RAD_ASSERT(users[useridx].userslot < NR14Net::eMaxUsers); return users[useridx].userslot; }
inline unsigned short CR14NetGame::UserSlot(SR14NetUserId id) const {
	const unsigned short useridx = UserIndex(id);
	return (useridx != 0xffff) ? UserSlot(useridx) : (unsigned short)0xffff;
}
inline unsigned short CR14NetGame::TeamSlot(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); return users[useridx].teamslot; }
inline unsigned short CR14NetGame::TeamSlot(SR14NetUserId id) const {
	const unsigned short useridx = UserIndex(id);
	return (useridx != 0xffff) ? TeamSlot(useridx) : (unsigned short)0xffff;
}
inline SActorGUID CR14NetGame::UserActor(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); return users[useridx].actor; }
} }
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::IsServer() const { return flags.True(1); }
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::HasUser(SR14NetUserId userid) const {
    return UserIndex(userid) != 0xffff;
}
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::IsDedicated() const { return flags.True(2); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned short CR14NetGame::NumUsers() const { return nusers; }
inline unsigned short CR14NetGame::TeamId(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); return users[useridx].teamid; }
inline unsigned short CR14NetGame::TeamId(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? TeamId(useridx) : (unsigned short)0xffff;
}
inline SR14NetUserId CR14NetGame::UserId(unsigned short useridx) const {
    if (useridx >= nusers)
        return SR14NetUserId::kInvalid;
    const unsigned short slotidx = UserSlot(useridx);
    SR14NetUserId userid;
    userid.slotidx = slotidx;
    userid.genidx = useridtoindex[slotidx].genidx;
    return userid;
}
inline unsigned short CR14NetGame::UserSlot() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? UserSlot((unsigned short)0) : (unsigned short)0xffff; }
inline float CR14NetGame::ServerPing() const { return serverping; }
inline unsigned __int64 CR14NetGame::EntrantSlot() const { return (!IsDedicated() && R14_NETGAME_FIRSTUSER) ? EntrantSlot((unsigned short)0) : (unsigned __int64)-1; }
inline SR14NetUserId CR14NetGame::UserId() const { return IsDedicated() ? SR14NetUserId::kInvalid : UserId((unsigned short)0); }
inline unsigned int CR14NetGame::IsLocalUser(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); return useridx < nlocalusers; }
inline unsigned int CR14NetGame::IsLocalUser(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? IsLocalUser(useridx) : 0;
}
inline unsigned int CR14NetGame::IsRemoteUser(unsigned short useridx) const { return !IsLocalUser(useridx); }
inline unsigned int CR14NetGame::IsRemoteUser(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? IsRemoteUser(useridx) : 0;
}
inline CR14Game &CR14NetGame::Game() { return game; }
inline const CR14Game &CR14NetGame::Game() const { return game; }
inline float CR14NetGame::PredictionOffset() const { return (float)localconnstats.predictionoffset * 1e-6f; }
inline unsigned __int64 CR14NetGame::FrameTimeStampMicroSeconds() const { return frametimestamp; }
inline void CR14NetGame::FreeMailboxRange(unsigned __int64 id, unsigned __int64 count) {
    if (mailboxids.MaxCount())
        mailboxids.FreeRange(id, count);
}
}}

#include "threading/cspinlocker.h"
#include "threading/cspinlockptr.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine { namespace NRadGame {
inline SPeer CR14NetGame::NextPeer(SPeer peer) const { return Broadcaster().NextPeer(peer); }
template <class T0>
void CR14NetGame::Broadcast(const T0 &msg, SPeer peer, unsigned __int64 dst) { Broadcast(msg, 0, 0, peer, dst); }
template <class T0>
void CR14NetGame::Broadcast(const T0 &msg, const void *buf, unsigned __int64 size, SPeer peer, unsigned __int64 dst) {
    if (peer == SPeer::kInvalidPeer)
        return;
    CSpinLocker lock_(bcastlock, 0, 1);
    if (peer == SPeer::kSelfAndAllPeers) {
        Broadcaster().Broadcast(msg, SPeer::kSelf, dst, 1.0f, kEmptySymbol);
        peer = SPeer::kAllPeers;
    }
    if (peer == SPeer::kAllPeers) {
        SPeer target;
        if (!IsServer()) {
            Broadcaster().Broadcast(msg, buf, size, Server(), dst, 1.0f, kEmptySymbol);
        } else if (IsDedicated()) {
            Broadcaster().Broadcast(msg, buf, size, SPeer::Mask(4), dst, 1.0f, kEmptySymbol);
        } else {
            for (SPeer p = NextPeer(SPeer::kSelf); p != SPeer::kInvalidPeer; p = NextPeer(p))
                Broadcaster().Broadcast(msg, buf, size, p, dst, 1.0f, kEmptySymbol);
        }
    } else {
        Broadcaster().Broadcast(msg, buf, size, peer, dst, 1.0f, kEmptySymbol);
    }
}
template <class T0>
void CR14NetGame::Broadcast(const T0 &msg, SPeer peer, SPeer excludepeer, unsigned __int64 dst) { Broadcast(msg, 0, 0, peer, excludepeer, dst); }
template <class T0>
void CR14NetGame::Broadcast(const T0 &msg, const void *data, unsigned __int64 size, SPeer peer, SPeer except, unsigned __int64 dst) {
    if (except != SPeer::kInvalidPeer) {
        if (peer == SPeer::kAllPeers) {
            for (SPeer p = NextPeer(SPeer::kSelf); p != SPeer::kInvalidPeer; p = NextPeer(p)) {
                if (p == except)
                    continue;
                Broadcast(msg, data, size, p, dst);
            }
        } else if (peer == SPeer::kSelfAndAllPeers) {
            for (SPeer p = NextPeer(SPeer::kInvalidPeer); p != SPeer::kInvalidPeer; p = NextPeer(p)) {
                if (p == except)
                    continue;
                Broadcast(msg, data, size, p, dst);
            }
        } else if (peer != except) {
            Broadcast(msg, data, size, peer, dst);
        }
    } else {
        Broadcast(msg, data, size, peer, dst);
    }
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/inspectutils.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetProgression::Inspect(I &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, maxlevel, RAD_INSPECT_NAME("maxlevel")));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, xpprogression, RAD_INSPECT_NAME("xpprogression")));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, levelicons, RAD_INSPECT_NAME("levelicons")));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, gamerewards, RAD_INSPECT_NAME("gamerewards")));
    return 0;
}
template <class I> int SR14NetScreenStatsConfig::Inspect(I &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, screens, RAD_INSPECT_NAME("screens")));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame { inline unsigned int CR14NetGame::Initialized() const { return flags.True(0x800); } }}

namespace NRadEngine {
inline void NRadGame::CR14NetGame::Unlisten(unsigned short id) {
    CSpinLocker locker(bcastlock, 0, 1);
    Broadcaster().Unlisten(id);
}
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::InVR() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? InVR((unsigned short)0) : 0; }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::IsDev(SR14NetUserId id) const { unsigned short user = UserIndex(id); return user != 0xffff ? IsDev(user) : 0; }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 CR14NetGame::Loadout(SR14NetUserId id) const { unsigned short user = UserIndex(id); return user != 0xffff ? Loadout(user) : kEmptySymbol; }
}}

namespace NRadEngine {
inline CFixedQueue<unsigned __int64,450>::CFixedQueue() : current(0), end(0), count(0), pad(0) {}
inline CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::CFixedQueue() : current(0), end(0), count(0), pad(0) {}
inline void CFixedQueue<unsigned __int64,450>::Enqueue(const unsigned __int64 &val) {
    RAD_ASSERT(Full() == false);
    data[end] = val;
    ++end;
    if (end == 450)
        end = 0;
    ++count;
}
inline unsigned int CFixedQueue<unsigned __int64,450>::Dequeue() {
    if (IsEmpty())
        return 0;
    ++current;
    if (current == 450)
        current = 0;
    --count;
    return 1;
}
inline unsigned __int64 CFixedQueue<unsigned __int64,450>::MaxSize() const { return 450; }
inline unsigned __int64 CFixedQueue<unsigned __int64,450>::Used() const { return count; }
inline unsigned int CFixedQueue<unsigned __int64,450>::Full() const { return count == 450; }
inline unsigned int CFixedQueue<unsigned __int64,450>::IsEmpty() const { return count == 0; }
inline unsigned int CFixedQueue<unsigned __int64,450>::GetFirstIndex() const { return current; }
inline CFixedQueue<unsigned short,14>::CFixedQueue() : current(0), end(0), count(0), pad(0) {}
inline void CFixedQueue<unsigned short,14>::Enqueue(const unsigned short &val) {
    RAD_ASSERT(Full() == false);
    data[end] = val;
    ++end;
    if (end == 14)
        end = 0;
    ++count;
}
inline unsigned int CFixedQueue<unsigned short,14>::Dequeue() {
    if (IsEmpty())
        return 0;
    ++current;
    if (current == 14)
        current = 0;
    --count;
    return 1;
}
inline unsigned __int64 CFixedQueue<unsigned short,14>::MaxSize() const { return 14; }
inline unsigned __int64 CFixedQueue<unsigned short,14>::Used() const { return count; }
inline unsigned int CFixedQueue<unsigned short,14>::Full() const { return count == 14; }
inline unsigned int CFixedQueue<unsigned short,14>::IsEmpty() const { return count == 0; }
inline unsigned int CFixedQueue<unsigned short,14>::GetFirstIndex() const { return current; }
inline unsigned short &CFixedQueue<unsigned short,14>::GetFirst() { return data[current]; }
inline CFixedQueue<unsigned short,15>::CFixedQueue() : current(0), end(0), count(0), pad(0) {}
inline void CFixedQueue<unsigned short,15>::Enqueue(const unsigned short &val) {
    RAD_ASSERT(Full() == false);
    data[end] = val;
    ++end;
    if (end == 15)
        end = 0;
    ++count;
}
inline unsigned int CFixedQueue<unsigned short,15>::Dequeue() {
    if (IsEmpty())
        return 0;
    ++current;
    if (current == 15)
        current = 0;
    --count;
    return 1;
}
inline unsigned __int64 CFixedQueue<unsigned short,15>::MaxSize() const { return 15; }
inline unsigned __int64 CFixedQueue<unsigned short,15>::Used() const { return count; }
inline unsigned int CFixedQueue<unsigned short,15>::Full() const { return count == 15; }
inline unsigned int CFixedQueue<unsigned short,15>::IsEmpty() const { return count == 0; }
inline unsigned int CFixedQueue<unsigned short,15>::GetFirstIndex() const { return current; }
inline unsigned short &CFixedQueue<unsigned short,15>::GetFirst() { return data[current]; }
inline void CFixedQueue<unsigned __int64,450>::Reset() { current = 0; end = 0; count = 0; }
inline void CFixedQueue<::NRadEngine::CPair<unsigned __int64,unsigned __int64>,450>::Reset() { current = 0; end = 0; count = 0; }
inline void CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::Enqueue(const CPair<unsigned __int64,unsigned __int64> &val) {
    RAD_ASSERT(Full() == false);
    data[end] = val;
    ++end;
    if (end == 450)
        end = 0;
    ++count;
}
inline unsigned int CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::Dequeue() {
    if (IsEmpty())
        return 0;
    ++current;
    if (current == 450)
        current = 0;
    --count;
    return 1;
}
inline unsigned __int64 CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::Used() const { return count; }
inline unsigned int CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::Full() const { return count == 450; }
inline unsigned int CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::IsEmpty() const { return count == 0; }
inline unsigned int CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::GetLastIndex() const { RAD_ASSERT(IsEmpty() == false); return end == 0 ? 449 : end - 1; }
inline CPair<unsigned __int64,unsigned __int64> &CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::GetFirst() { return data[current]; }
inline CPair<unsigned __int64,unsigned __int64> &CFixedQueue<CPair<unsigned __int64,unsigned __int64>,450>::GetLast() { return data[GetLastIndex()]; }
}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::DevFlow() const { return flags.True(4); }
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned short CR14NetGame::TeamId() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? TeamId((unsigned short)0) : (unsigned short)0xffff; }
}}

namespace NRadEngine { namespace NRadGame {
inline CNSISocial *CR14NetGame::Social() const { return social; }
inline unsigned int CR14NetGame::InGame() const { return state == eInGame; }
inline unsigned int CR14NetGame::LoggedIn() const { return state > eLoggingIn; }
inline unsigned short CR14NetGame::NumLocalUsers() const { return nlocalusers; }
inline const CJson &CR14NetGame::Config() const { return localcfg; }
inline unsigned short CR14NetGame::TeamSlot() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? TeamSlot((unsigned short)0) : (unsigned short)0xffff; }
inline unsigned short CR14NetGame::NumRemoteUsers() const { RAD_ASSERT(nlocalusers <= nusers); return nusers - nlocalusers; }
inline unsigned short CR14NetGame::NumBots() const { return NumLocalUsers() - 1; }
inline unsigned int CR14NetGame::IsCaptain(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); return users[useridx].iscaptain; }
inline SActorGUID CR14NetGame::UserActor() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? UserActor((unsigned short)0) : SActorGUID(kEmptySymbol, (unsigned short)0xffff); }
inline SActorGUID CR14NetGame::UserActor(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? UserActor(useridx) : SActorGUID(kEmptySymbol, (unsigned short)0xffff);
}
inline unsigned int CR14NetGame::IsGhost(unsigned short useridx) const { RAD_ASSERT(useridx < nusers); return users[useridx].isghost; }
inline SR14NetUser *CR14NetGame::User(SR14NetUserId id) {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? &users[useridx] : 0;
}
inline const char *CR14NetGame::UserName(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? UserName(useridx) : "[INVALID]";
}
}}

namespace NRadEngine { namespace NRadGame {
inline SPeer CR14NetGame::Peer(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? Peer(useridx) : SPeer::kInvalidPeer;
}
inline unsigned int CR14NetGame::IsPlayerUser(unsigned short useridx) const { return IsLocalUser(useridx) && useridx == 0; }
inline unsigned short CR14NetGame::LoadoutNumber(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? LoadoutNumber(useridx) : (unsigned short)0xffff;
}
inline unsigned int CR14NetGame::IsCaptain(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? IsCaptain(useridx) : 0;
}
inline unsigned int CR14NetGame::IsGhost(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? IsGhost(useridx) : 0;
}
inline unsigned int CR14NetGame::IsPlayerUser(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? IsPlayerUser(useridx) : 0;
}
inline unsigned int CR14NetGame::IsBot(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? IsBot(useridx) : 0;
}
inline unsigned int CR14NetGame::VoipEnabled(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? VoipEnabled(useridx) : 0;
}
inline unsigned short CR14NetGame::Ping(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? Ping(useridx) : 999;
}
}}

namespace NRadEngine { namespace NRadGame {
inline CDeferredMethodQueue &CR14NetGame::MethodQueue() { return methodqueue; }
inline unsigned int CR14NetGame::VoipChannelMask(SR14NetUserId id) const
{
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? VoipChannelMask(useridx) : 0;
}
inline void CR14NetGame::DeferredSetVoipChannelMask(unsigned int mask)
{
    CDeferredMethodQueue::SFunctor1<void, CR14NetGame, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::SetVoipChannelMask, mask);
}
inline void CR14NetGame::DeferredCancelFindMatch() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::CancelFindMatch); }
inline void CR14NetGame::DeferredProcessPostMatchStats() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::ProcessPostMatchStats); }
inline void CR14NetGame::DeferredLockLobby(unsigned int lock) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::LockLobby, lock); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::IsCaptain() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? IsCaptain((unsigned short)0) : 0; }
}}

inline unsigned __int64 NRadEngine::NRadGame::CR14NetGame::VoipProvider() const { return voipprovider; }

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::IsGhost() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? IsGhost((unsigned short)0) : 0; }
}}
namespace NRadEngine {
inline unsigned int CFixedQueue<unsigned __int64,450>::GetNextIndex(unsigned int curridx) const {
    RAD_ASSERT(curridx < 450);
    if (++curridx == 450)
        curridx = 0;
    if (curridx == end)
        return 0xffffffff;
    else
        return curridx;
}
inline unsigned __int64 &CFixedQueue<unsigned __int64,450>::GetEntry(unsigned int i) { RAD_ASSERT(i < 450); return data[i]; }
inline const unsigned __int64 &CFixedQueue<unsigned __int64,450>::GetEntry(unsigned int i) const { RAD_ASSERT(i < 450); return data[i]; }
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::VoipEnabled() const { return !IsDedicated() && R14_NETGAME_FIRSTUSER ? VoipEnabled((unsigned short)0) : 0; }
inline void CR14NetGame::UnlistenAll(void *object) {
    CSpinLocker lock_(bcastlock, 0, 1);
    Broadcaster().UnlistenAll(object);
}
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
inline void CR14NetGame::DeferredPartyKick(unsigned int idx) {
    CDeferredMethodQueue::SFunctor1<void,CR14NetGame,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PartyKick, idx);
}
}
}

#include "engine/libs/os/utilities/sysusers_defines.h"
namespace NRadEngine {
namespace NRadGame {
inline CFuture<unsigned __int64> CR14NetGame::DeferredFetchProfile(UserAccountID account) {
    return CDeferredMethodQueue::SFunctor1<unsigned __int64,CR14NetGame,UserAccountID>::QueueMethod(__MethodQueue(), this, &CR14NetGame::FetchProfile, account);
}
}
}

namespace NRadEngine {
namespace NRadGame {
inline void CR14NetGame::DeferredSetVoipEnabled(unsigned __int64 userdata, unsigned int value) {
    CDeferredMethodQueue::SFunctor2<void,CR14NetGame,unsigned __int64,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::SetVoipEnabled, userdata, value);
}
}
}

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
namespace NRadGame {
inline void CR14NetGame::DeferredApplyUISwatch(CComponentHandle<CCanvasUICS> comp, CSymbol64 element, CSymbol64 category, unsigned __int64 idx) {
    CDeferredMethodQueue::SFunctor4<void,CR14NetGame,CComponentHandle<CCanvasUICS>,CSymbol64,CSymbol64,unsigned __int64>::QueueMethod(__MethodQueue(), this, &CR14NetGame::ApplyUISwatch, comp, element, category, idx);
}
}
}

#include "game/r14net/r14netgame/sr14netmatchsettings.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredCreateMatch(SR14NetMatchSettings settings)
{
    CDeferredMethodQueue::SFunctor1<void,CR14NetGame,SR14NetMatchSettings>::QueueMethod(__MethodQueue(), this, &CR14NetGame::CreateMatch, settings);
}
} }

namespace NRadEngine { namespace NRadGame {
inline const SR14NetPlayerInfo *CR14NetGame::NetPlayerInfo(const SR14NetUserId &id) const {
    const unsigned short useridx = UserIndex(id);
    return useridx != 0xffff ? &playerinfo[useridx] : 0;
}
} }

namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredFindMatch(SR14NetMatchSettings settings) {
    CDeferredMethodQueue::SFunctor1<void, CR14NetGame, SR14NetMatchSettings>::QueueMethod(__MethodQueue(), this, &CR14NetGame::FindMatch, settings);
}
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredPartyLeave() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PartyLeave); }
inline void CR14NetGame::DeferredApplyMPSettings() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::ApplyMPSettings); }
inline void CR14NetGame::DeferredRefreshLocalPlayerProfile() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::RefreshLocalPlayerProfile); }
inline void CR14NetGame::DeferredSaveLoadout() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::SaveLoadout); }
inline void CR14NetGame::DeferredRemoveNewlyUnlockedItem(CSymbol64 name) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14NetGame::RemoveNewlyUnlockedItem, name); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::IsBot(unsigned short useridx) const {
    if (IsLocalUser(useridx)) {
        if (useridx != 0)
            return 1;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14NetGame::AllocMailboxRange(unsigned __int64 count) {
    RAD_ASSERT(count <= mailboxids.LargestFreeCount());
    unsigned __int64 first = (unsigned __int64)-1;
    if (!mailboxids.AllocRange(first, count)) {
    }
    return first;
}
}}

namespace NRadEngine { namespace NRadGame {
template <class T0> int SR14NetScreenStats::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, gamemode, "gamemode"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, stats, "stats"));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14NetGame::InputState(unsigned short useridx) const { return users[useridx].inputstate; }
inline unsigned int CR14NetGame::InputState(SR14NetUserId id) const {
    const unsigned short useridx = UserIndex(id);
    return (useridx != 0xffff) ? InputState(useridx) : 0;
}
inline const SR14NetGameInfo &CR14NetGame::NetGameInfo() const { return gameinfo; }
inline const SR14NetUserInfo *CR14NetGame::NetUserInfo(const SR14NetUserId &id) const {
    unsigned short netuseridx = UserIndex(id);
    return (netuseridx != 0xffff) ? &userinfo[netuseridx] : 0;
}
inline const CFixedStringT<128> &CR14NetGame::ServiceStatus() const { return servicestatus; }
inline unsigned short CR14NetGame::TeamCount(unsigned short teamid) const { return nteammembers[teamid]; }
inline void CR14NetGame::DeferredResetPlayerData() { CDeferredMethodQueue::SFunctor0<void, CR14NetGame>::QueueMethod(__MethodQueue(), this, &CR14NetGame::ResetPlayerData); }
}}

namespace NRadEngine {
template <class T0, class T1> unsigned short NRadGame::CR14NetGame::Listen(T1 *object, void (T1::*callback)(const SMsg<T0> &)) {
    CSpinLocker locker(bcastlock, 0, 1);
    return Broadcaster().Listen(object, callback);
}
}

inline unsigned __int64 NRadEngine::NRadGame::CR14NetGame::NSProvider() const { return nsprovider; }

namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredPartyPassOwnership(unsigned int a1) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PartyPassOwnership, a1); }
inline void CR14NetGame::DeferredPartySendInvite(unsigned int a1) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PartySendInvite, a1); }
inline void CR14NetGame::DeferredPartyAcceptInvite(unsigned int a1) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PartyAcceptInvite, a1); }
inline void CR14NetGame::DeferredPartyDismissInvite(unsigned int a1) { CDeferredMethodQueue::SFunctor1<void, CR14NetGame, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PartyDismissInvite, a1); }
inline void CR14NetGame::DeferredApplyLoadoutToActor(unsigned short a1, CSymbol64 a2, SActor a3) { CDeferredMethodQueue::SFunctor3<void, CR14NetGame, unsigned short, CSymbol64, SActor>::QueueMethod(__MethodQueue(), this, &CR14NetGame::ApplyLoadoutToActor, a1, a2, a3); }
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredGhostPlayer(SR14NetUserId a1, unsigned int a2) { CDeferredMethodQueue::SFunctor2<void, CR14NetGame, SR14NetUserId, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::GhostPlayer, a1, a2); }
inline void CR14NetGame::DeferredApplyItem(CSymbol64 a1, CSymbol64 a2, SActor a3, unsigned int a4) { CDeferredMethodQueue::SFunctor4<void, CR14NetGame, CSymbol64, CSymbol64, SActor, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14NetGame::ApplyItem, a1, a2, a3, a4); }
inline void CR14NetGame::DeferredEquipItem(CSymbol64 a1, CSymbol64 a2, CSymbol64 a3) { CDeferredMethodQueue::SFunctor3<void, CR14NetGame, CSymbol64, CSymbol64, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14NetGame::EquipItem, a1, a2, a3); }
inline void CR14NetGame::DeferredPlayEmote(SR14NetUserId a1, CSymbol64 a2) { CDeferredMethodQueue::SFunctor2<void, CR14NetGame, SR14NetUserId, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14NetGame::PlayEmote, a1, a2); }
inline void CR14NetGame::DeferredClearUISwatch(CComponentHandle<CCanvasUICS> a1, CSymbol64 a2) { CDeferredMethodQueue::SFunctor2<void, CR14NetGame, CComponentHandle<CCanvasUICS>, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14NetGame::ClearUISwatch, a1, a2); }
}}
