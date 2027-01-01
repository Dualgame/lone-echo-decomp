#pragma once

#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { struct SBroadcasterConnectEvent; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SBroadcasterPingUpdate; }
namespace NRadEngine { struct SBroadcasterMsgEncodingSupportEvent_0; }
namespace NRadEngine { struct SBroadcasterEnableCompressionEvent_0; }
namespace NRadEngine { struct SBroadcasterMsgEncodingSupportEvent_1; }
namespace NRadEngine { struct SBroadcasterEnableCompressionEvent_1; }
namespace NRadEngine { struct SBroadcasterRequestEncodingResetEvent; }
namespace NRadEngine { struct SBroadcasterResetEncodingEvent; }
namespace NRadEngine { struct SBroadcasterMsgEncodingFailEvent; }
namespace NRadEngine { struct SBroadcasterConnectFailedEvent; }
namespace NRadEngine { struct SBroadcasterDisconnectEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceReqEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceAckEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceFailEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceFinEvent; }
namespace NRadEngine { struct SBroadcasterData; }
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { struct SPacketEncoderConfig; }
namespace NRadEngine { class CBroadcastPort; }
namespace NRadEngine { struct SBroadcastPeer; }
namespace NRadEngine {
class CBroadcastPort {
public:
    struct SHeader;
    unsigned __int64 port : 16;
    unsigned __int64 read : 24;
    unsigned __int64 write : 24;
    unsigned __int64 socket;
    unsigned __int64 timestamp;
    unsigned __int64 senddelay;
    unsigned __int64 recvdelay;
    float sendloss;
    float recvloss;
    unsigned __int64 sendbufsize;
    unsigned __int64 recvbufsize;
    ::NRadEngine::CTable<char> inbox;
    ::NRadEngine::CTable<char> outbox;
protected:
    unsigned int RecoverSocket();
    void CloseSocket();
    unsigned int ResetSocket();
public:
    CBroadcastPort();
    ~CBroadcastPort();
    unsigned int Initialize(unsigned short, unsigned __int64, unsigned __int64, unsigned __int64);
    void Shutdown();
    unsigned __int64 Send(const ::NRadEngine::CSysNet::SAddress &, const void *, unsigned __int64);
    unsigned int Receive(::NRadEngine::CSysNet::SAddress &, char *&, unsigned __int64 &);
    void Defragment();
    void Update(float);
    void SetSendLatency(float);
    void SetRecvLatency(float);
    void SetSendLossPercent(float);
    void SetRecvLossPercent(float);
    float SendLatency() const;
    float RecvLatency() const;
    float SendLossPercent() const;
    float RecvLossPercent() const;
    unsigned short Port() const;
    unsigned __int64 Socket() const;
};
}
static_assert(sizeof(::NRadEngine::CBroadcastPort) == 176, "sizeof NRadEngine::CBroadcastPort");
static_assert(offsetof(::NRadEngine::CBroadcastPort, socket) == 8, "offsetof NRadEngine::CBroadcastPort::socket");
static_assert(offsetof(::NRadEngine::CBroadcastPort, timestamp) == 16, "offsetof NRadEngine::CBroadcastPort::timestamp");
static_assert(offsetof(::NRadEngine::CBroadcastPort, senddelay) == 24, "offsetof NRadEngine::CBroadcastPort::senddelay");
static_assert(offsetof(::NRadEngine::CBroadcastPort, recvdelay) == 32, "offsetof NRadEngine::CBroadcastPort::recvdelay");
static_assert(offsetof(::NRadEngine::CBroadcastPort, sendloss) == 40, "offsetof NRadEngine::CBroadcastPort::sendloss");
static_assert(offsetof(::NRadEngine::CBroadcastPort, recvloss) == 44, "offsetof NRadEngine::CBroadcastPort::recvloss");
static_assert(offsetof(::NRadEngine::CBroadcastPort, sendbufsize) == 48, "offsetof NRadEngine::CBroadcastPort::sendbufsize");
static_assert(offsetof(::NRadEngine::CBroadcastPort, recvbufsize) == 56, "offsetof NRadEngine::CBroadcastPort::recvbufsize");
static_assert(offsetof(::NRadEngine::CBroadcastPort, inbox) == 64, "offsetof NRadEngine::CBroadcastPort::inbox");
static_assert(offsetof(::NRadEngine::CBroadcastPort, outbox) == 120, "offsetof NRadEngine::CBroadcastPort::outbox");
namespace NRadEngine {
struct SPingResult {
public:
    enum EResult : unsigned int { eReceived = 0, eTimedOut = 1, eReplaced = 2, eCanceled = 3 };
    unsigned __int64 id;
    ::NRadEngine::CSysNet::SAddress addr{::NRadEngine::CSysNet::SAddress::eInvalid};
    ::NRadEngine::SPingResult::EResult result;
    unsigned int pingms;
};
}
static_assert(sizeof(::NRadEngine::SPingResult) == 144, "sizeof NRadEngine::SPingResult");
static_assert(offsetof(::NRadEngine::SPingResult, id) == 0, "offsetof NRadEngine::SPingResult::id");
static_assert(offsetof(::NRadEngine::SPingResult, addr) == 8, "offsetof NRadEngine::SPingResult::addr");
static_assert(offsetof(::NRadEngine::SPingResult, result) == 136, "offsetof NRadEngine::SPingResult::result");
static_assert(offsetof(::NRadEngine::SPingResult, pingms) == 140, "offsetof NRadEngine::SPingResult::pingms");
namespace NRadEngine {
struct SBroadcasterConnectEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterConnectEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSysNet::SXosIpv4SockAddr srcaddr;
    ::NRadEngine::CSysNet::SXosIpv4SockAddr dstaddr;
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterConnectEvent) == 16, "sizeof NRadEngine::SBroadcasterConnectEvent");
static_assert(offsetof(::NRadEngine::SBroadcasterConnectEvent, srcaddr) == 0, "offsetof NRadEngine::SBroadcasterConnectEvent::srcaddr");
static_assert(offsetof(::NRadEngine::SBroadcasterConnectEvent, dstaddr) == 8, "offsetof NRadEngine::SBroadcasterConnectEvent::dstaddr");
namespace NRadEngine {
struct SBroadcasterPingUpdate {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterPingUpdate> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterPingUpdate) == 1, "sizeof NRadEngine::SBroadcasterPingUpdate");
namespace NRadEngine {
struct SBroadcasterMsgEncodingSupportEvent_0 {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterMsgEncodingSupportEvent_0> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterMsgEncodingSupportEvent_0) == 1, "sizeof NRadEngine::SBroadcasterMsgEncodingSupportEvent_0");
namespace NRadEngine {
struct SBroadcasterEnableCompressionEvent_0 {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterEnableCompressionEvent_0> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterEnableCompressionEvent_0) == 1, "sizeof NRadEngine::SBroadcasterEnableCompressionEvent_0");
namespace NRadEngine {
struct SBroadcasterMsgEncodingSupportEvent_1 {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterMsgEncodingSupportEvent_1> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterMsgEncodingSupportEvent_1) == 1, "sizeof NRadEngine::SBroadcasterMsgEncodingSupportEvent_1");
namespace NRadEngine {
struct SBroadcasterEnableCompressionEvent_1 {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterEnableCompressionEvent_1> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterEnableCompressionEvent_1) == 1, "sizeof NRadEngine::SBroadcasterEnableCompressionEvent_1");
namespace NRadEngine {
struct SBroadcasterRequestEncodingResetEvent {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterRequestEncodingResetEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterRequestEncodingResetEvent) == 1, "sizeof NRadEngine::SBroadcasterRequestEncodingResetEvent");
namespace NRadEngine {
struct SBroadcasterResetEncodingEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterResetEncodingEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    unsigned __int64 nextkeyid;
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterResetEncodingEvent) == 8, "sizeof NRadEngine::SBroadcasterResetEncodingEvent");
static_assert(offsetof(::NRadEngine::SBroadcasterResetEncodingEvent, nextkeyid) == 0, "offsetof NRadEngine::SBroadcasterResetEncodingEvent::nextkeyid");
namespace NRadEngine {
struct SBroadcasterMsgEncodingFailEvent {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterMsgEncodingFailEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterMsgEncodingFailEvent) == 1, "sizeof NRadEngine::SBroadcasterMsgEncodingFailEvent");
namespace NRadEngine {
struct SBroadcasterConnectFailedEvent {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterConnectFailedEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterConnectFailedEvent) == 1, "sizeof NRadEngine::SBroadcasterConnectFailedEvent");
namespace NRadEngine {
struct SBroadcasterDisconnectEvent {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterDisconnectEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterDisconnectEvent) == 1, "sizeof NRadEngine::SBroadcasterDisconnectEvent");
namespace NRadEngine {
struct SBroadcasterIntroduceReqEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterIntroduceReqEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::CSysNet::SXosIpv4SockAddr addr;
    ::NRadEngine::SPeer peerid;
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterIntroduceReqEvent) == 16, "sizeof NRadEngine::SBroadcasterIntroduceReqEvent");
static_assert(offsetof(::NRadEngine::SBroadcasterIntroduceReqEvent, addr) == 0, "offsetof NRadEngine::SBroadcasterIntroduceReqEvent::addr");
static_assert(offsetof(::NRadEngine::SBroadcasterIntroduceReqEvent, peerid) == 8, "offsetof NRadEngine::SBroadcasterIntroduceReqEvent::peerid");
namespace NRadEngine {
struct SBroadcasterIntroduceAckEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterIntroduceAckEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SPeer introid;
    ::NRadEngine::SPeer peerid;
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterIntroduceAckEvent) == 16, "sizeof NRadEngine::SBroadcasterIntroduceAckEvent");
static_assert(offsetof(::NRadEngine::SBroadcasterIntroduceAckEvent, introid) == 0, "offsetof NRadEngine::SBroadcasterIntroduceAckEvent::introid");
static_assert(offsetof(::NRadEngine::SBroadcasterIntroduceAckEvent, peerid) == 8, "offsetof NRadEngine::SBroadcasterIntroduceAckEvent::peerid");
namespace NRadEngine {
struct SBroadcasterIntroduceFailEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterIntroduceFailEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SPeer introid;
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterIntroduceFailEvent) == 8, "sizeof NRadEngine::SBroadcasterIntroduceFailEvent");
static_assert(offsetof(::NRadEngine::SBroadcasterIntroduceFailEvent, introid) == 0, "offsetof NRadEngine::SBroadcasterIntroduceFailEvent::introid");
namespace NRadEngine {
struct SBroadcasterIntroduceFinEvent {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SBroadcasterIntroduceFinEvent> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SPeer srcid;
    ::NRadEngine::SPeer dstid;
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterIntroduceFinEvent) == 16, "sizeof NRadEngine::SBroadcasterIntroduceFinEvent");
static_assert(offsetof(::NRadEngine::SBroadcasterIntroduceFinEvent, srcid) == 0, "offsetof NRadEngine::SBroadcasterIntroduceFinEvent::srcid");
static_assert(offsetof(::NRadEngine::SBroadcasterIntroduceFinEvent, dstid) == 8, "offsetof NRadEngine::SBroadcasterIntroduceFinEvent::dstid");
namespace NRadEngine {
class CBroadcaster {
public:
    static const unsigned __int64 kReliable;
    enum EStStage : int { eStageEnqueued = 0, eStageSent = 1, eStageReceived = 2 };
    enum EStUnits : int { eUnitBits = 0, eUnitBytes = 1, eUnitKbits = 2, eUnitMbits = 3, eUnitBips = 4, eUnitByps = 5, eUnitKbps = 6, eUnitMbps = 7, eUnitPackets = 8, eUnitMessages = 9, eUnitMsgBytes = 10 };
    enum EStDestination : int { eDestReliable = 0, eDestMailbox = 1, eDestAll = 2 };
    ::NRadEngine::SBroadcasterData * data;
protected:
    void Send(::NRadEngine::CSymbol64, int, const void *, unsigned __int64, const void *, unsigned __int64, ::NRadEngine::SPeer, unsigned __int64, float, ::NRadEngine::CSymbol64);
public:
    void Send(unsigned int);
protected:
    void Batch(::NRadEngine::CSymbol64, const void *, unsigned __int64, const void *, unsigned __int64);
    unsigned short Listen(::NRadEngine::CSymbol64, unsigned int, const ::NRadEngine::CDelegateProxy<void,void const*,unsigned __int64,unsigned __int64,::NRadEngine::SPeer> &, unsigned int);
    void ReceiveLocalEvent(::NRadEngine::CSymbol64, const char *, const void *, unsigned __int64);
    void SetLoggerCB(const ::NRadEngine::CDelegate<void,char const*> &);
public:
    CBroadcaster();
    ~CBroadcaster();
    unsigned int Initialize(const char *, unsigned short, ::NRadEngine::CFlagsT<unsigned __int64,1>, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned int Initialize(const ::NRadEngine::CJson &, ::NRadEngine::CSymbol64);
    unsigned int Initialized();
    unsigned int ConfigureEncoding(::NRadEngine::SPeer, const ::NRadEngine::SPacketEncoderConfig &);
    unsigned int ConfigureDecoding(::NRadEngine::SPeer, const ::NRadEngine::SPacketEncoderConfig &);
    ::NRadEngine::SPeer Connect(const ::NRadEngine::CSysNet::SAddress &, const ::NRadEngine::SPacketEncoderConfig *, const ::NRadEngine::SPacketEncoderConfig *);
    ::NRadEngine::SPeer Connect(const char *, unsigned short, const ::NRadEngine::SPacketEncoderConfig *, const ::NRadEngine::SPacketEncoderConfig *);
    void Disconnect(::NRadEngine::SPeer);
    void DisconnectAll(unsigned int);
    void DestroyPeer(::NRadEngine::SPeer);
    void Introduce(::NRadEngine::SPeer, ::NRadEngine::SPeer);
    unsigned __int64 PeerCount() const;
    unsigned int HasPeer(::NRadEngine::SPeer) const;
    unsigned int Connected(::NRadEngine::SPeer) const;
    unsigned int Connected(const ::NRadEngine::CSysNet::SAddress &) const;
    ::NRadEngine::SPeer NextPeer(::NRadEngine::SPeer) const;
    ::NRadEngine::SPeer FindPeer(unsigned int, ::NRadEngine::SPeer) const;
    const char * PeerDisplayName(::NRadEngine::SPeer) const;
    ::NRadEngine::CSysNet::SAddress Address(::NRadEngine::SPeer) const;
    ::NRadEngine::CSysNet::SAddress Address(::NRadEngine::SPeer, ::NRadEngine::SPeer) const;
    ::NRadEngine::SPeer Peer(const ::NRadEngine::CSysNet::SAddress &) const;
    void SetNeverRelative(::NRadEngine::SPeer, ::NRadEngine::CSymbol64, unsigned __int64);
    void ClearNeverRelative(::NRadEngine::SPeer, ::NRadEngine::CSymbol64, unsigned __int64);
    void ClearNeverRelative(::NRadEngine::SPeer);
    void BroadcastBatch(::NRadEngine::SPeer, float, ::NRadEngine::CSymbol64);
    void SendLocalEvent(::NRadEngine::CSymbol64, unsigned int, const void *, unsigned __int64);
    template <class T0, class T1> unsigned short Listen(T1 *, void (T1::*)(const ::NRadEngine::SMsg<T0> &), unsigned int = 0);
    template <class T0> void Broadcast(const T0 &, ::NRadEngine::SPeer, unsigned __int64, float, ::NRadEngine::CSymbol64);
    void Unlisten(unsigned short);
    void UnlistenAll(void *);
    void Receive(unsigned int);
    void Update();
    ::NRadEngine::CFlagsT<unsigned int,1> & PeerType(::NRadEngine::SPeer);
    const ::NRadEngine::CFlagsT<unsigned int,1> & PeerType(::NRadEngine::SPeer) const;
    void SetTimeout(unsigned __int64);
    unsigned __int64 Timeout() const;
    void SetConnectTimeout(unsigned __int64);
    unsigned __int64 ConnectTimeout() const;
    void SetDisconnectTimeout(unsigned __int64);
    unsigned __int64 DisconnectTimeout() const;
    void SetStatisticsEnabled(unsigned int);
    unsigned int StatisticsEnabled() const;
    void SetInfoLoggingEnabled(unsigned int);
    void SetReliableLoggingEnabled(unsigned int);
    void SetMailboxLoggingEnabled(unsigned int);
    unsigned int InfoLoggingEnabled() const;
    unsigned int ReliableLoggingEnabled() const;
    unsigned int MailboxLoggingEnabled() const;
    void SetSuspendEvents(unsigned int);
    unsigned int EventsSuspended() const;
    void SetPoolBandwidth(::NRadEngine::SPeer, ::NRadEngine::CSymbol64, float);
    float PoolBandwidth(::NRadEngine::SPeer, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CBroadcastPort & Port();
    const ::NRadEngine::CBroadcastPort & Port() const;
    const char * DisplayName() const;
    void ResetStats();
    unsigned __int64 BroadcastTime() const;
    unsigned __int64 ListenTime() const;
    unsigned __int64 SendTime() const;
    unsigned __int64 ReceiveTime() const;
    unsigned __int64 EncodeTime() const;
    unsigned __int64 DecodeTime() const;
    unsigned __int64 TotalTime() const;
    unsigned __int64 Statistic(::NRadEngine::CBroadcaster::EStStage, ::NRadEngine::CBroadcaster::EStUnits, ::NRadEngine::CBroadcaster::EStDestination, ::NRadEngine::SPeer) const;
    float DecodeSuccessRate(::NRadEngine::SPeer) const;
    float DecodeFailureRate(::NRadEngine::SPeer) const;
    float TimeSinceLastReceived(::NRadEngine::SPeer) const;
    unsigned __int64 Ping(const ::NRadEngine::CSysNet::SAddress &, const ::NRadEngine::CDelegate<void,::NRadEngine::SPingResult const&> &, unsigned int);
    float Ping(::NRadEngine::SPeer) const;
    unsigned int CancelPing(unsigned __int64);
    void SetPingSpring(float);
    void SetSendInterval(float);
    void SetRecvInterval(float);
    float SendInterval() const;
    float RecvInterval() const;
    ::NRadEngine::SBroadcastPeer * PeerData(::NRadEngine::SPeer);
    const ::NRadEngine::SBroadcastPeer * PeerData(::NRadEngine::SPeer) const;
protected:
    template <class T0, class T1> static void ListenProxy(void *, const void *, const void *, unsigned __int64, unsigned __int64, ::NRadEngine::SPeer);
public:
    template <class T0> void Broadcast(const T0 &, const void *, unsigned __int64, ::NRadEngine::SPeer, unsigned __int64, float, ::NRadEngine::CSymbol64);
    template <class T0> void SendLocalEvent(const T0 &, const void *, unsigned __int64);
    template <class T0> void SendLocalEvent(const T0 &);
    template <class T> void AddToBatch(const T &, const void * = 0, unsigned __int64 = 0);
};
}
static_assert(sizeof(::NRadEngine::CBroadcaster) == 8, "sizeof NRadEngine::CBroadcaster");
static_assert(offsetof(::NRadEngine::CBroadcaster, data) == 0, "offsetof NRadEngine::CBroadcaster::data");
namespace NRadEngine {
template <class T>
inline void CBroadcaster::Broadcast(const T &msg, const void *data, unsigned __int64 size, SPeer peer,
                                               unsigned __int64 x, float pri, CSymbol64 pool) {
    RAD_ASSERT((x == kReliable) == SBroadcasterMessageReliable<T>::value); RAD_ASSERT(x != kReliable || pool == kEmptySymbol);
    Send(T::TypeId(), SBroadcasterMessageFlags<T>::value, &msg, T::TypeSize(), data, size, peer, x, pri, pool);
}
}

namespace NRadEngine {
inline CSymbol64 SBroadcasterDisconnectEvent::TypeId() { return RAD_SYM("SBroadcasterDisconnectEvent"); }
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterConnectEvent::TypeId() { return RAD_SYM("SBroadcasterConnectEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterConnectFailedEvent::TypeId() { return RAD_SYM("SBroadcasterConnectFailedEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterEnableCompressionEvent_0::TypeId() { return RAD_SYM("SBroadcasterEnableCompressionEvent_0"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterEnableCompressionEvent_1::TypeId() { return RAD_SYM("SBroadcasterEnableCompressionEvent_1"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterIntroduceAckEvent::TypeId() { return RAD_SYM("SBroadcasterIntroduceAckEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterIntroduceFailEvent::TypeId() { return RAD_SYM("SBroadcasterIntroduceFailEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterIntroduceFinEvent::TypeId() { return RAD_SYM("SBroadcasterIntroduceFinEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterIntroduceReqEvent::TypeId() { return RAD_SYM("SBroadcasterIntroduceReqEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterMsgEncodingFailEvent::TypeId() { return RAD_SYM("SBroadcasterMsgEncodingFailEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterMsgEncodingSupportEvent_0::TypeId() { return RAD_SYM("SBroadcasterMsgEncodingSupportEvent_0"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterMsgEncodingSupportEvent_1::TypeId() { return RAD_SYM("SBroadcasterMsgEncodingSupportEvent_1"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterPingUpdate::TypeId() { return RAD_SYM("SBroadcasterPingUpdate"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterRequestEncodingResetEvent::TypeId() { return RAD_SYM("SBroadcasterRequestEncodingResetEvent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBroadcasterResetEncodingEvent::TypeId() { return RAD_SYM("SBroadcasterResetEncodingEvent"); }
}

namespace NRadEngine {
template <class T0> inline void CBroadcaster::SendLocalEvent(const T0 &msg) {
    ReceiveLocalEvent(T0::TypeId(), T0::TypeName(), &msg, T0::TypeSize());
}
}

inline unsigned __int64 NRadEngine::SBroadcasterConnectEvent::TypeSize() { return sizeof(::NRadEngine::SBroadcasterConnectEvent); }
inline unsigned __int64 NRadEngine::SBroadcasterDisconnectEvent::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterConnectFailedEvent::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterEnableCompressionEvent_0::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterEnableCompressionEvent_1::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterIntroduceAckEvent::TypeSize() { return sizeof(::NRadEngine::SBroadcasterIntroduceAckEvent); }
inline unsigned __int64 NRadEngine::SBroadcasterIntroduceFailEvent::TypeSize() { return sizeof(::NRadEngine::SBroadcasterIntroduceFailEvent); }
inline unsigned __int64 NRadEngine::SBroadcasterIntroduceFinEvent::TypeSize() { return sizeof(::NRadEngine::SBroadcasterIntroduceFinEvent); }
inline unsigned __int64 NRadEngine::SBroadcasterIntroduceReqEvent::TypeSize() { return sizeof(::NRadEngine::SBroadcasterIntroduceReqEvent); }
inline unsigned __int64 NRadEngine::SBroadcasterMsgEncodingFailEvent::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterMsgEncodingSupportEvent_0::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterMsgEncodingSupportEvent_1::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterPingUpdate::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterRequestEncodingResetEvent::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SBroadcasterResetEncodingEvent::TypeSize() { return sizeof(::NRadEngine::SBroadcasterResetEncodingEvent); }
namespace NRadEngine {
template <> struct SBroadcasterMessageReliable<SBroadcasterMsgEncodingFailEvent> { enum { value = 0 }; };
template <> struct SBroadcasterMessageReliable<SBroadcasterPingUpdate> { enum { value = 0 }; };
template <class T0> inline void CBroadcaster::Broadcast(const T0 &msg, SPeer peer, unsigned __int64 dst, float pri, CSymbol64 pool) {
    RAD_ASSERT((dst == kReliable) == SBroadcasterMessageReliable<T0>::value); RAD_ASSERT(dst != kReliable || pool == kEmptySymbol);
    Send(T0::TypeId(), SBroadcasterMessageFlags<T0>::value, &msg, T0::TypeSize(), 0, 0, peer, dst, pri, pool);
}
template <class T0, class T1> inline unsigned short CBroadcaster::Listen(T1 *inst, void (T1::*fn)(const SMsg<T0> &), unsigned int flags) {
    return Listen(T0::TypeId(), SBroadcasterMessageReliable<T0>::value,
                  CDelegateProxy<void, const void *, unsigned __int64, unsigned __int64, SPeer>(inst, fn, &CBroadcaster::ListenProxy<T1, T0>), flags);
}
}

namespace NRadEngine {
template <class T> inline void CBroadcaster::AddToBatch(const T &msg, const void *data, unsigned __int64 size) {
    Batch(T::TypeId(), &msg, T::TypeSize(), data, size);
}
}

#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine {
template <class T0, class T1>
void CBroadcaster::ListenProxy(void *self, const void *fn, const void *msg, unsigned __int64 totalsize, unsigned __int64 dst, SPeer sender) {
    RAD_ASSERT(totalsize >= T1::TypeSize());
    if (totalsize < T1::TypeSize())
        return;
    void (T0::*const *method)(const SMsg<T1> &) = static_cast<void (T0::*const *)(const SMsg<T1> &)>(fn);
    unsigned char em[sizeof(T1)];
    if (T1::TypeSize() == 0)
        CMemory::Fill(em, 0, sizeof(T1));
    SMsg<T1> m(sender, dst, *static_cast<const T1 *>(T1::TypeSize() == 0 ? em : msg), static_cast<const char *>(msg) + T1::TypeSize(),
               totalsize - T1::TypeSize());
    (static_cast<T0 *>(self)->**method)(m);
}
}
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine {
template <class T0> void CBroadcaster::SendLocalEvent(const T0 &msg, const void *data, unsigned __int64 size)
{
    CTempArray<char, 0> buf(T0::TypeSize() + size);
    CMemory::Copy(buf.Get(), &msg, T0::TypeSize());
    CMemory::Copy(buf.Get() + T0::TypeSize(), data, size);
    ReceiveLocalEvent(T0::TypeId(), T0::TypeName(), buf.Get(), buf.Size());
}
}

namespace NRadEngine {
inline const char *SBroadcasterConnectEvent::TypeName() { return "SBroadcasterConnectEvent"; }
inline const SMsgReg<SBroadcasterConnectEvent> &SBroadcasterConnectEvent::MsgReg() { return SMsgReg<SBroadcasterConnectEvent>::inst; }
inline const char *SBroadcasterPingUpdate::TypeName() { return "SBroadcasterPingUpdate"; }
inline const SMsgReg<SBroadcasterPingUpdate> &SBroadcasterPingUpdate::MsgReg() { return SMsgReg<SBroadcasterPingUpdate>::inst; }
inline const char *SBroadcasterMsgEncodingSupportEvent_0::TypeName() { return "SBroadcasterMsgEncodingSupportEvent_0"; }
inline const SMsgReg<SBroadcasterMsgEncodingSupportEvent_0> &SBroadcasterMsgEncodingSupportEvent_0::MsgReg() { return SMsgReg<SBroadcasterMsgEncodingSupportEvent_0>::inst; }
inline const char *SBroadcasterEnableCompressionEvent_0::TypeName() { return "SBroadcasterEnableCompressionEvent_0"; }
inline const SMsgReg<SBroadcasterEnableCompressionEvent_0> &SBroadcasterEnableCompressionEvent_0::MsgReg() { return SMsgReg<SBroadcasterEnableCompressionEvent_0>::inst; }
inline const char *SBroadcasterMsgEncodingSupportEvent_1::TypeName() { return "SBroadcasterMsgEncodingSupportEvent_1"; }
inline const SMsgReg<SBroadcasterMsgEncodingSupportEvent_1> &SBroadcasterMsgEncodingSupportEvent_1::MsgReg() { return SMsgReg<SBroadcasterMsgEncodingSupportEvent_1>::inst; }
inline const char *SBroadcasterEnableCompressionEvent_1::TypeName() { return "SBroadcasterEnableCompressionEvent_1"; }
inline const SMsgReg<SBroadcasterEnableCompressionEvent_1> &SBroadcasterEnableCompressionEvent_1::MsgReg() { return SMsgReg<SBroadcasterEnableCompressionEvent_1>::inst; }
inline const char *SBroadcasterRequestEncodingResetEvent::TypeName() { return "SBroadcasterRequestEncodingResetEvent"; }
inline const SMsgReg<SBroadcasterRequestEncodingResetEvent> &SBroadcasterRequestEncodingResetEvent::MsgReg() { return SMsgReg<SBroadcasterRequestEncodingResetEvent>::inst; }
inline const char *SBroadcasterResetEncodingEvent::TypeName() { return "SBroadcasterResetEncodingEvent"; }
inline const SMsgReg<SBroadcasterResetEncodingEvent> &SBroadcasterResetEncodingEvent::MsgReg() { return SMsgReg<SBroadcasterResetEncodingEvent>::inst; }
inline const char *SBroadcasterMsgEncodingFailEvent::TypeName() { return "SBroadcasterMsgEncodingFailEvent"; }
inline const SMsgReg<SBroadcasterMsgEncodingFailEvent> &SBroadcasterMsgEncodingFailEvent::MsgReg() { return SMsgReg<SBroadcasterMsgEncodingFailEvent>::inst; }
inline const char *SBroadcasterConnectFailedEvent::TypeName() { return "SBroadcasterConnectFailedEvent"; }
inline const SMsgReg<SBroadcasterConnectFailedEvent> &SBroadcasterConnectFailedEvent::MsgReg() { return SMsgReg<SBroadcasterConnectFailedEvent>::inst; }
inline const char *SBroadcasterDisconnectEvent::TypeName() { return "SBroadcasterDisconnectEvent"; }
inline const SMsgReg<SBroadcasterDisconnectEvent> &SBroadcasterDisconnectEvent::MsgReg() { return SMsgReg<SBroadcasterDisconnectEvent>::inst; }
inline const char *SBroadcasterIntroduceReqEvent::TypeName() { return "SBroadcasterIntroduceReqEvent"; }
inline const SMsgReg<SBroadcasterIntroduceReqEvent> &SBroadcasterIntroduceReqEvent::MsgReg() { return SMsgReg<SBroadcasterIntroduceReqEvent>::inst; }
inline const char *SBroadcasterIntroduceAckEvent::TypeName() { return "SBroadcasterIntroduceAckEvent"; }
inline const SMsgReg<SBroadcasterIntroduceAckEvent> &SBroadcasterIntroduceAckEvent::MsgReg() { return SMsgReg<SBroadcasterIntroduceAckEvent>::inst; }
inline const char *SBroadcasterIntroduceFailEvent::TypeName() { return "SBroadcasterIntroduceFailEvent"; }
inline const SMsgReg<SBroadcasterIntroduceFailEvent> &SBroadcasterIntroduceFailEvent::MsgReg() { return SMsgReg<SBroadcasterIntroduceFailEvent>::inst; }
inline const char *SBroadcasterIntroduceFinEvent::TypeName() { return "SBroadcasterIntroduceFinEvent"; }
inline const SMsgReg<SBroadcasterIntroduceFinEvent> &SBroadcasterIntroduceFinEvent::MsgReg() { return SMsgReg<SBroadcasterIntroduceFinEvent>::inst; }
}

inline float NRadEngine::CBroadcastPort::RecvLossPercent() const { return recvloss; }
inline float NRadEngine::CBroadcastPort::SendLossPercent() const { return sendloss; }
inline unsigned __int64 NRadEngine::CBroadcastPort::Socket() const { return socket; }
