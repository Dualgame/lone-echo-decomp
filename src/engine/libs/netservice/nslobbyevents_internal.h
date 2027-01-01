#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/netservice/nslobbyevents.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/csysuuid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { struct SNSLobbyStartSessionv2; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { struct SNSLobbyAcceptPlayersSuccessv2; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { struct SNSLobbyAcceptPlayersFailurev2; }
namespace NRadEngine { struct SNSLobbyJoinRequestv3; }
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { struct SNSLobbyLocalEntrantv2; }
namespace NRadEngine { struct SNSLobbyJoinSetup; }
namespace NRadEngine { struct SNSLobbyJoinRejectedInternal; }
namespace NRadEngine { struct SNSLobbyAddEntrantRequestv3; }
namespace NRadEngine { struct SNSLobbyPassOwnership; }
namespace NRadEngine { struct SNSLobbyEntrantSlotChangeDone; }
namespace NRadEngine { struct SNSLobbySmiteEntrant; }
namespace NRadEngine { struct SNSLobbyLockEntrants; }
namespace NRadEngine { struct SNSLobbyUnlockEntrants; }
namespace NRadEngine { struct SNSLobbyUpdatePings; }
namespace NRadEngine { struct SNSLobbyOwnerState; }
namespace NRadEngine { struct SNSLobbyEntrantStatev2; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { struct SNSLobbyEntrantRemoved; }
namespace NRadEngine {
struct SNSLobbyLocalEntrantv2 {
public:
    ::NRadEngine::SUuid loginid;
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::SUuid plrsessionid;
    unsigned short teamidx;
    ::NRadEngine::SPad<6> pad;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyLocalEntrantv2) == 56, "sizeof NRadEngine::SNSLobbyLocalEntrantv2");
static_assert(offsetof(::NRadEngine::SNSLobbyLocalEntrantv2, loginid) == 0, "offsetof NRadEngine::SNSLobbyLocalEntrantv2::loginid");
static_assert(offsetof(::NRadEngine::SNSLobbyLocalEntrantv2, userid) == 16, "offsetof NRadEngine::SNSLobbyLocalEntrantv2::userid");
static_assert(offsetof(::NRadEngine::SNSLobbyLocalEntrantv2, plrsessionid) == 32, "offsetof NRadEngine::SNSLobbyLocalEntrantv2::plrsessionid");
static_assert(offsetof(::NRadEngine::SNSLobbyLocalEntrantv2, teamidx) == 48, "offsetof NRadEngine::SNSLobbyLocalEntrantv2::teamidx");
static_assert(offsetof(::NRadEngine::SNSLobbyLocalEntrantv2, pad) == 50, "offsetof NRadEngine::SNSLobbyLocalEntrantv2::pad");
namespace NRadEngine {
struct SNSLobbyStartSessionv2 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyStartSessionv2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 playerlimit;
    ::NRadEngine::SUuid gamesessionid;
    void SendLocal(::NRadEngine::CBroadcaster &, unsigned __int64, const ::NRadEngine::SUuid &, const ::NRadEngine::CJson &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyStartSessionv2) == 24, "sizeof NRadEngine::SNSLobbyStartSessionv2");
static_assert(offsetof(::NRadEngine::SNSLobbyStartSessionv2, playerlimit) == 0, "offsetof NRadEngine::SNSLobbyStartSessionv2::playerlimit");
static_assert(offsetof(::NRadEngine::SNSLobbyStartSessionv2, gamesessionid) == 8, "offsetof NRadEngine::SNSLobbyStartSessionv2::gamesessionid");
namespace NRadEngine {
struct SNSLobbyAcceptPlayersSuccessv2 {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyAcceptPlayersSuccessv2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void SendLocal(::NRadEngine::CBroadcaster &, const ::NRadEngine::CArrayView<::NRadEngine::SUuid const,0> &);
    void SendLocalDeferred(::NRadEngine::CBroadcaster &, const ::NRadEngine::CArrayView<::NRadEngine::SUuid const,0> &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyAcceptPlayersSuccessv2) == 1, "sizeof NRadEngine::SNSLobbyAcceptPlayersSuccessv2");
namespace NRadEngine {
struct SNSLobbyAcceptPlayersFailurev2 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyAcceptPlayersFailurev2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::ENSPlayerSessionError error;
    void SendLocal(::NRadEngine::CBroadcaster &, ::NRadEngine::ENSPlayerSessionError, const ::NRadEngine::CArrayView<::NRadEngine::SUuid const,0> &);
    void SendLocalDeferred(::NRadEngine::CBroadcaster &, ::NRadEngine::ENSPlayerSessionError, const ::NRadEngine::CArrayView<::NRadEngine::SUuid const,0> &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyAcceptPlayersFailurev2) == 1, "sizeof NRadEngine::SNSLobbyAcceptPlayersFailurev2");
static_assert(offsetof(::NRadEngine::SNSLobbyAcceptPlayersFailurev2, error) == 0, "offsetof NRadEngine::SNSLobbyAcceptPlayersFailurev2::error");
namespace NRadEngine {
struct SNSLobbyJoinRequestv3 {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyJoinRequestv3> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, const ::NRadEngine::CArrayView<::NRadEngine::SNSLobbyLocalEntrantv2 const,0> &);
    void SendLocal(::NRadEngine::CBroadcaster &, const ::NRadEngine::CArrayView<::NRadEngine::SNSLobbyLocalEntrantv2 const,0> &);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinRequestv3) == 1, "sizeof NRadEngine::SNSLobbyJoinRequestv3");
namespace NRadEngine {
struct SNSLobbyJoinSetup {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyJoinSetup> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 maxplayercount;
    unsigned __int64 settingscount;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinSetup) == 16, "sizeof NRadEngine::SNSLobbyJoinSetup");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSetup, maxplayercount) == 0, "offsetof NRadEngine::SNSLobbyJoinSetup::maxplayercount");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinSetup, settingscount) == 8, "offsetof NRadEngine::SNSLobbyJoinSetup::settingscount");
namespace NRadEngine {
struct SNSLobbyJoinRejectedInternal {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyJoinRejectedInternal> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SUuid gamesessionid;
    ::NRadEngine::ENSPlayerSessionError error;
    ::NRadEngine::SPad<3> errorpad;
    SNSLobbyJoinRejectedInternal(const ::NRadEngine::SUuid &, ::NRadEngine::ENSPlayerSessionError);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyJoinRejectedInternal) == 20, "sizeof NRadEngine::SNSLobbyJoinRejectedInternal");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinRejectedInternal, gamesessionid) == 0, "offsetof NRadEngine::SNSLobbyJoinRejectedInternal::gamesessionid");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinRejectedInternal, error) == 16, "offsetof NRadEngine::SNSLobbyJoinRejectedInternal::error");
static_assert(offsetof(::NRadEngine::SNSLobbyJoinRejectedInternal, errorpad) == 17, "offsetof NRadEngine::SNSLobbyJoinRejectedInternal::errorpad");
namespace NRadEngine {
struct SNSLobbyAddEntrantRequestv3 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyAddEntrantRequestv3> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SNSLobbyLocalEntrantv2 entrant;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyAddEntrantRequestv3) == 56, "sizeof NRadEngine::SNSLobbyAddEntrantRequestv3");
static_assert(offsetof(::NRadEngine::SNSLobbyAddEntrantRequestv3, entrant) == 0, "offsetof NRadEngine::SNSLobbyAddEntrantRequestv3::entrant");
namespace NRadEngine {
struct SNSLobbyPassOwnership {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyPassOwnership> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyPassOwnership) == 8, "sizeof NRadEngine::SNSLobbyPassOwnership");
static_assert(offsetof(::NRadEngine::SNSLobbyPassOwnership, slot) == 0, "offsetof NRadEngine::SNSLobbyPassOwnership::slot");
namespace NRadEngine {
struct SNSLobbyEntrantSlotChangeDone {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyEntrantSlotChangeDone> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 oldslot;
    unsigned __int64 newslot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantSlotChangeDone) == 16, "sizeof NRadEngine::SNSLobbyEntrantSlotChangeDone");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantSlotChangeDone, oldslot) == 0, "offsetof NRadEngine::SNSLobbyEntrantSlotChangeDone::oldslot");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantSlotChangeDone, newslot) == 8, "offsetof NRadEngine::SNSLobbyEntrantSlotChangeDone::newslot");
namespace NRadEngine {
struct SNSLobbySmiteEntrant {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbySmiteEntrant> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbySmiteEntrant) == 8, "sizeof NRadEngine::SNSLobbySmiteEntrant");
static_assert(offsetof(::NRadEngine::SNSLobbySmiteEntrant, slot) == 0, "offsetof NRadEngine::SNSLobbySmiteEntrant::slot");
namespace NRadEngine {
struct SNSLobbyLockEntrants {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyLockEntrants> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyLockEntrants) == 1, "sizeof NRadEngine::SNSLobbyLockEntrants");
namespace NRadEngine {
struct SNSLobbyUnlockEntrants {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyUnlockEntrants> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyUnlockEntrants) == 1, "sizeof NRadEngine::SNSLobbyUnlockEntrants");
namespace NRadEngine {
struct SNSLobbyUpdatePings {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyUpdatePings> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, const void *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyUpdatePings) == 1, "sizeof NRadEngine::SNSLobbyUpdatePings");
namespace NRadEngine {
struct SNSLobbyOwnerState {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyOwnerState> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    void Send(::NRadEngine::CBroadcaster &, ::NRadEngine::SPeer, const char *, unsigned __int64);
    void Batch(::NRadEngine::CBroadcaster &, const char *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyOwnerState) == 1, "sizeof NRadEngine::SNSLobbyOwnerState");
namespace NRadEngine {
struct SNSLobbyEntrantStatev2 {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyEntrantStatev2> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
    ::NRadEngine::SNSUserID userid;
    ::NRadEngine::CSymbol64 platformid;
    ::NRadEngine::CFixedStringT<36> uniquename;
    ::NRadEngine::CFixedStringT<36> displayname;
    unsigned int crossplayenabled;
    unsigned short genidx;
    unsigned short teamidx;
    SNSLobbyEntrantStatev2(unsigned __int64, const ::NRadEngine::SNSUserID &, ::NRadEngine::CSymbol64, const ::NRadEngine::CFixedStringT<36> &, const ::NRadEngine::CFixedStringT<36> &, unsigned int, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantStatev2) == 112, "sizeof NRadEngine::SNSLobbyEntrantStatev2");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, slot) == 0, "offsetof NRadEngine::SNSLobbyEntrantStatev2::slot");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, userid) == 8, "offsetof NRadEngine::SNSLobbyEntrantStatev2::userid");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, platformid) == 24, "offsetof NRadEngine::SNSLobbyEntrantStatev2::platformid");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, uniquename) == 32, "offsetof NRadEngine::SNSLobbyEntrantStatev2::uniquename");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, displayname) == 68, "offsetof NRadEngine::SNSLobbyEntrantStatev2::displayname");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, crossplayenabled) == 104, "offsetof NRadEngine::SNSLobbyEntrantStatev2::crossplayenabled");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, genidx) == 108, "offsetof NRadEngine::SNSLobbyEntrantStatev2::genidx");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantStatev2, teamidx) == 110, "offsetof NRadEngine::SNSLobbyEntrantStatev2::teamidx");
namespace NRadEngine {
struct SNSLobbyEntrantRemoved {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLobbyEntrantRemoved> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 slot;
};
}
static_assert(sizeof(::NRadEngine::SNSLobbyEntrantRemoved) == 8, "sizeof NRadEngine::SNSLobbyEntrantRemoved");
static_assert(offsetof(::NRadEngine::SNSLobbyEntrantRemoved, slot) == 0, "offsetof NRadEngine::SNSLobbyEntrantRemoved::slot");
namespace NRadEngine {
inline CSymbol64 SNSLobbyOwnerState::TypeId() { return RAD_SYM("SNSLobbyOwnerState"); }
}
namespace NRadEngine {
inline CSymbol64 SNSLobbyAcceptPlayersSuccessv2::TypeId() { return RAD_SYM("SNSLobbyAcceptPlayersSuccessv2"); }
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyAcceptPlayersFailurev2::TypeId() { return RAD_SYM("SNSLobbyAcceptPlayersFailurev2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyAddEntrantRequestv3::TypeId() { return RAD_SYM("SNSLobbyAddEntrantRequestv3"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyEntrantRemoved::TypeId() { return RAD_SYM("SNSLobbyEntrantRemoved"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyEntrantSlotChangeDone::TypeId() { return RAD_SYM("SNSLobbyEntrantSlotChangeDone"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyEntrantStatev2::TypeId() { return RAD_SYM("SNSLobbyEntrantStatev2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyJoinRejectedInternal::TypeId() { return RAD_SYM("SNSLobbyJoinRejectedInternal"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyJoinRequestv3::TypeId() { return RAD_SYM("SNSLobbyJoinRequestv3"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyJoinSetup::TypeId() { return RAD_SYM("SNSLobbyJoinSetup"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyLockEntrants::TypeId() { return RAD_SYM("SNSLobbyLockEntrants"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyPassOwnership::TypeId() { return RAD_SYM("SNSLobbyPassOwnership"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbySmiteEntrant::TypeId() { return RAD_SYM("SNSLobbySmiteEntrant"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyStartSessionv2::TypeId() { return RAD_SYM("SNSLobbyStartSessionv2"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyUnlockEntrants::TypeId() { return RAD_SYM("SNSLobbyUnlockEntrants"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLobbyUpdatePings::TypeId() { return RAD_SYM("SNSLobbyUpdatePings"); }
}
inline const char * NRadEngine::SNSLobbyEntrantSlotChangeDone::TypeName() { return "SNSLobbyEntrantSlotChangeDone"; }

#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/containers/ctemparray.h"
#include "engine/libs/json/json.h"
namespace NRadEngine {
template <> struct SMsg<SNSLobbyStartSessionv2> {
    SPeer sender;
    unsigned __int64 playerlimit;
    SUuid gamesessionid;
    const char *jsonbuf;
    unsigned __int64 jsonlen;
    SMsg(SPeer sender_, unsigned __int64, const SNSLobbyStartSessionv2 &msg, const void *buf, unsigned __int64 size)
        : sender(sender_), playerlimit(msg.playerlimit), gamesessionid(msg.gamesessionid), jsonbuf(static_cast<const char *>(buf)), jsonlen(size - 1) {
        RAD_ASSERT(buf != nullptr);
        RAD_ASSERT(size > 0);
    }
    int DecodeSettings(CJson &settings) const { return settings.DecodeFrom(jsonbuf, jsonlen); }
};
template <> struct SMsg<SNSLobbyJoinAcceptedv2> {
    SPeer sender;
    CArrayView<const SNSLobbyEntrantSession, 0> etrsessions;
    SMsg(SPeer sender_, unsigned __int64, const SNSLobbyJoinAcceptedv2 &, const void *data, unsigned __int64 size)
        : sender(sender_), etrsessions(data, size / CArrayView<const SNSLobbyEntrantSession, 0>::EntrySize()) { RAD_ASSERT(etrsessions.Size() == size); }
};
inline void SNSLobbyOwnerState::Send(CBroadcaster &broadcaster, SPeer peer, const char *jsondata, unsigned __int64 jsonsize) { RAD_ASSERT(jsondata == nullptr || jsondata[jsonsize - 1] == 0);
    broadcaster.Broadcast(*this, jsondata, jsonsize, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
}
inline const char *SNSLobbyAddEntrantRequestv3::TypeName() { return "SNSLobbyAddEntrantRequestv3"; }
inline const char *SNSLobbyAcceptPlayersSuccessv2::TypeName() { return "SNSLobbyAcceptPlayersSuccessv2"; }
}

inline void NRadEngine::SNSLobbyAcceptPlayersSuccessv2::SendLocal(CBroadcaster &broadcaster, const CArrayView<const SUuid, 0> &plrsessions) {
    broadcaster.SendLocalEvent(*this, plrsessions.GetString(), plrsessions.UsedSize());
}

inline NRadEngine::SNSLobbyEntrantStatev2::SNSLobbyEntrantStatev2(unsigned __int64 slot_, const SNSUserID &userid_, CSymbol64 platformid_, const CFixedStringT<36> &uniquename_,
    const CFixedStringT<36> &displayname_, unsigned int crossplayenabled_, unsigned short genidx_, unsigned short teamidx_)
    : slot(slot_), userid(userid_), platformid(platformid_), uniquename(uniquename_), displayname(displayname_), crossplayenabled(crossplayenabled_), genidx(genidx_), teamidx(teamidx_) {}

namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<SNSLobbyUpdatePings> { enum { value = 0 }; };
template <> struct SMsg<SNSLobbyAcceptPlayersSuccessv2> {
    SPeer sender;
    CArrayView<const SUuid, 0> plrsessionids;
    SMsg(SPeer sender_, unsigned __int64, const SNSLobbyAcceptPlayersSuccessv2 &, const void *data, unsigned __int64 size)
        : sender(sender_), plrsessionids(data, size / CArrayView<const SUuid, 0>::EntrySize()) { RAD_ASSERT(plrsessionids.Size() == size); }
};
template <> struct SMsg<SNSLobbyAcceptPlayersFailurev2> {
    SPeer sender;
    ENSPlayerSessionError error;
    SPad<7> pad;
    CArrayView<const SUuid, 0> plrsessionids;
    SMsg(SPeer sender_, unsigned __int64, const SNSLobbyAcceptPlayersFailurev2 &msg, const void *data, unsigned __int64 size)
        : sender(sender_), error(msg.error), pad(0), plrsessionids(data, size / CArrayView<const SUuid, 0>::EntrySize()) { RAD_ASSERT(plrsessionids.Size() == size); }
};
template <> struct SMsg<SNSLobbyJoinRequestv3> {
    SPeer sender;
    CArrayView<const SNSLobbyLocalEntrantv2, 0> entrants;
    SMsg(SPeer sender_, unsigned __int64, const SNSLobbyJoinRequestv3 &, const void *data, unsigned __int64 size)
        : sender(sender_), entrants(data, size / CArrayView<const SNSLobbyLocalEntrantv2, 0>::EntrySize()) { RAD_ASSERT(entrants.Size() == size); }
};
inline SNSLobbyJoinRejectedInternal::SNSLobbyJoinRejectedInternal(const SUuid &gamesessionid, ENSPlayerSessionError error)
    : gamesessionid(gamesessionid), error(error), errorpad(0) {}
inline void SNSLobbyOwnerState::Batch(CBroadcaster &broadcaster, const char *jsondata, unsigned __int64 jsonsize) { RAD_ASSERT(jsondata == nullptr || jsondata[jsonsize - 1] == 0);
    broadcaster.AddToBatch(*this, jsondata, jsonsize);
}
inline void SNSLobbyJoinAcceptedv2::Batch(CBroadcaster &broadcaster, const CArrayView<const SNSLobbyEntrantSession, 0> &etrsessions) {
    broadcaster.AddToBatch(*this, etrsessions.GetString(), etrsessions.UsedSize());
}
inline void SNSLobbyJoinRequestv3::Send(CBroadcaster &broadcaster, SPeer peer, const CArrayView<const SNSLobbyLocalEntrantv2, 0> &entrants) {
    broadcaster.Broadcast(*this, entrants.GetString(), entrants.UsedSize(), peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
}
inline void SNSLobbyUpdatePings::Send(CBroadcaster &broadcaster, SPeer peer, const void *data, unsigned __int64 size) {
    broadcaster.Broadcast(*this, data, size, peer, static_cast<unsigned __int64>(RAD_SYM("pings")), 1.0f, kEmptySymbol);
}
inline const char *SNSLobbyEntrantRemoved::TypeName() { return "SNSLobbyEntrantRemoved"; }
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *SNSLobbyStartSessionv2::TypeName() { return "SNSLobbyStartSessionv2"; }
inline const SMsgReg<SNSLobbyStartSessionv2> &SNSLobbyStartSessionv2::MsgReg() { return SMsgReg<SNSLobbyStartSessionv2>::inst; }
inline const SMsgReg<SNSLobbyAcceptPlayersSuccessv2> &SNSLobbyAcceptPlayersSuccessv2::MsgReg() { return SMsgReg<SNSLobbyAcceptPlayersSuccessv2>::inst; }
inline const char *SNSLobbyAcceptPlayersFailurev2::TypeName() { return "SNSLobbyAcceptPlayersFailurev2"; }
inline const SMsgReg<SNSLobbyAcceptPlayersFailurev2> &SNSLobbyAcceptPlayersFailurev2::MsgReg() { return SMsgReg<SNSLobbyAcceptPlayersFailurev2>::inst; }
inline const char *SNSLobbyJoinRequestv3::TypeName() { return "SNSLobbyJoinRequestv3"; }
inline const SMsgReg<SNSLobbyJoinRequestv3> &SNSLobbyJoinRequestv3::MsgReg() { return SMsgReg<SNSLobbyJoinRequestv3>::inst; }
inline const char *SNSLobbyJoinSetup::TypeName() { return "SNSLobbyJoinSetup"; }
inline const SMsgReg<SNSLobbyJoinSetup> &SNSLobbyJoinSetup::MsgReg() { return SMsgReg<SNSLobbyJoinSetup>::inst; }
inline const char *SNSLobbyJoinRejectedInternal::TypeName() { return "SNSLobbyJoinRejectedInternal"; }
inline const SMsgReg<SNSLobbyJoinRejectedInternal> &SNSLobbyJoinRejectedInternal::MsgReg() { return SMsgReg<SNSLobbyJoinRejectedInternal>::inst; }
inline const SMsgReg<SNSLobbyAddEntrantRequestv3> &SNSLobbyAddEntrantRequestv3::MsgReg() { return SMsgReg<SNSLobbyAddEntrantRequestv3>::inst; }
inline const char *SNSLobbyPassOwnership::TypeName() { return "SNSLobbyPassOwnership"; }
inline const SMsgReg<SNSLobbyPassOwnership> &SNSLobbyPassOwnership::MsgReg() { return SMsgReg<SNSLobbyPassOwnership>::inst; }
inline const SMsgReg<SNSLobbyEntrantSlotChangeDone> &SNSLobbyEntrantSlotChangeDone::MsgReg() { return SMsgReg<SNSLobbyEntrantSlotChangeDone>::inst; }
inline const char *SNSLobbySmiteEntrant::TypeName() { return "SNSLobbySmiteEntrant"; }
inline const SMsgReg<SNSLobbySmiteEntrant> &SNSLobbySmiteEntrant::MsgReg() { return SMsgReg<SNSLobbySmiteEntrant>::inst; }
inline const char *SNSLobbyLockEntrants::TypeName() { return "SNSLobbyLockEntrants"; }
inline const SMsgReg<SNSLobbyLockEntrants> &SNSLobbyLockEntrants::MsgReg() { return SMsgReg<SNSLobbyLockEntrants>::inst; }
inline const char *SNSLobbyUnlockEntrants::TypeName() { return "SNSLobbyUnlockEntrants"; }
inline const SMsgReg<SNSLobbyUnlockEntrants> &SNSLobbyUnlockEntrants::MsgReg() { return SMsgReg<SNSLobbyUnlockEntrants>::inst; }
inline const char *SNSLobbyUpdatePings::TypeName() { return "SNSLobbyUpdatePings"; }
inline const SMsgReg<SNSLobbyUpdatePings> &SNSLobbyUpdatePings::MsgReg() { return SMsgReg<SNSLobbyUpdatePings>::inst; }
inline const char *SNSLobbyOwnerState::TypeName() { return "SNSLobbyOwnerState"; }
inline const SMsgReg<SNSLobbyOwnerState> &SNSLobbyOwnerState::MsgReg() { return SMsgReg<SNSLobbyOwnerState>::inst; }
inline const char *SNSLobbyEntrantStatev2::TypeName() { return "SNSLobbyEntrantStatev2"; }
inline const SMsgReg<SNSLobbyEntrantStatev2> &SNSLobbyEntrantStatev2::MsgReg() { return SMsgReg<SNSLobbyEntrantStatev2>::inst; }
inline const SMsgReg<SNSLobbyEntrantRemoved> &SNSLobbyEntrantRemoved::MsgReg() { return SMsgReg<SNSLobbyEntrantRemoved>::inst; }
}

inline unsigned __int64 NRadEngine::SNSLobbyAcceptPlayersFailurev2::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyAcceptPlayersSuccessv2::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyAddEntrantRequestv3::TypeSize() { return 56; }
inline unsigned __int64 NRadEngine::SNSLobbyEntrantRemoved::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyEntrantSlotChangeDone::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::SNSLobbyEntrantStatev2::TypeSize() { return 112; }
inline unsigned __int64 NRadEngine::SNSLobbyJoinRejectedInternal::TypeSize() { return 20; }
inline unsigned __int64 NRadEngine::SNSLobbyJoinRequestv3::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyJoinSetup::TypeSize() { return 16; }
inline unsigned __int64 NRadEngine::SNSLobbyLockEntrants::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyOwnerState::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyPassOwnership::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbySmiteEntrant::TypeSize() { return 8; }
inline unsigned __int64 NRadEngine::SNSLobbyStartSessionv2::TypeSize() { return 24; }
inline unsigned __int64 NRadEngine::SNSLobbyUnlockEntrants::TypeSize() { return 1; }
inline unsigned __int64 NRadEngine::SNSLobbyUpdatePings::TypeSize() { return 1; }
