#pragma once

#include "engine/libs/os/csysuuid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { struct SNSLobbyTerminateProcess; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { struct SNSLobbyDirectoryv2; }
namespace NRadEngine {
enum ENSHandshakeResult : unsigned char { eNSHandshakeInvalidRequest = 0, eNSHandshakeTimeout = 1, eNSHandshakeCryptError = 2, eNSHandshakeDbError = 3, eNSHandshakeNoAccount = 4, eNSHandshakeConnectionFailed = 5, eNSHandshakeConnectionLost = 6, eNSHandshakeProviderError = 7, eNSHandshakeRestricted = 8, eNSHandshakeUnknownError = 9, eNSHandshakeFailed = 10, eNSHandshakeSuccess = 11, eNSHandshakeResultCount = 12 };
}
namespace NRadEngine {
struct SNSLobbyDirEntryv2 {
public:
    ::NRadEngine::SUuid lobbyid;
    unsigned __int64 membercnt;
    unsigned __int64 memberlimit;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyDirEntryv2) == 32, "sizeof NRadEngine::SNSLobbyDirEntryv2");
static_assert(offsetof(::NRadEngine::SNSLobbyDirEntryv2, lobbyid) == 0, "offsetof NRadEngine::SNSLobbyDirEntryv2::lobbyid");
static_assert(offsetof(::NRadEngine::SNSLobbyDirEntryv2, membercnt) == 16, "offsetof NRadEngine::SNSLobbyDirEntryv2::membercnt");
static_assert(offsetof(::NRadEngine::SNSLobbyDirEntryv2, memberlimit) == 24, "offsetof NRadEngine::SNSLobbyDirEntryv2::memberlimit");
namespace NRadEngine {
struct SNSLobbyTerminateProcess {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyTerminateProcess> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void SendLocal(::NRadEngine::CBroadcaster &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyTerminateProcess) == 1, "sizeof NRadEngine::SNSLobbyTerminateProcess");
namespace NRadEngine {
struct SNSLobbyDirectoryv2 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyDirectoryv2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 entrycount;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyDirectoryv2) == 8, "sizeof NRadEngine::SNSLobbyDirectoryv2");
static_assert(offsetof(::NRadEngine::SNSLobbyDirectoryv2, entrycount) == 0, "offsetof NRadEngine::SNSLobbyDirectoryv2::entrycount");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyDirectoryv2::TypeId() { return RAD_SYM("SNSLobbyDirectoryv2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyTerminateProcess::TypeId() { return RAD_SYM("SNSLobbyTerminateProcess"); }
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *SNSLobbyTerminateProcess::TypeName() { return "SNSLobbyTerminateProcess"; }
inline const SMsgReg<SNSLobbyTerminateProcess> &SNSLobbyTerminateProcess::MsgReg() { return SMsgReg<SNSLobbyTerminateProcess>::inst; }
inline const char *SNSLobbyDirectoryv2::TypeName() { return "SNSLobbyDirectoryv2"; }
inline const SMsgReg<SNSLobbyDirectoryv2> &SNSLobbyDirectoryv2::MsgReg() { return SMsgReg<SNSLobbyDirectoryv2>::inst; }
}

inline unsigned __int64 NRadEngine::SNSLobbyDirectoryv2::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyTerminateProcess::TypeSize() { return 1; }
