#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/json/json.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/os/utilities/sysusers_defines.h"
#include <stddef.h>
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { class CTcpBroadcaster; }
namespace NRadEngine { template <class T0> struct STcpMsg; }
namespace NRadEngine { struct SNSLoginProfileResult; }
namespace NRadEngine { struct SNSRefreshProfileResult; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { struct LocalUserID; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { struct SNSProviderID; }
namespace NRadEngine { struct UserAccountID; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { class CNSUser; }
namespace NRadEngine {
class CNSUser {
public:
    class CTraversal;
    ::NRadEngine::CJson data;
    ::NRadEngine::CJson readonlydata;
    ::NRadEngine::CBroadcaster & broadcaster;
    ::NRadEngine::CTcpBroadcaster & tcpbroadcaster;
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::CFixedTable<char,32> noncec;
    ::NRadEngine::CFixedStringT<64> displayname;
    ::NRadEngine::UserAccountID id;
    ::NRadEngine::SNSProviderID providerid;
    ::NRadEngine::LocalUserID localuserid;
    unsigned int dirty : 1;
    unsigned int loginready : 1;
    unsigned int loginpending : 1;
    unsigned int loggedin : 1;
    unsigned int playsonline : 1;
    unsigned int unrestricted : 1;
    unsigned int offline : 1;
    unsigned int unused : 25;
protected:
    void LoginResultCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLoginProfileResult> &);
    void RefreshDataCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSRefreshProfileResult> &);
    virtual void SetLoginInfoInternal(const ::NRadEngine::CFixedStringT<32> &, const ::NRadEngine::CFixedTable<char,32> &, unsigned int);
    virtual void RequestLoginInternal() = 0;
    virtual unsigned int HashedPassword(::NRadEngine::CFixedTable<char,32> &) const;
    virtual void UpdateInternal();
    virtual void ProcessInt(const char *, __int64);
    virtual void ProcessBoolean(const char *, unsigned int);
    virtual void ProcessReal(const char *, float);
    virtual void ProcessString(const char *, const char *);
    virtual void ProcessSymbol(const char *, ::NRadEngine::CSymbol64);
    unsigned int HasLocalData(const char *);
    int LoadLocalData(::NRadEngine::CJson &, const char *);
    void SaveLocalData(const ::NRadEngine::CJson &, const char *);
public:
    CNSUser(::NRadEngine::CBroadcaster &, ::NRadEngine::CTcpBroadcaster &, ::NRadEngine::CSymbol64, ::NRadEngine::LocalUserID);
    virtual ~CNSUser();
    void Initialize(const ::NRadEngine::SUuid &);
    void Update();
    virtual unsigned int LoginInfoRequired() const;
    void SetLoginInfo(const ::NRadEngine::CFixedStringT<32> &, const ::NRadEngine::CFixedTable<char,32> &, unsigned int);
    void RequestLogin();
    const ::NRadEngine::SUuid & LoginId() const;
    ::NRadEngine::SNSProviderID ProviderID() const;
    ::NRadEngine::LocalUserID LocalID() const;
    virtual ::NRadEngine::UserAccountID AccountID() const;
    ::NRadEngine::SNSUserID UserID() const;
    unsigned int IsGuest() const;
    unsigned int HasOnlinePermissions() const;
    unsigned int IsRestricted() const;
    unsigned int NeedsUpdate() const;
    unsigned int NoNetwork() const;
    unsigned int LoggedIn() const;
    unsigned int Offline() const;
    const char * DisplayName() const;
    ::NRadEngine::CFixedStringT<36> UniqueName() const;
    const ::NRadEngine::CFixedTable<char,32> Password() const;
    void SetupDisplayName(::NRadEngine::CNSUser *);
    void CheckNetwork();
    void ShowSystemProfile(::NRadEngine::UserAccountID);
    void SetGuestAccount(::NRadEngine::UserAccountID);
    int Int(const char *, int) const;
    unsigned int Boolean(const char *, unsigned int) const;
    float Real(const char *, float) const;
    ::NRadEngine::CSymbol64 Symbol(const char *, ::NRadEngine::CSymbol64) const;
    void SetInt(const char *, int);
    void SetBoolean(const char *, unsigned int);
    void SetReal(const char *, float);
    void SetString(const char *, const char *);
    void SetSymbol(const char *, ::NRadEngine::CSymbol64);
    virtual void SendData();
    void Traverse(const ::NRadEngine::CJson &);
    ::NRadEngine::CJson & Data();
    const ::NRadEngine::CJson & Data() const;
    const ::NRadEngine::CJson & ReadOnlyData() const;
    void SetDirty();
    void RefreshData();
    void SetOffline(const ::NRadEngine::CJson &, const ::NRadEngine::CJson &, const char *);
};
}
static_assert(sizeof(::NRadEngine::CNSUser) == 200, "sizeof NRadEngine::CNSUser");
static_assert(offsetof(::NRadEngine::CNSUser, data) == 8, "offsetof NRadEngine::CNSUser::data");
static_assert(offsetof(::NRadEngine::CNSUser, readonlydata) == 24, "offsetof NRadEngine::CNSUser::readonlydata");
static_assert(offsetof(::NRadEngine::CNSUser, loginid) == 56, "offsetof NRadEngine::CNSUser::loginid");
static_assert(offsetof(::NRadEngine::CNSUser, noncec) == 72, "offsetof NRadEngine::CNSUser::noncec");
static_assert(offsetof(::NRadEngine::CNSUser, displayname) == 112, "offsetof NRadEngine::CNSUser::displayname");
static_assert(offsetof(::NRadEngine::CNSUser, id) == 176, "offsetof NRadEngine::CNSUser::id");
static_assert(offsetof(::NRadEngine::CNSUser, providerid) == 184, "offsetof NRadEngine::CNSUser::providerid");
static_assert(offsetof(::NRadEngine::CNSUser, localuserid) == 192, "offsetof NRadEngine::CNSUser::localuserid");

inline const ::NRadEngine::CJson & NRadEngine::CNSUser::Data() const { return data; }
