#pragma once

#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/cheaparray.h"
#include "engine/libs/containers/cpool.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/json/json.h"
#include "engine/libs/netservice/nslobbyevents.h"
#include "engine/libs/netservice/nslobbyevents_internal.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { class CNSIServerLib; }
namespace NRadEngine { template <class T0, __int64 N1> class CTempTable; }
namespace NRadEngine { struct SPingResult; }
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { struct SNSLobbyRegistrationSuccess; }
namespace NRadEngine { struct SNSLobbyRegistrationFailure; }
namespace NRadEngine { struct SNSLobbyStartSessionv2; }
namespace NRadEngine { struct SBroadcasterConnectEvent; }
namespace NRadEngine { struct SBroadcasterDisconnectEvent; }
namespace NRadEngine { struct SNSLobbyJoinRequestv3; }
namespace NRadEngine { struct SNSLobbyAddEntrantRequestv3; }
namespace NRadEngine { struct SNSLobbySessionSuccessv3; }
namespace NRadEngine { struct SNSLobbyAcceptPlayersSuccessv2; }
namespace NRadEngine { struct SNSLobbyAcceptPlayersFailurev2; }
namespace NRadEngine { struct SNSLobbyEntrantSlotChangeDone; }
namespace NRadEngine { struct SNSLobbySmiteEntrant; }
namespace NRadEngine { struct SNSLobbyChatEntry; }
namespace NRadEngine { struct SNSLobbyVoiceEntry; }
namespace NRadEngine { struct SBroadcasterConnectFailedEvent; }
namespace NRadEngine { struct SNSLobbyJoinSetup; }
namespace NRadEngine { struct SNSLobbyJoinAcceptedv2; }
namespace NRadEngine { struct SNSLobbyJoinRejectedInternal; }
namespace NRadEngine { struct SNSLobbyAddEntrantAcceptedv2; }
namespace NRadEngine { struct SNSLobbyAddEntrantRejectedv2; }
namespace NRadEngine { struct SNSLobbyEntrantSlotChanged; }
namespace NRadEngine { struct SNSLobbyUpdatePings; }
namespace NRadEngine { template <class T0> struct STcpMsg; }
namespace NRadEngine { struct SNSLobbyDirectoryv2; }
namespace NRadEngine { struct SNSLobbyPingRequestv3; }
namespace NRadEngine { struct SNSLobbySessionFailurev2; }
namespace NRadEngine { struct SNSLobbyPlayerSessionsSuccessv3; }
namespace NRadEngine { struct SNSLobbyPlayerSessionsFailurev3; }
namespace NRadEngine { struct SNSLobbyPassOwnership; }
namespace NRadEngine { struct SNSLobbyLockEntrants; }
namespace NRadEngine { struct SNSLobbyUnlockEntrants; }
namespace NRadEngine { struct SNSLobbyOwnerState; }
namespace NRadEngine { struct SNSLobbyEntrantStatev2; }
namespace NRadEngine { struct SNSLobbyEntrantRemoved; }
namespace NRadEngine { class CNSLobby; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { enum ENSLobbyType : unsigned char; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { class CNSUser; }
namespace NRadEngine { struct SNSProviderID; }
namespace NRadEngine { struct UserAccountID; }
namespace NRadEngine {
class CNSLobby {
public:
    enum EHostConfigFlags { eOfflineMode = 1, eHostIsOwner = 2 };
    enum EJoinState : unsigned __int64 { eNotJoined = 0, eJoinPending = 1, eAddPending = 2, eEtrStatePending = 3, eAccepted = 4 };
protected:
    static const char * JoinStateString(::NRadEngine::CNSLobby::EJoinState);
public:
    struct SNetworkJson {
    public:
        ::NRadEngine::CJson json;
        unsigned int owned;
        unsigned int dirty;
        SNetworkJson();
        void Reset();
    };
    enum ESettingsType : unsigned __int64 { eInvalid = 0, eInt = 1, eReal = 2, eBoolean = 3, eString = 4 };
    struct SSettingsEntry {
    public:
        ::NRadEngine::CNSLobby::ESettingsType type;
        union {
            __int64 intvalue;
            float realvalue;
            unsigned int booleanvalue;
            unsigned __int64 stringidx;
        };
        SSettingsEntry();
        SSettingsEntry(const ::NRadEngine::CNSLobby::SSettingsEntry &);
        ::NRadEngine::CNSLobby::SSettingsEntry & operator=(const ::NRadEngine::CNSLobby::SSettingsEntry &);
    };
    struct SEtrData {
    public:
        ::NRadEngine::SNSUserID userid;
        ::NRadEngine::CSymbol64 platformid;
        ::NRadEngine::CFixedStringT<36> uniquename;
        ::NRadEngine::CFixedStringT<36> displayname;
        ::NRadEngine::CFixedStringT<36> sfwdisplayname;
        int censorhandle;
        unsigned short owned : 1;
        unsigned short dirty : 1;
        unsigned short crossplayenabled : 1;
        unsigned short unused : 13;
        unsigned short ping;
        unsigned short genidx;
        unsigned short teamidx;
        ::NRadEngine::CJson json;
        SEtrData();
        ::NRadEngine::CNSLobby::SEtrData & operator=(::NRadEngine::CNSLobby::SEtrData &&);
        void Reset();
    };
    struct SNetworkJson;
    struct SEtrConn {
    public:
        ::NRadEngine::SPeer peer;
        ::NRadEngine::SUuid loginid;
        ::NRadEngine::SUuid plrsessionid;
        ::NRadEngine::CNSLobby::EJoinState joinstate;
        unsigned int movepending;
        float timeout;
        SEtrConn();
        ::NRadEngine::CNSLobby::SEtrConn & operator=(::NRadEngine::CNSLobby::SEtrConn &&);
        void Reset();
    };
    struct SPendConn {
    public:
        float timeout;
        SPendConn();
    };
    struct SPingRequest {
    public:
        unsigned __int64 pendingintpingid;
        unsigned __int64 pendingextpingid;
        ::NRadEngine::CSysNet::TIpv4Addr intipaddr;
        ::NRadEngine::CSysNet::TIpv4Addr extipaddr;
        unsigned short remaining;
        unsigned short resultcount;
        unsigned int avgpingms;
    };
    ::NRadEngine::CBroadcaster & broadcaster;
    ::NRadEngine::CTable<::NRadEngine::CNSLobby::SPingRequest> pingrequests;
    unsigned int pingtimeout;
    ::NRadEngine::SPad<4> pingpad;
    unsigned __int64 svrlibmod;
    ::NRadEngine::CNSIServerLib * svrlib;
    ::NRadEngine::CDelegate<int,::NRadEngine::CTempTable<unsigned __int64,0>&> acceptslotsfn;
    ::NRadEngine::CFlagsT<unsigned __int64,1> hostconfig;
    ::NRadEngine::CHashTable<::NRadEngine::CNSLobby::SPendConn,unsigned __int64,&NRadEngine::CastHashKey<unsigned __int64>> pendconn;
    ::NRadEngine::CHeapArray<::NRadEngine::CNSLobby::SEtrConn,1> etrconn;
    float updpingt;
    unsigned int registerpending;
    unsigned __int64 maxentrants;
    ::NRadEngine::SPeer hstpeer;
    ::NRadEngine::SPeer inthstpeer;
    ::NRadEngine::CPool<::NRadEngine::SNSLobbyLocalEntrantv2,0,0> localentrants;
    ::NRadEngine::CSymbol64 localplatformid;
    unsigned int localcrossplayenabled;
    unsigned int joinpending;
    unsigned int hosting;
    ::NRadEngine::SUuid gamesessionid;
    unsigned int entrantslocked;
    unsigned __int64 ownerslot;
    unsigned int ownerchanged;
    ::NRadEngine::SPad<4> pad2;
    ::NRadEngine::CTable<unsigned char> unreliabledata;
    ::NRadEngine::CHashTable<::NRadEngine::CNSLobby::SSettingsEntry,unsigned __int64,&NRadEngine::CastHashKey<unsigned __int64>> settings;
    ::NRadEngine::CStringTable settingsstrings;
    ::NRadEngine::CNSLobby::SNetworkJson onrdata;
    ::NRadEngine::CHeapArray<::NRadEngine::CNSLobby::SEtrData,1> etrdata;
    ::NRadEngine::CTable<unsigned short> hostcb;
    ::NRadEngine::CTable<unsigned short> clientcb;
    ::NRadEngine::CTable<unsigned short> commoncb;
protected:
    void RegisterHostCallbacks();
    void UnregisterHostCallbacks();
    void RegisterClientCallbacks();
    void UnregisterClientCallbacks();
    void RegisterCommonCallbacks();
    void UnregisterCommonCallbacks();
    void RegisterMatchmakerCallbacks();
    void UnregisterMatchmakerCallbacks();
    void SendMatchmakerPingResponse();
    void CheckServerPingsComplete();
    void ServerPingResultCB(const ::NRadEngine::SPingResult &);
    unsigned int PeerIsEntrant(::NRadEngine::SPeer) const;
    void RemovePeer(::NRadEngine::SPeer, ::NRadEngine::ENSPlayerSessionError);
    void RemoveEntrant(unsigned __int64, ::NRadEngine::ENSPlayerSessionError);
    void SendOwnerState(::NRadEngine::SPeer, unsigned int);
    void SendEntrantState(unsigned __int64, ::NRadEngine::SPeer, unsigned int);
    void BatchOwnerState();
    void BatchEntrantState(unsigned __int64);
    void RegistrationSuccessCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRegistrationSuccess> &);
    void RegistrationFailureCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRegistrationFailure> &);
    void StartSessionCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyStartSessionv2> &);
    void ConnectionCBHost(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterConnectEvent> &);
    void DisconnectionCBHost(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterDisconnectEvent> &);
    void JoinRequestCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinRequestv3> &);
    void AddEntrantRequestCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyAddEntrantRequestv3> &);
    void ExpectPlayerConnectionCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionSuccessv3> &);
    void AcceptPlayersSuccessCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyAcceptPlayersSuccessv2> &);
    void AcceptPlayersFailureCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyAcceptPlayersFailurev2> &);
    void EntrantSlotChangeDoneCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyEntrantSlotChangeDone> &);
    void SmiteEntrantCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySmiteEntrant> &);
    void ChatEntryCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyChatEntry> &);
    void VoiceEntryCBHost(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyVoiceEntry> &);
    void ConnectionCBClient(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterConnectEvent> &);
    void ConnectFailedCBClient(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterConnectFailedEvent> &);
    void DisconnectionCBClient(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterDisconnectEvent> &);
    void JoinSetupCBClient(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinSetup> &);
    void JoinAcceptedCBClient(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinAcceptedv2> &);
    void JoinRejectedCBClient(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinRejectedInternal> &);
    void AddEntrantAcceptedCBClient(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyAddEntrantAcceptedv2> &);
    void AddEntrantRejectedCBClient(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyAddEntrantRejectedv2> &);
    void EntrantSlotChangedCBClient(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyEntrantSlotChanged> &);
    void UpdatePingsCBClient(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyUpdatePings> &);
    void DirectoryCBClient(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLobbyDirectoryv2> &);
    void PingRequestCBClient(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLobbyPingRequestv3> &);
    void SessionSuccessCBClient(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLobbySessionSuccessv3> &);
    void SessionFailureCBClient(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLobbySessionFailurev2> &);
    void PlayerSessionsSuccessCBClient(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLobbyPlayerSessionsSuccessv3> &);
    void PlayerSessionsFailureCBClient(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLobbyPlayerSessionsFailurev3> &);
    void PassOwnershipCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyPassOwnership> &);
    void LockEntrantsCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyLockEntrants> &);
    void UnlockEntrantsCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyUnlockEntrants> &);
    void OwnerStateCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyOwnerState> &);
    void EntrantStateCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyEntrantStatev2> &);
    void EntrantRemovedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyEntrantRemoved> &);
public:
    CNSLobby(::NRadEngine::CBroadcaster &);
    CNSLobby(const ::NRadEngine::CNSLobby &);
    CNSLobby(::NRadEngine::CNSLobby &&);
    ~CNSLobby();
    ::NRadEngine::CNSLobby & operator=(const ::NRadEngine::CNSLobby &);
    ::NRadEngine::CNSLobby & operator=(::NRadEngine::CNSLobby &&);
    void Update(float);
    int LoadServerSupport(const char *);
    unsigned int ServerSupportEnabled() const;
    void RequestRegistration(::NRadEngine::CSymbol64, unsigned __int64, const char *, unsigned __int64, const ::NRadEngine::CJson &, const ::NRadEngine::CDelegate<int,::NRadEngine::CTempTable<unsigned __int64,0>&> &, ::NRadEngine::CFlagsT<unsigned __int64,1>);
    void Unregister();
    int ConnectMatchmaker(::NRadEngine::CUriContainer &);
    unsigned int MatchmakerHasConnection() const;
    void DisconnectMatchmaker();
    void RequestSearchSessions(unsigned __int64, const char *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int);
    void RequestCreateSession(unsigned __int64, unsigned __int64, const char *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, ::NRadEngine::ENSLobbyType, unsigned int, const ::NRadEngine::CJson &);
    void RequestCreateSession(unsigned __int64, const char *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, ::NRadEngine::ENSLobbyType, unsigned int, const ::NRadEngine::CJson &);
    void RequestCreateSession(::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort, unsigned __int64, const char *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, ::NRadEngine::ENSLobbyType, unsigned int, const ::NRadEngine::CJson &);
    void RequestFindSession(unsigned __int64, const char *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, unsigned int, const ::NRadEngine::CJson &);
    void RequestJoinSession(const ::NRadEngine::SUuid &, unsigned __int64, const char *, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, unsigned int);
    void RequestJoinSession(::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort, unsigned __int64, const char *, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, unsigned int);
    void CancelPendingSession();
    void CancelFindingSession();
    void RequestJoin(const ::NRadEngine::SNSLobbySessionSuccessv3 &, const void *, ::NRadEngine::CSymbol64, const ::NRadEngine::SUuid *, const ::NRadEngine::SNSUserID *, unsigned __int64, unsigned int);
    void CreateAndJoinOfflineSession(const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CJson &);
    void EndSession();
    ::NRadEngine::SPeer OwnerPeer() const;
    unsigned __int64 EntrantMax() const;
    unsigned __int64 EntrantLimit() const;
    ::NRadEngine::SPeer EntrantPeer(unsigned __int64) const;
    const ::NRadEngine::SUuid & EntrantLoginId(unsigned __int64) const;
    const ::NRadEngine::SUuid & EntrantPlayerSessionId(unsigned __int64) const;
    unsigned __int64 OccupiedSlots() const;
    unsigned int SlotAvailable(unsigned __int64) const;
    void SetEntrantSlot(unsigned __int64, unsigned __int64);
    void LockEntrants();
    void UnlockEntrants();
    void RequestAddPlayer(const ::NRadEngine::CNSUser &);
    void RequestAddBot();
    void LeaveSession();
    void SendChatMessage(unsigned __int64, const char *);
    void SendVoiceMessage(unsigned int, const char *, unsigned __int64, int);
    void PassOwnership(unsigned __int64);
    void SmiteEntrant(unsigned __int64);
    unsigned int InSession() const;
    const ::NRadEngine::SUuid & LobbyId() const;
    unsigned int CreatePending() const;
    unsigned int JoinPending() const;
    ::NRadEngine::SPeer HostPeer() const;
    unsigned __int64 Owner() const;
    unsigned int Hosted() const;
    unsigned int Owned() const;
    unsigned int EntrantsLocked() const;
    unsigned __int64 EntrantSlots() const;
    unsigned __int64 EntrantCount() const;
    unsigned int ValidEntrant(unsigned __int64) const;
    unsigned int InvalidEntrant(unsigned __int64) const;
    unsigned int LocalEntrant(unsigned __int64) const;
    ::NRadEngine::SNSUserID EntrantUserID(unsigned __int64) const;
    ::NRadEngine::SNSProviderID EntrantProviderID(unsigned __int64) const;
    ::NRadEngine::UserAccountID EntrantAccountID(unsigned __int64) const;
    ::NRadEngine::CSymbol64 EntrantPlatformID(unsigned __int64) const;
    const char * EntrantUniqueName(unsigned __int64) const;
    const char * EntrantDisplayName(unsigned __int64, unsigned int) const;
    unsigned int EntrantCrossplayEnabled(unsigned __int64) const;
    unsigned short EntrantPing(unsigned __int64) const;
    unsigned __int64 EntrantSlot(::NRadEngine::SNSUserID) const;
    unsigned short EntrantTeamIdx(unsigned __int64) const;
    unsigned short EntrantGenIdx(unsigned __int64) const;
    ::NRadEngine::CSymbol64 SettingsSymbol(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 SettingsSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    __int64 SettingsInt(::NRadEngine::CSymbol64) const;
    __int64 SettingsInt(::NRadEngine::CSymbol64, __int64) const;
    float SettingsReal(::NRadEngine::CSymbol64) const;
    float SettingsReal(::NRadEngine::CSymbol64, float) const;
    unsigned int SettingsBoolean(::NRadEngine::CSymbol64) const;
    unsigned int SettingsBoolean(::NRadEngine::CSymbol64, unsigned int) const;
    const char * SettingsString(::NRadEngine::CSymbol64) const;
    unsigned __int64 SettingsCount() const;
    unsigned __int64 SettingsNext(unsigned __int64) const;
    ::NRadEngine::CSymbol64 SettingsKeyAtIndex(unsigned __int64) const;
    ::NRadEngine::CFixedStringT<32> SettingsValueAtIndex(unsigned __int64) const;
    unsigned __int64 GetUnreliableHostData(const char * &) const;
    const ::NRadEngine::CJson & OwnerData() const;
    ::NRadEngine::CSymbol64 OwnerSymbol(const char *, ::NRadEngine::CSymbol64) const;
    const char * OwnerString(const char *, const char *) const;
    int OwnerInt(const char *, int) const;
    float OwnerReal(const char *, float) const;
    unsigned int OwnerBoolean(const char *, unsigned int) const;
    const ::NRadEngine::CJson & EntrantData(unsigned __int64) const;
    ::NRadEngine::CSymbol64 EntrantSymbol(unsigned __int64, const char *, ::NRadEngine::CSymbol64) const;
    const char * EntrantString(unsigned __int64, const char *, const char *) const;
    int EntrantInt(unsigned __int64, const char *, int) const;
    float EntrantReal(unsigned __int64, const char *, float) const;
    unsigned int EntrantBoolean(unsigned __int64, const char *, unsigned int) const;
    void SetUnreliableHostData(const char *, unsigned __int64);
    void SetOwnerSymbol(const char *, ::NRadEngine::CSymbol64);
    void SetOwnerString(const char *, const char *);
    void SetOwnerInt(const char *, int);
    void SetOwnerReal(const char *, float);
    void SetOwnerBoolean(const char *, unsigned int);
    void SetEntrantSymbol(unsigned __int64, const char *, ::NRadEngine::CSymbol64);
    void SetEntrantString(unsigned __int64, const char *, const char *);
    void SetEntrantInt(unsigned __int64, const char *, int);
    void SetEntrantReal(unsigned __int64, const char *, float);
    void SetEntrantBoolean(unsigned __int64, const char *, unsigned int);
    void SetEntrantDisplayName(unsigned __int64, const char *);
    void SetEntrantData(unsigned __int64, const ::NRadEngine::CJson &, const char *, const char *);
    void SetEntrantData(unsigned __int64, const ::NRadEngine::CJson &, const char *);
    void AccumulateEntrantInt(unsigned __int64, const char *);
};
}
static_assert(sizeof(::NRadEngine::CNSLobby) == 1008, "sizeof NRadEngine::CNSLobby");
static_assert(offsetof(::NRadEngine::CNSLobby, pingrequests) == 8, "offsetof NRadEngine::CNSLobby::pingrequests");
static_assert(offsetof(::NRadEngine::CNSLobby, pingtimeout) == 64, "offsetof NRadEngine::CNSLobby::pingtimeout");
static_assert(offsetof(::NRadEngine::CNSLobby, pingpad) == 68, "offsetof NRadEngine::CNSLobby::pingpad");
static_assert(offsetof(::NRadEngine::CNSLobby, svrlibmod) == 72, "offsetof NRadEngine::CNSLobby::svrlibmod");
static_assert(offsetof(::NRadEngine::CNSLobby, svrlib) == 80, "offsetof NRadEngine::CNSLobby::svrlib");
static_assert(offsetof(::NRadEngine::CNSLobby, acceptslotsfn) == 88, "offsetof NRadEngine::CNSLobby::acceptslotsfn");
static_assert(offsetof(::NRadEngine::CNSLobby, hostconfig) == 120, "offsetof NRadEngine::CNSLobby::hostconfig");
static_assert(offsetof(::NRadEngine::CNSLobby, pendconn) == 128, "offsetof NRadEngine::CNSLobby::pendconn");
static_assert(offsetof(::NRadEngine::CNSLobby, etrconn) == 256, "offsetof NRadEngine::CNSLobby::etrconn");
static_assert(offsetof(::NRadEngine::CNSLobby, updpingt) == 280, "offsetof NRadEngine::CNSLobby::updpingt");
static_assert(offsetof(::NRadEngine::CNSLobby, registerpending) == 284, "offsetof NRadEngine::CNSLobby::registerpending");
static_assert(offsetof(::NRadEngine::CNSLobby, maxentrants) == 288, "offsetof NRadEngine::CNSLobby::maxentrants");
static_assert(offsetof(::NRadEngine::CNSLobby, hstpeer) == 296, "offsetof NRadEngine::CNSLobby::hstpeer");
static_assert(offsetof(::NRadEngine::CNSLobby, inthstpeer) == 304, "offsetof NRadEngine::CNSLobby::inthstpeer");
static_assert(offsetof(::NRadEngine::CNSLobby, localentrants) == 312, "offsetof NRadEngine::CNSLobby::localentrants");
static_assert(offsetof(::NRadEngine::CNSLobby, localplatformid) == 432, "offsetof NRadEngine::CNSLobby::localplatformid");
static_assert(offsetof(::NRadEngine::CNSLobby, localcrossplayenabled) == 440, "offsetof NRadEngine::CNSLobby::localcrossplayenabled");
static_assert(offsetof(::NRadEngine::CNSLobby, joinpending) == 444, "offsetof NRadEngine::CNSLobby::joinpending");
static_assert(offsetof(::NRadEngine::CNSLobby, hosting) == 448, "offsetof NRadEngine::CNSLobby::hosting");
static_assert(offsetof(::NRadEngine::CNSLobby, gamesessionid) == 452, "offsetof NRadEngine::CNSLobby::gamesessionid");
static_assert(offsetof(::NRadEngine::CNSLobby, entrantslocked) == 468, "offsetof NRadEngine::CNSLobby::entrantslocked");
static_assert(offsetof(::NRadEngine::CNSLobby, ownerslot) == 472, "offsetof NRadEngine::CNSLobby::ownerslot");
static_assert(offsetof(::NRadEngine::CNSLobby, ownerchanged) == 480, "offsetof NRadEngine::CNSLobby::ownerchanged");
static_assert(offsetof(::NRadEngine::CNSLobby, pad2) == 484, "offsetof NRadEngine::CNSLobby::pad2");
static_assert(offsetof(::NRadEngine::CNSLobby, unreliabledata) == 488, "offsetof NRadEngine::CNSLobby::unreliabledata");
static_assert(offsetof(::NRadEngine::CNSLobby, settings) == 544, "offsetof NRadEngine::CNSLobby::settings");
static_assert(offsetof(::NRadEngine::CNSLobby, settingsstrings) == 672, "offsetof NRadEngine::CNSLobby::settingsstrings");
static_assert(offsetof(::NRadEngine::CNSLobby, onrdata) == 792, "offsetof NRadEngine::CNSLobby::onrdata");
static_assert(offsetof(::NRadEngine::CNSLobby, etrdata) == 816, "offsetof NRadEngine::CNSLobby::etrdata");
static_assert(offsetof(::NRadEngine::CNSLobby, hostcb) == 840, "offsetof NRadEngine::CNSLobby::hostcb");
static_assert(offsetof(::NRadEngine::CNSLobby, clientcb) == 896, "offsetof NRadEngine::CNSLobby::clientcb");
static_assert(offsetof(::NRadEngine::CNSLobby, commoncb) == 952, "offsetof NRadEngine::CNSLobby::commoncb");
static_assert(sizeof(::NRadEngine::CNSLobby::SNetworkJson) == 24, "sizeof NRadEngine::CNSLobby::SNetworkJson");
static_assert(offsetof(::NRadEngine::CNSLobby::SNetworkJson, json) == 0, "offsetof NRadEngine::CNSLobby::SNetworkJson::json");
static_assert(offsetof(::NRadEngine::CNSLobby::SNetworkJson, owned) == 16, "offsetof NRadEngine::CNSLobby::SNetworkJson::owned");
static_assert(offsetof(::NRadEngine::CNSLobby::SNetworkJson, dirty) == 20, "offsetof NRadEngine::CNSLobby::SNetworkJson::dirty");
static_assert(sizeof(::NRadEngine::CNSLobby::SPingRequest) == 32, "sizeof NRadEngine::CNSLobby::SPingRequest");
static_assert(offsetof(::NRadEngine::CNSLobby::SPingRequest, pendingintpingid) == 0, "offsetof NRadEngine::CNSLobby::SPingRequest::pendingintpingid");
static_assert(offsetof(::NRadEngine::CNSLobby::SPingRequest, pendingextpingid) == 8, "offsetof NRadEngine::CNSLobby::SPingRequest::pendingextpingid");
static_assert(offsetof(::NRadEngine::CNSLobby::SPingRequest, intipaddr) == 16, "offsetof NRadEngine::CNSLobby::SPingRequest::intipaddr");
static_assert(offsetof(::NRadEngine::CNSLobby::SPingRequest, extipaddr) == 20, "offsetof NRadEngine::CNSLobby::SPingRequest::extipaddr");
static_assert(offsetof(::NRadEngine::CNSLobby::SPingRequest, remaining) == 24, "offsetof NRadEngine::CNSLobby::SPingRequest::remaining");
static_assert(offsetof(::NRadEngine::CNSLobby::SPingRequest, resultcount) == 26, "offsetof NRadEngine::CNSLobby::SPingRequest::resultcount");
static_assert(offsetof(::NRadEngine::CNSLobby::SPingRequest, avgpingms) == 28, "offsetof NRadEngine::CNSLobby::SPingRequest::avgpingms");
static_assert(sizeof(::NRadEngine::CNSLobby::SPendConn) == 4, "sizeof NRadEngine::CNSLobby::SPendConn");
static_assert(offsetof(::NRadEngine::CNSLobby::SPendConn, timeout) == 0, "offsetof NRadEngine::CNSLobby::SPendConn::timeout");
static_assert(sizeof(::NRadEngine::CNSLobby::SEtrConn) == 56, "sizeof NRadEngine::CNSLobby::SEtrConn");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrConn, peer) == 0, "offsetof NRadEngine::CNSLobby::SEtrConn::peer");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrConn, loginid) == 8, "offsetof NRadEngine::CNSLobby::SEtrConn::loginid");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrConn, plrsessionid) == 24, "offsetof NRadEngine::CNSLobby::SEtrConn::plrsessionid");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrConn, joinstate) == 40, "offsetof NRadEngine::CNSLobby::SEtrConn::joinstate");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrConn, movepending) == 48, "offsetof NRadEngine::CNSLobby::SEtrConn::movepending");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrConn, timeout) == 52, "offsetof NRadEngine::CNSLobby::SEtrConn::timeout");
static_assert(sizeof(::NRadEngine::CNSLobby::SEtrData) == 160, "sizeof NRadEngine::CNSLobby::SEtrData");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, userid) == 0, "offsetof NRadEngine::CNSLobby::SEtrData::userid");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, platformid) == 16, "offsetof NRadEngine::CNSLobby::SEtrData::platformid");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, uniquename) == 24, "offsetof NRadEngine::CNSLobby::SEtrData::uniquename");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, displayname) == 60, "offsetof NRadEngine::CNSLobby::SEtrData::displayname");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, sfwdisplayname) == 96, "offsetof NRadEngine::CNSLobby::SEtrData::sfwdisplayname");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, censorhandle) == 132, "offsetof NRadEngine::CNSLobby::SEtrData::censorhandle");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, ping) == 138, "offsetof NRadEngine::CNSLobby::SEtrData::ping");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, genidx) == 140, "offsetof NRadEngine::CNSLobby::SEtrData::genidx");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, teamidx) == 142, "offsetof NRadEngine::CNSLobby::SEtrData::teamidx");
static_assert(offsetof(::NRadEngine::CNSLobby::SEtrData, json) == 144, "offsetof NRadEngine::CNSLobby::SEtrData::json");
static_assert(sizeof(::NRadEngine::CNSLobby::SSettingsEntry) == 16, "sizeof NRadEngine::CNSLobby::SSettingsEntry");
static_assert(offsetof(::NRadEngine::CNSLobby::SSettingsEntry, type) == 0, "offsetof NRadEngine::CNSLobby::SSettingsEntry::type");
static_assert(offsetof(::NRadEngine::CNSLobby::SSettingsEntry, intvalue) == 8, "offsetof NRadEngine::CNSLobby::SSettingsEntry::intvalue");
static_assert(offsetof(::NRadEngine::CNSLobby::SSettingsEntry, realvalue) == 8, "offsetof NRadEngine::CNSLobby::SSettingsEntry::realvalue");
static_assert(offsetof(::NRadEngine::CNSLobby::SSettingsEntry, booleanvalue) == 8, "offsetof NRadEngine::CNSLobby::SSettingsEntry::booleanvalue");
static_assert(offsetof(::NRadEngine::CNSLobby::SSettingsEntry, stringidx) == 8, "offsetof NRadEngine::CNSLobby::SSettingsEntry::stringidx");

#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/broadcast/tcpbroadcastertypes.h"
namespace NRadEngine {
enum { kNSPeerServer = 2, kNSPeerClient = 4, kNSPeerPlayer = 8 };
struct SNSLobbyUserSessionv2;
template <> struct STcpMsg<SNSLobbyPlayerSessionsSuccessv3> {
    STcpPeer sender;
    CArrayView<const SNSLobbyUserSessionv2, 0> usersessions;
};
template <> struct STcpMsg<SNSLobbyPlayerSessionsFailurev3> {
    STcpPeer sender;
    SUuid gamesessionuuid;
    ENSPlayerSessionError error;
    SPad<7> errorpad;
    CArrayView<const SNSUserID, 0> players;
};
}

namespace NRadEngine { extern const unsigned __int64 kLobbySlotTimeoutUs; }
inline NRadEngine::CNSLobby::SEtrConn::SEtrConn()
    : peer(SPeer::kInvalidPeer), loginid(kInvalidLoginId), joinstate(eNotJoined), movepending(0), timeout(kLobbySlotTimeoutUs * 1e-6f) {}
inline NRadEngine::CNSLobby::SPendConn::SPendConn() : timeout(kLobbySlotTimeoutUs * 1e-6f) {}
inline NRadEngine::CNSLobby::SSettingsEntry::SSettingsEntry() : type(eInvalid), intvalue(0) {}
inline void NRadEngine::CNSLobby::SEtrConn::Reset() {
    peer = SPeer::kInvalidPeer;
    loginid = kInvalidLoginId;
    plrsessionid = SUuid();
    joinstate = eNotJoined;
    movepending = 0;
    timeout = kLobbySlotTimeoutUs * 1e-6f;
}
inline NRadEngine::CNSLobby::SEtrConn &NRadEngine::CNSLobby::SEtrConn::operator=(SEtrConn &&rhs) {
    peer = rhs.peer;
    loginid = rhs.loginid;
    plrsessionid = rhs.plrsessionid;
    joinstate = rhs.joinstate;
    movepending = rhs.movepending;
    timeout = rhs.timeout;
    rhs.Reset();
    return *this;
}
inline void NRadEngine::CNSLobby::SNetworkJson::Reset() {
    json.Clear("", 0);
    owned = 0;
    dirty = 0;
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CNSLobby::SNetworkJson::SNetworkJson() : owned(0), dirty(0) {}

inline unsigned int NRadEngine::CNSLobby::CreatePending() const { return registerpending; }
inline unsigned int NRadEngine::CNSLobby::EntrantsLocked() const { return entrantslocked; }
inline unsigned int NRadEngine::CNSLobby::Hosted() const { return hosting; }
inline unsigned int NRadEngine::CNSLobby::JoinPending() const { return joinpending; }
inline unsigned __int64 NRadEngine::CNSLobby::Owner() const { return ownerslot; }
