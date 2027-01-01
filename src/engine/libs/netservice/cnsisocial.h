#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cheaparray.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/json/json.h"
#include "engine/libs/netservice/nssocialtypes.h"
#include "engine/libs/netservice/nslobbytypes.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/os/utilities/sysusers_defines.h"
#include <stddef.h>
namespace NRadEngine { struct LocalUserID; }
namespace NRadEngine { struct UserAccountID; }
namespace NRadEngine { enum ESocialStatus : int { eUninitialized = 0, eCreating = 1, eJoining = 2, eReady = 3 }; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { enum ENSLobbyType : unsigned char; }
namespace NRadEngine { class CJson; }
namespace NRadEngine {
enum ESocialJoinError : int { eUnknown = 0, eNotFound = 1, eTimeout = 2, eLocked = 3, eFull = 4 };
}
namespace NRadEngine {
class CNSISocial {
public:
    struct SUpdateParameters {
    public:
        unsigned int allowrecovery : 1;
        unsigned int unused : 31;
        SUpdateParameters();
    };
    struct SCallbacks {
        ::NRadEngine::CDelegate<void> hostchangedcb;
        ::NRadEngine::CDelegate<void,::NRadEngine::ESocialJoinError> joinerrorcb;
        ::NRadEngine::CDelegate<unsigned int,::NRadEngine::LocalUserID,unsigned int> invitationcb;
        ::NRadEngine::CDelegate<void> kickedcb;
        ::NRadEngine::CDelegate<void,::NRadEngine::UserAccountID,char const*> memberjoinedcb;
        ::NRadEngine::CDelegate<void,::NRadEngine::UserAccountID,char const*> memberleftcb;
        SCallbacks() noexcept;
    };
    ::NRadEngine::CDelegate<void> hostchangedcb;
    ::NRadEngine::CDelegate<void,::NRadEngine::ESocialJoinError> joinerrorcb;
    ::NRadEngine::CDelegate<unsigned int,::NRadEngine::LocalUserID,unsigned int> invitationcb;
    ::NRadEngine::CDelegate<void> kickedcb;
    ::NRadEngine::CDelegate<void,::NRadEngine::UserAccountID,char const*> memberjoinedcb;
    ::NRadEngine::CDelegate<void,::NRadEngine::UserAccountID,char const*> memberleftcb;
    ::NRadEngine::CJson data;
    unsigned int nlocalmembers;
    unsigned int nmembers;
    ::NRadEngine::CBitMap membersdirty;
    ::NRadEngine::CHeapArray<::NRadEngine::CJson,1> membersdata;
    ::NRadEngine::SUuid lobbyid;
    unsigned short team;
    ::NRadEngine::ENSLobbyType lobbytype;
    ::NRadEngine::SPad<1> pad;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
protected:
    virtual void MoveMember(unsigned int, unsigned int);
    unsigned int AddLocalMember();
    void RemoveLocalMember(unsigned int);
    virtual void ShareData() = 0;
    virtual void ShareData(unsigned int) = 0;
public:
    CNSISocial();
    virtual int Initialize(unsigned int);
    virtual void Reset();
    virtual void Shutdown();
    virtual void Update(const ::NRadEngine::CNSISocial::SUpdateParameters &);
    void SetCallbacks(const ::NRadEngine::CNSISocial::SCallbacks &);
    void ClearCallbacks();
    virtual void AddMember(::NRadEngine::LocalUserID) = 0;
    virtual void RemoveMember(::NRadEngine::LocalUserID) = 0;
    virtual void Leave() = 0;
    virtual void PassOwnership(unsigned int) = 0;
    void PassOwnership(::NRadEngine::UserAccountID);
    virtual void Kick(unsigned int) = 0;
    void Kick(::NRadEngine::UserAccountID);
    ::NRadEngine::ESocialStatus Status() const;
    virtual unsigned int Ready() const = 0;
    virtual unsigned int Joinable() const = 0;
    virtual ::NRadEngine::UserAccountID Host() const = 0;
    virtual unsigned int IsHost() const = 0;
    virtual unsigned __int64 Id() const = 0;
    SUuid LobbyId() const { return IsHost() ? lobbyid : SUuid(CUuidString(data.TString("lobbyid", CUuidString::kInvalid, 0))); }
    unsigned short Team() const;
    ::NRadEngine::ENSLobbyType LobbyType() const;
    const ::NRadEngine::CJson & Data() const;
    virtual void SetJoinable(unsigned int);
    ::NRadEngine::CJson & DataWritable();
    virtual ::NRadEngine::UserAccountID MemberId(unsigned int) const = 0;
    virtual const char * MemberName(unsigned int) const;
    virtual ::NRadEngine::LocalUserID LocalId(unsigned int) const = 0;
    unsigned int IsLocal(unsigned int) const;
    unsigned int IsLocal(::NRadEngine::UserAccountID) const;
    unsigned int IsMember(::NRadEngine::UserAccountID) const;
    unsigned int MemberMax() const;
    virtual unsigned int MemberCount() const;
    unsigned int MemberCountPlusGuests() const;
    virtual unsigned int LocalMemberCount() const;
    unsigned int LocalMemberCountPlusGuests() const;
    unsigned int RemoteMemberCount() const;
    unsigned int RemoteMemberCountPlusGuests() const;
    const ::NRadEngine::CJson & MemberData(unsigned int) const;
    const ::NRadEngine::CJson * MemberData(::NRadEngine::UserAccountID) const;
    virtual ::NRadEngine::CJson * MemberDataWritable(::NRadEngine::LocalUserID) = 0;
    ::NRadEngine::CJson & MemberDataWritable(unsigned int);
    virtual void EnterLobby(const ::NRadEngine::SUuid &, unsigned short, ::NRadEngine::ENSLobbyType);
    virtual void ExitLobby();
    virtual void EnterGame(const ::NRadEngine::SUuid &);
    virtual void ExitGame();
    virtual void OpenSendInviteUI(::NRadEngine::LocalUserID) = 0;
    virtual void OpenRecvInviteUI(::NRadEngine::LocalUserID) = 0;
    virtual unsigned int RefreshingFriends() const;
    virtual void RefreshFriends();
    virtual unsigned int FriendCount() const;
    virtual ::NRadEngine::UserAccountID FriendId(unsigned int) const;
    virtual const char * FriendName(unsigned int) const;
    virtual const char * FriendStatus(unsigned int) const;
    virtual unsigned int RefreshingInvitableUsers() const;
    virtual void RefreshInvitableUsers();
    virtual unsigned int InvitableUserCount() const;
    virtual ::NRadEngine::UserAccountID InvitableUserId(unsigned int) const;
    virtual const char * InvitableUserName(unsigned int) const;
    virtual const char * InvitableUserStatus(unsigned int) const;
    virtual void SendInvite(unsigned int);
    unsigned int InvitableUser(UserAccountID id) const
    {
        for (unsigned int i = 0, iused = InvitableUserCount(); i < iused; ++i) {
            if (InvitableUserId(i) == id)
                return i;
        }
        return (unsigned int)-1;
    }
    virtual unsigned int RefreshingInvites() const;
    virtual void RefreshInvites();
    virtual unsigned int InviteCount() const;
    virtual const char * InviteSender(unsigned int) const;
    virtual __int64 InviteSentTime(unsigned int) const;
    virtual void AcceptInvite(unsigned int);
    virtual void DismissInvite(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CNSISocial) == 312, "sizeof NRadEngine::CNSISocial");
static_assert(offsetof(::NRadEngine::CNSISocial, hostchangedcb) == 8, "offsetof NRadEngine::CNSISocial::hostchangedcb");
static_assert(offsetof(::NRadEngine::CNSISocial, joinerrorcb) == 40, "offsetof NRadEngine::CNSISocial::joinerrorcb");
static_assert(offsetof(::NRadEngine::CNSISocial, invitationcb) == 72, "offsetof NRadEngine::CNSISocial::invitationcb");
static_assert(offsetof(::NRadEngine::CNSISocial, kickedcb) == 104, "offsetof NRadEngine::CNSISocial::kickedcb");
static_assert(offsetof(::NRadEngine::CNSISocial, memberjoinedcb) == 136, "offsetof NRadEngine::CNSISocial::memberjoinedcb");
static_assert(offsetof(::NRadEngine::CNSISocial, memberleftcb) == 168, "offsetof NRadEngine::CNSISocial::memberleftcb");
static_assert(offsetof(::NRadEngine::CNSISocial, data) == 200, "offsetof NRadEngine::CNSISocial::data");
static_assert(offsetof(::NRadEngine::CNSISocial, nlocalmembers) == 216, "offsetof NRadEngine::CNSISocial::nlocalmembers");
static_assert(offsetof(::NRadEngine::CNSISocial, nmembers) == 220, "offsetof NRadEngine::CNSISocial::nmembers");
static_assert(offsetof(::NRadEngine::CNSISocial, membersdirty) == 224, "offsetof NRadEngine::CNSISocial::membersdirty");
static_assert(offsetof(::NRadEngine::CNSISocial, membersdata) == 264, "offsetof NRadEngine::CNSISocial::membersdata");
static_assert(offsetof(::NRadEngine::CNSISocial, lobbyid) == 288, "offsetof NRadEngine::CNSISocial::lobbyid");
static_assert(offsetof(::NRadEngine::CNSISocial, team) == 304, "offsetof NRadEngine::CNSISocial::team");
static_assert(offsetof(::NRadEngine::CNSISocial, lobbytype) == 306, "offsetof NRadEngine::CNSISocial::lobbytype");
static_assert(offsetof(::NRadEngine::CNSISocial, pad) == 307, "offsetof NRadEngine::CNSISocial::pad");
static_assert(offsetof(::NRadEngine::CNSISocial, flags) == 308, "offsetof NRadEngine::CNSISocial::flags");
static_assert(sizeof(::NRadEngine::CNSISocial::SCallbacks) == 192, "sizeof NRadEngine::CNSISocial::SCallbacks");
static_assert(offsetof(::NRadEngine::CNSISocial::SCallbacks, hostchangedcb) == 0, "offsetof NRadEngine::CNSISocial::SCallbacks::hostchangedcb");
static_assert(offsetof(::NRadEngine::CNSISocial::SCallbacks, joinerrorcb) == 32, "offsetof NRadEngine::CNSISocial::SCallbacks::joinerrorcb");
static_assert(offsetof(::NRadEngine::CNSISocial::SCallbacks, invitationcb) == 64, "offsetof NRadEngine::CNSISocial::SCallbacks::invitationcb");
static_assert(offsetof(::NRadEngine::CNSISocial::SCallbacks, kickedcb) == 96, "offsetof NRadEngine::CNSISocial::SCallbacks::kickedcb");
static_assert(offsetof(::NRadEngine::CNSISocial::SCallbacks, memberjoinedcb) == 128, "offsetof NRadEngine::CNSISocial::SCallbacks::memberjoinedcb");
static_assert(offsetof(::NRadEngine::CNSISocial::SCallbacks, memberleftcb) == 160, "offsetof NRadEngine::CNSISocial::SCallbacks::memberleftcb");
static_assert(sizeof(::NRadEngine::CNSISocial::SUpdateParameters) == 4, "sizeof NRadEngine::CNSISocial::SUpdateParameters");
inline NRadEngine::CNSISocial::SUpdateParameters::SUpdateParameters() : allowrecovery(1), unused(0) {}

namespace NRadEngine {
inline unsigned short CNSISocial::Team() const { return IsHost() ? team : (unsigned short)data.Int("team", 0xffff, 0); }
inline const CJson &CNSISocial::MemberData(unsigned int idx) const { RAD_ASSERT(i < MemberCount()); return membersdata[idx]; }
}

namespace NRadEngine {
inline CNSISocial::SCallbacks::SCallbacks() noexcept
    : hostchangedcb(nullptr), joinerrorcb(nullptr), invitationcb(nullptr), kickedcb(nullptr), memberjoinedcb(nullptr), memberleftcb(nullptr) {}
inline void CNSISocial::SetCallbacks(const SCallbacks &cbs) {
    hostchangedcb = cbs.hostchangedcb;
    joinerrorcb = cbs.joinerrorcb;
    invitationcb = cbs.invitationcb;
    kickedcb = cbs.kickedcb;
    memberjoinedcb = cbs.memberjoinedcb;
    memberleftcb = cbs.memberleftcb;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CNSISocial::IsLocal(unsigned int i) const { RAD_ASSERT(i < MemberCount()); return i < LocalMemberCount(); }
}

namespace NRadEngine {
inline unsigned int CNSISocial::IsMember(UserAccountID id) const {
    for (unsigned int i = 0; i < MemberCount(); ++i) {
        if (MemberId(i) == id) return 1;
    }
    return 0;
}
}

namespace NRadEngine {
inline ESocialStatus CNSISocial::Status() const {
    if (flags.True(4))
        return eCreating;
    if (flags.True(8))
        return eJoining;
    return Ready() ? eReady : eUninitialized;
}
inline ENSLobbyType CNSISocial::LobbyType() const { return IsHost() ? lobbytype : (ENSLobbyType)data.Int("lobbytype", eUnassigned, 0); }
}
