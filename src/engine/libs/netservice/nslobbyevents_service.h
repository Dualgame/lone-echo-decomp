#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/netservice/nslobbyevents.h"
#include "engine/libs/netservice/nslobbytypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTcpBroadcaster; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { enum ENSLobbyType : unsigned char; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { struct STcpPeer; }
namespace NRadEngine { struct SNSLobbyUserSessionv2; }
namespace NRadEngine {
struct SNSLobbyUserSessionv2 {
public:
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::SUuid plrsessionid;
    unsigned short teamidx;
    ::NRadEngine::SPad<6> pad;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyUserSessionv2) == 40, "sizeof NRadEngine::SNSLobbyUserSessionv2");
static_assert(offsetof(::NRadEngine::SNSLobbyUserSessionv2, userid) == 0, "offsetof NRadEngine::SNSLobbyUserSessionv2::userid");
static_assert(offsetof(::NRadEngine::SNSLobbyUserSessionv2, plrsessionid) == 16, "offsetof NRadEngine::SNSLobbyUserSessionv2::plrsessionid");
static_assert(offsetof(::NRadEngine::SNSLobbyUserSessionv2, teamidx) == 32, "offsetof NRadEngine::SNSLobbyUserSessionv2::teamidx");
static_assert(offsetof(::NRadEngine::SNSLobbyUserSessionv2, pad) == 34, "offsetof NRadEngine::SNSLobbyUserSessionv2::pad");
namespace NRadEngine {
struct SNSLobbyCreateSessionRequestv6 {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    union {
    unsigned __int64 serverid;
        struct {
            ::NRadEngine::CSysNet::TIpv4Addr serverip;
            ::NRadEngine::CSysNet::TPort serverport;
            ::NRadEngine::SPad<2> pad;
        };
    };
    ::NRadEngine::CSymbol64 lockedversion;
    ::NRadEngine::CSymbol64 matchtypename;
    ::NRadEngine::CSymbol64 platformid;
    unsigned __int64 playercount;
    ::NRadEngine::ENSLobbyType lobbytype;
    ::NRadEngine::SPad<3> lobbytypepad;
    unsigned int crossplayenabled : 1;
    unsigned int hasteams : 1;
    unsigned int byaddress : 1;
    unsigned int unused : 29;
    SNSLobbyCreateSessionRequestv6();
    void Broadcast(::NRadEngine::CTcpBroadcaster &, unsigned __int64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, ::NRadEngine::ENSLobbyType, unsigned int, const ::NRadEngine::CJson &);
    void Broadcast(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, ::NRadEngine::ENSLobbyType, unsigned int, const ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyCreateSessionRequestv6) == 48, "sizeof NRadEngine::SNSLobbyCreateSessionRequestv6");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, serverid) == 0, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::serverid");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, serverip) == 0, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::serverip");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, serverport) == 4, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::serverport");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, pad) == 6, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::pad");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, lockedversion) == 8, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::lockedversion");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, matchtypename) == 16, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::matchtypename");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, platformid) == 24, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::platformid");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, playercount) == 32, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::playercount");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, lobbytype) == 40, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::lobbytype");
static_assert(offsetof(::NRadEngine::SNSLobbyCreateSessionRequestv6, lobbytypepad) == 41, "offsetof NRadEngine::SNSLobbyCreateSessionRequestv6::lobbytypepad");
namespace NRadEngine {
struct SNSLobbyFindSessionRequestv5 {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 lockedversion;
    ::NRadEngine::CSymbol64 matchtypename;
    ::NRadEngine::CSymbol64 platformid;
    unsigned int playercount : 8;
    unsigned int hasteams : 1;
    unsigned int crossplayenabled : 1;
    unsigned int unused : 22;
    ::NRadEngine::SPad<4> pad;
    void Broadcast(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, unsigned int, const ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyFindSessionRequestv5) == 32, "sizeof NRadEngine::SNSLobbyFindSessionRequestv5");
static_assert(offsetof(::NRadEngine::SNSLobbyFindSessionRequestv5, lockedversion) == 0, "offsetof NRadEngine::SNSLobbyFindSessionRequestv5::lockedversion");
static_assert(offsetof(::NRadEngine::SNSLobbyFindSessionRequestv5, matchtypename) == 8, "offsetof NRadEngine::SNSLobbyFindSessionRequestv5::matchtypename");
static_assert(offsetof(::NRadEngine::SNSLobbyFindSessionRequestv5, platformid) == 16, "offsetof NRadEngine::SNSLobbyFindSessionRequestv5::platformid");
static_assert(offsetof(::NRadEngine::SNSLobbyFindSessionRequestv5, pad) == 28, "offsetof NRadEngine::SNSLobbyFindSessionRequestv5::pad");
namespace NRadEngine {
struct SNSLobbyPendingSessionCancel {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPendingSessionCancel) == 1, "sizeof NRadEngine::SNSLobbyPendingSessionCancel");
namespace NRadEngine {
struct SNSLobbyJoinSessionFailure {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::ENSPlayerSessionError error;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinSessionFailure) == 1, "sizeof NRadEngine::SNSLobbyJoinSessionFailure");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionFailure, error) == 0, "offsetof NRadEngine::SNSLobbyJoinSessionFailure::error");
namespace NRadEngine {
struct SNSLobbyAddress {
public:
    ::NRadEngine::CSysNet::TIpv4Addr intipaddr;
    ::NRadEngine::CSysNet::TIpv4Addr extipaddr;
    ::NRadEngine::CSysNet::TPort port;
    ::NRadEngine::SPad<2> pad;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyAddress) == 12, "sizeof NRadEngine::SNSLobbyAddress");
static_assert(offsetof(::NRadEngine::SNSLobbyAddress, intipaddr) == 0, "offsetof NRadEngine::SNSLobbyAddress::intipaddr");
static_assert(offsetof(::NRadEngine::SNSLobbyAddress, extipaddr) == 4, "offsetof NRadEngine::SNSLobbyAddress::extipaddr");
static_assert(offsetof(::NRadEngine::SNSLobbyAddress, port) == 8, "offsetof NRadEngine::SNSLobbyAddress::port");
static_assert(offsetof(::NRadEngine::SNSLobbyAddress, pad) == 10, "offsetof NRadEngine::SNSLobbyAddress::pad");
namespace NRadEngine {
struct SNSLobbyPingRequestv3 {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SPad<2> pad;
    unsigned short attempts;
    unsigned int timeout;
    SNSLobbyPingRequestv3(unsigned short, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPingRequestv3) == 8, "sizeof NRadEngine::SNSLobbyPingRequestv3");
static_assert(offsetof(::NRadEngine::SNSLobbyPingRequestv3, pad) == 0, "offsetof NRadEngine::SNSLobbyPingRequestv3::pad");
static_assert(offsetof(::NRadEngine::SNSLobbyPingRequestv3, attempts) == 2, "offsetof NRadEngine::SNSLobbyPingRequestv3::attempts");
static_assert(offsetof(::NRadEngine::SNSLobbyPingRequestv3, timeout) == 4, "offsetof NRadEngine::SNSLobbyPingRequestv3::timeout");
namespace NRadEngine {
struct SNSLobbyJoinSessionRequestv5 {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    union {
        ::NRadEngine::SUuid gamesessionuuid;
        struct {
            ::NRadEngine::CSysNet::TIpv4Addr serverip;
            ::NRadEngine::CSysNet::TPort serverport;
            ::NRadEngine::SPad<10> pad;
        };
    };
    ::NRadEngine::CSymbol64 lockedversion;
    ::NRadEngine::CSymbol64 platformid;
    unsigned __int64 playercount;
    unsigned int hasteams : 1;
    unsigned int crossplayenabled : 1;
    unsigned int byaddress : 1;
    unsigned int unused : 29;
    ::NRadEngine::SPad<4> flagpad;
    SNSLobbyJoinSessionRequestv5();
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, unsigned int);
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, const ::NRadEngine::CArrayView<unsigned short const,0> &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinSessionRequestv5) == 48, "sizeof NRadEngine::SNSLobbyJoinSessionRequestv5");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, gamesessionuuid) == 0, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::gamesessionuuid");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, serverip) == 0, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::serverip");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, serverport) == 4, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::serverport");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, pad) == 6, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::pad");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, lockedversion) == 16, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::lockedversion");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, platformid) == 24, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::platformid");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, playercount) == 32, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::playercount");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSessionRequestv5, flagpad) == 44, "offsetof NRadEngine::SNSLobbyJoinSessionRequestv5::flagpad");
namespace NRadEngine {
struct SNSLobbyPing {
public:
    ::NRadEngine::CSysNet::TIpv4Addr intipaddr;
    ::NRadEngine::CSysNet::TIpv4Addr extipaddr;
    unsigned int pingms;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPing) == 12, "sizeof NRadEngine::SNSLobbyPing");
static_assert(offsetof(::NRadEngine::SNSLobbyPing, intipaddr) == 0, "offsetof NRadEngine::SNSLobbyPing::intipaddr");
static_assert(offsetof(::NRadEngine::SNSLobbyPing, extipaddr) == 4, "offsetof NRadEngine::SNSLobbyPing::extipaddr");
static_assert(offsetof(::NRadEngine::SNSLobbyPing, pingms) == 8, "offsetof NRadEngine::SNSLobbyPing::pingms");
namespace NRadEngine {
struct SNSLobbyPingResponse {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 count;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPingResponse) == 8, "sizeof NRadEngine::SNSLobbyPingResponse");
static_assert(offsetof(::NRadEngine::SNSLobbyPingResponse, count) == 0, "offsetof NRadEngine::SNSLobbyPingResponse::count");
namespace NRadEngine {
struct SNSLobbyDirectoryRequestv3 {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 lockedversion;
    ::NRadEngine::CSymbol64 matchtypename;
    ::NRadEngine::CSymbol64 platformid;
    unsigned __int64 crossplayenabled : 1;
    unsigned __int64 unused : 63;
    SNSLobbyDirectoryRequestv3(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyDirectoryRequestv3) == 32, "sizeof NRadEngine::SNSLobbyDirectoryRequestv3");
static_assert(offsetof(::NRadEngine::SNSLobbyDirectoryRequestv3, lockedversion) == 0, "offsetof NRadEngine::SNSLobbyDirectoryRequestv3::lockedversion");
static_assert(offsetof(::NRadEngine::SNSLobbyDirectoryRequestv3, matchtypename) == 8, "offsetof NRadEngine::SNSLobbyDirectoryRequestv3::matchtypename");
static_assert(offsetof(::NRadEngine::SNSLobbyDirectoryRequestv3, platformid) == 16, "offsetof NRadEngine::SNSLobbyDirectoryRequestv3::platformid");
namespace NRadEngine {
struct SNSLobbyPlayerSessionsRequestv3 {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid gamesessionuuid;
    ::NRadEngine::CSymbol64 platformid;
    unsigned __int64 crossplayenabled : 1;
    unsigned __int64 unused : 63;
    void Send(::NRadEngine::CTcpBroadcaster &, const ::NRadEngine::SUuid &, ::NRadEngine::CSymbol64, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPlayerSessionsRequestv3) == 32, "sizeof NRadEngine::SNSLobbyPlayerSessionsRequestv3");
static_assert(offsetof(::NRadEngine::SNSLobbyPlayerSessionsRequestv3, gamesessionuuid) == 0, "offsetof NRadEngine::SNSLobbyPlayerSessionsRequestv3::gamesessionuuid");
static_assert(offsetof(::NRadEngine::SNSLobbyPlayerSessionsRequestv3, platformid) == 16, "offsetof NRadEngine::SNSLobbyPlayerSessionsRequestv3::platformid");
namespace NRadEngine {
struct SNSLobbyPlayerSessionsCancel {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid gamesessionuuid;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::SUuid, const ::NRadEngine::CArrayView<::NRadEngine::SUuid const,0> &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPlayerSessionsCancel) == 16, "sizeof NRadEngine::SNSLobbyPlayerSessionsCancel");
static_assert(offsetof(::NRadEngine::SNSLobbyPlayerSessionsCancel, gamesessionuuid) == 0, "offsetof NRadEngine::SNSLobbyPlayerSessionsCancel::gamesessionuuid");
namespace NRadEngine {
struct SNSLobbyPlayerSessionsSuccessv3 {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::CArrayView<::NRadEngine::SNSLobbyUserSessionv2 const,0> &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPlayerSessionsSuccessv3) == 1, "sizeof NRadEngine::SNSLobbyPlayerSessionsSuccessv3");
namespace NRadEngine {
struct SNSLobbyPlayerSessionsFailurev3 {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::SUuid gamesessionuuid;
    ::NRadEngine::ENSPlayerSessionError error;
    ::NRadEngine::SPad<3> errorpad;
    void Send(::NRadEngine::CTcpBroadcaster &, ::NRadEngine::STcpPeer, const ::NRadEngine::SUuid &, ::NRadEngine::ENSPlayerSessionError, const ::NRadEngine::CArrayView<::NRadEngine::SNSUserID const,0> &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPlayerSessionsFailurev3) == 20, "sizeof NRadEngine::SNSLobbyPlayerSessionsFailurev3");
static_assert(offsetof(::NRadEngine::SNSLobbyPlayerSessionsFailurev3, gamesessionuuid) == 0, "offsetof NRadEngine::SNSLobbyPlayerSessionsFailurev3::gamesessionuuid");
static_assert(offsetof(::NRadEngine::SNSLobbyPlayerSessionsFailurev3, error) == 16, "offsetof NRadEngine::SNSLobbyPlayerSessionsFailurev3::error");
static_assert(offsetof(::NRadEngine::SNSLobbyPlayerSessionsFailurev3, errorpad) == 17, "offsetof NRadEngine::SNSLobbyPlayerSessionsFailurev3::errorpad");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyDirectoryRequestv3::TypeId() { return RAD_SYM("SNSLobbyDirectoryRequestv3"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPendingSessionCancel::TypeId() { return RAD_SYM("SNSLobbyPendingSessionCancel"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPingRequestv3::TypeId() { return RAD_SYM("SNSLobbyPingRequestv3"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPingResponse::TypeId() { return RAD_SYM("SNSLobbyPingResponse"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPlayerSessionsCancel::TypeId() { return RAD_SYM("SNSLobbyPlayerSessionsCancel"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPlayerSessionsFailurev3::TypeId() { return RAD_SYM("SNSLobbyPlayerSessionsFailurev3"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPlayerSessionsRequestv3::TypeId() { return RAD_SYM("SNSLobbyPlayerSessionsRequestv3"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPlayerSessionsSuccessv3::TypeId() { return RAD_SYM("SNSLobbyPlayerSessionsSuccessv3"); }
}

namespace NRadEngine {
}

#include "engine/libs/broadcast/ctcpbroadcaster.h"
#include "engine/libs/containers/carrayview.h"
inline void NRadEngine::SNSLobbyPlayerSessionsRequestv3::Send(CTcpBroadcaster &broadcaster, const SUuid &gamesessionuuid, CSymbol64 platformid,
    const CArrayView<const SNSUserID, 0> &userids, unsigned int crossplayenabled) {
    this->gamesessionuuid = gamesessionuuid;
    this->platformid = platformid;
    this->crossplayenabled = crossplayenabled;
    broadcaster.Broadcast(*this, userids.GetString(), userids.UsedSize(), RAD_SYM("matchmaker"), 1);
}

inline NRadEngine::SNSLobbyDirectoryRequestv3::SNSLobbyDirectoryRequestv3(CSymbol64 lockedversion_, CSymbol64 matchtypename_, CSymbol64 platformid_, unsigned int crossplayenabled_)
    : lockedversion(lockedversion_), matchtypename(matchtypename_), platformid(platformid_), crossplayenabled(crossplayenabled_) {}

#include "engine/libs/broadcast/ctcpbroadcaster.h"
namespace NRadEngine {
inline void SNSLobbyPlayerSessionsCancel::Send(CTcpBroadcaster &broadcaster, SUuid gamesessionuuid_, const CArrayView<const SUuid, 0> &plrsessions) {
    gamesessionuuid = gamesessionuuid_;
    broadcaster.Broadcast(*this, plrsessions.GetString(), plrsessions.UsedSize(), RAD_SYM("matchmaker"), 1);
}
}

#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/json/json.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/threading/cthreaddata.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/broadcast/ctcpbroadcaster.h"
#include "engine/libs/containers/ctemptable.h"
namespace NRadEngine {
}

#include "engine/libs/os/network/csysnet.h"
namespace NRadEngine {
inline CSymbol64 SNSLobbyCreateSessionRequestv6::TypeId() { return RAD_SYM("SNSLobbyCreateSessionRequestv6"); }
inline CSymbol64 SNSLobbyFindSessionRequestv5::TypeId() { return RAD_SYM("SNSLobbyFindSessionRequestv5"); }
inline CSymbol64 SNSLobbyJoinSessionRequestv5::TypeId() { return RAD_SYM("SNSLobbyJoinSessionRequestv5"); }
inline SNSLobbyCreateSessionRequestv6::SNSLobbyCreateSessionRequestv6() {}
inline SNSLobbyJoinSessionRequestv5::SNSLobbyJoinSessionRequestv5() {}

inline void SNSLobbyCreateSessionRequestv6::Broadcast(CTcpBroadcaster &bcast, unsigned __int64 serverid, CSymbol64 lockedversion, CSymbol64 matchtypename, CSymbol64 platformid,
    const CArrayView<const SNSUserID, 0> &players, const CArrayView<const unsigned short, 0> &playerteams, ENSLobbyType lobbytype, unsigned int crossplayenabled, const CJson &settings)
{
    this->serverid = serverid;
    this->lockedversion = lockedversion;
    this->matchtypename = matchtypename;
    this->platformid = platformid;
    playercount = players.Used();
    this->lobbytype = lobbytype;
    this->crossplayenabled = crossplayenabled;
    byaddress = 0;
    unused = 0;

    CString buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    settings.EncodeTo(buf, 0, 0, 0);

    unsigned __int64 bufpos = buf.Used();
    buf.Grow((const char *)0, players.UsedSize());
    CMemory::Copy(buf.GetString() + bufpos, players.Get(), players.UsedSize());

    if (playerteams.Used() > 0) {
        RAD_ASSERT(playerteams.Used() == players.Used());
        bufpos = buf.Used();
        buf.Grow((const char *)0, playerteams.UsedSize());
        CMemory::Copy(buf.GetString() + bufpos, playerteams.Get(), playerteams.UsedSize());
        hasteams = 1;
    } else {
        hasteams = 0;
    }
    bcast.Broadcast(*this, buf.Ascii(), buf.Used(), RAD_SYM("matchmaker"), 1);
}

inline void SNSLobbyCreateSessionRequestv6::Broadcast(CTcpBroadcaster &bcast, CSysNet::TIpv4Addr serverip, CSysNet::TPort serverport, CSymbol64 lockedversion, CSymbol64 matchtypename, CSymbol64 platformid,
    const CArrayView<const SNSUserID, 0> &players, const CArrayView<const unsigned short, 0> &playerteams, ENSLobbyType lobbytype, unsigned int crossplayenabled, const CJson &settings)
{
    this->serverip = serverip;
    this->serverport = serverport;
    this->lockedversion = lockedversion;
    this->matchtypename = matchtypename;
    this->platformid = platformid;
    playercount = players.Used();
    this->lobbytype = lobbytype;
    this->crossplayenabled = crossplayenabled;
    byaddress = 1;
    unused = 0;

    CString buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    settings.EncodeTo(buf, 0, 0, 0);

    unsigned __int64 bufpos = buf.Used();
    buf.Grow((const char *)0, players.UsedSize());
    CMemory::Copy(buf.GetString() + bufpos, players.Get(), players.UsedSize());

    if (playerteams.Used() > 0) {
        RAD_ASSERT(playerteams.Used() == players.Used());
        bufpos = buf.Used();
        buf.Grow((const char *)0, playerteams.UsedSize());
        CMemory::Copy(buf.GetString() + bufpos, playerteams.Get(), playerteams.UsedSize());
        hasteams = 1;
    } else {
        hasteams = 0;
    }
    bcast.Broadcast(*this, buf.Ascii(), buf.Used(), RAD_SYM("matchmaker"), 1);
}

inline void SNSLobbyFindSessionRequestv5::Broadcast(CTcpBroadcaster &bcast, CSymbol64 lockedversion, CSymbol64 matchtypename, CSymbol64 platformid,
    const CArrayView<const SNSUserID, 0> &players, const CArrayView<const unsigned short, 0> &playerteams, unsigned int crossplayenabled, const CJson &settings)
{
    this->lockedversion = lockedversion;
    this->matchtypename = matchtypename;
    this->platformid = platformid;
    playercount = uint32_(players.Used());
    hasteams = playerteams.Used() > 0;
    this->crossplayenabled = crossplayenabled;

    CString buf((CMemParmsT<unsigned __int64>()));
    buf.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    settings.EncodeTo(buf, 0, 0, 0);

    unsigned __int64 bufpos = buf.Used();
    buf.Grow((const char *)0, players.UsedSize());
    CMemory::Copy(buf.GetString() + bufpos, players.Get(), players.UsedSize());

    bufpos = buf.Used();
    buf.Grow((const char *)0, playerteams.UsedSize());
    CMemory::Copy(buf.GetString() + bufpos, playerteams.Get(), playerteams.UsedSize());

    bcast.Broadcast(*this, buf.Ascii(), buf.Used(), RAD_SYM("matchmaker"), 1);
}

inline void SNSLobbyJoinSessionRequestv5::Send(CTcpBroadcaster &bcast, const SUuid &gamesessionuuid, CSymbol64 lockedversion, CSymbol64 platformid,
    const CArrayView<const SNSUserID, 0> &players, const CArrayView<const unsigned short, 0> &playerteams, unsigned int crossplayenabled)
{
    RAD_ASSERT(playerteams.Used() == 0 || playerteams.Used() == players.Used());
    this->gamesessionuuid = gamesessionuuid;
    this->lockedversion = lockedversion;
    this->platformid = platformid;
    playercount = players.Used();
    hasteams = playerteams.Used() > 0;
    this->crossplayenabled = crossplayenabled;
    byaddress = 0;
    unused = 0;

    CTempArray<char, 0> buf(players.UsedSize() + playerteams.UsedSize());
    CMemory::Copy(buf.Get(), players.Get(), players.UsedSize());
    CMemory::Copy(buf.Get() + players.UsedSize(), playerteams.Get(), playerteams.UsedSize());

    bcast.Broadcast(*this, buf.Get(), buf.Used(), RAD_SYM("matchmaker"), 1);
}

inline void SNSLobbyJoinSessionRequestv5::Send(CTcpBroadcaster &bcast, CSysNet::TIpv4Addr serverip, CSysNet::TPort serverport, CSymbol64 lockedversion, CSymbol64 platformid,
    const CArrayView<const SNSUserID, 0> &players, const CArrayView<const unsigned short, 0> &playerteams, unsigned int crossplayenabled)
{
    RAD_ASSERT(playerteams.Used() == 0 || playerteams.Used() == players.Used());
    this->serverip = serverip;
    this->serverport = serverport;
    this->lockedversion = lockedversion;
    this->platformid = platformid;
    playercount = players.Used();
    hasteams = playerteams.Used() > 0;
    this->crossplayenabled = crossplayenabled;
    byaddress = 1;
    unused = 0;

    CTempArray<char, 0> buf(players.UsedSize() + playerteams.UsedSize());
    CMemory::Copy(buf.Get(), players.Get(), players.UsedSize());
    CMemory::Copy(buf.Get() + players.UsedSize(), playerteams.Get(), playerteams.UsedSize());

    bcast.Broadcast(*this, buf.Get(), buf.Used(), RAD_SYM("matchmaker"), 1);
}
}
