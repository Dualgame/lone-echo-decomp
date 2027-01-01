#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct STcpPeerConnectEvent {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
};
}
static_assert(sizeof(::NRadEngine::STcpPeerConnectEvent) == 1, "sizeof NRadEngine::STcpPeerConnectEvent");
namespace NRadEngine {
struct STcpPeerConnectFailedEvent {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
};
}
static_assert(sizeof(::NRadEngine::STcpPeerConnectFailedEvent) == 1, "sizeof NRadEngine::STcpPeerConnectFailedEvent");
namespace NRadEngine {
struct STcpPeerDisconnectEvent {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
};
}
static_assert(sizeof(::NRadEngine::STcpPeerDisconnectEvent) == 1, "sizeof NRadEngine::STcpPeerDisconnectEvent");
namespace NRadEngine {
struct STcpConnectionEstablishedEvent {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 cid;
};
}
static_assert(sizeof(::NRadEngine::STcpConnectionEstablishedEvent) == 8, "sizeof NRadEngine::STcpConnectionEstablishedEvent");
static_assert(offsetof(::NRadEngine::STcpConnectionEstablishedEvent, cid) == 0, "offsetof NRadEngine::STcpConnectionEstablishedEvent::cid");
namespace NRadEngine {
struct STcpConnectionFailedEvent {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 cid;
};
}
static_assert(sizeof(::NRadEngine::STcpConnectionFailedEvent) == 8, "sizeof NRadEngine::STcpConnectionFailedEvent");
static_assert(offsetof(::NRadEngine::STcpConnectionFailedEvent, cid) == 0, "offsetof NRadEngine::STcpConnectionFailedEvent::cid");
namespace NRadEngine {
struct STcpConnectionLostEvent {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 cid;
};
}
static_assert(sizeof(::NRadEngine::STcpConnectionLostEvent) == 8, "sizeof NRadEngine::STcpConnectionLostEvent");
static_assert(offsetof(::NRadEngine::STcpConnectionLostEvent, cid) == 0, "offsetof NRadEngine::STcpConnectionLostEvent::cid");
namespace NRadEngine {
struct STcpConnectionRestoredEvent {
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CSymbol64 cid;
};
}
static_assert(sizeof(::NRadEngine::STcpConnectionRestoredEvent) == 8, "sizeof NRadEngine::STcpConnectionRestoredEvent");
static_assert(offsetof(::NRadEngine::STcpConnectionRestoredEvent, cid) == 0, "offsetof NRadEngine::STcpConnectionRestoredEvent::cid");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::STcpConnectionEstablishedEvent::TypeId() { return RAD_SYM("STcpConnectionEstablishedEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::STcpConnectionFailedEvent::TypeId() { return RAD_SYM("STcpConnectionFailedEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::STcpConnectionLostEvent::TypeId() { return RAD_SYM("STcpConnectionLostEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::STcpConnectionRestoredEvent::TypeId() { return RAD_SYM("STcpConnectionRestoredEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::STcpPeerConnectEvent::TypeId() { return RAD_SYM("STcpPeerConnectEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::STcpPeerConnectFailedEvent::TypeId() { return RAD_SYM("STcpPeerConnectFailedEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::STcpPeerDisconnectEvent::TypeId() { return RAD_SYM("STcpPeerDisconnectEvent"); }
}
