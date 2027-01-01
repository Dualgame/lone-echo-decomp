#include "os/network/csysnet.h"
#include "os/network/csystcpip.h"

namespace NRadEngine {

int CSysTcpIp::Connect(unsigned __int64 socket, const char *hostname, unsigned short port) {
    return Connect(socket, Lookup(hostname, port));
}

}
