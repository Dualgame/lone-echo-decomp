#pragma once

namespace NRadEngine { template <class T0> struct STcpMsg; }
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/network/uritypes.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
namespace NRadEngine { struct STcpBroadcasterData; }
namespace NRadEngine { struct STcpPeer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine { struct STcpServerSettings; }
namespace NRadEngine { class CPoolBufferBase; }
namespace NRadEngine { enum ETcpBroadcastConnectionMode : unsigned short; }
namespace NRadEngine { struct STcpConnectionSettings; }
namespace NRadEngine {
struct STcpServerSettings {
public:
    unsigned int backlog;
    unsigned int nworkersperprocessor;
    unsigned int mworkersperprocessor;
};
}
static_assert(sizeof(::NRadEngine::STcpServerSettings) == 12, "sizeof NRadEngine::STcpServerSettings");
static_assert(offsetof(::NRadEngine::STcpServerSettings, backlog) == 0, "offsetof NRadEngine::STcpServerSettings::backlog");
static_assert(offsetof(::NRadEngine::STcpServerSettings, nworkersperprocessor) == 4, "offsetof NRadEngine::STcpServerSettings::nworkersperprocessor");
static_assert(offsetof(::NRadEngine::STcpServerSettings, mworkersperprocessor) == 8, "offsetof NRadEngine::STcpServerSettings::mworkersperprocessor");
namespace NRadEngine {
struct STcpConnectionSettings {
public:
    ::NRadEngine::SUriScheme::EValues schemedefault = ::NRadEngine::SUriScheme::eTcp;
    unsigned short portdefaults[7] = {0};
    ::NRadEngine::SPad<4> pad;
    float retryinterval = 5.0f;
    unsigned __int64 nattemptsbeforerequired = 3;
};
}
static_assert(sizeof(::NRadEngine::STcpConnectionSettings) == 32, "sizeof NRadEngine::STcpConnectionSettings");
static_assert(offsetof(::NRadEngine::STcpConnectionSettings, schemedefault) == 0, "offsetof NRadEngine::STcpConnectionSettings::schemedefault");
static_assert(offsetof(::NRadEngine::STcpConnectionSettings, portdefaults) == 2, "offsetof NRadEngine::STcpConnectionSettings::portdefaults");
static_assert(offsetof(::NRadEngine::STcpConnectionSettings, pad) == 16, "offsetof NRadEngine::STcpConnectionSettings::pad");
static_assert(offsetof(::NRadEngine::STcpConnectionSettings, retryinterval) == 20, "offsetof NRadEngine::STcpConnectionSettings::retryinterval");
static_assert(offsetof(::NRadEngine::STcpConnectionSettings, nattemptsbeforerequired) == 24, "offsetof NRadEngine::STcpConnectionSettings::nattemptsbeforerequired");
namespace NRadEngine {
class CTcpBroadcaster {
public:
    ::NRadEngine::STcpBroadcasterData * data;
protected:
    void Send(::NRadEngine::STcpPeer, ::NRadEngine::CSymbol64, const void *, unsigned __int64, const void *, unsigned __int64);
    void Send(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void *, unsigned __int64, const void *, unsigned __int64, unsigned int);
public:
    template <class T0, class T1> unsigned short Listen(T0 *, void (T0::*)(const ::NRadEngine::STcpMsg<T1> &), unsigned int = 0);
protected:
    unsigned short Listen(::NRadEngine::CSymbol64, const ::NRadEngine::CDelegateProxy<void,::NRadEngine::STcpPeer,void const*,unsigned __int64> &, unsigned int);
public:
    CTcpBroadcaster();
    ~CTcpBroadcaster();
    unsigned int Initialized() const;
    void InitializeClient();
    int InitializeServer(const ::NRadEngine::CSet<::NRadEngine::CUriContainer,::NRadEngine::CTable> &, const ::NRadEngine::STcpServerSettings &);
    void Shutdown();
    void AddPeerBuffer(::NRadEngine::CPoolBufferBase &);
    ::NRadEngine::STcpPeer Connect(const ::NRadEngine::CUriContainer &);
    void BeginConnection(::NRadEngine::CSymbol64, ::NRadEngine::ETcpBroadcastConnectionMode, ::NRadEngine::CUriContainer &, const ::NRadEngine::STcpConnectionSettings &);
    void EndConnection(::NRadEngine::CSymbol64);
    void ChangeConnectionMode(::NRadEngine::CSymbol64, ::NRadEngine::ETcpBroadcastConnectionMode);
    ::NRadEngine::STcpPeer RequireConnection(::NRadEngine::CSymbol64);
    void UnrequireConnection(::NRadEngine::CSymbol64);
    void EndOfTransmission(::NRadEngine::STcpPeer);
    void Disconnect(::NRadEngine::STcpPeer);
    void DisconnectAll();
    void Update(float);
    unsigned int HasConnection(::NRadEngine::CSymbol64) const;
    ::NRadEngine::STcpPeer ConnectionPeer(::NRadEngine::CSymbol64) const;
    unsigned int ConnectionAlive(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CUriContainer * ConnectionUri(::NRadEngine::CSymbol64) const;
    unsigned __int64 PeerCount() const;
    unsigned int HasPeer(::NRadEngine::STcpPeer) const;
    unsigned int Connecting(::NRadEngine::STcpPeer) const;
    unsigned int Connected(::NRadEngine::STcpPeer) const;
    unsigned int Disconnecting(::NRadEngine::STcpPeer) const;
    ::NRadEngine::CSysNet::SAddress Address(::NRadEngine::STcpPeer) const;
    const char * PeerDisplayName(::NRadEngine::STcpPeer) const;
    ::NRadEngine::STcpPeer Peer(const ::NRadEngine::CSysNet::SAddress &) const;
    void Unlisten(unsigned short);
    void UnlistenAll(const void *);
    void SetStatisticsEnabled(unsigned int);
    unsigned int StatisticsEnabled() const;
protected:
    template <class T0, class T1> static void ListenProxy(void *, const void *, ::NRadEngine::STcpPeer, const void *, unsigned __int64);
public:
    template <class T0> void Broadcast(const T0 &msg, const void *data, unsigned __int64 size, CSymbol64 conn, unsigned int flags) {
        Send(conn, T0::TypeId(), &msg, sizeof(T0), data, size, flags);
    }
};
}
static_assert(sizeof(::NRadEngine::CTcpBroadcaster) == 8, "sizeof NRadEngine::CTcpBroadcaster");
static_assert(offsetof(::NRadEngine::CTcpBroadcaster, data) == 0, "offsetof NRadEngine::CTcpBroadcaster::data");

#include "engine/libs/containers/cdelegate.h"
namespace NRadEngine {
template <class T0, class T1> inline unsigned short CTcpBroadcaster::Listen(T0 *inst, void (T0::*fn)(const STcpMsg<T1> &), unsigned int flags) {
    return Listen(T1::TypeId(), CDelegateProxy<void, STcpPeer, const void *, unsigned __int64>(inst, fn, &CTcpBroadcaster::ListenProxy<T0, T1>), flags);
}
}

#include "engine/libs/broadcast/tcpbroadcastertypes.h"
namespace NRadEngine {
class CNSLobby;
struct SNSLobbyPlayerSessionsSuccessv3;
struct SNSLobbyPlayerSessionsFailurev3;
template <> void CTcpBroadcaster::ListenProxy<CNSLobby, SNSLobbyPlayerSessionsSuccessv3>(void *, const void *, STcpPeer, const void *, unsigned __int64);
template <> void CTcpBroadcaster::ListenProxy<CNSLobby, SNSLobbyPlayerSessionsFailurev3>(void *, const void *, STcpPeer, const void *, unsigned __int64);
template <class T, class Msg>
void CTcpBroadcaster::ListenProxy(void *inst, const void *fn, STcpPeer peer, const void *msg, unsigned __int64 msgsize)
{
    if (msgsize >= sizeof(Msg)) {
        const char *extra = msgsize > sizeof(Msg) ? static_cast<const char *>(msg) + sizeof(Msg) : 0;
        STcpMsg<Msg> m = { peer, *static_cast<const Msg *>(msg), extra, msgsize - sizeof(Msg) };
        (static_cast<T *>(inst)->**static_cast<void (T::*const *)(const STcpMsg<Msg> &)>(fn))(m);
    }
}
}
