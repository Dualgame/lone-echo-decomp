#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/netservice/nsevents.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/csysuuid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTcpBroadcaster; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { struct STcpPeer; }
namespace NRadEngine { enum ENSHandshakeResult : unsigned char; }
namespace NRadEngine { template <class T0> struct STcpMsg; }
namespace NRadEngine { struct SNSLoginProfileResult; }
namespace NRadEngine { struct SNSUpdateProfile; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { struct SNSPlayerSkillEntry; }
namespace NRadEngine { struct SNSUpdateProfileFromServer; }
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { struct SNSRefreshProfileFromServer; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { struct SNSItemPurchaseCatalog; }
namespace NRadEngine { struct SNSPlayerProgression; }
namespace NRadEngine { struct SNSPlayerProgressionFromServer; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { struct SNSPlayerRewards; }
namespace NRadEngine { struct SNSPlayerRewardsFromServer; }
namespace NRadEngine { struct SNSEula; }
namespace NRadEngine { class CString; }
namespace NRadEngine { struct SNSLeaderboardResponse; }
namespace NRadEngine { struct SNSProfileResponse; }
namespace NRadEngine { enum ENSUserNameResult : int; }
namespace NRadEngine {
enum ENSUserNameResult : int { eNSUserNameTaken = 0, eNSUserNameDirty = 1, eNSUserNameAvailable = 2, ENSUserNameResultCount = 3 };
}
namespace NRadEngine {
struct SNSLoginRequest {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    char langcode[3];
    ::NRadEngine::SPad<5> pad;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, const char *, const ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSLoginRequest) == 40, "sizeof NRadEngine::SNSLoginRequest");
static_assert(offsetof(::NRadEngine::SNSLoginRequest, loginid) == 0, "offsetof NRadEngine::SNSLoginRequest::loginid");
static_assert(offsetof(::NRadEngine::SNSLoginRequest, userid) == 16, "offsetof NRadEngine::SNSLoginRequest::userid");
static_assert(offsetof(::NRadEngine::SNSLoginRequest, langcode) == 32, "offsetof NRadEngine::SNSLoginRequest::langcode");
static_assert(offsetof(::NRadEngine::SNSLoginRequest, pad) == 35, "offsetof NRadEngine::SNSLoginRequest::pad");
namespace NRadEngine {
struct SNSLoginProfileResult {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    unsigned int maybestale;
    ::NRadEngine::ENSHandshakeResult result;
    ::NRadEngine::SPad<3> pad_;
    unsigned __int64 ucsz;
    void SendFailure(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, ::NRadEngine::ENSHandshakeResult, const ::NRadEngine::SNSUserID &);
    int SendSuccess(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &, const ::NRadEngine::CJson &, unsigned int);
    static int Decode(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLoginProfileResult> &, ::NRadEngine::CJson &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSLoginProfileResult) == 48, "sizeof NRadEngine::SNSLoginProfileResult");
static_assert(offsetof(::NRadEngine::SNSLoginProfileResult, loginid) == 0, "offsetof NRadEngine::SNSLoginProfileResult::loginid");
static_assert(offsetof(::NRadEngine::SNSLoginProfileResult, userid) == 16, "offsetof NRadEngine::SNSLoginProfileResult::userid");
static_assert(offsetof(::NRadEngine::SNSLoginProfileResult, maybestale) == 32, "offsetof NRadEngine::SNSLoginProfileResult::maybestale");
static_assert(offsetof(::NRadEngine::SNSLoginProfileResult, result) == 36, "offsetof NRadEngine::SNSLoginProfileResult::result");
static_assert(offsetof(::NRadEngine::SNSLoginProfileResult, pad_) == 37, "offsetof NRadEngine::SNSLoginProfileResult::pad_");
static_assert(offsetof(::NRadEngine::SNSLoginProfileResult, ucsz) == 40, "offsetof NRadEngine::SNSLoginProfileResult::ucsz");
namespace NRadEngine {
struct SNSRefreshProfile {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    unsigned int checkentitlements;
    ::NRadEngine::SPad<4> pad;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SNSRefreshProfile) == 40, "sizeof NRadEngine::SNSRefreshProfile");
static_assert(offsetof(::NRadEngine::SNSRefreshProfile, loginid) == 0, "offsetof NRadEngine::SNSRefreshProfile::loginid");
static_assert(offsetof(::NRadEngine::SNSRefreshProfile, userid) == 16, "offsetof NRadEngine::SNSRefreshProfile::userid");
static_assert(offsetof(::NRadEngine::SNSRefreshProfile, checkentitlements) == 32, "offsetof NRadEngine::SNSRefreshProfile::checkentitlements");
static_assert(offsetof(::NRadEngine::SNSRefreshProfile, pad) == 36, "offsetof NRadEngine::SNSRefreshProfile::pad");
namespace NRadEngine {
struct SNSRefreshProfileResult {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SNSUserID userid;
    unsigned int maybestale;
    ::NRadEngine::ENSHandshakeResult result;
    ::NRadEngine::SPad<3> pad;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &, ::NRadEngine::CJson &, unsigned int);
    void SendFailure(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &, ::NRadEngine::ENSHandshakeResult);
};
}
static_assert(sizeof(::NRadEngine::SNSRefreshProfileResult) == 24, "sizeof NRadEngine::SNSRefreshProfileResult");
static_assert(offsetof(::NRadEngine::SNSRefreshProfileResult, userid) == 0, "offsetof NRadEngine::SNSRefreshProfileResult::userid");
static_assert(offsetof(::NRadEngine::SNSRefreshProfileResult, maybestale) == 16, "offsetof NRadEngine::SNSRefreshProfileResult::maybestale");
static_assert(offsetof(::NRadEngine::SNSRefreshProfileResult, result) == 20, "offsetof NRadEngine::SNSRefreshProfileResult::result");
static_assert(offsetof(::NRadEngine::SNSRefreshProfileResult, pad) == 21, "offsetof NRadEngine::SNSRefreshProfileResult::pad");
namespace NRadEngine {
struct SNSUpdateProfile {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
    static int DecodeProfile(const ::NRadEngine::STcpMsg<::NRadEngine::SNSUpdateProfile> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSUpdateProfile) == 32, "sizeof NRadEngine::SNSUpdateProfile");
static_assert(offsetof(::NRadEngine::SNSUpdateProfile, loginid) == 0, "offsetof NRadEngine::SNSUpdateProfile::loginid");
static_assert(offsetof(::NRadEngine::SNSUpdateProfile, userid) == 16, "offsetof NRadEngine::SNSUpdateProfile::userid");
namespace NRadEngine {
struct SNSPlayerSkillEntry {
public:
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    unsigned short teamidx;
    ::NRadEngine::SPad<6> pad;
};
}
static_assert(sizeof(::NRadEngine::SNSPlayerSkillEntry) == 40, "sizeof NRadEngine::SNSPlayerSkillEntry");
static_assert(offsetof(::NRadEngine::SNSPlayerSkillEntry, loginid) == 0, "offsetof NRadEngine::SNSPlayerSkillEntry::loginid");
static_assert(offsetof(::NRadEngine::SNSPlayerSkillEntry, userid) == 16, "offsetof NRadEngine::SNSPlayerSkillEntry::userid");
static_assert(offsetof(::NRadEngine::SNSPlayerSkillEntry, teamidx) == 32, "offsetof NRadEngine::SNSPlayerSkillEntry::teamidx");
static_assert(offsetof(::NRadEngine::SNSPlayerSkillEntry, pad) == 34, "offsetof NRadEngine::SNSPlayerSkillEntry::pad");
namespace NRadEngine {
struct SNSProcessSkillUpdates {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned short winningteam;
    ::NRadEngine::SPad<6> pad;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::CArrayView<::NRadEngine::SNSPlayerSkillEntry const,0> &, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SNSProcessSkillUpdates) == 8, "sizeof NRadEngine::SNSProcessSkillUpdates");
static_assert(offsetof(::NRadEngine::SNSProcessSkillUpdates, winningteam) == 0, "offsetof NRadEngine::SNSProcessSkillUpdates::winningteam");
static_assert(offsetof(::NRadEngine::SNSProcessSkillUpdates, pad) == 2, "offsetof NRadEngine::SNSProcessSkillUpdates::pad");
namespace NRadEngine {
struct SNSUpdateProfileFromServer {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
    static int DecodeProfile(const ::NRadEngine::STcpMsg<::NRadEngine::SNSUpdateProfileFromServer> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSUpdateProfileFromServer) == 32, "sizeof NRadEngine::SNSUpdateProfileFromServer");
static_assert(offsetof(::NRadEngine::SNSUpdateProfileFromServer, loginid) == 0, "offsetof NRadEngine::SNSUpdateProfileFromServer::loginid");
static_assert(offsetof(::NRadEngine::SNSUpdateProfileFromServer, userid) == 16, "offsetof NRadEngine::SNSUpdateProfileFromServer::userid");
namespace NRadEngine {
struct SNSRefreshProfileFromServer {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSRefreshProfileFromServer> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSRefreshProfileFromServer) == 16, "sizeof NRadEngine::SNSRefreshProfileFromServer");
static_assert(offsetof(::NRadEngine::SNSRefreshProfileFromServer, userid) == 0, "offsetof NRadEngine::SNSRefreshProfileFromServer::userid");
namespace NRadEngine {
struct SNSProductPurchase {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSProductPurchase) == 32, "sizeof NRadEngine::SNSProductPurchase");
static_assert(offsetof(::NRadEngine::SNSProductPurchase, loginid) == 0, "offsetof NRadEngine::SNSProductPurchase::loginid");
static_assert(offsetof(::NRadEngine::SNSProductPurchase, userid) == 16, "offsetof NRadEngine::SNSProductPurchase::userid");
namespace NRadEngine {
struct SNSProductPurchaseResult {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::ENSHandshakeResult result;
    ::NRadEngine::SPad<7> pad_;
    void SendFailure(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &);
    void SendSuccess(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &);
};
}
static_assert(sizeof(::NRadEngine::SNSProductPurchaseResult) == 24, "sizeof NRadEngine::SNSProductPurchaseResult");
static_assert(offsetof(::NRadEngine::SNSProductPurchaseResult, userid) == 0, "offsetof NRadEngine::SNSProductPurchaseResult::userid");
static_assert(offsetof(::NRadEngine::SNSProductPurchaseResult, result) == 16, "offsetof NRadEngine::SNSProductPurchaseResult::result");
static_assert(offsetof(::NRadEngine::SNSProductPurchaseResult, pad_) == 17, "offsetof NRadEngine::SNSProductPurchaseResult::pad_");
namespace NRadEngine {
struct SNSLogout {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &);
};
}
static_assert(sizeof(::NRadEngine::SNSLogout) == 32, "sizeof NRadEngine::SNSLogout");
static_assert(offsetof(::NRadEngine::SNSLogout, loginid) == 0, "offsetof NRadEngine::SNSLogout::loginid");
static_assert(offsetof(::NRadEngine::SNSLogout, userid) == 16, "offsetof NRadEngine::SNSLogout::userid");
namespace NRadEngine {
struct SNSItemPurchaseCatalogRefresh {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &);
};
}
static_assert(sizeof(::NRadEngine::SNSItemPurchaseCatalogRefresh) == 32, "sizeof NRadEngine::SNSItemPurchaseCatalogRefresh");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseCatalogRefresh, loginid) == 0, "offsetof NRadEngine::SNSItemPurchaseCatalogRefresh::loginid");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseCatalogRefresh, userid) == 16, "offsetof NRadEngine::SNSItemPurchaseCatalogRefresh::userid");
namespace NRadEngine {
struct SNSItemPurchaseCatalog {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 ucsz;
    int Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::STcpMsg<::NRadEngine::SNSItemPurchaseCatalog> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSItemPurchaseCatalog) == 8, "sizeof NRadEngine::SNSItemPurchaseCatalog");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseCatalog, ucsz) == 0, "offsetof NRadEngine::SNSItemPurchaseCatalog::ucsz");
namespace NRadEngine {
struct SNSItemPurchaseRequest {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, const ::NRadEngine::SNSUserID &, const char *);
};
}
static_assert(sizeof(::NRadEngine::SNSItemPurchaseRequest) == 32, "sizeof NRadEngine::SNSItemPurchaseRequest");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseRequest, loginid) == 0, "offsetof NRadEngine::SNSItemPurchaseRequest::loginid");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseRequest, userid) == 16, "offsetof NRadEngine::SNSItemPurchaseRequest::userid");
namespace NRadEngine {
struct SNSItemPurchaseResult {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    enum EResult : int { eInvalid = 0, eDbError = 1, eExpired = 2, eAlreadyUnlocked = 3, ePrereqsNotMet = 4, eCannotAfford = 5, eSuccess = 6 };
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::SNSItemPurchaseResult::EResult result;
    ::NRadEngine::SPad<4> pad;
    void SendSuccess(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &);
    void SendFailure(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &, ::NRadEngine::SNSItemPurchaseResult::EResult);
};
}
static_assert(sizeof(::NRadEngine::SNSItemPurchaseResult) == 24, "sizeof NRadEngine::SNSItemPurchaseResult");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseResult, userid) == 0, "offsetof NRadEngine::SNSItemPurchaseResult::userid");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseResult, result) == 16, "offsetof NRadEngine::SNSItemPurchaseResult::result");
static_assert(offsetof(::NRadEngine::SNSItemPurchaseResult, pad) == 20, "offsetof NRadEngine::SNSItemPurchaseResult::pad");
namespace NRadEngine {
struct SNSPlayerProgressionRefresh {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    void Send(::NRadEngine::CTcpBroadcaster &);
};
}
static_assert(sizeof(::NRadEngine::SNSPlayerProgressionRefresh) == 1, "sizeof NRadEngine::SNSPlayerProgressionRefresh");
namespace NRadEngine {
struct SNSPlayerProgression {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 ucsz;
    int Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::STcpMsg<::NRadEngine::SNSPlayerProgression> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSPlayerProgression) == 8, "sizeof NRadEngine::SNSPlayerProgression");
static_assert(offsetof(::NRadEngine::SNSPlayerProgression, ucsz) == 0, "offsetof NRadEngine::SNSPlayerProgression::ucsz");
namespace NRadEngine {
struct SNSPlayerProgressionFromServer {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSPlayerProgressionFromServer> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::SMsg<::NRadEngine::SNSPlayerProgressionFromServer> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSPlayerProgressionFromServer) == 1, "sizeof NRadEngine::SNSPlayerProgressionFromServer");
namespace NRadEngine {
struct SNSPlayerRewardsRefresh {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    void Send(::NRadEngine::CTcpBroadcaster &);
};
}
static_assert(sizeof(::NRadEngine::SNSPlayerRewardsRefresh) == 1, "sizeof NRadEngine::SNSPlayerRewardsRefresh");
namespace NRadEngine {
struct SNSPlayerRewards {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 ucsz;
    int Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::STcpMsg<::NRadEngine::SNSPlayerRewards> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSPlayerRewards) == 8, "sizeof NRadEngine::SNSPlayerRewards");
static_assert(offsetof(::NRadEngine::SNSPlayerRewards, ucsz) == 0, "offsetof NRadEngine::SNSPlayerRewards::ucsz");
namespace NRadEngine {
struct SNSPlayerRewardsFromServer {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSPlayerRewardsFromServer> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::SMsg<::NRadEngine::SNSPlayerRewardsFromServer> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSPlayerRewardsFromServer) == 1, "sizeof NRadEngine::SNSPlayerRewardsFromServer");
namespace NRadEngine {
struct SNSScript {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CFixedStringT<64> name;
    unsigned int import;
    unsigned short priority;
    ::NRadEngine::SPad<2> pad0;
    unsigned __int64 version;
    int Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::CJson &, const char *);
    int Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSScript) == 80, "sizeof NRadEngine::SNSScript");
static_assert(offsetof(::NRadEngine::SNSScript, name) == 0, "offsetof NRadEngine::SNSScript::name");
static_assert(offsetof(::NRadEngine::SNSScript, import) == 64, "offsetof NRadEngine::SNSScript::import");
static_assert(offsetof(::NRadEngine::SNSScript, priority) == 68, "offsetof NRadEngine::SNSScript::priority");
static_assert(offsetof(::NRadEngine::SNSScript, pad0) == 70, "offsetof NRadEngine::SNSScript::pad0");
static_assert(offsetof(::NRadEngine::SNSScript, version) == 72, "offsetof NRadEngine::SNSScript::version");
namespace NRadEngine {
struct SNSEula {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SNSUserID userid;
    unsigned __int64 version;
    float scroll_lim;
    ::NRadEngine::SPad<4> pad0;
    unsigned __int64 ucsz;
    int Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::STcpMsg<::NRadEngine::SNSEula> &, ::NRadEngine::CString &);
};
}
static_assert(sizeof(::NRadEngine::SNSEula) == 40, "sizeof NRadEngine::SNSEula");
static_assert(offsetof(::NRadEngine::SNSEula, userid) == 0, "offsetof NRadEngine::SNSEula::userid");
static_assert(offsetof(::NRadEngine::SNSEula, version) == 16, "offsetof NRadEngine::SNSEula::version");
static_assert(offsetof(::NRadEngine::SNSEula, scroll_lim) == 24, "offsetof NRadEngine::SNSEula::scroll_lim");
static_assert(offsetof(::NRadEngine::SNSEula, pad0) == 28, "offsetof NRadEngine::SNSEula::pad0");
static_assert(offsetof(::NRadEngine::SNSEula, ucsz) == 32, "offsetof NRadEngine::SNSEula::ucsz");
namespace NRadEngine {
struct SNSLeaderboardRequest {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    enum EType : unsigned int { eGlobal = 0, eUsers = 1 };
    ::NRadEngine::CSymbol64 tag;
    ::NRadEngine::SNSLeaderboardRequest::EType type;
    unsigned int ascending = 0;
    __int64 start = 0;
    __int64 stop = -1;
    void Send(::NRadEngine::CTcpBroadcaster &, const char *, const char * const *, unsigned __int64);
    void Send(::NRadEngine::CTcpBroadcaster &, const char *, const ::NRadEngine::SNSUserID *, unsigned __int64, const char * const *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SNSLeaderboardRequest) == 32, "sizeof NRadEngine::SNSLeaderboardRequest");
static_assert(offsetof(::NRadEngine::SNSLeaderboardRequest, tag) == 0, "offsetof NRadEngine::SNSLeaderboardRequest::tag");
static_assert(offsetof(::NRadEngine::SNSLeaderboardRequest, type) == 8, "offsetof NRadEngine::SNSLeaderboardRequest::type");
static_assert(offsetof(::NRadEngine::SNSLeaderboardRequest, ascending) == 12, "offsetof NRadEngine::SNSLeaderboardRequest::ascending");
static_assert(offsetof(::NRadEngine::SNSLeaderboardRequest, start) == 16, "offsetof NRadEngine::SNSLeaderboardRequest::start");
static_assert(offsetof(::NRadEngine::SNSLeaderboardRequest, stop) == 24, "offsetof NRadEngine::SNSLeaderboardRequest::stop");
namespace NRadEngine {
struct SNSLeaderboardResponse {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 tag;
    unsigned __int64 ucsz;
    int Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, ::NRadEngine::CSymbol64, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLeaderboardResponse> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSLeaderboardResponse) == 16, "sizeof NRadEngine::SNSLeaderboardResponse");
static_assert(offsetof(::NRadEngine::SNSLeaderboardResponse, tag) == 0, "offsetof NRadEngine::SNSLeaderboardResponse::tag");
static_assert(offsetof(::NRadEngine::SNSLeaderboardResponse, ucsz) == 8, "offsetof NRadEngine::SNSLeaderboardResponse::ucsz");
namespace NRadEngine {
struct SNSProfileRequest {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 id;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, unsigned __int64, const ::NRadEngine::SNSUserID &, const char *);
};
}
static_assert(sizeof(::NRadEngine::SNSProfileRequest) == 24, "sizeof NRadEngine::SNSProfileRequest");
static_assert(offsetof(::NRadEngine::SNSProfileRequest, id) == 0, "offsetof NRadEngine::SNSProfileRequest::id");
static_assert(offsetof(::NRadEngine::SNSProfileRequest, userid) == 8, "offsetof NRadEngine::SNSProfileRequest::userid");
namespace NRadEngine {
struct SNSProfileResponse {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 id;
    ::NRadEngine::SNSUserID userid;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, unsigned __int64, const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
    static int Decode(const ::NRadEngine::STcpMsg<::NRadEngine::SNSProfileResponse> &, ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSProfileResponse) == 24, "sizeof NRadEngine::SNSProfileResponse");
static_assert(offsetof(::NRadEngine::SNSProfileResponse, id) == 0, "offsetof NRadEngine::SNSProfileResponse::id");
static_assert(offsetof(::NRadEngine::SNSProfileResponse, userid) == 8, "offsetof NRadEngine::SNSProfileResponse::userid");
namespace NRadEngine {
struct SNSClientVersionRequest {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    void Send(::NRadEngine::CTcpBroadcaster &);
};
}
static_assert(sizeof(::NRadEngine::SNSClientVersionRequest) == 1, "sizeof NRadEngine::SNSClientVersionRequest");
namespace NRadEngine {
struct SNSClientVersionResponse {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 clientversion;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SNSClientVersionResponse) == 8, "sizeof NRadEngine::SNSClientVersionResponse");
static_assert(offsetof(::NRadEngine::SNSClientVersionResponse, clientversion) == 0, "offsetof NRadEngine::SNSClientVersionResponse::clientversion");
namespace NRadEngine {
struct SNSAccountNameRequest {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::CFixedStringT<1024> rqname;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SNSUserID &, const char *);
};
}
static_assert(sizeof(::NRadEngine::SNSAccountNameRequest) == 1040, "sizeof NRadEngine::SNSAccountNameRequest");
static_assert(offsetof(::NRadEngine::SNSAccountNameRequest, userid) == 0, "offsetof NRadEngine::SNSAccountNameRequest::userid");
static_assert(offsetof(::NRadEngine::SNSAccountNameRequest, rqname) == 16, "offsetof NRadEngine::SNSAccountNameRequest::rqname");
namespace NRadEngine {
struct SNSAccountNameResponse {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::ENSUserNameResult result;
    ::NRadEngine::CFixedStringT<1024> rqname;
    ::NRadEngine::SPad<4> pad_;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &, const char *, ::NRadEngine::ENSUserNameResult);
};
}
static_assert(sizeof(::NRadEngine::SNSAccountNameResponse) == 1048, "sizeof NRadEngine::SNSAccountNameResponse");
static_assert(offsetof(::NRadEngine::SNSAccountNameResponse, userid) == 0, "offsetof NRadEngine::SNSAccountNameResponse::userid");
static_assert(offsetof(::NRadEngine::SNSAccountNameResponse, result) == 16, "offsetof NRadEngine::SNSAccountNameResponse::result");
static_assert(offsetof(::NRadEngine::SNSAccountNameResponse, rqname) == 20, "offsetof NRadEngine::SNSAccountNameResponse::rqname");
static_assert(offsetof(::NRadEngine::SNSAccountNameResponse, pad_) == 1044, "offsetof NRadEngine::SNSAccountNameResponse::pad_");
namespace NRadEngine {
struct SNSAccountCreateRequest {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::CFixedStringT<1024> rqname;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SNSUserID &, const char *);
};
}
static_assert(sizeof(::NRadEngine::SNSAccountCreateRequest) == 1040, "sizeof NRadEngine::SNSAccountCreateRequest");
static_assert(offsetof(::NRadEngine::SNSAccountCreateRequest, userid) == 0, "offsetof NRadEngine::SNSAccountCreateRequest::userid");
static_assert(offsetof(::NRadEngine::SNSAccountCreateRequest, rqname) == 16, "offsetof NRadEngine::SNSAccountCreateRequest::rqname");
namespace NRadEngine {
struct SNSUserPlayTimeNotification {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned int hours;
    ::NRadEngine::SPad<4> pad_;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SNSUserPlayTimeNotification) == 8, "sizeof NRadEngine::SNSUserPlayTimeNotification");
static_assert(offsetof(::NRadEngine::SNSUserPlayTimeNotification, hours) == 0, "offsetof NRadEngine::SNSUserPlayTimeNotification::hours");
static_assert(offsetof(::NRadEngine::SNSUserPlayTimeNotification, pad_) == 4, "offsetof NRadEngine::SNSUserPlayTimeNotification::pad_");
#include "engine/libs/os/utilities/csysservice.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SNSClientVersionRequest::TypeId() { return RAD_SYM("SNSClientVersionRequest"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSClientVersionResponse::TypeId() { return RAD_SYM("SNSClientVersionResponse"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSItemPurchaseCatalogRefresh::TypeId() { return RAD_SYM("SNSItemPurchaseCatalogRefresh"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSItemPurchaseRequest::TypeId() { return RAD_SYM("SNSItemPurchaseRequest"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLeaderboardRequest::TypeId() { return RAD_SYM("SNSLeaderboardRequest"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLeaderboardResponse::TypeId() { return RAD_SYM("SNSLeaderboardResponse"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLoginProfileResult::TypeId() { return RAD_SYM("SNSLoginProfileResult"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLogout::TypeId() { return RAD_SYM("SNSLogout"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSPlayerProgressionFromServer::TypeId() { return RAD_SYM("SNSPlayerProgressionFromServer"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSPlayerRewardsFromServer::TypeId() { return RAD_SYM("SNSPlayerRewardsFromServer"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSProcessSkillUpdates::TypeId() { return RAD_SYM("SNSProcessSkillUpdates"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSProductPurchase::TypeId() { return RAD_SYM("SNSProductPurchase"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSProfileRequest::TypeId() { return RAD_SYM("SNSProfileRequest"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSProfileResponse::TypeId() { return RAD_SYM("SNSProfileResponse"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSRefreshProfile::TypeId() { return RAD_SYM("SNSRefreshProfile"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSRefreshProfileFromServer::TypeId() { return RAD_SYM("SNSRefreshProfileFromServer"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSRefreshProfileResult::TypeId() { return RAD_SYM("SNSRefreshProfileResult"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSUpdateProfile::TypeId() { return RAD_SYM("SNSUpdateProfile"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSUpdateProfileFromServer::TypeId() { return RAD_SYM("SNSUpdateProfileFromServer"); }
}

#include "engine/libs/containers/carrayview.h"
#include "engine/libs/broadcast/ctcpbroadcaster.h"
inline void NRadEngine::SNSProcessSkillUpdates::Send(CTcpBroadcaster &bcast, const CArrayView<SNSPlayerSkillEntry const, 0> &entries, unsigned short team) {
    winningteam = team;
    bcast.Broadcast(*this, entries.GetString(), entries.UsedSize(), RAD_SYM("login"), 1);
}

inline void NRadEngine::SNSClientVersionRequest::Send(CTcpBroadcaster &bcast) { bcast.Broadcast(*this, 0, 0, RAD_SYM("login"), 1); }
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/json/json.h"
#include "engine/libs/threading/cthreaddata.h"
inline void NRadEngine::SNSUpdateProfileFromServer::Send(CTcpBroadcaster &bcast, const SUuid &login, const SNSUserID &user, const CJson &profile) {
    loginid = login;
    userid = user;
    CString buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    profile.EncodeTo(buf, 0, 0, 0);
    bcast.Broadcast(*this, buf.Ascii(), buf.Used(), RAD_SYM("login"), 1);
}

#include "engine/libs/broadcast/tcpbroadcastertypes.h"
#include "engine/libs/os/csysstring.h"
inline void NRadEngine::SNSRefreshProfile::Send(CTcpBroadcaster &bcast, const SUuid &login, const SNSUserID &user, unsigned int entitlements) {
    RAD_ASSERT(loginid != kInvalidLoginId);
    loginid = login;
    userid = user;
    checkentitlements = entitlements;
    bcast.Broadcast(*this, 0, 0, RAD_SYM("login"), 1);
}
inline void NRadEngine::SNSProfileRequest::Send(CTcpBroadcaster &bcast, unsigned __int64 reqid, const SNSUserID &user, const char *filter) {
    if (!filter)
        filter = "";
    id = reqid;
    userid = user;
    bcast.Broadcast(*this, filter, CSysString::Length(filter, (unsigned __int64)-1) + 1, RAD_SYM("login"), 1);
}
inline int NRadEngine::SNSProfileResponse::Decode(const STcpMsg<SNSProfileResponse> &rec, CJson &json) { return json.DecodeFrom(static_cast<const char *>(rec.buf), rec.size - 1); }

#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/os/csyscompression.h"
namespace NRadEngine {
inline int SNSLoginProfileResult::Decode(const STcpMsg<SNSLoginProfileResult> &rec, CJson &profile, CJson &readonlyprofile)
{
    unsigned __int64 ucsz = rec->ucsz;
    CTempArray<char, 0> ucbuf(ucsz);
    RAD_RETURN_ON_ERROR(CSysCompression::Inflate(ucbuf.Get(), ucsz, static_cast<const char *>(rec.buf), rec.size));
    const char *buf = ucbuf.Get();
    unsigned __int64 len = CSysString::Length(buf);
    RAD_RETURN_ON_ERROR(profile.DecodeFrom(buf, len));
    buf += len + 1;
    len = ucbuf.Size() - (len + 1);
    return readonlyprofile.DecodeFrom(buf, len);
}
}

namespace NRadEngine {
inline void SNSUpdateProfile::Send(CTcpBroadcaster &bcast, const SUuid &loginid, const SNSUserID &userid, const CJson &profile)
{
    RAD_ASSERT(loginid != kInvalidLoginId);
    this->loginid = loginid;
    this->userid = userid;
    CString buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    profile.EncodeTo(buf, 0, 0, 0);
    bcast.Broadcast(*this, buf.Ascii(), buf.Used(), RAD_SYM("login"), 1);
}
}

namespace NRadEngine {
inline void SNSRefreshProfileFromServer::Send(CBroadcaster &bcast, SPeer peer, const SNSUserID &userid_, const CJson &data)
{
    userid = userid_;
    CString buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    data.EncodeTo(buf, 0, 0, 0);
    bcast.Broadcast(*this, buf.Ascii(), buf.Used(), peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
}
}

namespace NRadEngine {
inline void SNSLeaderboardRequest::Send(CTcpBroadcaster &bcast, const char *statname, const char *const *relatedstatnames, unsigned __int64 nrelatedstatnames)
{
    RAD_ASSERT(statname != nullptr);
    type = eGlobal;
    CTable<char> buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    unsigned __int64 idx = 0;
    unsigned __int64 len = CSysString::Length(statname);
    RAD_ASSERT(len > 0);
    buf.Grow(nullptr, len + 1);
    CMemory::Copy(buf.Get(), statname, len + 1);
    idx += len + 1;
    if (nrelatedstatnames > 0) {
        RAD_ASSERT(relatedstatnames != nullptr);
        for (unsigned __int64 i = 0; i < nrelatedstatnames; ++i) {
            len = relatedstatnames[i] ? CSysString::Length(relatedstatnames[i]) : 0;
            if (len > 0) {
                buf.Grow(nullptr, len + 1);
                CMemory::Copy(buf.Get() + idx, relatedstatnames[i], len + 1);
                idx += len + 1;
            }
        }
    }
    buf.Grow('\0');
    bcast.Broadcast(*this, buf.Get(), buf.Used(), RAD_SYM("login"), 1);
}
}

namespace NRadEngine {
inline void SNSLeaderboardRequest::Send(CTcpBroadcaster &bcast, const char *statname, const SNSUserID *users, unsigned __int64 nusers, const char *const *relatedstatnames,
                                        unsigned __int64 nrelatedstatnames)
{
    RAD_ASSERT(statname != nullptr);
    RAD_ASSERT(nusers > 0 && users != nullptr);
    type = eUsers;
    CTable<char> buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    unsigned __int64 idx = 0;
    unsigned __int64 len = CSysString::Length(statname);
    RAD_ASSERT(len > 0);
    buf.Grow(nullptr, len + 1);
    CMemory::Copy(buf.Get(), statname, len + 1);
    idx += len + 1;
    if (nrelatedstatnames > 0) {
        RAD_ASSERT(relatedstatnames != nullptr);
        for (unsigned __int64 i = 0; i < nrelatedstatnames; ++i) {
            len = relatedstatnames[i] ? CSysString::Length(relatedstatnames[i]) : 0;
            if (len > 0) {
                buf.Grow(nullptr, len + 1);
                CMemory::Copy(buf.Get() + idx, relatedstatnames[i], len + 1);
                idx += len + 1;
            }
        }
    }
    buf.Grow('\0');
    ++idx;
    buf.Grow(nullptr, sizeof(unsigned __int64) + nusers * sizeof(SNSUserID));
    *(unsigned __int64 *)(buf.Get() + idx) = nusers;
    idx += sizeof(unsigned __int64);
    for (unsigned __int64 i = 0; i < nusers; ++i, idx += sizeof(SNSUserID))
        *(SNSUserID *)(buf.Get() + idx) = users[i];
    bcast.Broadcast(*this, buf.Get(), buf.Used(), RAD_SYM("login"), 1);
}
}

namespace NRadEngine {
inline int SNSLeaderboardResponse::Decode(const STcpMsg<SNSLeaderboardResponse> &rec, CJson &leaderboard)
{
    unsigned __int64 ucsz = rec->ucsz;
    CTempArray<char, 0> ucbuf(ucsz);
    RAD_RETURN_ON_ERROR(CSysCompression::Inflate(ucbuf.Get(), ucsz, static_cast<const char *>(rec.buf), rec.size));
    return leaderboard.DecodeFrom(ucbuf.Get(), ucbuf.Size());
}
}

inline void NRadEngine::SNSLogout::Send(CTcpBroadcaster &bcast, const SUuid &login, const SNSUserID &user) {
    loginid = login;
    userid = user;
    bcast.Broadcast(*this, 0, 0, RAD_SYM("login"), 0);
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *SNSRefreshProfileFromServer::TypeName() { return "SNSRefreshProfileFromServer"; }
inline const SMsgReg<SNSRefreshProfileFromServer> &SNSRefreshProfileFromServer::MsgReg() { return SMsgReg<SNSRefreshProfileFromServer>::inst; }
inline const char *SNSPlayerProgressionFromServer::TypeName() { return "SNSPlayerProgressionFromServer"; }
inline const SMsgReg<SNSPlayerProgressionFromServer> &SNSPlayerProgressionFromServer::MsgReg() { return SMsgReg<SNSPlayerProgressionFromServer>::inst; }
inline const char *SNSPlayerRewardsFromServer::TypeName() { return "SNSPlayerRewardsFromServer"; }
inline const SMsgReg<SNSPlayerRewardsFromServer> &SNSPlayerRewardsFromServer::MsgReg() { return SMsgReg<SNSPlayerRewardsFromServer>::inst; }
}

inline unsigned __int64 NRadEngine::SNSRefreshProfileFromServer::TypeSize() { return 16; }
