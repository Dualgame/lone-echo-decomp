#pragma once
#include "engine/libs/containers/cpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/network/cnetstreamdefragmenter.h"
#include "engine/libs/network/ctlscodec.h"
#include "engine/libs/network/cwebsocket.h"
#include "engine/libs/os/csystime.h"
#include "engine/libs/os/network/csystcpip.h"
#include <stddef.h>

namespace NRadEngine {

struct SClientData : public STcpBroadcasterData {
public:
    struct SPeerData;
    struct STcpPeerData;
    struct STcpTlsPeerData;
    struct SWSPeerData;
    CPool<SPeerData *, 0, 0> peers;
    CPoolBuffer<unsigned int,0> peersgen;
    CTable<unsigned char> sendbuf;
    SClientData(CTcpBroadcaster &);
    virtual ~SClientData();
    virtual void Shutdown();
    virtual unsigned int IsServer() const;
    virtual void AddPeerBuffer(CPoolBufferBase &);
    virtual unsigned __int64 PeerCount() const;
    virtual unsigned int HasPeer(STcpPeer) const;
    virtual unsigned int Connecting(STcpPeer) const;
    virtual unsigned int Connected(STcpPeer) const;
    virtual unsigned int Disconnecting(STcpPeer) const;
    virtual CSysNet::SAddress Address(STcpPeer) const;
    virtual const char * PeerDisplayName(STcpPeer) const;
    virtual STcpPeer Peer(unsigned int) const;
    virtual STcpPeer Peer(const CSysNet::SAddress &) const;
    virtual void FreePeer(STcpPeer);
    virtual void Disconnect(STcpPeer);
    virtual void DisconnectAll();
    virtual STcpPeer CreatePeer(const CUriContainer &);
    virtual void DestroyPeer(STcpPeer);
    SClientData::SPeerData * PeerData(STcpPeer);
    const SClientData::SPeerData * PeerData(STcpPeer) const;
    virtual void Send(STcpPeer, CSymbol64, const void *, unsigned __int64, const void *, unsigned __int64);
    void Send();
    virtual void Update();
    virtual STcpPeerStats * Stats(STcpPeer);
    virtual const STcpPeerStats * Stats(STcpPeer) const;
    void Receive();
    void CleanupPeers();
};
static_assert(sizeof(SClientData) == 1016, "sizeof NRadEngine::SClientData");

struct SClientData::SPeerData {
public:
    SClientData * owner;
    CSysNet::SAddress addr;
    CFixedStringT<128> displayname;
    CTable<unsigned char> sendbuf;
    CNetStreamDefragmenter defragmenter;
    unsigned __int64 lastactivetime;
    unsigned int connecting : 1;
    unsigned int disconnecting : 1;
    unsigned int unused : 30;
    unsigned int key;
    STcpPeerStats stats;
    SPeerData();
    virtual ~SPeerData() = 0;
    virtual int Update() = 0;
    virtual int Connect(const CUriContainer &) = 0;
    void Disconnect();
    void DropConnection();
    virtual char *AllocSend(unsigned __int64);
    virtual int Send(ENetConnState &) = 0;
    virtual int Receive(ENetConnState &) = 0;
    int ReceiveHeaderCB(char *, unsigned __int64 &);
    int ReceiveBodyCB(char *, unsigned __int64 &);
    const CSysNet::SAddress & SockAddr() const;
    const char * DisplayName() const;
    unsigned int Connecting() const;
    unsigned int Connected() const;
    unsigned int Disconnecting() const;
    unsigned int SendPending() const;
};
static_assert(sizeof(SClientData::SPeerData) == 472, "sizeof NRadEngine::SClientData::SPeerData");

struct SClientData::STcpPeerData : public SClientData::SPeerData {
public:
    unsigned __int64 socket;
    STcpPeerData();
    virtual ~STcpPeerData();
    virtual int Update();
    virtual int Connect(const CUriContainer &);
    virtual int Send(ENetConnState &);
    virtual int Receive(ENetConnState &);
};
static_assert(sizeof(SClientData::STcpPeerData) == 480, "sizeof SClientData::STcpPeerData");

struct SClientData::STcpTlsPeerData : public SClientData::STcpPeerData {
public:
    CTlsCodec tlscodec;
    CTable<unsigned char> appsendbuf;
protected:
    int CodecSend(const CArrayView<unsigned char const, 0> &);
    int CodecRecv(const CArrayView<unsigned char, 0> &);
public:
    STcpTlsPeerData();
    virtual ~STcpTlsPeerData();
    virtual int Connect(const CUriContainer &);
    virtual char *AllocSend(unsigned __int64);
    virtual int Send(ENetConnState &);
    virtual int Receive(ENetConnState &);
};
static_assert(sizeof(SClientData::STcpTlsPeerData) == 1096, "sizeof SClientData::STcpTlsPeerData");

struct SClientData::SWSPeerData : public SClientData::SPeerData {
public:
    CWebSocket socket;
    SWSPeerData();
    virtual ~SWSPeerData();
    virtual int Update();
    virtual int Connect(const CUriContainer &);
    virtual int Send(ENetConnState &);
    virtual int Receive(ENetConnState &);
};
static_assert(sizeof(SClientData::SWSPeerData) == 480, "sizeof SClientData::SWSPeerData");

inline unsigned short CUriContainer::Port() const { return HasPort() ? port : SUriScheme::kPortDefaults[scheme]; }

static const unsigned __int64 kMaxMsgSize = 0x4000;

inline void SClientData::SPeerData::Disconnect() {
    if (connecting)
        sendbuf.RemoveAll();
    disconnecting = 1;
}
inline void SClientData::SPeerData::DropConnection() {
    sendbuf.RemoveAll();
    disconnecting = 1;
}
inline const CSysNet::SAddress &SClientData::SPeerData::SockAddr() const { return addr; }
inline const char *SClientData::SPeerData::DisplayName() const { return displayname.Ascii(); }
inline unsigned int SClientData::SPeerData::Connecting() const { return connecting; }
inline unsigned int SClientData::SPeerData::Connected() const { return !connecting && !disconnecting; }
inline unsigned int SClientData::SPeerData::Disconnecting() const { return disconnecting; }
inline unsigned int SClientData::SPeerData::SendPending() const { return sendbuf.Used() > 0; }
inline unsigned int SClientData::IsServer() const { return 0; }
inline SClientData::STcpTlsPeerData::~STcpTlsPeerData() {}
inline SClientData::SWSPeerData::SWSPeerData() {}
inline SClientData::SWSPeerData::~SWSPeerData() {}

}

namespace NRadEngine {
inline SClientData::SPeerData::SPeerData()
    : owner(0), addr(CSysNet::SAddress::kInvalid), displayname("[UNINITIALIZED]"),
      sendbuf(CMemParmsT<unsigned __int64>(1024, 1024, CMemoryContext::CurrentPtr())), lastactivetime(0), connecting(0), disconnecting(0),
      unused(0), key((unsigned int)-1), stats()
{
}
}

namespace NRadEngine {
inline char *SClientData::SPeerData::AllocSend(unsigned __int64 size)
{
    const unsigned __int64 used = sendbuf.Used();
    sendbuf.Grow((const unsigned char *)0, size);
    return sendbuf.GetString() + used;
}
}

namespace NRadEngine {
inline int SClientData::SPeerData::ReceiveHeaderCB(char *buf, unsigned __int64 &size)
{
    size = 0;
    const STcpBroadcastHeader *header = reinterpret_cast<const STcpBroadcastHeader *>(buf);
    if (header->size > kMaxMsgSize)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\broadcast/ctcpbroadcaster_client.h", 271, RAD_SYM("tcpmessage"),
            "%s Rejecting peer %s for exceeding the max message size (max: %llu, msg: %llu)", "CTcpBroadcaster:", DisplayName(), kMaxMsgSize, header->size);
    defragmenter.QueueReceive({this, &SPeerData::ReceiveBodyCB}, header->size + sizeof(STcpBroadcastHeader));
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::SPeerData::ReceiveBodyCB(char *buf, unsigned __int64 &size)
{
    const STcpBroadcastHeader *header = reinterpret_cast<const STcpBroadcastHeader *>(buf);
    const char *item = buf + sizeof(STcpBroadcastHeader);
    const STcpPeer peer = owner->Peer(key);
    if (owner->statsenabled)
        owner->StatsRecordRecv(peer, header->size, header->size + sizeof(STcpBroadcastHeader));
    if (!owner->Handle(header->type, peer, item, header->size))
        owner->Raise(header->type, peer, item, header->size);
    if (!disconnecting)
        defragmenter.QueueReceive({this, &SPeerData::ReceiveHeaderCB}, sizeof(STcpBroadcastHeader));
    else
        size = (unsigned __int64)-1;
    return 0;
}
}

namespace NRadEngine {
inline SClientData::STcpPeerData::STcpPeerData() : socket((unsigned __int64)-1) {}
}

namespace NRadEngine {
inline SClientData::STcpPeerData::~STcpPeerData()
{
    OutputError(CSysTcpIp::CloseSocket(socket), NWriteLog::eError);
}
}

namespace NRadEngine {
inline int SClientData::STcpPeerData::Update()
{
    if (connecting && !disconnecting) {
        unsigned int writable;
        RAD_CHECK(CSysTcpIp::WaitWritable(socket, 0, writable));
        if (writable) {
            connecting = 0;
            lastactivetime = CSysTime::GetTickMs();
        }
    }
    if (Connected() && CSysTime::GetTickMs() - lastactivetime > 30000) {
        char *sendbuf = AllocSend(sizeof(STcpBroadcastHeader));
        STcpBroadcastHeader header = { RAD_SYM("keepalive"), 0 };
        *reinterpret_cast<STcpBroadcastHeader *>(sendbuf) = header;
    }
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::STcpPeerData::Connect(const CUriContainer &uri)
{
    unsigned short localport = 0;
    RAD_CHECK(CSysTcpIp::CreateSocket(socket));
    RAD_CHECK(CSysTcpIp::BindSocket(socket, localport));
    CSysTcpIp::SetNoDelay(socket, 1);
    CSysTcpIp::SetNonBlocking(socket, 1);
    RAD_CHECK(defragmenter.Initialize(kMaxMsgSize + sizeof(STcpBroadcastHeader), CMemoryContext::CurrentPtr()));
    defragmenter.QueueReceive({this, &SPeerData::ReceiveHeaderCB}, sizeof(STcpBroadcastHeader));
    addr = CSysNet::Lookup(uri.Host().Ascii(), uri.Port());
    displayname = CSysNet::HostNamePort(addr);
    RAD_CHECK(CSysTcpIp::Connect(socket, addr));
    connecting = 1;
    lastactivetime = CSysTime::GetTickMs();
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::STcpPeerData::Send(ENetConnState &connstate)
{
    if (!connecting && sendbuf.Used() > 0) {
        unsigned __int64 sent = sendbuf.Used();
        RAD_CHECK(CSysTcpIp::Send(socket, sendbuf.GetString(), sent, connstate));
        lastactivetime = CSysTime::GetTickMs();
        const unsigned __int64 unsent = sendbuf.Used() - sent;
        if (unsent > 0)
            CMemory::Move(sendbuf.GetString(), sendbuf.GetString() + sent, unsent);
        else
            sendbuf.RemoveAll();
    } else {
        connstate = eOkay;
    }
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::STcpTlsPeerData::CodecSend(const CArrayView<unsigned char const, 0> &data)
{
    sendbuf.Reserve(data.Used());
    CMemory::Copy(sendbuf.Get() + sendbuf.Used(), data.Get(), data.Used());
    sendbuf.SetUsed(sendbuf.Used() + data.Used(), 0);
    return 0;
}
}

namespace NRadEngine {
inline char *SClientData::STcpTlsPeerData::AllocSend(unsigned __int64 size)
{
    const unsigned __int64 used = appsendbuf.Used();
    appsendbuf.Grow((const unsigned char *)0, size);
    return appsendbuf.GetString() + used;
}
}

namespace NRadEngine {
inline int SClientData::STcpTlsPeerData::Send(ENetConnState &connstate)
{
    if (tlscodec.HandshakeComplete()) {
        RAD_CHECK(tlscodec.Send(CArrayView<unsigned char const, 0>(appsendbuf.Get(), appsendbuf.Used())));
        appsendbuf.SetUsed(0, 0);
    }
    return STcpPeerData::Send(connstate);
}
}

namespace NRadEngine {
inline int SClientData::STcpTlsPeerData::Receive(ENetConnState &connstate)
{
    if (connecting || disconnecting) {
        connstate = eOkay;
        return 0;
    }
    unsigned __int64 recvsize;
    do {
        char *recvbuf = tlscodec.DecodeAlloc(recvsize);
        RAD_CHECK(CSysTcpIp::Receive(socket, recvbuf, recvsize, connstate));
        RAD_CHECK(tlscodec.DecodeCommit(recvsize));
    } while (recvsize && connstate == eOkay && !disconnecting);
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::SWSPeerData::Update()
{
    RAD_CHECK(socket.Update());
    if (connecting && socket.Connected()) {
        connecting = 0;
        lastactivetime = CSysTime::GetTickMs();
    }
    if (socket.Connected() && CSysTime::GetTickMs() - lastactivetime > 30000) {
        OutputError(socket.Ping(), NWriteLog::eError);
        lastactivetime = CSysTime::GetTickMs();
    }
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::SWSPeerData::Connect(const CUriContainer &uri)
{
    RAD_CHECK(defragmenter.Initialize(kMaxMsgSize + sizeof(STcpBroadcastHeader), CMemoryContext::CurrentPtr()));
    defragmenter.QueueReceive({this, &SPeerData::ReceiveHeaderCB}, sizeof(STcpBroadcastHeader));
    displayname = uri.Recomposite().Ascii();
    RAD_CHECK(socket.Connect(uri));
    connecting = 1;
    lastactivetime = CSysTime::GetTickMs();
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::SWSPeerData::Send(ENetConnState &connstate)
{
    connstate = eOkay;
    if (!connecting && sendbuf.Used() > 0) {
        RAD_CHECK(socket.Send(sendbuf.GetString(), sendbuf.Used()));
        sendbuf.RemoveAll();
        lastactivetime = CSysTime::GetTickMs();
    }
    return 0;
}
}

namespace NRadEngine {
inline SClientData::SClientData(CTcpBroadcaster &o)
    : STcpBroadcasterData(o), peers(32, 0), peersgen(0), sendbuf(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
{
    AddPeerBuffer(peersgen);
}
}

namespace NRadEngine {
inline SClientData::~SClientData() { SClientData::Shutdown(); }
}

namespace NRadEngine {
inline void SClientData::Shutdown()
{
    Send();
    unsigned int idx = peers.Iterate((unsigned int)-1);
    while (idx != (unsigned int)-1) {
        const unsigned int nextidx = peers.Iterate(idx);
        DestroyPeer(Peer(idx));
        idx = nextidx;
    }
}
}

namespace NRadEngine {
inline void SClientData::AddPeerBuffer(CPoolBufferBase &buf) { buf.Attach(peers); }
}

namespace NRadEngine {
inline unsigned int SClientData::HasPeer(STcpPeer peer) const { return peers.InUse(peer.idx) && peersgen.Get(peer.idx) == peer.gen; }
}

namespace NRadEngine {
inline unsigned int SClientData::Connecting(STcpPeer peer) const
{
    const SPeerData *p = PeerData(peer);
    return p ? p->Connecting() : 0;
}
}

namespace NRadEngine {
inline unsigned int SClientData::Connected(STcpPeer peer) const
{
    const SPeerData *p = PeerData(peer);
    return p ? p->Connected() : 0;
}
}

namespace NRadEngine {
inline unsigned int SClientData::Disconnecting(STcpPeer peer) const
{
    const SPeerData *p = PeerData(peer);
    return p ? p->Disconnecting() : 0;
}
}

namespace NRadEngine {
inline CSysNet::SAddress SClientData::Address(STcpPeer peer) const
{
    const SPeerData *p = PeerData(peer);
    if (p)
        return p->SockAddr();
    return CSysNet::SAddress(CSysNet::SAddress::eInvalid);
}
}

namespace NRadEngine {
inline const char *SClientData::PeerDisplayName(STcpPeer peer) const
{
    const SPeerData *p = PeerData(peer);
    return p ? p->DisplayName() : "[DISCONNECTED]";
}
}

namespace NRadEngine {
inline STcpPeer SClientData::Peer(unsigned int idx) const
{
    if (idx == STcpPeer::kAllPeers.idx || idx == STcpPeer::kSelf.idx)
        return STcpPeer(idx, 0);
    return peers.InUse(idx) ? STcpPeer(idx, peersgen.Get(idx)) : STcpPeer::kInvalidPeer;
}
}

namespace NRadEngine {
inline STcpPeer SClientData::Peer(const CSysNet::SAddress &addr) const
{
    for (unsigned int idx = peers.Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = peers.Iterate(idx)) {
        if (peers.Get(idx)->SockAddr() == addr)
            return Peer(idx);
    }
    return STcpPeer::kInvalidPeer;
}
}

namespace NRadEngine {
inline void SClientData::FreePeer(STcpPeer peer)
{
    CSystemAllocatorSelect sel;
    ++peersgen.Get(peer.idx);
    RAD_DELETE(peers.Get(peer.idx));
    peers.Remove(peer.idx);
}
}

namespace NRadEngine {
inline void SClientData::Disconnect(STcpPeer peer)
{
    if (peers.InUse(peer.idx))
        peers.Get(peer.idx)->Disconnect();
}
}

namespace NRadEngine {
inline void SClientData::DisconnectAll()
{
    for (unsigned int idx = peers.Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = peers.Iterate(idx))
        peers.Get(idx)->Disconnect();
}
}

namespace NRadEngine {
inline STcpPeer SClientData::CreatePeer(const CUriContainer &uri)
{
    CSystemAllocatorSelect sel;
    SPeerData *peerdata = 0;
    switch (uri.Scheme()) {
    case SUriScheme::eTcp:
        peerdata = RAD_NEW(STcpPeerData)();
        break;
    case SUriScheme::eTls:
        peerdata = RAD_NEW(STcpTlsPeerData)();
        break;
    case SUriScheme::eWs:
    case SUriScheme::eWss:
        peerdata = RAD_NEW(SWSPeerData)();
        break;
    case SUriScheme::eHttp:
    case SUriScheme::eHttps:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Attempted to create peer with connectionless protocol", "CTcpBroadcaster:"); } while (0);
        return STcpPeer::kInvalidPeer;
    default:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Attempted to create peer with invalid protocol", "CTcpBroadcaster:"); } while (0);
        return STcpPeer::kInvalidPeer;
    }
    if (!peerdata) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Failed to allocate a new peer", "CTcpBroadcaster:"); } while (0);
        return STcpPeer::kInvalidPeer;
    }
    STcpPeer peer = Peer(peers.Add(peerdata));
    if (peer == STcpPeer::kInvalidPeer) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Failed to add new peer to pool", "CTcpBroadcaster:"); } while (0);
        RAD_DELETE(peerdata);
    } else {
        peerdata->key = peer.idx;
        peerdata->owner = this;
        if (OutputError(peerdata->Connect(uri), NWriteLog::eError)) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Failed to connect to %s", "CTcpBroadcaster:", uri.Recomposite().Ascii()); } while (0);
            FreePeer(peer);
            peer = STcpPeer::kInvalidPeer;
        }
    }
    return peer;
}
}

namespace NRadEngine {
inline void SClientData::DestroyPeer(STcpPeer peer)
{
    if (Connecting(peer)) {
        STcpPeerConnectFailedEvent evt;
        Raise(STcpPeerConnectFailedEvent::TypeId(), peer, &evt, sizeof(evt));
    } else {
        STcpPeerDisconnectEvent evt;
        Raise(STcpPeerDisconnectEvent::TypeId(), peer, &evt, sizeof(evt));
    }
    FreePeer(peer);
}
}

namespace NRadEngine {
inline SClientData::SPeerData *SClientData::PeerData(STcpPeer peer) { return HasPeer(peer) ? peers.Get(peer.idx) : 0; }
inline const SClientData::SPeerData *SClientData::PeerData(STcpPeer peer) const { return HasPeer(peer) ? peers.Get(peer.idx) : 0; }
}

namespace NRadEngine {
inline void SClientData::Send(STcpPeer peer, CSymbol64 msgtype, const void *item, unsigned __int64 itemsize, const void *buf, unsigned __int64 bufsize)
{
    if (peer == STcpPeer::kAllPeers) {
        for (unsigned int idx = peers.Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = peers.Iterate(idx))
            Send(Peer(idx), msgtype, item, itemsize, buf, bufsize);
        return;
    }
    SPeerData *p = 0;
    if (peer != STcpPeer::kSelf) {
        p = PeerData(peer);
        if (!p)
            return;
    }
    RAD_ASSERT(p != nullptr || peer == STcpPeer::kSelf);
    if (p && p->Disconnecting())
        return;
    const unsigned __int64 msgsize = itemsize + bufsize;
    const unsigned __int64 memreq = msgsize + sizeof(STcpBroadcastHeader);
    RAD_ASSERT(memreq <= kMaxMsgSize);
    if (memreq > kMaxMsgSize) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s %s Max message size exceeded during send (max: %llu, msg: %llu, type: 0x%016llX [%s])", "CTcpBroadcaster:",
            p ? p->displayname.Ascii() : displayname.Ascii(), kMaxMsgSize, memreq, (__int64)msgtype, msgtype.String()); } while (0);
        return;
    }
    char *sendbuf;
    if (p) {
        sendbuf = p->AllocSend(memreq);
    } else {
        const unsigned __int64 idx = this->sendbuf.Used();
        this->sendbuf.Grow((const unsigned char *)0, memreq);
        sendbuf = this->sendbuf.GetString() + idx;
    }
    STcpBroadcastHeader *header = reinterpret_cast<STcpBroadcastHeader *>(sendbuf);
    header->type = msgtype;
    header->size = msgsize;
    char *pitem = sendbuf + sizeof(STcpBroadcastHeader);
    CMemory::Copy(pitem, item, itemsize);
    if (bufsize > 0) {
        RAD_ASSERT(buf != nullptr);
        char *pbuf = pitem + itemsize;
        CMemory::Copy(pbuf, buf, bufsize);
    }
    if (statsenabled)
        StatsRecordSent(peer, msgsize, memreq);
}
}

namespace NRadEngine {
inline void SClientData::Send()
{
    for (unsigned int idx = peers.Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = peers.Iterate(idx)) {
        SPeerData &p = *peers.Get(idx);
        ENetConnState connstate = eOkay;
        if (OutputError(p.Send(connstate), NWriteLog::eError)) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Send failed, disconnecting peer %s", "CTcpBroadcaster:", p.DisplayName()); } while (0);
            p.DropConnection();
        } else if (connstate != eOkay) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s Lost connection (%s) to peer %s", "CTcpBroadcaster:", CSysNet::TranslateConnState(connstate), p.DisplayName()); } while (0);
            p.DropConnection();
        }
    }
}
}

namespace NRadEngine {
inline void SClientData::Receive()
{
    if (sendbuf.Used() > 0) {
        char *cur = sendbuf.GetString();
        char *end = cur + sendbuf.Used();
        while (cur < end) {
            const STcpBroadcastHeader *header = reinterpret_cast<const STcpBroadcastHeader *>(cur);
            const char *item = cur + sizeof(STcpBroadcastHeader);
            const unsigned __int64 size = header->size + sizeof(STcpBroadcastHeader);
            if (statsenabled)
                StatsRecordRecv(STcpPeer::kSelf, header->size, size);
            if (!Handle(header->type, STcpPeer::kSelf, item, header->size))
                Raise(header->type, STcpPeer::kSelf, item, header->size);
            cur += size;
        }
        sendbuf.RemoveAll();
    }
    for (unsigned int idx = peers.Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = peers.Iterate(idx)) {
        SPeerData &p = *peers.Get(idx);
        const unsigned int wasconnecting = p.Connecting();
        const unsigned int drop = OutputError(p.Update(), MakeTStrPrintF<512>("Peer %s update", p.DisplayName()).Ascii(), NWriteLog::eError);
        if (wasconnecting && !p.Connecting() && !drop) {
            STcpPeerConnectEvent evt;
            Raise(STcpPeerConnectEvent::TypeId(), Peer(idx), &evt, sizeof(evt));
        }
        ENetConnState connstate = eOkay;
        if (OutputError(p.Receive(connstate), NWriteLog::eError)) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Receive failed, disconnecting peer %s", "CTcpBroadcaster:", p.DisplayName()); } while (0);
            p.DropConnection();
        } else if (drop || connstate != eOkay) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s Lost connection (%s) to peer %s", "CTcpBroadcaster:", CSysNet::TranslateConnState(connstate), p.DisplayName()); } while (0);
            p.DropConnection();
        }
    }
    CleanupListeners();
    CleanupPeers();
}
}

namespace NRadEngine {
inline void SClientData::CleanupPeers()
{
    unsigned int idx = peers.Iterate((unsigned int)-1);
    while (idx != (unsigned int)-1) {
        const unsigned int nextidx = peers.Iterate(idx);
        SPeerData *p = peers.Get(idx);
        if (p->Disconnecting() && !p->SendPending())
            DestroyPeer(Peer(idx));
        idx = nextidx;
    }
}
}

namespace NRadEngine {
inline int SClientData::STcpPeerData::Receive(ENetConnState &connstate)
{
    if (connecting || disconnecting) {
        connstate = eOkay;
        return 0;
    }
    unsigned __int64 recvsize;
    for (;;) {
        char *recvbuf = defragmenter.DefragmentAlloc(recvsize);
        RAD_CHECK(CSysTcpIp::Receive(socket, recvbuf, recvsize, connstate));
        RAD_CHECK(defragmenter.DefragmentCommit(recvsize));
        if (recvsize > 0)
            lastactivetime = CSysTime::GetTickMs();
        if (recvsize == 0 || connstate != eOkay || disconnecting)
            break;
    }
    return 0;
}
}

namespace NRadEngine {
inline int SClientData::SWSPeerData::Receive(ENetConnState &connstate)
{
    connstate = eOkay;
    if (connecting || disconnecting)
        return 0;
    unsigned __int64 recvsize;
    for (;;) {
        char *recvbuf = defragmenter.DefragmentAlloc(recvsize);
        RAD_CHECK(socket.Receive(recvbuf, recvsize));
        RAD_CHECK(defragmenter.DefragmentCommit(recvsize));
        if (recvsize > 0)
            lastactivetime = CSysTime::GetTickMs();
        if (recvsize == 0 || connstate != eOkay || disconnecting)
            break;
    }
    return 0;
}
}

namespace NRadEngine {
inline SClientData::SPeerData::~SPeerData() {}
}

namespace NRadEngine {
inline STcpPeerStats *SClientData::Stats(STcpPeer peer) {
    RAD_ASSERT(statsenabled);
    if (peer == STcpPeer::kSelf)
        return &stats;
    if (peer == STcpPeer::kAllPeers)
        return &allpeerstats;
    SPeerData *peerdata = PeerData(peer);
    return peerdata ? &peerdata->stats : 0;
}
}

namespace NRadEngine {
inline SClientData::STcpTlsPeerData::STcpTlsPeerData()
    : tlscodec({this, &STcpTlsPeerData::CodecSend}, {&defragmenter, &CNetStreamDefragmenter::DefragmentExternal}),
      appsendbuf(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
{
}
}

namespace NRadEngine {
inline int SClientData::STcpTlsPeerData::Connect(const CUriContainer &uri)
{
    RAD_RETURN_ON_ERROR(STcpPeerData::Connect(uri));
    RAD_RETURN_ON_ERROR(tlscodec.InitializeClient());
    RAD_RETURN_ON_ERROR(tlscodec.StartClientHandshake());
    return 0;
}
}

namespace NRadEngine {
inline const STcpPeerStats *SClientData::Stats(STcpPeer peer) const {
    if (peer == STcpPeer::kSelf)
        return &stats;
    if (peer == STcpPeer::kAllPeers)
        return &allpeerstats;
    const SPeerData *peerdata = PeerData(peer);
    return peerdata ? &peerdata->stats : 0;
}
}

namespace NRadEngine {
inline unsigned __int64 SClientData::PeerCount() const { return peers.curused; }
inline void SClientData::Update() {
    Receive();
    SClientData::Send();
}
}
