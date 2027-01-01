#pragma once

#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
struct NRadEngine::CBroadcastPort::SHeader {
public:
    unsigned __int64 size;
    unsigned __int64 timestamp;
    ::NRadEngine::CSysNet::SAddress addr;
};
static_assert(sizeof(::NRadEngine::CBroadcastPort::SHeader) == 144, "sizeof NRadEngine::CBroadcastPort::SHeader");
static_assert(offsetof(::NRadEngine::CBroadcastPort::SHeader, size) == 0, "offsetof NRadEngine::CBroadcastPort::SHeader::size");
static_assert(offsetof(::NRadEngine::CBroadcastPort::SHeader, timestamp) == 8, "offsetof NRadEngine::CBroadcastPort::SHeader::timestamp");
static_assert(offsetof(::NRadEngine::CBroadcastPort::SHeader, addr) == 16, "offsetof NRadEngine::CBroadcastPort::SHeader::addr");
