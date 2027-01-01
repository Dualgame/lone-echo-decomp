#pragma once

#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetUserId {
    static const ::NRadEngine::NRadGame::SR14NetUserId kInvalid;
    unsigned short slotidx;
    unsigned short genidx;
    SR14NetUserId(unsigned short = 0xffff, unsigned short = 0xffff);
    SR14NetUserId(::NRadEngine::CSymbol64);
    ::NRadEngine::CSymbol64 ToSymbol() const;
    unsigned int ToUint32();
    static __int64 Compare(::NRadEngine::NRadGame::SR14NetUserId, ::NRadEngine::NRadGame::SR14NetUserId);
    unsigned int operator==(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
    unsigned int operator!=(const NRadGame::SR14NetUserId &rhs) const { return Compare(*this, rhs) != 0; }
    unsigned int operator>(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
    unsigned int operator>=(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
    unsigned int operator<(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
    unsigned int operator<=(const ::NRadEngine::NRadGame::SR14NetUserId &) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUserId) == 4, "sizeof NRadEngine::NRadGame::SR14NetUserId");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserId, slotidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetUserId::slotidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUserId, genidx) == 2, "offsetof NRadEngine::NRadGame::SR14NetUserId::genidx");
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetUserId::SR14NetUserId(unsigned short slot, unsigned short gen) : slotidx(slot), genidx(gen) {}
inline SR14NetUserId::SR14NetUserId(CSymbol64 sym) {
    unsigned __int64 val = sym;
    slotidx = (unsigned short)val;
    genidx = (unsigned short)(val >> 16);
}
inline CSymbol64 SR14NetUserId::ToSymbol() const { return CSymbol64((unsigned __int64)(genidx << 16) | slotidx); }
inline unsigned int SR14NetUserId::ToUint32() { return (genidx << 16) | slotidx; }
inline __int64 SR14NetUserId::Compare(NRadGame::SR14NetUserId lhs, NRadGame::SR14NetUserId rhs) {
    __int64 result = (__int64)(lhs.slotidx > rhs.slotidx) - (__int64)(lhs.slotidx < rhs.slotidx);
    if (result == 0)
        result = (__int64)(lhs.genidx > rhs.genidx) - (__int64)(lhs.genidx < rhs.genidx);
    return result;
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14NetUserId::operator==(const NRadGame::SR14NetUserId &rhs) const { return Compare(*this, rhs) == 0; }
}}
