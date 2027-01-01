#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { enum ENetConnState : unsigned int; }
namespace NRadEngine {
enum ENetConnState : unsigned int { eOkay = 0, eClosed = 1, eBufferFull = 2, eNetUnreach = 3, eNetReset = 4, eConnReset = 5, eBadAddress = 6, eConnAborted = 7, eHostDown = 8, eHostUnreach = 9, eTimedOut = 10, eIpReleased = 11, eUnknownError = 12 };
}
namespace NRadEngine {
class CSysNet {
public:
    struct TPort;
    struct TIpv4Addr;
    struct SAddress;
    struct SXosIpv4SockAddr;
    static int Initialize();
    static void Shutdown();
    static unsigned int HasInternet();
    static unsigned __int64 OpenSocket(unsigned __int64);
    static unsigned int BindSocket(unsigned __int64, unsigned short &, unsigned __int64);
    static void CloseSocket(unsigned __int64);
    static unsigned int ValidAddress(const ::NRadEngine::CSysNet::SAddress &);
    static ::NRadEngine::CSysNet::SAddress Lookup(const char *, unsigned short);
    static ::NRadEngine::CSysNet::SAddress LocalHost(unsigned short);
    static ::NRadEngine::CFixedStringT<64> LocalHostName();
    static ::NRadEngine::CFixedStringT<256> LocalDomainName();
    static ::NRadEngine::CFixedStringT<256> LocalFQDN();
    static void HostNamePort(const ::NRadEngine::CSysNet::SAddress &, char *, unsigned __int64, unsigned int);
    static ::NRadEngine::CFixedStringT<24> HostNamePort(::NRadEngine::CFixedStringT<16>, ::NRadEngine::CSysNet::TPort);
    static ::NRadEngine::CFixedStringT<24> HostNamePort(const ::NRadEngine::CSysNet::SAddress &);
    static ::NRadEngine::CSysNet::TIpv4Addr LookupIpv4(const char *);
    static ::NRadEngine::CFixedStringT<16> GetIpv4String(const ::NRadEngine::CSysNet::SAddress &);
    static ::NRadEngine::CFixedStringT<16> GetIpv4String(::NRadEngine::CSysNet::TIpv4Addr);
    static int SendTo(unsigned __int64, const ::NRadEngine::CSysNet::SAddress &, const void *, unsigned __int64 &, ::NRadEngine::ENetConnState &);
    static int ReceiveFrom(unsigned __int64, ::NRadEngine::CSysNet::SAddress &, char *, unsigned __int64 &, ::NRadEngine::ENetConnState &);
    static unsigned short HToNS(unsigned short);
    static unsigned short NToHS(unsigned short);
    static unsigned int HToNL(unsigned int);
    static unsigned int NToHL(unsigned int);
    static unsigned int Ipv4(const char *);
    static const char * TranslateConnState(::NRadEngine::ENetConnState);
};
}
static_assert(sizeof(::NRadEngine::CSysNet) == 1, "sizeof NRadEngine::CSysNet");
struct NRadEngine::CSysNet::TIpv4Addr {
public:
    unsigned int netipaddr;
    TIpv4Addr();
    TIpv4Addr(const ::NRadEngine::CSysNet::TIpv4Addr &);
    TIpv4Addr(unsigned int);
    TIpv4Addr(const char *);
    ::NRadEngine::CSysNet::TIpv4Addr & operator=(const ::NRadEngine::CSysNet::TIpv4Addr &);
    operator unsigned int() const;
    unsigned int operator==(const ::NRadEngine::CSysNet::TIpv4Addr &) const;
    unsigned int operator!=(const ::NRadEngine::CSysNet::TIpv4Addr &) const;
};
static_assert(sizeof(::NRadEngine::CSysNet::TIpv4Addr) == 4, "sizeof NRadEngine::CSysNet::TIpv4Addr");
static_assert(offsetof(::NRadEngine::CSysNet::TIpv4Addr, netipaddr) == 0, "offsetof NRadEngine::CSysNet::TIpv4Addr::netipaddr");
struct NRadEngine::CSysNet::TPort {
public:
    unsigned short netport;
    TPort();
    TPort(const ::NRadEngine::CSysNet::TPort &);
    TPort(unsigned short);
    ::NRadEngine::CSysNet::TPort & operator=(const ::NRadEngine::CSysNet::TPort &);
    operator unsigned short() const;
    unsigned int operator==(const ::NRadEngine::CSysNet::TPort &) const;
    unsigned int operator!=(const ::NRadEngine::CSysNet::TPort &) const;
};
static_assert(sizeof(::NRadEngine::CSysNet::TPort) == 2, "sizeof NRadEngine::CSysNet::TPort");
static_assert(offsetof(::NRadEngine::CSysNet::TPort, netport) == 0, "offsetof NRadEngine::CSysNet::TPort::netport");
struct NRadEngine::CSysNet::SXosIpv4SockAddr {
public:
    ::NRadEngine::CSysNet::TIpv4Addr ipaddr;
    ::NRadEngine::CSysNet::TPort port;
    ::NRadEngine::SPad<2> pad;
    SXosIpv4SockAddr();
    SXosIpv4SockAddr(unsigned int, unsigned short);
    SXosIpv4SockAddr(::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort);
    SXosIpv4SockAddr(const ::NRadEngine::CSysNet::SXosIpv4SockAddr &);
    SXosIpv4SockAddr(const ::NRadEngine::CSysNet::SAddress &);
    ::NRadEngine::CSysNet::SXosIpv4SockAddr & operator=(const ::NRadEngine::CSysNet::SXosIpv4SockAddr &);
    operator ::NRadEngine::CSysNet::SAddress();
    unsigned int operator==(const ::NRadEngine::CSysNet::SXosIpv4SockAddr &) const;
    unsigned int operator!=(const ::NRadEngine::CSysNet::SXosIpv4SockAddr &) const;
    ::NRadEngine::CSysNet::TIpv4Addr Ipv4Addr() const;
    ::NRadEngine::CSysNet::TPort Port() const;
};
static_assert(sizeof(::NRadEngine::CSysNet::SXosIpv4SockAddr) == 8, "sizeof NRadEngine::CSysNet::SXosIpv4SockAddr");
static_assert(offsetof(::NRadEngine::CSysNet::SXosIpv4SockAddr, ipaddr) == 0, "offsetof NRadEngine::CSysNet::SXosIpv4SockAddr::ipaddr");
static_assert(offsetof(::NRadEngine::CSysNet::SXosIpv4SockAddr, port) == 4, "offsetof NRadEngine::CSysNet::SXosIpv4SockAddr::port");
static_assert(offsetof(::NRadEngine::CSysNet::SXosIpv4SockAddr, pad) == 6, "offsetof NRadEngine::CSysNet::SXosIpv4SockAddr::pad");
struct NRadEngine::CSysNet::SAddress {
    unsigned __int64 raw[16];
    enum EAddrTag : int { eInvalid = 0, eUnknown = 1 };
    static const ::NRadEngine::CSysNet::SAddress kInvalid;
    static const ::NRadEngine::CSysNet::SAddress kUnknown;
    SAddress(::NRadEngine::CSysNet::SAddress::EAddrTag);
    SAddress(unsigned int, unsigned short);
    SAddress(::NRadEngine::CSysNet::TIpv4Addr, ::NRadEngine::CSysNet::TPort);
    SAddress(const ::NRadEngine::CSysNet::SAddress &);
    SAddress(const ::NRadEngine::CSysNet::SXosIpv4SockAddr &);
    ::NRadEngine::CSysNet::SAddress & operator=(const ::NRadEngine::CSysNet::SAddress &);
    operator ::NRadEngine::CSysNet::SXosIpv4SockAddr();
    unsigned int operator==(const ::NRadEngine::CSysNet::SAddress &) const;
    unsigned int operator!=(const ::NRadEngine::CSysNet::SAddress &) const;
    ::NRadEngine::CSysNet::TIpv4Addr Ipv4Addr() const;
    ::NRadEngine::CSysNet::TPort Port() const;
};
static_assert(sizeof(::NRadEngine::CSysNet::SAddress) == 128, "sizeof NRadEngine::CSysNet::SAddress");
static_assert(offsetof(::NRadEngine::CSysNet::SAddress, raw) == 0, "offsetof NRadEngine::CSysNet::SAddress::raw");

#include "engine/libs/essentials/cmemory.h"
inline NRadEngine::CSysNet::TIpv4Addr::TIpv4Addr(const TIpv4Addr &rhs) : netipaddr(rhs.netipaddr) {}
inline NRadEngine::CSysNet::TIpv4Addr &NRadEngine::CSysNet::TIpv4Addr::operator=(const TIpv4Addr &rhs) { netipaddr = rhs.netipaddr; return *this; }
inline NRadEngine::CSysNet::TPort::TPort(const TPort &rhs) : netport(rhs.netport) {}
inline NRadEngine::CSysNet::TPort &NRadEngine::CSysNet::TPort::operator=(const TPort &rhs) { netport = rhs.netport; return *this; }
inline NRadEngine::CSysNet::SXosIpv4SockAddr::SXosIpv4SockAddr(TIpv4Addr i, TPort p) : ipaddr(i), port(p) {}
inline NRadEngine::CSysNet::SXosIpv4SockAddr &NRadEngine::CSysNet::SXosIpv4SockAddr::operator=(const SXosIpv4SockAddr &rhs) {
    ipaddr = rhs.ipaddr;
    port = rhs.port;
    return *this;
}
inline NRadEngine::CSysNet::SAddress::SAddress(const SAddress &rhs) { CMemory::Copy(raw, rhs.raw, sizeof(raw)); }
inline NRadEngine::CSysNet::SAddress &NRadEngine::CSysNet::SAddress::operator=(const SAddress &rhs) {
    CMemory::Copy(this, &rhs, sizeof(*this));
    return *this;
}
inline NRadEngine::CSysNet::SAddress::operator NRadEngine::CSysNet::SXosIpv4SockAddr() { return SXosIpv4SockAddr(Ipv4Addr(), Port()); }
inline unsigned int NRadEngine::CSysNet::SAddress::operator==(const SAddress &rhs) const { return CMemory::Compare(this, &rhs, sizeof(*this)) == 0; }
inline NRadEngine::CSysNet::SXosIpv4SockAddr::SXosIpv4SockAddr(const SAddress &a) : SXosIpv4SockAddr(a.Ipv4Addr(), a.Port()) {}

inline NRadEngine::CSysNet::TIpv4Addr::TIpv4Addr() : netipaddr(0) {}
inline NRadEngine::CSysNet::TPort::TPort() : netport(0) {}
inline NRadEngine::CSysNet::SXosIpv4SockAddr::SXosIpv4SockAddr() {}

inline unsigned int NRadEngine::CSysNet::TIpv4Addr::operator==(const TIpv4Addr &rhs) const { return netipaddr == rhs.netipaddr; }
inline unsigned int NRadEngine::CSysNet::TIpv4Addr::operator!=(const TIpv4Addr &rhs) const { return netipaddr != rhs.netipaddr; }
inline unsigned int NRadEngine::CSysNet::TPort::operator==(const TPort &rhs) const { return netport == rhs.netport; }
inline NRadEngine::CSysNet::SAddress::SAddress(TIpv4Addr ipaddr, TPort port) : SAddress(SXosIpv4SockAddr(ipaddr, port)) {}
inline unsigned int NRadEngine::CSysNet::SAddress::operator!=(const SAddress &rhs) const { return CMemory::Compare(raw, rhs.raw, sizeof(raw)) != 0; }
inline NRadEngine::CSysNet::SAddress::SAddress(EAddrTag tag) { CMemory::Fill(raw, tag == eInvalid ? 0 : 0xff, sizeof(raw)); }
inline NRadEngine::CSysNet::TPort::operator unsigned short() const { return HToNS(netport); }

inline NRadEngine::CSysNet::TIpv4Addr NRadEngine::CSysNet::SXosIpv4SockAddr::Ipv4Addr() const { return ipaddr; }
inline NRadEngine::CSysNet::TPort NRadEngine::CSysNet::SXosIpv4SockAddr::Port() const { return port; }

inline NRadEngine::CSysNet::TIpv4Addr::TIpv4Addr(const char *addr) : netipaddr(CSysNet::Ipv4(addr)) {}
inline NRadEngine::CSysNet::TPort::TPort(unsigned short port) : netport(CSysNet::NToHS(port)) {}
