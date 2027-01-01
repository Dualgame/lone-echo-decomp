#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14net/r14netcommon/sr14netrewards.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetTierRewardMsg; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetTopAwardsMsg; }}
namespace NRadEngine { namespace NRadGame { class CR14NetGame; }}
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayerTopAward; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetReliableStatUpdate; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetMatchStats; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUnreliableStatUpdate; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetReliablePostScoreStats; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetNewUnlocks; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetReliableTeamStatUpdate; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetSaveLoadoutRequest; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetLoadout; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetSaveLoadoutResult; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetCurrentLoadoutRequest; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetCurrentLoadoutResult; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetItemEquippedMsg; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetLoadoutNumberMsg; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetLeaderboardMsg; }}
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetTierRewardMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTierRewardMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14NetPlayerTierReward reward;
    SR14NetTierRewardMsg();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTierRewardMsg) == 32, "sizeof NRadEngine::NRadGame::SR14NetTierRewardMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTierRewardMsg, reward) == 0, "offsetof NRadEngine::NRadGame::SR14NetTierRewardMsg::reward");
namespace NRadEngine { namespace NRadGame {
struct SR14NetTopAwardsMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetTopAwardsMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 count;
    SR14NetTopAwardsMsg();
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPlayerTopAward> &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTopAwardsMsg) == 8, "sizeof NRadEngine::NRadGame::SR14NetTopAwardsMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTopAwardsMsg, count) == 0, "offsetof NRadEngine::NRadGame::SR14NetTopAwardsMsg::count");
namespace NRadEngine { namespace NRadGame {
struct SR14NetReliableStatUpdate {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetReliableStatUpdate> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned int etrslot;
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::NRadGame::SR14NetMatchStats &, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetReliableStatUpdate) == 4, "sizeof NRadEngine::NRadGame::SR14NetReliableStatUpdate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliableStatUpdate, etrslot) == 0, "offsetof NRadEngine::NRadGame::SR14NetReliableStatUpdate::etrslot");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUnreliableStatUpdate {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetUnreliableStatUpdate> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 frame;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    ::NRadEngine::SPad<4> pad;
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::NRadGame::SR14NetMatchStats &, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUnreliableStatUpdate) == 16, "sizeof NRadEngine::NRadGame::SR14NetUnreliableStatUpdate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnreliableStatUpdate, frame) == 0, "offsetof NRadEngine::NRadGame::SR14NetUnreliableStatUpdate::frame");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnreliableStatUpdate, userid) == 8, "offsetof NRadEngine::NRadGame::SR14NetUnreliableStatUpdate::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUnreliableStatUpdate, pad) == 12, "offsetof NRadEngine::NRadGame::SR14NetUnreliableStatUpdate::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetReliablePostScoreStats {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetReliablePostScoreStats> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned short lastscoreteam;
    unsigned short lastscorepoints;
    unsigned short lastgoaltype;
    ::NRadEngine::NRadGame::SR14NetUserId lastpersontoscoreuserid;
    ::NRadEngine::NRadGame::SR14NetUserId assistplayernameuserid;
    ::NRadEngine::SPad<2> pad;
    float discspeed;
    float distancethrown;
    float goaltime;
    void Send(::NRadEngine::NRadGame::CR14NetGame &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats) == 28, "sizeof NRadEngine::NRadGame::SR14NetReliablePostScoreStats");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, lastscoreteam) == 0, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::lastscoreteam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, lastscorepoints) == 2, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::lastscorepoints");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, lastgoaltype) == 4, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::lastgoaltype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, lastpersontoscoreuserid) == 6, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::lastpersontoscoreuserid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, assistplayernameuserid) == 10, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::assistplayernameuserid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, pad) == 14, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, discspeed) == 16, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::discspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, distancethrown) == 20, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::distancethrown");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliablePostScoreStats, goaltime) == 24, "offsetof NRadEngine::NRadGame::SR14NetReliablePostScoreStats::goaltime");
namespace NRadEngine { namespace NRadGame {
struct SR14NetNewUnlocks {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetNewUnlocks> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 count;
    SR14NetNewUnlocks();
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetNewUnlocks) == 8, "sizeof NRadEngine::NRadGame::SR14NetNewUnlocks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetNewUnlocks, count) == 0, "offsetof NRadEngine::NRadGame::SR14NetNewUnlocks::count");
namespace NRadEngine { namespace NRadGame {
struct SR14NetReliableTeamStatUpdate {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetReliableTeamStatUpdate> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned int teamid;
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::NRadGame::SR14NetMatchStats &, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetReliableTeamStatUpdate) == 4, "sizeof NRadEngine::NRadGame::SR14NetReliableTeamStatUpdate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReliableTeamStatUpdate, teamid) == 0, "offsetof NRadEngine::NRadGame::SR14NetReliableTeamStatUpdate::teamid");
namespace NRadEngine { namespace NRadGame {
struct SR14NetSaveLoadoutRequest {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetSaveLoadoutRequest> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
    unsigned __int64 loadoutcount;
    unsigned short number;
    ::NRadEngine::SPad<6> pad_;
    SR14NetSaveLoadoutRequest();
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, unsigned __int64, const ::NRadEngine::NRadGame::SR14NetLoadout &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSaveLoadoutRequest) == 24, "sizeof NRadEngine::NRadGame::SR14NetSaveLoadoutRequest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSaveLoadoutRequest, slot) == 0, "offsetof NRadEngine::NRadGame::SR14NetSaveLoadoutRequest::slot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSaveLoadoutRequest, loadoutcount) == 8, "offsetof NRadEngine::NRadGame::SR14NetSaveLoadoutRequest::loadoutcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSaveLoadoutRequest, number) == 16, "offsetof NRadEngine::NRadGame::SR14NetSaveLoadoutRequest::number");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSaveLoadoutRequest, pad_) == 18, "offsetof NRadEngine::NRadGame::SR14NetSaveLoadoutRequest::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14NetSaveLoadoutResult {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetSaveLoadoutResult> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 loadoutcount;
    unsigned __int64 slot;
    SR14NetSaveLoadoutResult();
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::NRadGame::SR14NetLoadout &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetSaveLoadoutResult) == 16, "sizeof NRadEngine::NRadGame::SR14NetSaveLoadoutResult");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSaveLoadoutResult, loadoutcount) == 0, "offsetof NRadEngine::NRadGame::SR14NetSaveLoadoutResult::loadoutcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetSaveLoadoutResult, slot) == 8, "offsetof NRadEngine::NRadGame::SR14NetSaveLoadoutResult::slot");
namespace NRadEngine { namespace NRadGame {
struct SR14NetCurrentLoadoutRequest {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
    SR14NetCurrentLoadoutRequest();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest) == 8, "sizeof NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest, slot) == 0, "offsetof NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest::slot");
namespace NRadEngine { namespace NRadGame {
struct SR14NetCurrentLoadoutResult {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetCurrentLoadoutResult> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
    unsigned __int64 loadoutcount;
    unsigned short number;
    ::NRadEngine::SPad<6> pad_;
    SR14NetCurrentLoadoutResult();
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::NRadGame::SR14NetLoadout &, unsigned __int64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetCurrentLoadoutResult) == 24, "sizeof NRadEngine::NRadGame::SR14NetCurrentLoadoutResult");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCurrentLoadoutResult, slot) == 0, "offsetof NRadEngine::NRadGame::SR14NetCurrentLoadoutResult::slot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCurrentLoadoutResult, loadoutcount) == 8, "offsetof NRadEngine::NRadGame::SR14NetCurrentLoadoutResult::loadoutcount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCurrentLoadoutResult, number) == 16, "offsetof NRadEngine::NRadGame::SR14NetCurrentLoadoutResult::number");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetCurrentLoadoutResult, pad_) == 18, "offsetof NRadEngine::NRadGame::SR14NetCurrentLoadoutResult::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14NetItemEquippedMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetItemEquippedMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
    ::NRadEngine::CSymbol64 loadoutinstance;
    ::NRadEngine::CSymbol64 itemslot;
    ::NRadEngine::CSymbol64 item;
    SR14NetItemEquippedMsg();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetItemEquippedMsg) == 32, "sizeof NRadEngine::NRadGame::SR14NetItemEquippedMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetItemEquippedMsg, slot) == 0, "offsetof NRadEngine::NRadGame::SR14NetItemEquippedMsg::slot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetItemEquippedMsg, loadoutinstance) == 8, "offsetof NRadEngine::NRadGame::SR14NetItemEquippedMsg::loadoutinstance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetItemEquippedMsg, itemslot) == 16, "offsetof NRadEngine::NRadGame::SR14NetItemEquippedMsg::itemslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetItemEquippedMsg, item) == 24, "offsetof NRadEngine::NRadGame::SR14NetItemEquippedMsg::item");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLoadoutNumberMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetLoadoutNumberMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
    unsigned short number;
    ::NRadEngine::SPad<6> pad_;
    SR14NetLoadoutNumberMsg();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLoadoutNumberMsg) == 16, "sizeof NRadEngine::NRadGame::SR14NetLoadoutNumberMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutNumberMsg, slot) == 0, "offsetof NRadEngine::NRadGame::SR14NetLoadoutNumberMsg::slot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutNumberMsg, number) == 8, "offsetof NRadEngine::NRadGame::SR14NetLoadoutNumberMsg::number");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutNumberMsg, pad_) == 10, "offsetof NRadEngine::NRadGame::SR14NetLoadoutNumberMsg::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLeaderboardMsg {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetLeaderboardMsg> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSymbol64 name;
    void Send(::NRadEngine::NRadGame::CR14NetGame &, ::NRadEngine::SPeer, const ::NRadEngine::CJson &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardMsg) == 8, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardMsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardMsg, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardMsg::name");
inline NRadEngine::NRadGame::SR14NetCurrentLoadoutResult::SR14NetCurrentLoadoutResult() : slot((unsigned __int64)-1), loadoutcount(0), number(0) {}
namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetCurrentLoadoutResult::TypeId() { return RAD_SYM("SR14NetCurrentLoadoutResult"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetLeaderboardMsg::TypeId() { return RAD_SYM("SR14NetLeaderboardMsg"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetNewUnlocks::TypeId() { return RAD_SYM("SR14NetNewUnlocks"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetReliableStatUpdate::TypeId() { return RAD_SYM("SR14NetReliableStatUpdate"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetSaveLoadoutRequest::TypeId() { return RAD_SYM("SR14NetSaveLoadoutRequest"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetSaveLoadoutResult::TypeId() { return RAD_SYM("SR14NetSaveLoadoutResult"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetTopAwardsMsg::TypeId() { return RAD_SYM("SR14NetTopAwardsMsg"); }
}}

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14NetUnreliableStatUpdate::TypeId() { return RAD_SYM("SR14NetUnreliableStatUpdate"); }
}}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest::TypeId() { return RAD_SYM("SR14NetCurrentLoadoutRequest"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetItemEquippedMsg::TypeId() { return RAD_SYM("SR14NetItemEquippedMsg"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetLoadoutNumberMsg::TypeId() { return RAD_SYM("SR14NetLoadoutNumberMsg"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetTierRewardMsg::TypeId() { return RAD_SYM("SR14NetTierRewardMsg"); }
}
inline NRadEngine::NRadGame::SR14NetLoadoutNumberMsg::SR14NetLoadoutNumberMsg() : slot((unsigned __int64)-1), number(0) {}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetUnreliableStatUpdate> { enum { value = 0 }; };
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14NetTierRewardMsg::TypeName() { return "SR14NetTierRewardMsg"; }
inline const SMsgReg<NRadGame::SR14NetTierRewardMsg> &NRadGame::SR14NetTierRewardMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetTierRewardMsg>::inst; }
inline const char *NRadGame::SR14NetTopAwardsMsg::TypeName() { return "SR14NetTopAwardsMsg"; }
inline const SMsgReg<NRadGame::SR14NetTopAwardsMsg> &NRadGame::SR14NetTopAwardsMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetTopAwardsMsg>::inst; }
inline const char *NRadGame::SR14NetReliableStatUpdate::TypeName() { return "SR14NetReliableStatUpdate"; }
inline const SMsgReg<NRadGame::SR14NetReliableStatUpdate> &NRadGame::SR14NetReliableStatUpdate::MsgReg() { return SMsgReg<NRadGame::SR14NetReliableStatUpdate>::inst; }
inline CSymbol64 NRadGame::SR14NetReliablePostScoreStats::TypeId() { return RAD_SYM("SR14NetReliablePostScoreStats"); }
inline const char *NRadGame::SR14NetReliablePostScoreStats::TypeName() { return "SR14NetReliablePostScoreStats"; }
inline unsigned __int64 NRadGame::SR14NetReliablePostScoreStats::TypeSize() { return 28; }
inline const SMsgReg<NRadGame::SR14NetReliablePostScoreStats> &NRadGame::SR14NetReliablePostScoreStats::MsgReg() { return SMsgReg<NRadGame::SR14NetReliablePostScoreStats>::inst; }
inline CSymbol64 NRadGame::SR14NetReliableTeamStatUpdate::TypeId() { return RAD_SYM("SR14NetReliableTeamStatUpdate"); }
inline const char *NRadGame::SR14NetReliableTeamStatUpdate::TypeName() { return "SR14NetReliableTeamStatUpdate"; }
inline unsigned __int64 NRadGame::SR14NetReliableTeamStatUpdate::TypeSize() { return 4; }
inline const SMsgReg<NRadGame::SR14NetReliableTeamStatUpdate> &NRadGame::SR14NetReliableTeamStatUpdate::MsgReg() { return SMsgReg<NRadGame::SR14NetReliableTeamStatUpdate>::inst; }
inline const char *NRadGame::SR14NetUnreliableStatUpdate::TypeName() { return "SR14NetUnreliableStatUpdate"; }
inline const SMsgReg<NRadGame::SR14NetUnreliableStatUpdate> &NRadGame::SR14NetUnreliableStatUpdate::MsgReg() { return SMsgReg<NRadGame::SR14NetUnreliableStatUpdate>::inst; }
inline const char *NRadGame::SR14NetNewUnlocks::TypeName() { return "SR14NetNewUnlocks"; }
inline const SMsgReg<NRadGame::SR14NetNewUnlocks> &NRadGame::SR14NetNewUnlocks::MsgReg() { return SMsgReg<NRadGame::SR14NetNewUnlocks>::inst; }
inline const char *NRadGame::SR14NetSaveLoadoutRequest::TypeName() { return "SR14NetSaveLoadoutRequest"; }
inline const SMsgReg<NRadGame::SR14NetSaveLoadoutRequest> &NRadGame::SR14NetSaveLoadoutRequest::MsgReg() { return SMsgReg<NRadGame::SR14NetSaveLoadoutRequest>::inst; }
inline const char *NRadGame::SR14NetSaveLoadoutResult::TypeName() { return "SR14NetSaveLoadoutResult"; }
inline const SMsgReg<NRadGame::SR14NetSaveLoadoutResult> &NRadGame::SR14NetSaveLoadoutResult::MsgReg() { return SMsgReg<NRadGame::SR14NetSaveLoadoutResult>::inst; }
inline const char *NRadGame::SR14NetCurrentLoadoutRequest::TypeName() { return "SR14NetCurrentLoadoutRequest"; }
inline const SMsgReg<NRadGame::SR14NetCurrentLoadoutRequest> &NRadGame::SR14NetCurrentLoadoutRequest::MsgReg() { return SMsgReg<NRadGame::SR14NetCurrentLoadoutRequest>::inst; }
inline const char *NRadGame::SR14NetCurrentLoadoutResult::TypeName() { return "SR14NetCurrentLoadoutResult"; }
inline const SMsgReg<NRadGame::SR14NetCurrentLoadoutResult> &NRadGame::SR14NetCurrentLoadoutResult::MsgReg() { return SMsgReg<NRadGame::SR14NetCurrentLoadoutResult>::inst; }
inline const char *NRadGame::SR14NetItemEquippedMsg::TypeName() { return "SR14NetItemEquippedMsg"; }
inline const SMsgReg<NRadGame::SR14NetItemEquippedMsg> &NRadGame::SR14NetItemEquippedMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetItemEquippedMsg>::inst; }
inline const char *NRadGame::SR14NetLoadoutNumberMsg::TypeName() { return "SR14NetLoadoutNumberMsg"; }
inline const SMsgReg<NRadGame::SR14NetLoadoutNumberMsg> &NRadGame::SR14NetLoadoutNumberMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetLoadoutNumberMsg>::inst; }
inline const char *NRadGame::SR14NetLeaderboardMsg::TypeName() { return "SR14NetLeaderboardMsg"; }
inline const SMsgReg<NRadGame::SR14NetLeaderboardMsg> &NRadGame::SR14NetLeaderboardMsg::MsgReg() { return SMsgReg<NRadGame::SR14NetLeaderboardMsg>::inst; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest::SR14NetCurrentLoadoutRequest() : slot(0xffffffffffffffff) {}
inline NRadEngine::NRadGame::SR14NetItemEquippedMsg::SR14NetItemEquippedMsg() : slot(0xffffffffffffffff), loadoutinstance(::NRadEngine::kEmptySymbol), itemslot(::NRadEngine::kEmptySymbol), item(::NRadEngine::kEmptySymbol) {}
inline NRadEngine::NRadGame::SR14NetNewUnlocks::SR14NetNewUnlocks() : count(0) {}
inline NRadEngine::NRadGame::SR14NetSaveLoadoutRequest::SR14NetSaveLoadoutRequest() : slot(0), loadoutcount(0) {}
inline NRadEngine::NRadGame::SR14NetSaveLoadoutResult::SR14NetSaveLoadoutResult() : loadoutcount(0), slot(0xffffffffffffffff) {}
inline NRadEngine::NRadGame::SR14NetTierRewardMsg::SR14NetTierRewardMsg() {}
inline NRadEngine::NRadGame::SR14NetTopAwardsMsg::SR14NetTopAwardsMsg() : count(0) {}

inline unsigned __int64 NRadEngine::NRadGame::SR14NetCurrentLoadoutRequest::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetCurrentLoadoutResult::TypeSize() { return 24; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetItemEquippedMsg::TypeSize() { return 32; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetLeaderboardMsg::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetLoadoutNumberMsg::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetNewUnlocks::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetReliableStatUpdate::TypeSize() { return 4; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetSaveLoadoutRequest::TypeSize() { return 24; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetSaveLoadoutResult::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTierRewardMsg::TypeSize() { return 32; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetTopAwardsMsg::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetUnreliableStatUpdate::TypeSize() { return 16; }
