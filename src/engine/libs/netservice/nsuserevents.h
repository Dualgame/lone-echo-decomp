#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/netservice/nsevents.h"
#include "engine/libs/netservice/nstypes.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { struct SNSLoginResult; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { enum ENSHandshakeResult : unsigned char; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine {
struct SNSLoginResult {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSLoginResult> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SNSUserID userid;
    unsigned int maybestale;
    ::NRadEngine::ENSHandshakeResult result;
    ::NRadEngine::SPad<3> pad_;
    void SendLocal(::NRadEngine::CBroadcaster &, ::NRadEngine::ENSHandshakeResult, const ::NRadEngine::SNSUserID &, unsigned int);
    void SendLocalDeferred(::NRadEngine::CBroadcaster &, ::NRadEngine::ENSHandshakeResult, const ::NRadEngine::SNSUserID &);
};
}
static_assert(sizeof(::NRadEngine::SNSLoginResult) == 24, "sizeof NRadEngine::SNSLoginResult");
static_assert(offsetof(::NRadEngine::SNSLoginResult, userid) == 0, "offsetof NRadEngine::SNSLoginResult::userid");
static_assert(offsetof(::NRadEngine::SNSLoginResult, maybestale) == 16, "offsetof NRadEngine::SNSLoginResult::maybestale");
static_assert(offsetof(::NRadEngine::SNSLoginResult, result) == 20, "offsetof NRadEngine::SNSLoginResult::result");
static_assert(offsetof(::NRadEngine::SNSLoginResult, pad_) == 21, "offsetof NRadEngine::SNSLoginResult::pad_");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SNSLoginResult::TypeId() { return RAD_SYM("SNSLoginResult"); }
}

#include "engine/libs/broadcast/cbroadcaster.h"
namespace NRadEngine {
inline const char *SNSLoginResult::TypeName() { return "SNSLoginResult"; }
inline void SNSLoginResult::SendLocal(CBroadcaster &broadcaster, ENSHandshakeResult result_, const SNSUserID &userid_, unsigned int maybestale_) {
    result = result_;
    userid = userid_;
    maybestale = maybestale_;
    broadcaster.SendLocalEvent(*this);
}
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const SMsgReg<SNSLoginResult> &SNSLoginResult::MsgReg() { return SMsgReg<SNSLoginResult>::inst; }
}

inline unsigned __int64 NRadEngine::SNSLoginResult::TypeSize() { return 24; }
