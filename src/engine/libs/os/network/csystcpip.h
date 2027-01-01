#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/os/network/csysnet.h"
namespace NRadEngine { enum ENetConnState : unsigned int; }
namespace NRadEngine {
class CSysTcpIp {
public:
    static const int kDefaultTimeoutMs;
    static const unsigned short kDevkitPort;
    static unsigned short ComputeUniquePort(const char *);
    static ::NRadEngine::CSysNet::SAddress Lookup(const char *, unsigned short);
    static int CreateSocket(unsigned __int64 &);
    static int CloseSocket(unsigned __int64 &);
    static int BindSocket(unsigned __int64, unsigned short &);
    static void SetNonBlocking(unsigned __int64, unsigned int);
    static void SetNoDelay(unsigned __int64, unsigned int);
    static void SetSendBufferSize(unsigned __int64, unsigned __int64);
    static void SetReceiveBufferSize(unsigned __int64, unsigned __int64);
    static void SetSendTimeout(unsigned __int64, unsigned int);
    static void SetReceiveTimeout(unsigned __int64, unsigned int);
    static int SetSocketToListen(unsigned __int64, unsigned short, unsigned int);
    static int Accept(unsigned __int64 &, unsigned __int64);
    static int Connect(unsigned __int64, const ::NRadEngine::CSysNet::SAddress &);
    static int Connect(unsigned __int64, const char *, unsigned short);
    static int WaitWritable(unsigned __int64, unsigned int, unsigned int &);
    static int WaitReadable(unsigned __int64, unsigned int, unsigned int &);
    static int Send(unsigned __int64, const char *, unsigned __int64 &, ::NRadEngine::ENetConnState &);
    static int Receive(unsigned __int64, char *, unsigned __int64 &, ::NRadEngine::ENetConnState &);
    static int Peek(unsigned __int64, char *, unsigned __int64 &);
    static int Peek(unsigned __int64, unsigned __int64 &);
    static ::NRadEngine::CSysNet::SAddress PeerAddress(unsigned __int64);
    static unsigned short PortNumber(unsigned __int64);
    static ::NRadEngine::CFixedStringT<16> Address(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CSysTcpIp) == 1, "sizeof NRadEngine::CSysTcpIp");
