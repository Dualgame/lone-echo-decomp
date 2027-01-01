#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/os/utilities/sysusers_defines.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SNSProviderID; }
namespace NRadEngine { struct UserAccountID; }
namespace NRadEngine { struct CXPlatformId; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { struct SNSEntrantID; }
namespace NRadEngine {
struct SNSProviderID {
public:
    unsigned __int64 platform : 4;
    unsigned __int64 usertype : 2;
    unsigned __int64 unused : 58;
    SNSProviderID() : platform(0), usertype(0), unused(0) {}
    SNSProviderID(CSymbol64 symbol) : SNSProviderID() {
        if (symbol == RAD_SYM("Steam"))
            platform = 1;
        else if (symbol == RAD_SYM("PS4"))
            platform = 2;
        else if (symbol == RAD_SYM("XB1"))
            platform = 3;
        else if (symbol == RAD_SYM("OVR"))
            platform = 4;
        else if (symbol == RAD_SYM("RAD"))
            platform = 6;
        else if (symbol == RAD_SYM("Demo"))
            platform = 7;
        else if (symbol == RAD_SYM("Tencent"))
            platform = 8;
        else if (symbol == RAD_SYM("Guest"))
            usertype = 1;
        else if (symbol == RAD_SYM("Bot"))
            usertype = 2;
    }
    SNSProviderID(unsigned __int64);
    operator ::NRadEngine::CSymbol64() const;
    operator unsigned __int64() const;
    unsigned int operator==(const ::NRadEngine::SNSProviderID &) const;
    unsigned int operator!=(const ::NRadEngine::SNSProviderID &) const;
    const char *PlatformCode() const {
        switch (platform) {
        case 1: return "STM";
        case 2: return "PS4";
        case 3: return "XB1";
        case 4: return "OVR-ORG";
        case 5: return "OVR";
        case 6: return "RAD";
        case 7: return "DMO";
        case 8: return "TEN";
        }
        return "???";
    }
};
}
static_assert(sizeof(::NRadEngine::SNSProviderID) == 8, "sizeof NRadEngine::SNSProviderID");
namespace NRadEngine {
struct CXPlatformId : public ::NRadEngine::CFixedStringT<40> {
public:
    using CFixedStringT<40>::CFixedStringT;
};
}
static_assert(sizeof(::NRadEngine::CXPlatformId) == 40, "sizeof NRadEngine::CXPlatformId");
namespace NRadEngine {
struct SNSUserID {
public:
    ::NRadEngine::SNSProviderID providerid;
    ::NRadEngine::UserAccountID accountid;
    SNSUserID();
    SNSUserID(::NRadEngine::SNSProviderID, ::NRadEngine::UserAccountID);
    SNSUserID(const ::NRadEngine::CXPlatformId &);
    __int64 Compare(const SNSUserID &a, const SNSUserID &b) const {
        __int64 ret = (int)((unsigned __int64)a.providerid > (unsigned __int64)b.providerid) - (int)((unsigned __int64)a.providerid < (unsigned __int64)b.providerid);
        if (ret == 0)
            ret = (int)((unsigned __int64)a.accountid > (unsigned __int64)b.accountid) - (int)((unsigned __int64)a.accountid < (unsigned __int64)b.accountid);
        return ret;
    }
    unsigned int operator==(const ::NRadEngine::SNSUserID &) const;
    unsigned int operator!=(const ::NRadEngine::SNSUserID &) const;
    unsigned int operator>(const ::NRadEngine::SNSUserID &) const;
    unsigned int operator>=(const ::NRadEngine::SNSUserID &) const;
    unsigned int operator<(const ::NRadEngine::SNSUserID &) const;
    unsigned int operator<=(const ::NRadEngine::SNSUserID &) const;
    ::NRadEngine::CXPlatformId ToString() const;
    static ::NRadEngine::SNSUserID FromTencentQQ(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SNSUserID) == 16, "sizeof NRadEngine::SNSUserID");
static_assert(offsetof(::NRadEngine::SNSUserID, providerid) == 0, "offsetof NRadEngine::SNSUserID::providerid");
static_assert(offsetof(::NRadEngine::SNSUserID, accountid) == 8, "offsetof NRadEngine::SNSUserID::accountid");
namespace NRadEngine {
struct SNSEntrantID {
public:
    unsigned __int64 slot;
    unsigned short genidx;
    ::NRadEngine::SPad<6> pad_;
    SNSEntrantID();
    SNSEntrantID(unsigned __int64, unsigned short);
    unsigned int operator==(const ::NRadEngine::SNSEntrantID &) const;
    unsigned int operator!=(const ::NRadEngine::SNSEntrantID &) const;
};
}
static_assert(sizeof(::NRadEngine::SNSEntrantID) == 16, "sizeof NRadEngine::SNSEntrantID");
static_assert(offsetof(::NRadEngine::SNSEntrantID, slot) == 0, "offsetof NRadEngine::SNSEntrantID::slot");
static_assert(offsetof(::NRadEngine::SNSEntrantID, genidx) == 8, "offsetof NRadEngine::SNSEntrantID::genidx");
static_assert(offsetof(::NRadEngine::SNSEntrantID, pad_) == 10, "offsetof NRadEngine::SNSEntrantID::pad_");

#include "engine/libs/os/csysuuid.h"

namespace NRadEngine {
static ::NRadEngine::SUuid kInvalidLoginId = ::NRadEngine::SUuid::kInvalid;
}
namespace NRadEngine {
}

namespace NRadEngine { extern const CSymbol64 kNSDevelopmentRegionId; }
inline NRadEngine::SNSEntrantID::SNSEntrantID(unsigned __int64 slot_, unsigned short genidx_) : slot(slot_), genidx(genidx_), pad_(0) {}
namespace NRadEngine { extern const char * const kNSDefaultPublisherLock; }

inline NRadEngine::SNSUserID::SNSUserID() : providerid(kEmptySymbol), accountid(0) {}
inline NRadEngine::SNSUserID::SNSUserID(SNSProviderID p, UserAccountID a) : providerid(p), accountid(a) {}

inline NRadEngine::SNSProviderID::operator unsigned __int64() const {
    CSymbol64 symbol = *this;
    return (unsigned __int64)(__int64)symbol;
}
inline unsigned int NRadEngine::SNSProviderID::operator==(const SNSProviderID &rhs) const {
    return platform == rhs.platform || (usertype == 1 && rhs.usertype == 1) || (usertype == 2 && rhs.usertype == 2);
}
inline unsigned int NRadEngine::SNSProviderID::operator!=(const SNSProviderID &rhs) const { return !(*this == rhs); }

inline NRadEngine::SNSProviderID::operator NRadEngine::CSymbol64() const {
    switch (usertype) {
    case 1: return RAD_SYM("Guest");
    case 2: return RAD_SYM("Bot");
    }
    switch (platform) {
    case 1: return RAD_SYM("Steam");
    case 2: return RAD_SYM("PS4");
    case 3: return RAD_SYM("XB1");
    case 4: return RAD_SYM("OVR");
    case 6: return RAD_SYM("RAD");
    case 7: return RAD_SYM("Demo");
    case 8: return RAD_SYM("Tencent");
    }
    return kEmptySymbol;
}

inline unsigned int NRadEngine::SNSUserID::operator!=(const SNSUserID &rhs) const { return Compare(*this, rhs) != 0; }
inline NRadEngine::CXPlatformId NRadEngine::SNSUserID::ToString() const {
    CXPlatformId str;
    str.SPrintF("%s-%llu", providerid.PlatformCode(), (unsigned __int64)accountid);
    return str;
}

inline unsigned int NRadEngine::SNSUserID::operator==(const SNSUserID &rhs) const { return Compare(*this, rhs) == 0; }
