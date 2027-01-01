#include "containers/cfixedstring.h"
#include "os/network/csysnet.h"

namespace NRadEngine {

const CSysNet::SAddress CSysNet::SAddress::kInvalid(CSysNet::SAddress::eInvalid);
const CSysNet::SAddress CSysNet::SAddress::kUnknown(CSysNet::SAddress::eUnknown);

CFixedStringT<24> CSysNet::HostNamePort(CFixedStringT<16> hostname, TPort port) {
    CFixedStringT<24> hostport;
    hostport.SPrintF("[%s:%d]", hostname.data, (unsigned short)port);
    return hostport;
}

CFixedStringT<24> CSysNet::HostNamePort(const SAddress &addr) {
    return HostNamePort(GetIpv4String(addr), addr.Port());
}

const char *CSysNet::TranslateConnState(ENetConnState connstate) {
    switch (connstate) {
    case eOkay:
        return "okay";
    case eClosed:
        return "closed";
    case eBufferFull:
        return "buffer full";
    case eNetUnreach:
        return "network unreachable";
    case eNetReset:
        return "network reset";
    case eConnReset:
        return "reset by host";
    case eBadAddress:
        return "bad address";
    case eConnAborted:
        return "internal abort";
    case eHostDown:
        return "host is down";
    case eHostUnreach:
        return "no route to host";
    case eTimedOut:
        return "timed out";
    case eIpReleased:
        return "ip address was released";
    default:
        return "invalid state";
    }
}

}
