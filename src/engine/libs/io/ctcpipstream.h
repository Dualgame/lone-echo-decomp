#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CTcpIpAddress; }
namespace NRadEngine { class CTcpIpStream; }
namespace NRadEngine {
class CTcpIpAddress {
public:
    ::NRadEngine::CFixedStringT<64> ipaddress;
    unsigned short port;
    ::NRadEngine::SPad<2> padding;
    CTcpIpAddress();
    CTcpIpAddress(const ::NRadEngine::CFixedStringT<64> &, unsigned short);
    ~CTcpIpAddress();
    unsigned int operator==(const ::NRadEngine::CTcpIpAddress &) const;
    ::NRadEngine::CFixedStringT<64> & IpAddress();
    const ::NRadEngine::CFixedStringT<64> & IpAddress() const;
    unsigned short Port() const;
    unsigned int Valid() const;
    void SetIpAddress(const ::NRadEngine::CFixedStringT<64> &);
    void SetPort(unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CTcpIpAddress) == 68, "sizeof NRadEngine::CTcpIpAddress");
static_assert(offsetof(::NRadEngine::CTcpIpAddress, ipaddress) == 0, "offsetof NRadEngine::CTcpIpAddress::ipaddress");
static_assert(offsetof(::NRadEngine::CTcpIpAddress, port) == 64, "offsetof NRadEngine::CTcpIpAddress::port");
static_assert(offsetof(::NRadEngine::CTcpIpAddress, padding) == 66, "offsetof NRadEngine::CTcpIpAddress::padding");
namespace NRadEngine {
class CTcpIpStream : public ::NRadEngine::CStream {
public:
    unsigned __int64 socket;
    unsigned __int64 timeoutms;
    ::NRadEngine::CTcpIpAddress address;
    ::NRadEngine::SPad<4> padding;
protected:
    CTcpIpStream(const ::NRadEngine::CTcpIpStream &);
public:
    CTcpIpStream();
    CTcpIpStream(unsigned __int64);
protected:
    void operator=(const ::NRadEngine::CTcpIpStream &);
public:
    virtual ~CTcpIpStream();
    unsigned __int64 TimeOut();
    unsigned int Connected();
    void SetTimeout(unsigned __int64);
    virtual int Connect(const ::NRadEngine::CTcpIpAddress &, __int64);
    virtual int Reconnect();
    virtual int Listen(short, unsigned int, int);
    virtual int Accept(::NRadEngine::CTcpIpStream &);
    virtual int Accept(unsigned __int64 &);
    virtual int Close();
    virtual int Flush() const;
    const ::NRadEngine::CTcpIpAddress & IpAddress() const;
    virtual ::NRadEngine::CFixedStringT<64> Address() const;
    virtual unsigned short Port() const;
    virtual unsigned __int64 GetSize() const;
    virtual int SetSize(unsigned __int64);
    virtual unsigned __int64 GetPos() const;
    virtual int SetPos(::NRadEngine::CStream::EPosMode, __int64);
    virtual int Read(unsigned __int64 *, char *, unsigned int);
    virtual int Read(unsigned __int64, char *, unsigned int);
    int ReadOnce(unsigned __int64 *, char *);
    virtual int Write(unsigned __int64, const char *);
};
}
static_assert(sizeof(::NRadEngine::CTcpIpStream) == 104, "sizeof NRadEngine::CTcpIpStream");
static_assert(offsetof(::NRadEngine::CTcpIpStream, socket) == 16, "offsetof NRadEngine::CTcpIpStream::socket");
static_assert(offsetof(::NRadEngine::CTcpIpStream, timeoutms) == 24, "offsetof NRadEngine::CTcpIpStream::timeoutms");
static_assert(offsetof(::NRadEngine::CTcpIpStream, address) == 32, "offsetof NRadEngine::CTcpIpStream::address");
static_assert(offsetof(::NRadEngine::CTcpIpStream, padding) == 100, "offsetof NRadEngine::CTcpIpStream::padding");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CTcpIpAddress::CTcpIpAddress() : port(0xffff) {}

inline unsigned short NRadEngine::CTcpIpAddress::Port() const { return port; }
inline void NRadEngine::CTcpIpAddress::SetIpAddress(const ::NRadEngine::CFixedStringT<64> &a0) { ipaddress = a0; }
inline void NRadEngine::CTcpIpAddress::SetPort(unsigned short a0) { port = a0; }
inline void NRadEngine::CTcpIpStream::SetTimeout(unsigned __int64 a0) { timeoutms = a0; }
