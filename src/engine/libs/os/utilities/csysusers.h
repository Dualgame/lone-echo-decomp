#pragma once

namespace NRadEngine { struct LocalUserID; }
namespace NRadEngine { struct UserAccountID; }
namespace NRadEngine {
class CSysUsers {
public:
    static void Initialize(const char *);
    static void Shutdown();
    static ::NRadEngine::LocalUserID GetLocalID(unsigned __int64);
    static int GetSystemID(::NRadEngine::LocalUserID);
    static int GetSystemIDByIndex(unsigned __int64);
    static ::NRadEngine::UserAccountID GetAccountIDByIndex(unsigned __int64);
    static ::NRadEngine::UserAccountID GetAccountID(::NRadEngine::LocalUserID);
    static const char * GetOnlineID(::NRadEngine::LocalUserID);
    static const char * GetOfflineID(::NRadEngine::LocalUserID);
    static unsigned __int64 GetNumUsers();
    static unsigned int IsOnlineUser(::NRadEngine::LocalUserID);
    static ::NRadEngine::LocalUserID Sponsor(::NRadEngine::LocalUserID);
    static unsigned int HasOnlinePermissions(::NRadEngine::LocalUserID);
    static unsigned int IsRestricted(::NRadEngine::LocalUserID);
    static void CheckNetwork(::NRadEngine::LocalUserID);
    static unsigned int NeedsUpdate(::NRadEngine::LocalUserID);
    static unsigned int NoNetwork(::NRadEngine::LocalUserID);
    static void ShowSystemProfile(::NRadEngine::LocalUserID, ::NRadEngine::UserAccountID);
    static void RegisterUserSignInCallback(void (*)(::NRadEngine::LocalUserID));
    static void RegisterUserSignOutCallback(void (*)(::NRadEngine::LocalUserID));
    static void RegisterUserListResetCallback(void (*)());
    static void RegisterNetworkSignInCallback(void (*)(::NRadEngine::LocalUserID));
    static void RegisterNetworkSignOutCallback(void (*)(::NRadEngine::LocalUserID));
    static unsigned int BeginOnlinePermissionCheck(::NRadEngine::LocalUserID);
    static unsigned int UpdateOnlinePermissionCheck(unsigned int &);
    static void CancelOnlinePermissionCheck();
    static void Update();
};
}
static_assert(sizeof(::NRadEngine::CSysUsers) == 1, "sizeof NRadEngine::CSysUsers");

inline void NRadEngine::CSysUsers::CancelOnlinePermissionCheck() {}
inline unsigned __int64 NRadEngine::CSysUsers::GetNumUsers() { return 4; }
inline void NRadEngine::CSysUsers::Update() {}
