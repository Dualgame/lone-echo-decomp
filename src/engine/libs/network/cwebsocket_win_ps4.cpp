#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/network/ctlscodec.h"
#include "engine/libs/network/curicontainer.h"
#include "engine/libs/network/cwebsocketcodec.h"
#include <stddef.h>
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine {
struct SWebSocketData {
public:
    unsigned __int64 socket;
    ::NRadEngine::CWebSocketCodec wscodec;
    ::NRadEngine::CTlsCodec tlscodec;
    unsigned int connected;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CUriContainer uri;
    ::NRadEngine::CTable<unsigned char> sendbuf;
    ::NRadEngine::CTable<unsigned char> recvbuf;
protected:
    int TcpSend(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int WebSocketSend(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int WebSocketRecv(const ::NRadEngine::CArrayView<unsigned char,0> &);
public:
    SWebSocketData();
    ~SWebSocketData();
    int Connect(const ::NRadEngine::CUriContainer &);
    int Send(const char *, unsigned __int64);
    int Receive(char *, unsigned __int64 &);
    int Ping();
    int Update();
    unsigned int Connected() const;
};
}
static_assert(sizeof(::NRadEngine::SWebSocketData) == 1592, "sizeof NRadEngine::SWebSocketData");
static_assert(offsetof(::NRadEngine::SWebSocketData, socket) == 0, "offsetof NRadEngine::SWebSocketData::socket");
static_assert(offsetof(::NRadEngine::SWebSocketData, wscodec) == 8, "offsetof NRadEngine::SWebSocketData::wscodec");
static_assert(offsetof(::NRadEngine::SWebSocketData, tlscodec) == 624, "offsetof NRadEngine::SWebSocketData::tlscodec");
static_assert(offsetof(::NRadEngine::SWebSocketData, connected) == 1184, "offsetof NRadEngine::SWebSocketData::connected");
static_assert(offsetof(::NRadEngine::SWebSocketData, pad) == 1188, "offsetof NRadEngine::SWebSocketData::pad");
static_assert(offsetof(::NRadEngine::SWebSocketData, uri) == 1192, "offsetof NRadEngine::SWebSocketData::uri");
static_assert(offsetof(::NRadEngine::SWebSocketData, sendbuf) == 1480, "offsetof NRadEngine::SWebSocketData::sendbuf");
static_assert(offsetof(::NRadEngine::SWebSocketData, recvbuf) == 1536, "offsetof NRadEngine::SWebSocketData::recvbuf");

#include "containers/carrayview.h"
#include "containers/cdelegate.h"
#include "os/network/csystcpip.h"
#include "essentials/cmemory.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/os/network/csysnet.h"
#include "engine/libs/network/cwebsocket.h"

namespace NRadEngine {
int SWebSocketData::TcpSend(const CArrayView<unsigned char const, 0> &data)
{
    sendbuf.Reserve(data.count);
    CMemory::Copy(&sendbuf[sendbuf.Used()], data.entries, data.count);
    sendbuf.iused += data.count;
    return 0;
}
}

namespace NRadEngine {
int SWebSocketData::WebSocketSend(const CArrayView<unsigned char const, 0> &data)
{
    if (uri.Scheme() == SUriScheme::eWss)
        return tlscodec.Send(data);
    return TcpSend(data);
}
}

namespace NRadEngine {
int SWebSocketData::WebSocketRecv(const CArrayView<unsigned char, 0> &data)
{
    recvbuf.Reserve(data.count);
    CMemory::Copy(&recvbuf[recvbuf.Used()], data.entries, data.count);
    recvbuf.iused += data.count;
    return 0;
}
}

namespace NRadEngine {
SWebSocketData::SWebSocketData()
    : socket(0xffffffffffffffff)
    , wscodec({this, &SWebSocketData::WebSocketSend},
              {this, &SWebSocketData::WebSocketRecv})
    , tlscodec({this, &SWebSocketData::TcpSend},
               {&wscodec, &CWebSocketCodec::DecodeExternal})
    , connected(0)
    , sendbuf(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , recvbuf(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
{
}
}

namespace NRadEngine {
SWebSocketData::~SWebSocketData()
{
    OutputError(CSysTcpIp::CloseSocket(socket), NWriteLog::eError);
}
}

namespace NRadEngine {
int SWebSocketData::Connect(const CUriContainer &uri)
{
    this->uri = uri;
    RAD_CHECK(CSysTcpIp::CreateSocket(socket));
    CSysTcpIp::SetNoDelay(socket, 1);
    CSysTcpIp::SetNonBlocking(socket, 1);
    if (uri.Scheme() == 4)
        RAD_CHECK(tlscodec.InitializeClient());
    RAD_CHECK(wscodec.InitializeClient(uri));
    RAD_CHECK(CSysTcpIp::Connect(socket, uri.Host().Ascii(), uri.Port()));
    return 0;
}
}

namespace NRadEngine {
int SWebSocketData::Receive(char *buf, unsigned __int64 &sz) {
    if (recvbuf.Used() == 0) {
        sz = 0;
        return 0;
    }
    sz = CMath::Min(sz, recvbuf.Used());
    CMemory::Copy(buf, &recvbuf[0], sz);
    unsigned __int64 unrecvd = recvbuf.Used() - sz;
    if (unrecvd) {
        CMemory::Copy(&recvbuf[0], &recvbuf[sz], unrecvd);
        recvbuf.SetUsed(unrecvd);
    } else {
        recvbuf.RemoveAll();
    }
    return 0;
}
}

namespace NRadEngine {
int SWebSocketData::Update()
{
    CSuppressErrorBreakSelect suppress_(1);
    if (!connected) {
        RAD_CHECK(CSysTcpIp::WaitWritable(socket, 0, connected));
        if (connected) {
            if (tlscodec.Initialized()) {
                RAD_CHECK(tlscodec.StartClientHandshake());
            } else {
                RAD_CHECK(wscodec.StartClientHandshake());
            }
        }
        return 0;
    }
    if (sendbuf.Used() > 0) {
        unsigned __int64 sent = sendbuf.Used();
        ENetConnState connstate;
        RAD_CHECK(CSysTcpIp::Send(socket, sendbuf.GetString(), sent, connstate));
        if (connstate != 0)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cwebsocket_win_ps4.cpp", RAD_BUILD_LINE(197, 202), RAD_SYM("RAD:CODE ERROR"),
                "WebSocket lost connection (%s)", CSysNet::TranslateConnState(connstate));
        const unsigned __int64 remaining = sendbuf.Used() - sent;
        if (remaining > 0)
            CMemory::Copy(sendbuf.Get(), sendbuf.Get() + sent, remaining);
        else
            sendbuf.RemoveAll();
    }
    if (uri.Scheme() == 4) {
        for (;;) {
            unsigned __int64 size;
            ENetConnState connstate;
            char *buf = tlscodec.DecodeAlloc(size);
            RAD_CHECK(CSysTcpIp::Receive(socket, buf, size, connstate));
            RAD_CHECK(tlscodec.DecodeCommit(size));
            if (connstate != 0)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cwebsocket_win_ps4.cpp", RAD_BUILD_LINE(218, 223), RAD_SYM("RAD:CODE ERROR"),
                    "WebSocket lost connection (%s)", CSysNet::TranslateConnState(connstate));
            if (size == 0)
                break;
        }
    } else {
        for (;;) {
            unsigned __int64 size;
            ENetConnState connstate;
            char *buf = wscodec.DecodeAlloc(size);
            RAD_CHECK(CSysTcpIp::Receive(socket, buf, size, connstate));
            RAD_CHECK(wscodec.DecodeCommit(size));
            if (connstate != 0)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cwebsocket_win_ps4.cpp", RAD_BUILD_LINE(236, 241), RAD_SYM("RAD:CODE ERROR"),
                    "WebSocket lost connection (%s)", CSysNet::TranslateConnState(connstate));
            if (size == 0)
                break;
        }
    }
    return 0;
}
}

namespace NRadEngine {
CWebSocket::CWebSocket() : data(RAD_NEW_IN_(CMemoryContext::Current(), SWebSocketData)())
{
}
}

namespace NRadEngine {
CWebSocket::~CWebSocket()
{
    RAD_DELETE(data);
}
}

namespace NRadEngine {
int CWebSocket::Update()
{
    return data->Update();
}
int CWebSocket::Connect(const CUriContainer &server)
{
    return data->Connect(server);
}
int CWebSocket::Send(const char *buffer, unsigned __int64 size)
{
    return data->wscodec.Send(CArrayView<unsigned char const, 0>((const unsigned char *)buffer, size));
}
int CWebSocket::Receive(char *buffer, unsigned __int64 &size)
{
    return data->Receive(buffer, size);
}
int CWebSocket::Ping()
{
    return data->wscodec.Ping();
}
unsigned int CWebSocket::Connected() const
{
    return data->wscodec.connectionstate == CWebSocketCodec::eReady;
}
}
