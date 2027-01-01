#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/script/cscriptinstance.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetGameLoadLevelEvent; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetGameSettingsEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetGameBotSpawnRequest; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetGameTutorialModeRequest; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetComponentEvent; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetReplicatedDeltaUnreliableVars; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetReplicatedDeltaAck; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayEmote; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetGameLoadLevelEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetGameLoadLevelEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSymbol64 levelname;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGameLoadLevelEvent) == 8, "sizeof NRadEngine::NRadGame::SR14NetGameLoadLevelEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameLoadLevelEvent, levelname) == 0, "offsetof NRadEngine::NRadGame::SR14NetGameLoadLevelEvent::levelname");
namespace NRadEngine { namespace NRadGame {
struct SR14NetGameSettingsEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetGameSettingsEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::NRadGame::SR14MPSettings settings;
    ::NRadEngine::CSymbol64 settingtype;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGameSettingsEvent) == 840, "sizeof NRadEngine::NRadGame::SR14NetGameSettingsEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameSettingsEvent, settings) == 0, "offsetof NRadEngine::NRadGame::SR14NetGameSettingsEvent::settings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameSettingsEvent, settingtype) == 832, "offsetof NRadEngine::NRadGame::SR14NetGameSettingsEvent::settingtype");
namespace NRadEngine { namespace NRadGame {
struct SR14NetGameBotSpawnRequest {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetGameBotSpawnRequest> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned short teamid : 2;
    unsigned short unused : 14;
    ::NRadEngine::SPad<6> pad;
    ::NRadEngine::CSymbol64 loadout;
    ::NRadEngine::CTransfQ xf;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGameBotSpawnRequest) == 48, "sizeof NRadEngine::NRadGame::SR14NetGameBotSpawnRequest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameBotSpawnRequest, pad) == 2, "offsetof NRadEngine::NRadGame::SR14NetGameBotSpawnRequest::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameBotSpawnRequest, loadout) == 8, "offsetof NRadEngine::NRadGame::SR14NetGameBotSpawnRequest::loadout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGameBotSpawnRequest, xf) == 16, "offsetof NRadEngine::NRadGame::SR14NetGameBotSpawnRequest::xf");
namespace NRadEngine { namespace NRadGame {
struct SR14NetGameTutorialModeRequest {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetGameTutorialModeRequest> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned short teamid : 2;
    unsigned short enable : 1;
    unsigned short unused : 13;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGameTutorialModeRequest) == 2, "sizeof NRadEngine::NRadGame::SR14NetGameTutorialModeRequest");
namespace NRadEngine { namespace NRadGame {
struct SR14NetComponentEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetComponentEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SComponentEvent data;
    unsigned short teamid : 2;
    unsigned short relay : 1;
    unsigned short unused : 13;
    ::NRadEngine::SPad<6> pad;
    SR14NetComponentEvent();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetComponentEvent) == 64, "sizeof NRadEngine::NRadGame::SR14NetComponentEvent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetComponentEvent, data) == 0, "offsetof NRadEngine::NRadGame::SR14NetComponentEvent::data");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetComponentEvent, pad) == 58, "offsetof NRadEngine::NRadGame::SR14NetComponentEvent::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetReplicatedDeltaUnreliableVars {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned int framenum;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars) == 4, "sizeof NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars, framenum) == 0, "offsetof NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars::framenum");
namespace NRadEngine { namespace NRadGame {
struct SR14NetReplicatedDeltaAck {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetReplicatedDeltaAck> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned int clientid;
    unsigned int framenum;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetReplicatedDeltaAck) == 8, "sizeof NRadEngine::NRadGame::SR14NetReplicatedDeltaAck");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReplicatedDeltaAck, clientid) == 0, "offsetof NRadEngine::NRadGame::SR14NetReplicatedDeltaAck::clientid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetReplicatedDeltaAck, framenum) == 4, "offsetof NRadEngine::NRadGame::SR14NetReplicatedDeltaAck::framenum");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayEmote {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::NRadGame::SR14NetPlayEmote> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSymbol64 emoteslot;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    ::NRadEngine::SPad<4> pad_;
    SR14NetPlayEmote();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayEmote) == 16, "sizeof NRadEngine::NRadGame::SR14NetPlayEmote");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayEmote, emoteslot) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayEmote::emoteslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayEmote, userid) == 8, "offsetof NRadEngine::NRadGame::SR14NetPlayEmote::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayEmote, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14NetPlayEmote::pad_");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetComponentEvent::TypeId() { return RAD_SYM("SR14NetComponentEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetGameBotSpawnRequest::TypeId() { return RAD_SYM("SR14NetGameBotSpawnRequest"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetGameLoadLevelEvent::TypeId() { return RAD_SYM("SR14NetGameLoadLevelEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetGameSettingsEvent::TypeId() { return RAD_SYM("SR14NetGameSettingsEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetGameTutorialModeRequest::TypeId() { return RAD_SYM("SR14NetGameTutorialModeRequest"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetPlayEmote::TypeId() { return RAD_SYM("SR14NetPlayEmote"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetReplicatedDeltaAck::TypeId() { return RAD_SYM("SR14NetReplicatedDeltaAck"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars::TypeId() { return RAD_SYM("SR14NetReplicatedDeltaUnreliableVars"); }
}
inline NRadEngine::NRadGame::SR14NetComponentEvent::SR14NetComponentEvent() : teamid(3), relay(0), unused(0) {}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetReplicatedDeltaAck> { enum { value = 0 }; };
template <> struct SBroadcasterMessageReliable<NRadGame::SR14NetReplicatedDeltaUnreliableVars> { enum { value = 0 }; };
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *NRadGame::SR14NetGameLoadLevelEvent::TypeName() { return "SR14NetGameLoadLevelEvent"; }
inline const SMsgReg<NRadGame::SR14NetGameLoadLevelEvent> &NRadGame::SR14NetGameLoadLevelEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetGameLoadLevelEvent>::inst; }
inline const char *NRadGame::SR14NetGameSettingsEvent::TypeName() { return "SR14NetGameSettingsEvent"; }
inline const SMsgReg<NRadGame::SR14NetGameSettingsEvent> &NRadGame::SR14NetGameSettingsEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetGameSettingsEvent>::inst; }
inline const char *NRadGame::SR14NetGameBotSpawnRequest::TypeName() { return "SR14NetGameBotSpawnRequest"; }
inline const SMsgReg<NRadGame::SR14NetGameBotSpawnRequest> &NRadGame::SR14NetGameBotSpawnRequest::MsgReg() { return SMsgReg<NRadGame::SR14NetGameBotSpawnRequest>::inst; }
inline const char *NRadGame::SR14NetGameTutorialModeRequest::TypeName() { return "SR14NetGameTutorialModeRequest"; }
inline const SMsgReg<NRadGame::SR14NetGameTutorialModeRequest> &NRadGame::SR14NetGameTutorialModeRequest::MsgReg() { return SMsgReg<NRadGame::SR14NetGameTutorialModeRequest>::inst; }
inline const char *NRadGame::SR14NetComponentEvent::TypeName() { return "SR14NetComponentEvent"; }
inline const SMsgReg<NRadGame::SR14NetComponentEvent> &NRadGame::SR14NetComponentEvent::MsgReg() { return SMsgReg<NRadGame::SR14NetComponentEvent>::inst; }
inline const char *NRadGame::SR14NetReplicatedDeltaUnreliableVars::TypeName() { return "SR14NetReplicatedDeltaUnreliableVars"; }
inline const SMsgReg<NRadGame::SR14NetReplicatedDeltaUnreliableVars> &NRadGame::SR14NetReplicatedDeltaUnreliableVars::MsgReg() { return SMsgReg<NRadGame::SR14NetReplicatedDeltaUnreliableVars>::inst; }
inline const char *NRadGame::SR14NetReplicatedDeltaAck::TypeName() { return "SR14NetReplicatedDeltaAck"; }
inline const SMsgReg<NRadGame::SR14NetReplicatedDeltaAck> &NRadGame::SR14NetReplicatedDeltaAck::MsgReg() { return SMsgReg<NRadGame::SR14NetReplicatedDeltaAck>::inst; }
inline const char *NRadGame::SR14NetPlayEmote::TypeName() { return "SR14NetPlayEmote"; }
inline const SMsgReg<NRadGame::SR14NetPlayEmote> &NRadGame::SR14NetPlayEmote::MsgReg() { return SMsgReg<NRadGame::SR14NetPlayEmote>::inst; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetPlayEmote::SR14NetPlayEmote() : emoteslot(::NRadEngine::kEmptySymbol) {}

inline unsigned __int64 NRadEngine::NRadGame::SR14NetComponentEvent::TypeSize() { return 64; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetGameBotSpawnRequest::TypeSize() { return 48; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetGameSettingsEvent::TypeSize() { return 840; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetGameTutorialModeRequest::TypeSize() { return 2; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetPlayEmote::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetReplicatedDeltaAck::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::NRadGame::SR14NetReplicatedDeltaUnreliableVars::TypeSize() { return 4; }
