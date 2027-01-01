#pragma once

#include "engine/libs/broadcast/tcpbroadcastertypes.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/cpriorityq.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine {
struct STcpPeerTimestampQ {
public:
    struct SItem;
    ::NRadEngine::CSpinLockPtr lock;
    ::NRadEngine::CPriorityQ<::NRadEngine::STcpPeerTimestampQ::SItem,::NRadEngine::STcpPeerTimestampQ::SItem> queue;
    STcpPeerTimestampQ(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
};
}
static_assert(sizeof(::NRadEngine::STcpPeerTimestampQ) == 72, "sizeof NRadEngine::STcpPeerTimestampQ");
static_assert(offsetof(::NRadEngine::STcpPeerTimestampQ, lock) == 0, "offsetof NRadEngine::STcpPeerTimestampQ::lock");
static_assert(offsetof(::NRadEngine::STcpPeerTimestampQ, queue) == 16, "offsetof NRadEngine::STcpPeerTimestampQ::queue");
struct NRadEngine::STcpPeerTimestampQ::SItem {
public:
    ::NRadEngine::STcpPeer peer;
    unsigned __int64 timeus;
    static unsigned int HasHigherPriority(const ::NRadEngine::STcpPeerTimestampQ::SItem &, const ::NRadEngine::STcpPeerTimestampQ::SItem &);
};
static_assert(sizeof(::NRadEngine::STcpPeerTimestampQ::SItem) == 16, "sizeof NRadEngine::STcpPeerTimestampQ::SItem");
static_assert(offsetof(::NRadEngine::STcpPeerTimestampQ::SItem, peer) == 0, "offsetof NRadEngine::STcpPeerTimestampQ::SItem::peer");
static_assert(offsetof(::NRadEngine::STcpPeerTimestampQ::SItem, timeus) == 8, "offsetof NRadEngine::STcpPeerTimestampQ::SItem::timeus");
