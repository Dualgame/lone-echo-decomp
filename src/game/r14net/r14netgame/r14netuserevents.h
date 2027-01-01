#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserSpawnedEvent; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserDisconnectEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserAssignTeamSettings; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserAssignTeamRequest; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserSpectateEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserParticipateEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserInputStateEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetRequestUserApplyEntrant; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetServerInfo; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserAppliedEntrant; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserVoipEvent; }}
namespace NRadEngine { namespace NRadGame { class CR14NetGameMT; }}
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { namespace NRadGame { struct SR14NetServerFrameMsg; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetClientPingResponseMsg; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserPingEstMsg; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserSpawnedEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserSpawnedEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserSpawnedEvent) == 4, "sizeof NRadEngine::NRadGame::SR14NetUserSpawnedEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserSpawnedEvent, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserSpawnedEvent::userid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserDisconnectEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserDisconnectEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserDisconnectEvent) == 4, "sizeof NRadEngine::NRadGame::SR14NetUserDisconnectEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserDisconnectEvent, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserDisconnectEvent::userid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserAssignTeamRequest {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserAssignTeamRequest> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    unsigned short teamid : 2;
    unsigned short unused : 14;
    ::NRadEngine::SPad<2> pad;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, unsigned short);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserAssignTeamRequest) == 8, "sizeof NRadEngine::NRadGame::SR14NetUserAssignTeamRequest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserAssignTeamRequest, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserAssignTeamRequest::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserAssignTeamRequest, pad) == 6, "offsetof NRadEngine::NRadGame::SR14NetUserAssignTeamRequest::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserSpectateEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserSpectateEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserSpectateEvent) == 4, "sizeof NRadEngine::NRadGame::SR14NetUserSpectateEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserSpectateEvent, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserSpectateEvent::userid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserParticipateEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserParticipateEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserParticipateEvent) == 4, "sizeof NRadEngine::NRadGame::SR14NetUserParticipateEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserParticipateEvent, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserParticipateEvent::userid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserInputStateEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserInputStateEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    unsigned int state;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserInputStateEvent) == 8, "sizeof NRadEngine::NRadGame::SR14NetUserInputStateEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInputStateEvent, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserInputStateEvent::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserInputStateEvent, state) == 4, "offsetof NRadEngine::NRadGame::SR14NetUserInputStateEvent::state");
namespace NRadEngine { namespace NRadGame {
struct SR14NetRequestUserApplyEntrant {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetRequestUserApplyEntrant> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetRequestUserApplyEntrant) == 1, "sizeof NRadEngine::NRadGame::SR14NetRequestUserApplyEntrant");
namespace NRadEngine { namespace NRadGame {
struct SR14NetServerInfo {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetServerInfo> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CFixedStringT<32> serverid;
    ::NRadEngine::CFixedStringT<32> serverlocation;
    ::NRadEngine::CFixedStringT<32> servercountry;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetServerInfo) == 96, "sizeof NRadEngine::NRadGame::SR14NetServerInfo");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetServerInfo, serverid) == 0, "offsetof NRadEngine::NRadGame::SR14NetServerInfo::serverid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetServerInfo, serverlocation) == 32, "offsetof NRadEngine::NRadGame::SR14NetServerInfo::serverlocation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetServerInfo, servercountry) == 64, "offsetof NRadEngine::NRadGame::SR14NetServerInfo::servercountry");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserAppliedEntrant {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserAppliedEntrant> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned short teampreference;
    unsigned short iscaptain;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserAppliedEntrant) == 8, "sizeof NRadEngine::NRadGame::SR14NetUserAppliedEntrant");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserAppliedEntrant, teampreference) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserAppliedEntrant::teampreference");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserAppliedEntrant, iscaptain) == 2, "offsetof NRadEngine::NRadGame::SR14NetUserAppliedEntrant::iscaptain");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserAppliedEntrant, userid) == 4, "offsetof NRadEngine::NRadGame::SR14NetUserAppliedEntrant::userid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserVoipEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserVoipEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    unsigned short frame : 10;
    unsigned short unused : 6;
    unsigned short fpmsg;
    ::NRadEngine::SPad<2> pad;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, char *, unsigned __int64, ::NRadEngine::SPeer, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserVoipEvent) == 10, "sizeof NRadEngine::NRadGame::SR14NetUserVoipEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserVoipEvent, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserVoipEvent::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserVoipEvent, fpmsg) == 6, "offsetof NRadEngine::NRadGame::SR14NetUserVoipEvent::fpmsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserVoipEvent, pad) == 8, "offsetof NRadEngine::NRadGame::SR14NetUserVoipEvent::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetServerFrameMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetServerFrameMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 framenum;
    unsigned __int64 servertime;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetServerFrameMsg) == 16, "sizeof NRadEngine::NRadGame::SR14NetServerFrameMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetServerFrameMsg, framenum) == 0, "offsetof NRadEngine::NRadGame::SR14NetServerFrameMsg::framenum");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetServerFrameMsg, servertime) == 8, "offsetof NRadEngine::NRadGame::SR14NetServerFrameMsg::servertime");
namespace NRadEngine { namespace NRadGame {
struct SR14NetClientPingResponseMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetClientPingResponseMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 framenum;
    unsigned __int64 servertime;
    unsigned __int64 clienttime;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    float packetlossratio;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetClientPingResponseMsg) == 32, "sizeof NRadEngine::NRadGame::SR14NetClientPingResponseMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClientPingResponseMsg, framenum) == 0, "offsetof NRadEngine::NRadGame::SR14NetClientPingResponseMsg::framenum");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClientPingResponseMsg, servertime) == 8, "offsetof NRadEngine::NRadGame::SR14NetClientPingResponseMsg::servertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClientPingResponseMsg, clienttime) == 16, "offsetof NRadEngine::NRadGame::SR14NetClientPingResponseMsg::clienttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClientPingResponseMsg, userid) == 24, "offsetof NRadEngine::NRadGame::SR14NetClientPingResponseMsg::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetClientPingResponseMsg, packetlossratio) == 28, "offsetof NRadEngine::NRadGame::SR14NetClientPingResponseMsg::packetlossratio");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserPingEstMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUserPingEstMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    float pingest;
    unsigned __int64 clienttime;
    void Send(::NRadEngine::NRadGame::CR14NetGameMT &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserPingEstMsg) == 16, "sizeof NRadEngine::NRadGame::SR14NetUserPingEstMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserPingEstMsg, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserPingEstMsg::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserPingEstMsg, pingest) == 4, "offsetof NRadEngine::NRadGame::SR14NetUserPingEstMsg::pingest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserPingEstMsg, clienttime) == 8, "offsetof NRadEngine::NRadGame::SR14NetUserPingEstMsg::clienttime");

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetClientPingResponseMsg::TypeId() { return RAD_SYM("SR14NetClientPingResponseMsg"); }
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetClientPingResponseMsg> { enum { value = 3 }; };
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetRequestUserApplyEntrant::TypeId() { return RAD_SYM("SR14NetRequestUserApplyEntrant"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetServerFrameMsg::TypeId() { return RAD_SYM("SR14NetServerFrameMsg"); }
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetServerFrameMsg> { enum { value = 3 }; };
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetServerInfo::TypeId() { return RAD_SYM("SR14NetServerInfo"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserAppliedEntrant::TypeId() { return RAD_SYM("SR14NetUserAppliedEntrant"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserDisconnectEvent::TypeId() { return RAD_SYM("SR14NetUserDisconnectEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserInputStateEvent::TypeId() { return RAD_SYM("SR14NetUserInputStateEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserParticipateEvent::TypeId() { return RAD_SYM("SR14NetUserParticipateEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserPingEstMsg::TypeId() { return RAD_SYM("SR14NetUserPingEstMsg"); }
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetUserPingEstMsg> { enum { value = 3 }; };
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserSpawnedEvent::TypeId() { return RAD_SYM("SR14NetUserSpawnedEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserSpectateEvent::TypeId() { return RAD_SYM("SR14NetUserSpectateEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetUserVoipEvent::TypeId() { return RAD_SYM("SR14NetUserVoipEvent"); }
template <> struct SBroadcasterMessageFlags< ::NRadEngine::NRadGame::SR14NetUserVoipEvent> { enum { value = 1 }; };
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetClientPingResponseMsg> { enum { value = 0 }; };
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetServerFrameMsg> { enum { value = 0 }; };
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetUserPingEstMsg> { enum { value = 0 }; };
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetUserVoipEvent> { enum { value = 0 }; };
}

namespace NRadEngine {
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14NetUserSpawnedEvent::TypeName() { return "SR14NetUserSpawnedEvent"; }
inline const SMsgReg<NRadGame::SR14NetUserSpawnedEvent> &NRadGame::SR14NetUserSpawnedEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetUserSpawnedEvent>::inst; }
inline const char *NRadGame::SR14NetUserDisconnectEvent::TypeName() { return "SR14NetUserDisconnectEvent"; }
inline const SMsgReg<NRadGame::SR14NetUserDisconnectEvent> &NRadGame::SR14NetUserDisconnectEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetUserDisconnectEvent>::inst; }
inline CSymbol64 NRadGame::SR14NetUserAssignTeamRequest::TypeId() { return RAD_SYM("SR14NetUserAssignTeamRequest"); }
inline const char *NRadGame::SR14NetUserAssignTeamRequest::TypeName() { return "SR14NetUserAssignTeamRequest"; }
inline unsigned __int64 NRadGame::SR14NetUserAssignTeamRequest::TypeSize() { return 8; }
inline const SMsgReg<NRadGame::SR14NetUserAssignTeamRequest> &NRadGame::SR14NetUserAssignTeamRequest::MsgReg() { return SMsgReg<NRadGame::SR14NetUserAssignTeamRequest>::inst; }
inline const char *NRadGame::SR14NetUserSpectateEvent::TypeName() { return "SR14NetUserSpectateEvent"; }
inline const SMsgReg<NRadGame::SR14NetUserSpectateEvent> &NRadGame::SR14NetUserSpectateEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetUserSpectateEvent>::inst; }
inline const char *NRadGame::SR14NetUserParticipateEvent::TypeName() { return "SR14NetUserParticipateEvent"; }
inline const SMsgReg<NRadGame::SR14NetUserParticipateEvent> &NRadGame::SR14NetUserParticipateEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetUserParticipateEvent>::inst; }
inline const char *NRadGame::SR14NetUserInputStateEvent::TypeName() { return "SR14NetUserInputStateEvent"; }
inline const SMsgReg<NRadGame::SR14NetUserInputStateEvent> &NRadGame::SR14NetUserInputStateEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetUserInputStateEvent>::inst; }
inline const char *NRadGame::SR14NetRequestUserApplyEntrant::TypeName() { return "SR14NetRequestUserApplyEntrant"; }
inline const SMsgReg<NRadGame::SR14NetRequestUserApplyEntrant> &NRadGame::SR14NetRequestUserApplyEntrant::MsgReg() { return SMsgReg<NRadGame::SR14NetRequestUserApplyEntrant>::inst; }
inline const char *NRadGame::SR14NetServerInfo::TypeName() { return "SR14NetServerInfo"; }
inline const SMsgReg<NRadGame::SR14NetServerInfo> &NRadGame::SR14NetServerInfo::MsgReg() { return SMsgReg<NRadGame::SR14NetServerInfo>::inst; }
inline const char *NRadGame::SR14NetUserAppliedEntrant::TypeName() { return "SR14NetUserAppliedEntrant"; }
inline const SMsgReg<NRadGame::SR14NetUserAppliedEntrant> &NRadGame::SR14NetUserAppliedEntrant::MsgReg() { return SMsgReg<NRadGame::SR14NetUserAppliedEntrant>::inst; }
inline const char *NRadGame::SR14NetUserVoipEvent::TypeName() { return "SR14NetUserVoipEvent"; }
inline const SMsgReg<NRadGame::SR14NetUserVoipEvent> &NRadGame::SR14NetUserVoipEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetUserVoipEvent>::inst; }
inline const char *NRadGame::SR14NetServerFrameMsg::TypeName() { return "SR14NetServerFrameMsg"; }
inline const SMsgReg<NRadGame::SR14NetServerFrameMsg> &NRadGame::SR14NetServerFrameMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetServerFrameMsg>::inst; }
inline const char *NRadGame::SR14NetClientPingResponseMsg::TypeName() { return "SR14NetClientPingResponseMsg"; }
inline const SMsgReg<NRadGame::SR14NetClientPingResponseMsg> &NRadGame::SR14NetClientPingResponseMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetClientPingResponseMsg>::inst; }
inline const char *NRadGame::SR14NetUserPingEstMsg::TypeName() { return "SR14NetUserPingEstMsg"; }
inline const SMsgReg<NRadGame::SR14NetUserPingEstMsg> &NRadGame::SR14NetUserPingEstMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetUserPingEstMsg>::inst; }
}

namespace NRadEngine { namespace NRadGame {
}}

inline unsigned __int64 NRadEngine::NRadGame::SR14NetClientPingResponseMsg::TypeSize() { return 32; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetServerFrameMsg::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetServerInfo::TypeSize() { return 96; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetUserInputStateEvent::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetUserParticipateEvent::TypeSize() { return 4; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetUserPingEstMsg::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetUserSpawnedEvent::TypeSize() { return 4; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetUserSpectateEvent::TypeSize() { return 4; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetUserVoipEvent::TypeSize() { return 10; }
