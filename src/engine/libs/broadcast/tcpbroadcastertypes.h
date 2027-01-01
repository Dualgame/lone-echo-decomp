#pragma once

#include <stddef.h>
namespace NRadEngine { struct STcpPeer; }
namespace NRadEngine {
struct STcpPeer {
    unsigned int idx;
    unsigned int gen;
    STcpPeer();
    STcpPeer(unsigned int, unsigned int);
    STcpPeer(unsigned __int64);
    operator unsigned __int64() const;
    static const ::NRadEngine::STcpPeer kSelf;
    static const ::NRadEngine::STcpPeer kAllPeers;
    static const ::NRadEngine::STcpPeer kInvalidPeer;
};
}
static_assert(sizeof(::NRadEngine::STcpPeer) == 8, "sizeof NRadEngine::STcpPeer");
static_assert(offsetof(::NRadEngine::STcpPeer, idx) == 0, "offsetof NRadEngine::STcpPeer::idx");
static_assert(offsetof(::NRadEngine::STcpPeer, gen) == 4, "offsetof NRadEngine::STcpPeer::gen");

namespace NRadEngine {
template <class T0> struct STcpMsg {
    STcpPeer sender;
    const T0 &item;
    const void *buf;
    unsigned __int64 size;
    const T0 *operator->() const { return &item; }
    const T0 &operator*() const { return item; }
};
}
