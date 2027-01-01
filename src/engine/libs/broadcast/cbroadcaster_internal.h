#pragma once
#ifndef RAD_W0_DEFINES_SPEER
#define RAD_W0_DEFINES_SPEER
namespace NRadEngine {
struct SPeer {
    unsigned __int64 idx;
    SPeer();
    SPeer(unsigned __int64);
    operator unsigned __int64() const;
    static __int64 Compare(::NRadEngine::SPeer, ::NRadEngine::SPeer);
    unsigned int operator==(const ::NRadEngine::SPeer &) const;
    unsigned int operator!=(const ::NRadEngine::SPeer &) const;
    unsigned int operator>(const ::NRadEngine::SPeer &) const;
    unsigned int operator>=(const ::NRadEngine::SPeer &) const;
    unsigned int operator<(const ::NRadEngine::SPeer &) const;
    unsigned int operator<=(const ::NRadEngine::SPeer &) const;
    static const ::NRadEngine::SPeer kSelf;
    static const ::NRadEngine::SPeer kAllPeers;
    static const ::NRadEngine::SPeer kSelfAndAllPeers;
    static const ::NRadEngine::SPeer kInvalidPeer;
    static ::NRadEngine::SPeer Mask(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPeer) == 8, "sizeof NRadEngine::SPeer");
#endif
namespace NRadEngine {
inline __int64 SPeer::Compare(SPeer a, SPeer b) {
	return (__int64)(a.idx > b.idx) - (__int64)(b.idx > a.idx);
}
}
namespace NRadEngine {
inline unsigned int SPeer::operator==(const SPeer &o) const { return Compare(*this, o) == 0; }
}

namespace NRadEngine {
inline unsigned int SPeer::operator!=(const SPeer &o) const { return Compare(*this, o) != 0; }
}

namespace NRadEngine {
inline SPeer::SPeer() : idx(kInvalidPeer.idx) {}
inline SPeer::SPeer(unsigned __int64 i) : idx(i) {}
}

namespace NRadEngine {
inline SPeer SPeer::Mask(unsigned int m) { return SPeer(0x8000000000000000ull | m); }
}

namespace NRadEngine {
template <class Msg> struct SBroadcasterMessageFlags { enum { value = 0 }; };
}

namespace NRadEngine {
template <class Msg> struct SBroadcasterMessageReliable { enum { value = 1 }; };
}

namespace NRadEngine {
class CSymbol64;
void RegMsgName(CSymbol64, const char *, unsigned int);
template <class T0> struct SMsgReg {
    static SMsgReg inst;
    SMsgReg() { RegMsgName(T0::TypeId(), T0::TypeName(), SBroadcasterMessageReliable<T0>::value); }
};
template <class T0> SMsgReg<T0> SMsgReg<T0>::inst;
}

namespace NRadEngine {
inline SPeer::operator unsigned __int64() const { return idx; }
}

namespace NRadEngine {
template <class T0> struct SMsg {
    SPeer sender;
    unsigned __int64 dst;
    const T0 &item;
    const void *buf;
    unsigned __int64 size;
    const T0 *operator->() const { return &item; }
    SMsg(SPeer sender_, unsigned __int64 dst_, const T0 &item_, const void *buf_, unsigned __int64 size_) : sender(sender_), dst(dst_), item(item_), buf(buf_), size(size_) {}
    const T0 &operator*() const { return item; }
};
}
