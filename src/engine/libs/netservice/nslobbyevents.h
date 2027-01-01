#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/netservice/nsevents.h"
#include "engine/libs/netservice/nslobbytypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { struct SNSLobbyHostConnected; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SNSLobbyHostConnectFailed; }
namespace NRadEngine { struct SNSLobbyHostDisconnected; }
namespace NRadEngine { struct SNSLobbyLeft; }
namespace NRadEngine { struct SNSLobbyRegistrationSuccess; }
namespace NRadEngine { struct SNSLobbyRegistrationFailure; }
namespace NRadEngine { struct SNSLobbySessionStarting; }
namespace NRadEngine { struct SPacketEncoderConfig; }
namespace NRadEngine { struct SNSLobbyEncoding; }
namespace NRadEngine { struct SNSLobbySessionSuccessv3; }
namespace NRadEngine { struct SNSLobbySessionFailurev2; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { struct SNSLobbySessionError; }
namespace NRadEngine { struct SNSLobbyJoinAcceptedv2; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { struct SNSLobbyEntrantSession; }
namespace NRadEngine { struct SNSLobbyJoinComplete; }
namespace NRadEngine { struct SNSLobbyJoinRejected; }
namespace NRadEngine { struct SNSLobbyAddEntrantAcceptedv2; }
namespace NRadEngine { struct SNSLobbyAddEntrantRejectedv2; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { struct SNSLobbyEntrantAdded; }
namespace NRadEngine { struct SNSLobbyEntrantAccepted; }
namespace NRadEngine { struct SNSLobbyEntrantSlotChanged; }
namespace NRadEngine { struct SNSLobbyRemovingEntrant; }
namespace NRadEngine { struct SNSLobbyChatEntry; }
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { struct SNSLobbyVoiceEntry; }
namespace NRadEngine { struct SNSLobbyOwnerDataChanged; }
namespace NRadEngine { struct SNSLobbyEntrantDataChanged; }
#include "engine/libs/netservice/nslobbytypes.h"
namespace NRadEngine {
struct SNSLobbyEntrantSession {
public:
    ::NRadEngine::SNSEntrantID entrantid;
    ::NRadEngine::SUuid plrsessionid;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantSession) == 32, "sizeof NRadEngine::SNSLobbyEntrantSession");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantSession, entrantid) == 0, "offsetof NRadEngine::SNSLobbyEntrantSession::entrantid");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantSession, plrsessionid) == 16, "offsetof NRadEngine::SNSLobbyEntrantSession::plrsessionid");
namespace NRadEngine {
struct SNSLobbyHostConnected {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyHostConnected> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SPeer hostpeer;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyHostConnected) == 8, "sizeof NRadEngine::SNSLobbyHostConnected");
static_assert(offsetof(::NRadEngine::SNSLobbyHostConnected, hostpeer) == 0, "offsetof NRadEngine::SNSLobbyHostConnected::hostpeer");
namespace NRadEngine {
struct SNSLobbyHostConnectFailed {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyHostConnectFailed> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyHostConnectFailed) == 1, "sizeof NRadEngine::SNSLobbyHostConnectFailed");
namespace NRadEngine {
struct SNSLobbyHostDisconnected {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyHostDisconnected> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyHostDisconnected) == 1, "sizeof NRadEngine::SNSLobbyHostDisconnected");
namespace NRadEngine {
struct SNSLobbyLeft {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyLeft> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SPeer hostpeer;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyLeft) == 8, "sizeof NRadEngine::SNSLobbyLeft");
static_assert(offsetof(::NRadEngine::SNSLobbyLeft, hostpeer) == 0, "offsetof NRadEngine::SNSLobbyLeft::hostpeer");
namespace NRadEngine {
struct SNSLobbyRegistrationSuccess {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyRegistrationSuccess> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 serverid;
    ::NRadEngine::CSysNet::TIpv4Addr extipaddr;
    ::NRadEngine::SPad<4> pad;
    SNSLobbyRegistrationSuccess(unsigned __int64, ::NRadEngine::CSysNet::TIpv4Addr);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyRegistrationSuccess) == 16, "sizeof NRadEngine::SNSLobbyRegistrationSuccess");
static_assert(offsetof(::NRadEngine::SNSLobbyRegistrationSuccess, serverid) == 0, "offsetof NRadEngine::SNSLobbyRegistrationSuccess::serverid");
static_assert(offsetof(::NRadEngine::SNSLobbyRegistrationSuccess, extipaddr) == 8, "offsetof NRadEngine::SNSLobbyRegistrationSuccess::extipaddr");
static_assert(offsetof(::NRadEngine::SNSLobbyRegistrationSuccess, pad) == 12, "offsetof NRadEngine::SNSLobbyRegistrationSuccess::pad");
namespace NRadEngine {
struct SNSLobbyRegistrationFailure {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyRegistrationFailure> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::ENSHandshakeResult result;
    const char * ResultString() const;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyRegistrationFailure) == 1, "sizeof NRadEngine::SNSLobbyRegistrationFailure");
static_assert(offsetof(::NRadEngine::SNSLobbyRegistrationFailure, result) == 0, "offsetof NRadEngine::SNSLobbyRegistrationFailure::result");
namespace NRadEngine {
struct SNSLobbySessionStarting {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbySessionStarting> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbySessionStarting) == 1, "sizeof NRadEngine::SNSLobbySessionStarting");
namespace NRadEngine {
struct SNSLobbyEncoding {
public:
    union {
        unsigned __int64 opts = 0;
        struct {
            unsigned __int64 encryption : 1;
            unsigned __int64 integrity : 1;
            unsigned __int64 hashsize : 12;
            unsigned __int64 hashiter : 12;
            unsigned __int64 hashsecretsize : 12;
            unsigned __int64 cryptsecretsize : 12;
            unsigned __int64 streamsecretsize : 12;
            unsigned __int64 : 2;
        };
    };
    static unsigned int BindSecret(const void * &, const char * &, unsigned int);
    static void Fill(::NRadEngine::SPacketEncoderConfig &, const ::NRadEngine::SNSLobbyEncoding &, const char * &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEncoding) == 8, "sizeof NRadEngine::SNSLobbyEncoding");
static_assert(offsetof(::NRadEngine::SNSLobbyEncoding, opts) == 0, "offsetof NRadEngine::SNSLobbyEncoding::opts");
namespace NRadEngine {
struct SNSLobbySessionSuccessv3 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbySessionSuccessv3> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SUuid gamesessionuuid;
    ::NRadEngine::CSysNet::TIpv4Addr intipaddr;
    ::NRadEngine::CSysNet::TIpv4Addr extipaddr;
    ::NRadEngine::CSysNet::TPort port;
    unsigned short teamidx;
    ::NRadEngine::ENSLobbyType lobbytype;
    ::NRadEngine::SPad<3> pad;
    ::NRadEngine::SNSLobbyEncoding encserver;
    ::NRadEngine::SNSLobbyEncoding encclient;
    void FillEncoding(::NRadEngine::SPacketEncoderConfig &, ::NRadEngine::SPacketEncoderConfig &, const void *) const;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbySessionSuccessv3) == 48, "sizeof NRadEngine::SNSLobbySessionSuccessv3");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, gamesessionuuid) == 0, "offsetof NRadEngine::SNSLobbySessionSuccessv3::gamesessionuuid");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, intipaddr) == 16, "offsetof NRadEngine::SNSLobbySessionSuccessv3::intipaddr");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, extipaddr) == 20, "offsetof NRadEngine::SNSLobbySessionSuccessv3::extipaddr");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, port) == 24, "offsetof NRadEngine::SNSLobbySessionSuccessv3::port");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, teamidx) == 26, "offsetof NRadEngine::SNSLobbySessionSuccessv3::teamidx");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, lobbytype) == 28, "offsetof NRadEngine::SNSLobbySessionSuccessv3::lobbytype");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, pad) == 29, "offsetof NRadEngine::SNSLobbySessionSuccessv3::pad");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, encserver) == 32, "offsetof NRadEngine::SNSLobbySessionSuccessv3::encserver");
static_assert(offsetof(::NRadEngine::SNSLobbySessionSuccessv3, encclient) == 40, "offsetof NRadEngine::SNSLobbySessionSuccessv3::encclient");
namespace NRadEngine {
struct SNSLobbySessionFailurev2 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbySessionFailurev2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SUuid gamesessionuuid;
    ::NRadEngine::ENSLobbySessionFailureReason reason;
    ::NRadEngine::SPad<3> reasonpad;
    SNSLobbySessionFailurev2(const ::NRadEngine::SUuid &, ::NRadEngine::ENSLobbySessionFailureReason);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbySessionFailurev2) == 20, "sizeof NRadEngine::SNSLobbySessionFailurev2");
static_assert(offsetof(::NRadEngine::SNSLobbySessionFailurev2, gamesessionuuid) == 0, "offsetof NRadEngine::SNSLobbySessionFailurev2::gamesessionuuid");
static_assert(offsetof(::NRadEngine::SNSLobbySessionFailurev2, reason) == 16, "offsetof NRadEngine::SNSLobbySessionFailurev2::reason");
static_assert(offsetof(::NRadEngine::SNSLobbySessionFailurev2, reasonpad) == 17, "offsetof NRadEngine::SNSLobbySessionFailurev2::reasonpad");
namespace NRadEngine {
struct SNSLobbySessionError {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbySessionError> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbySessionError) == 1, "sizeof NRadEngine::SNSLobbySessionError");
namespace NRadEngine {
struct SNSLobbyJoinAcceptedv2 {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyJoinAcceptedv2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void Batch(::NRadEngine::CBroadcaster &, const ::NRadEngine::CArrayView<::NRadEngine::SNSLobbyEntrantSession const,0> &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinAcceptedv2) == 1, "sizeof NRadEngine::SNSLobbyJoinAcceptedv2");
namespace NRadEngine {
struct SNSLobbyJoinComplete {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyJoinComplete> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinComplete) == 1, "sizeof NRadEngine::SNSLobbyJoinComplete");
namespace NRadEngine {
struct SNSLobbyJoinRejected {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyJoinRejected> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SUuid gamesessionid;
    ::NRadEngine::ENSPlayerSessionError error;
    ::NRadEngine::SPad<3> errorpad;
    SNSLobbyJoinRejected(const ::NRadEngine::SUuid &, ::NRadEngine::ENSPlayerSessionError);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinRejected) == 20, "sizeof NRadEngine::SNSLobbyJoinRejected");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinRejected, gamesessionid) == 0, "offsetof NRadEngine::SNSLobbyJoinRejected::gamesessionid");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinRejected, error) == 16, "offsetof NRadEngine::SNSLobbyJoinRejected::error");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinRejected, errorpad) == 17, "offsetof NRadEngine::SNSLobbyJoinRejected::errorpad");
namespace NRadEngine {
struct SNSLobbyAddEntrantAcceptedv2 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyAddEntrantAcceptedv2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SNSLobbyEntrantSession etrsession;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyAddEntrantAcceptedv2) == 32, "sizeof NRadEngine::SNSLobbyAddEntrantAcceptedv2");
static_assert(offsetof(::NRadEngine::SNSLobbyAddEntrantAcceptedv2, etrsession) == 0, "offsetof NRadEngine::SNSLobbyAddEntrantAcceptedv2::etrsession");
namespace NRadEngine {
struct SNSLobbyAddEntrantRejectedv2 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyAddEntrantRejectedv2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::ENSPlayerSessionError error;
    ::NRadEngine::SPad<7> pad;
    ::NRadEngine::SNSUserID userid;
    SNSLobbyAddEntrantRejectedv2(::NRadEngine::ENSPlayerSessionError, const ::NRadEngine::SNSUserID &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyAddEntrantRejectedv2) == 24, "sizeof NRadEngine::SNSLobbyAddEntrantRejectedv2");
static_assert(offsetof(::NRadEngine::SNSLobbyAddEntrantRejectedv2, error) == 0, "offsetof NRadEngine::SNSLobbyAddEntrantRejectedv2::error");
static_assert(offsetof(::NRadEngine::SNSLobbyAddEntrantRejectedv2, pad) == 1, "offsetof NRadEngine::SNSLobbyAddEntrantRejectedv2::pad");
static_assert(offsetof(::NRadEngine::SNSLobbyAddEntrantRejectedv2, userid) == 8, "offsetof NRadEngine::SNSLobbyAddEntrantRejectedv2::userid");
namespace NRadEngine {
struct SNSLobbyEntrantAdded {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyEntrantAdded> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantAdded) == 8, "sizeof NRadEngine::SNSLobbyEntrantAdded");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantAdded, slot) == 0, "offsetof NRadEngine::SNSLobbyEntrantAdded::slot");
namespace NRadEngine {
struct SNSLobbyEntrantAccepted {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyEntrantAccepted> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantAccepted) == 8, "sizeof NRadEngine::SNSLobbyEntrantAccepted");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantAccepted, slot) == 0, "offsetof NRadEngine::SNSLobbyEntrantAccepted::slot");
namespace NRadEngine {
struct SNSLobbyEntrantSlotChanged {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyEntrantSlotChanged> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 oldslot;
    unsigned __int64 newslot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantSlotChanged) == 16, "sizeof NRadEngine::SNSLobbyEntrantSlotChanged");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantSlotChanged, oldslot) == 0, "offsetof NRadEngine::SNSLobbyEntrantSlotChanged::oldslot");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantSlotChanged, newslot) == 8, "offsetof NRadEngine::SNSLobbyEntrantSlotChanged::newslot");
namespace NRadEngine {
struct SNSLobbyRemovingEntrant {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyRemovingEntrant> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyRemovingEntrant) == 8, "sizeof NRadEngine::SNSLobbyRemovingEntrant");
static_assert(offsetof(::NRadEngine::SNSLobbyRemovingEntrant, slot) == 0, "offsetof NRadEngine::SNSLobbyRemovingEntrant::slot");
namespace NRadEngine {
struct SNSLobbyChatEntry {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyChatEntry> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, unsigned __int64, const char *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyChatEntry) == 8, "sizeof NRadEngine::SNSLobbyChatEntry");
static_assert(offsetof(::NRadEngine::SNSLobbyChatEntry, slot) == 0, "offsetof NRadEngine::SNSLobbyChatEntry::slot");
namespace NRadEngine {
struct SNSLobbyVoiceEntry {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyVoiceEntry> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned int slot;
    unsigned int mask;
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, unsigned int, const char *, unsigned __int64, int);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyVoiceEntry) == 8, "sizeof NRadEngine::SNSLobbyVoiceEntry");
static_assert(offsetof(::NRadEngine::SNSLobbyVoiceEntry, slot) == 0, "offsetof NRadEngine::SNSLobbyVoiceEntry::slot");
static_assert(offsetof(::NRadEngine::SNSLobbyVoiceEntry, mask) == 4, "offsetof NRadEngine::SNSLobbyVoiceEntry::mask");
namespace NRadEngine {
struct SNSLobbyOwnerDataChanged {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyOwnerDataChanged> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyOwnerDataChanged) == 1, "sizeof NRadEngine::SNSLobbyOwnerDataChanged");
namespace NRadEngine {
struct SNSLobbyEntrantDataChanged {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyEntrantDataChanged> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantDataChanged) == 8, "sizeof NRadEngine::SNSLobbyEntrantDataChanged");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantDataChanged, slot) == 0, "offsetof NRadEngine::SNSLobbyEntrantDataChanged::slot");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyAddEntrantAcceptedv2::TypeId() { return RAD_SYM("SNSLobbyAddEntrantAcceptedv2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyAddEntrantRejectedv2::TypeId() { return RAD_SYM("SNSLobbyAddEntrantRejectedv2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyChatEntry::TypeId() { return RAD_SYM("SNSLobbyChatEntry"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyEntrantAccepted::TypeId() { return RAD_SYM("SNSLobbyEntrantAccepted"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyEntrantAdded::TypeId() { return RAD_SYM("SNSLobbyEntrantAdded"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyEntrantDataChanged::TypeId() { return RAD_SYM("SNSLobbyEntrantDataChanged"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyEntrantSlotChanged::TypeId() { return RAD_SYM("SNSLobbyEntrantSlotChanged"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyHostConnectFailed::TypeId() { return RAD_SYM("SNSLobbyHostConnectFailed"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyHostConnected::TypeId() { return RAD_SYM("SNSLobbyHostConnected"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyHostDisconnected::TypeId() { return RAD_SYM("SNSLobbyHostDisconnected"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyJoinAcceptedv2::TypeId() { return RAD_SYM("SNSLobbyJoinAcceptedv2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyJoinComplete::TypeId() { return RAD_SYM("SNSLobbyJoinComplete"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyJoinRejected::TypeId() { return RAD_SYM("SNSLobbyJoinRejected"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyLeft::TypeId() { return RAD_SYM("SNSLobbyLeft"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyOwnerDataChanged::TypeId() { return RAD_SYM("SNSLobbyOwnerDataChanged"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyRegistrationFailure::TypeId() { return RAD_SYM("SNSLobbyRegistrationFailure"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyRegistrationSuccess::TypeId() { return RAD_SYM("SNSLobbyRegistrationSuccess"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyRemovingEntrant::TypeId() { return RAD_SYM("SNSLobbyRemovingEntrant"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbySessionError::TypeId() { return RAD_SYM("SNSLobbySessionError"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbySessionFailurev2::TypeId() { return RAD_SYM("SNSLobbySessionFailurev2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbySessionStarting::TypeId() { return RAD_SYM("SNSLobbySessionStarting"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbySessionSuccessv3::TypeId() { return RAD_SYM("SNSLobbySessionSuccessv3"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyVoiceEntry::TypeId() { return RAD_SYM("SNSLobbyVoiceEntry"); }
}

inline const char * NRadEngine::SNSLobbySessionFailurev2::TypeName() { return "SNSLobbySessionFailurev2"; }
inline const char * NRadEngine::SNSLobbyHostConnectFailed::TypeName() { return "SNSLobbyHostConnectFailed"; }
inline const char * NRadEngine::SNSLobbyHostConnected::TypeName() { return "SNSLobbyHostConnected"; }

#include "engine/libs/broadcast/cbroadcaster.h"
namespace NRadEngine {
inline SNSLobbyJoinRejected::SNSLobbyJoinRejected(const SUuid &gamesessionid, ENSPlayerSessionError error)
    : gamesessionid(gamesessionid), error(error), errorpad(0) {}
inline SNSLobbyAddEntrantRejectedv2::SNSLobbyAddEntrantRejectedv2(ENSPlayerSessionError error, const SNSUserID &userid)
    : error(error), pad(0), userid(userid) {}
inline void SNSLobbyChatEntry::Send(CBroadcaster &broadcaster, SPeer peer, unsigned __int64 slot, const char *message, unsigned __int64 messagesize) {
    RAD_ASSERT(message == nullptr || message[messagesize - 1] == '\0');
    this->slot = slot;
    broadcaster.Broadcast(*this, message, messagesize, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
}
inline void SNSLobbyVoiceEntry::Send(CBroadcaster &broadcaster, SPeer peer, unsigned int slot, const char *data, unsigned __int64 size, int mask) {
    RAD_ASSERT(peer != SPeer::kInvalidPeer && data != nullptr && size != size && mask != 0);
    this->slot = slot;
    this->mask = mask;
    broadcaster.Broadcast(*this, data, size, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
}
inline const char *SNSLobbySessionStarting::TypeName() { return "SNSLobbySessionStarting"; }
inline const char *SNSLobbyAddEntrantRejectedv2::TypeName() { return "SNSLobbyAddEntrantRejectedv2"; }
inline const char *SNSLobbyOwnerDataChanged::TypeName() { return "SNSLobbyOwnerDataChanged"; }
inline const char *SNSLobbyEntrantSlotChanged::TypeName() { return "SNSLobbyEntrantSlotChanged"; }
}

inline const char * NRadEngine::SNSLobbyHostDisconnected::TypeName() { return "SNSLobbyHostDisconnected"; }
inline const char * NRadEngine::SNSLobbyRemovingEntrant::TypeName() { return "SNSLobbyRemovingEntrant"; }

namespace NRadEngine {
inline const char *SNSLobbyEntrantAccepted::TypeName() { return "SNSLobbyEntrantAccepted"; }
inline const char *SNSLobbyEntrantAdded::TypeName() { return "SNSLobbyEntrantAdded"; }
inline const char *SNSLobbyEntrantDataChanged::TypeName() { return "SNSLobbyEntrantDataChanged"; }
inline SNSLobbyRegistrationSuccess::SNSLobbyRegistrationSuccess(unsigned __int64 serverid, CSysNet::TIpv4Addr extipaddr) : serverid(serverid), extipaddr(extipaddr), pad(0) {}
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const SMsgReg<SNSLobbyHostConnected> &SNSLobbyHostConnected::MsgReg() { return SMsgReg<SNSLobbyHostConnected>::inst; }
inline const SMsgReg<SNSLobbyHostConnectFailed> &SNSLobbyHostConnectFailed::MsgReg() { return SMsgReg<SNSLobbyHostConnectFailed>::inst; }
inline const SMsgReg<SNSLobbyHostDisconnected> &SNSLobbyHostDisconnected::MsgReg() { return SMsgReg<SNSLobbyHostDisconnected>::inst; }
inline const char *SNSLobbyLeft::TypeName() { return "SNSLobbyLeft"; }
inline const SMsgReg<SNSLobbyLeft> &SNSLobbyLeft::MsgReg() { return SMsgReg<SNSLobbyLeft>::inst; }
inline const char *SNSLobbyRegistrationSuccess::TypeName() { return "SNSLobbyRegistrationSuccess"; }
inline const SMsgReg<SNSLobbyRegistrationSuccess> &SNSLobbyRegistrationSuccess::MsgReg() { return SMsgReg<SNSLobbyRegistrationSuccess>::inst; }
inline const char *SNSLobbyRegistrationFailure::TypeName() { return "SNSLobbyRegistrationFailure"; }
inline const SMsgReg<SNSLobbyRegistrationFailure> &SNSLobbyRegistrationFailure::MsgReg() { return SMsgReg<SNSLobbyRegistrationFailure>::inst; }
inline const SMsgReg<SNSLobbySessionStarting> &SNSLobbySessionStarting::MsgReg() { return SMsgReg<SNSLobbySessionStarting>::inst; }
inline const char *SNSLobbySessionSuccessv3::TypeName() { return "SNSLobbySessionSuccessv3"; }
inline const SMsgReg<SNSLobbySessionSuccessv3> &SNSLobbySessionSuccessv3::MsgReg() { return SMsgReg<SNSLobbySessionSuccessv3>::inst; }
inline const SMsgReg<SNSLobbySessionFailurev2> &SNSLobbySessionFailurev2::MsgReg() { return SMsgReg<SNSLobbySessionFailurev2>::inst; }
inline const char *SNSLobbySessionError::TypeName() { return "SNSLobbySessionError"; }
inline const SMsgReg<SNSLobbySessionError> &SNSLobbySessionError::MsgReg() { return SMsgReg<SNSLobbySessionError>::inst; }
inline const char *SNSLobbyJoinAcceptedv2::TypeName() { return "SNSLobbyJoinAcceptedv2"; }
inline const SMsgReg<SNSLobbyJoinAcceptedv2> &SNSLobbyJoinAcceptedv2::MsgReg() { return SMsgReg<SNSLobbyJoinAcceptedv2>::inst; }
inline const char *SNSLobbyJoinComplete::TypeName() { return "SNSLobbyJoinComplete"; }
inline const SMsgReg<SNSLobbyJoinComplete> &SNSLobbyJoinComplete::MsgReg() { return SMsgReg<SNSLobbyJoinComplete>::inst; }
inline const char *SNSLobbyJoinRejected::TypeName() { return "SNSLobbyJoinRejected"; }
inline const SMsgReg<SNSLobbyJoinRejected> &SNSLobbyJoinRejected::MsgReg() { return SMsgReg<SNSLobbyJoinRejected>::inst; }
inline const char *SNSLobbyAddEntrantAcceptedv2::TypeName() { return "SNSLobbyAddEntrantAcceptedv2"; }
inline const SMsgReg<SNSLobbyAddEntrantAcceptedv2> &SNSLobbyAddEntrantAcceptedv2::MsgReg() { return SMsgReg<SNSLobbyAddEntrantAcceptedv2>::inst; }
inline const SMsgReg<SNSLobbyAddEntrantRejectedv2> &SNSLobbyAddEntrantRejectedv2::MsgReg() { return SMsgReg<SNSLobbyAddEntrantRejectedv2>::inst; }
inline const SMsgReg<SNSLobbyEntrantAdded> &SNSLobbyEntrantAdded::MsgReg() { return SMsgReg<SNSLobbyEntrantAdded>::inst; }
inline const SMsgReg<SNSLobbyEntrantAccepted> &SNSLobbyEntrantAccepted::MsgReg() { return SMsgReg<SNSLobbyEntrantAccepted>::inst; }
inline const SMsgReg<SNSLobbyEntrantSlotChanged> &SNSLobbyEntrantSlotChanged::MsgReg() { return SMsgReg<SNSLobbyEntrantSlotChanged>::inst; }
inline const SMsgReg<SNSLobbyRemovingEntrant> &SNSLobbyRemovingEntrant::MsgReg() { return SMsgReg<SNSLobbyRemovingEntrant>::inst; }
inline const char *SNSLobbyChatEntry::TypeName() { return "SNSLobbyChatEntry"; }
inline const SMsgReg<SNSLobbyChatEntry> &SNSLobbyChatEntry::MsgReg() { return SMsgReg<SNSLobbyChatEntry>::inst; }
inline const char *SNSLobbyVoiceEntry::TypeName() { return "SNSLobbyVoiceEntry"; }
inline const SMsgReg<SNSLobbyVoiceEntry> &SNSLobbyVoiceEntry::MsgReg() { return SMsgReg<SNSLobbyVoiceEntry>::inst; }
inline const SMsgReg<SNSLobbyOwnerDataChanged> &SNSLobbyOwnerDataChanged::MsgReg() { return SMsgReg<SNSLobbyOwnerDataChanged>::inst; }
inline const SMsgReg<SNSLobbyEntrantDataChanged> &SNSLobbyEntrantDataChanged::MsgReg() { return SMsgReg<SNSLobbyEntrantDataChanged>::inst; }
}

namespace NRadEngine {
static const char *kNSHandshakeResultStrings[] = {"invalid request", "timeout", "os security error", "database error", "no account error", "connection failed",
                                                  "lost connection", "login provider error", "restricted", "unknown error", "authentication failed", "success"};
inline const char *SNSLobbyRegistrationFailure::ResultString() const { return kNSHandshakeResultStrings[(unsigned char)result]; }
}

#include "engine/libs/broadcast/cpacketencoder.h"
namespace NRadEngine {
inline unsigned int SNSLobbyEncoding::BindSecret(const void *&secret, const char *&data, unsigned int size) {
    secret = data;
    data += size;
    return size;
}
inline void SNSLobbyEncoding::Fill(SPacketEncoderConfig &config, const SNSLobbyEncoding &encoding, const char *&data) {
    config.encryption = encoding.encryption;
    config.integrity = encoding.integrity;
    config.hashsize = encoding.hashsize;
    config.hashiter = encoding.hashiter;
    config.seqidx = *(const unsigned __int64 *)data & 0x7fffffffffffffff;
    data += sizeof(unsigned __int64);
    config.hashsecretsize = BindSecret(config.hashsecret, data, encoding.hashsecretsize);
    config.cryptsecretsize = BindSecret(config.cryptsecret, data, encoding.cryptsecretsize);
    config.streamsecretsize = BindSecret(config.streamsecret, data, encoding.streamsecretsize);
}
inline void SNSLobbySessionSuccessv3::FillEncoding(SPacketEncoderConfig &server, SPacketEncoderConfig &client, const void *buffer) const {
    const char *data = (const char *)buffer;
    SNSLobbyEncoding::Fill(server, encserver, data);
    SNSLobbyEncoding::Fill(client, encclient, data);
}
}

inline unsigned __int64 NRadEngine::SNSLobbyAddEntrantAcceptedv2::TypeSize() { return 32; }
inline unsigned __int64 NRadEngine::SNSLobbyAddEntrantRejectedv2::TypeSize() { return 24; }
inline unsigned __int64 NRadEngine::SNSLobbyChatEntry::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyEntrantAccepted::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyEntrantAdded::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyEntrantDataChanged::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyEntrantSlotChanged::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::SNSLobbyHostConnectFailed::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyHostConnected::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyHostDisconnected::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyJoinAcceptedv2::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyJoinComplete::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyJoinRejected::TypeSize() { return 20; }
inline unsigned __int64 NRadEngine::SNSLobbyLeft::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyOwnerDataChanged::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyRegistrationFailure::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyRegistrationSuccess::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::SNSLobbyRemovingEntrant::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbySessionError::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbySessionFailurev2::TypeSize() { return 20; }
inline unsigned __int64 NRadEngine::SNSLobbySessionStarting::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbySessionSuccessv3::TypeSize() { return 48; }
inline unsigned __int64 NRadEngine::SNSLobbyVoiceEntry::TypeSize() { return 8; }
