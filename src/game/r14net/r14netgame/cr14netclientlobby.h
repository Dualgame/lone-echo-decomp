#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/json/json.h"
#include "engine/libs/netservice/nslobbyevents.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/os/network/csysnet.h"
#include "game/r14net/r14netgame/cr14netlobby.h"
#include "game/r14net/r14netgame/sr14netmatchsettings.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { namespace NR14Net { struct SProfile; }}}
namespace NRadEngine { struct SNSLobbyDirEntryv2; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { struct SNSLobbyHostConnectFailed; }
namespace NRadEngine { struct SNSLobbyHostDisconnected; }
namespace NRadEngine { struct SNSLobbyJoinAcceptedv2; }
namespace NRadEngine { struct SNSLobbyJoinRejected; }
namespace NRadEngine { struct SNSLobbyAddEntrantAcceptedv2; }
namespace NRadEngine { struct SNSLobbyRemovingEntrant; }
namespace NRadEngine { struct SNSLobbyOwnerDataChanged; }
namespace NRadEngine { struct SNSLobbySessionError; }
namespace NRadEngine { struct SNSLobbyRegistrationSuccess; }
namespace NRadEngine { struct SNSLobbyRegistrationFailure; }
namespace NRadEngine { struct SNSLobbySessionSuccessv3; }
namespace NRadEngine { struct SNSLobbySessionFailurev2; }
namespace NRadEngine { struct SNSLobbyDirectoryv2; }
namespace NRadEngine { struct SNSLobbyTerminateProcess; }
namespace NRadEngine { template <class T0, __int64 N1> class CTempTable; }
namespace NRadEngine { namespace NRadGame { class CR14NetGame; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetMatchSettings; }}
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetCachedLobby {
public:
    ::NRadEngine::SNSLobbySessionSuccessv3 msg;
    unsigned char buffer[512];
    SR14NetCachedLobby();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetCachedLobby) == 560, "sizeof NRadEngine::NRadGame::SR14NetCachedLobby");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCachedLobby, msg) == 0, "offsetof NRadEngine::NRadGame::SR14NetCachedLobby::msg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCachedLobby, buffer) == 48, "offsetof NRadEngine::NRadGame::SR14NetCachedLobby::buffer");
namespace NRadEngine { namespace NRadGame {
class CR14NetClientLobby : public ::NRadEngine::NRadGame::CR14NetLobby {
public:
    ::NRadEngine::NRadGame::NR14Net::SProfile & profile;
    ::NRadEngine::CJson lobbysettings;
    ::NRadEngine::CTable<::NRadEngine::SNSLobbyDirEntryv2> lobbies;
    ::NRadEngine::NRadGame::SR14NetMatchSettings matchsettings;
    ::NRadEngine::NRadGame::SR14NetCachedLobby cachedlobby;
    ::NRadEngine::SUuid uiselectedlobby;
    ::NRadEngine::CFixedStringT<32> publisherlock;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int uigamemode;
    unsigned int uilevel;
    float lobbiesdt;
protected:
    void HostConnectionFailedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyHostConnectFailed> &);
    void HostDisconnectedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyHostDisconnected> &);
    void JoinAcceptedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinAcceptedv2> &);
    void JoinRejectedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyJoinRejected> &);
    void AddEntrantAcceptedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyAddEntrantAcceptedv2> &);
    void RemovingEntrantCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRemovingEntrant> &);
    void OwnerDataChangedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyOwnerDataChanged> &);
    void SessionErrorCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionError> &);
    void RegisterSuccessCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRegistrationSuccess> &);
    void RegisterFailureCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRegistrationFailure> &);
    void LobbySessionSuccessCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionSuccessv3> &);
    void LobbySessionFailureCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionFailurev2> &);
    void LobbyDirectoryCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyDirectoryv2> &);
    void TerminateProcessCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyTerminateProcess> &);
    void RequestLobbyDirectory();
    void RequestCreateLocalLobby();
    void RequestCreateCloudLobby(unsigned __int64);
    void RequestCreateCloudLobby(::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort);
    void RequestFindLobby();
    void RequestJoinLobby(const ::NRadEngine::SNSLobbySessionSuccessv3 &, const void *);
    int AcceptEntrantsCB(::NRadEngine::CTempTable<unsigned __int64,0> &);
    void UpdateEntrantDataUI(unsigned __int64);
    void RegisterEvents();
    void SwitchTo(unsigned __int64);
public:
    CR14NetClientLobby(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::NRadGame::NR14Net::SProfile &);
    virtual ~CR14NetClientLobby();
    virtual void Update(float);
    void BeginMenu();
    void CreateLobby(const ::NRadEngine::NRadGame::SR14NetMatchSettings &);
    void CreateLobby(const ::NRadEngine::NRadGame::SR14NetMatchSettings &, ::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort);
    void FindLobby(const ::NRadEngine::NRadGame::SR14NetMatchSettings &);
    void CancelFindLobby();
    void JoinFoundLobby();
    void JoinLobby(const ::NRadEngine::SUuid &, unsigned int);
    void JoinLobby(::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort, unsigned short);
    void RequestFindSocialLobby();
    virtual void EndLobby(unsigned int);
    virtual void ProcessUI();
    virtual ::NRadEngine::CSymbol64 GameType() const;
    virtual ::NRadEngine::CSymbol64 Level() const;
    enum { eHideEmptyServers = 1, eHideBusyServers = 2, eAutoJoin = 4 };
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetClientLobby) == 1824, "sizeof NRadEngine::NRadGame::CR14NetClientLobby");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, lobbysettings) == 1064, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::lobbysettings");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, lobbies) == 1080, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::lobbies");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, matchsettings) == 1136, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::matchsettings");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, cachedlobby) == 1200, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::cachedlobby");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, uiselectedlobby) == 1760, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::uiselectedlobby");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, publisherlock) == 1776, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::publisherlock");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, flags) == 1808, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::flags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, uigamemode) == 1812, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::uigamemode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, uilevel) == 1816, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::uilevel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetClientLobby, lobbiesdt) == 1820, "offsetof NRadEngine::NRadGame::CR14NetClientLobby::lobbiesdt");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetCachedLobby::SR14NetCachedLobby() {}

inline void NRadEngine::NRadGame::CR14NetClientLobby::UpdateEntrantDataUI(unsigned __int64) {}
