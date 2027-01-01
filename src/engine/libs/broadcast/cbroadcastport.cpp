#include "broadcast/cbroadcastport.h"
#include "broadcast/cbroadcaster.h"
#include "essentials/cmemory.h"
#include "os/network/csysnet.h"
#include "essentials/cmemorycontext.h"
#include "os/csystime.h"
#include "numerics/crandom.h"
#include "threading/cthreaddata.h"
#include "error/errormacros.h"
#include "engine/libs/crypt/crypt.h"
#include <limits>

namespace NRadEngine {
unsigned int CBroadcastPort::RecoverSocket()
{
    if (socket != (unsigned __int64)-1) {
        return 1;
    }
    if (port == 0xffff) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "No port configured to recover"); } while (0);
        return 0;
    }
    unsigned short uport = (unsigned short)port;
    socket = CSysNet::OpenSocket(sendbufsize);
    if (socket == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "OpenSocket() failed"); } while (0);
        return 0;
    }
    if (!CSysNet::BindSocket(socket, uport, recvbufsize)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "BindSocket() failed"); } while (0);
        return 0;
    }
    if (port != uport) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Recover got wrong port (%llu, expected %llu)", (unsigned __int64)uport, (unsigned __int64)port); } while (0);
        CloseSocket();
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
void CBroadcastPort::CloseSocket()
{
    if (socket != (unsigned __int64)-1) {
        CSysNet::CloseSocket(socket);
        socket = (unsigned __int64)-1;
    }
}
}

namespace NRadEngine {
unsigned int CBroadcastPort::ResetSocket()
{
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Resetting socket..."); } while (0);
    if (socket != (unsigned __int64)-1) {
        CSysNet::CloseSocket(socket);
        socket = (unsigned __int64)-1;
    }
    if (!RecoverSocket()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failed to reset socket"); } while (0);
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
CBroadcastPort::CBroadcastPort()
    : port(0xffff)
    , read(0)
    , write(0)
    , socket((unsigned __int64)-1)
    , timestamp(CSysTime::GetTick())
    , senddelay(0)
    , recvdelay(0)
    , sendloss(0.0f)
    , recvloss(0.0f)
    , inbox(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , outbox(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
{
}
}

namespace NRadEngine {
CBroadcastPort::~CBroadcastPort()
{
    if (socket != (unsigned __int64)-1) {
        CSysNet::CloseSocket(socket);
        socket = (unsigned __int64)-1;
    }
    port = 0xffff;
    inbox.RemoveAll();
    outbox.RemoveAll();
}
}

namespace NRadEngine {
unsigned int CBroadcastPort::Initialize(unsigned short firstport, unsigned __int64 retries, unsigned __int64 sendbufsize, unsigned __int64 recvbufsize)
{
    if (firstport == 0xffff)
        return 0;
    if (socket != (unsigned __int64)-1) {
        CSysNet::CloseSocket(socket);
        socket = (unsigned __int64)-1;
    }
    port = 0xffff;
    inbox.RemoveAll();
    outbox.RemoveAll();
    this->sendbufsize = sendbufsize;
    this->recvbufsize = recvbufsize;
    socket = CSysNet::OpenSocket(sendbufsize);
    if (socket == (unsigned __int64)-1)
        return 0;
    while (!CSysNet::BindSocket(socket, firstport, recvbufsize)) {
        if (firstport)
            firstport++;
        if (!retries) {
            if (socket != (unsigned __int64)-1) {
                CSysNet::CloseSocket(socket);
                socket = (unsigned __int64)-1;
            }
            port = 0xffff;
            inbox.RemoveAll();
            outbox.RemoveAll();
            return 0;
        }
        retries--;
    }
    port = firstport;
    return 1;
}
}

namespace NRadEngine {
unsigned __int64 CBroadcastPort::Send(const CSysNet::SAddress &addr, const void *data, unsigned __int64 size)
{
    if (!RecoverSocket())
        return 0;

    if (sendloss != 0.0f && CThreadData<CRandom, 0>()->real_() < sendloss)
        return 0;

    ENetConnState connstate;
    if (senddelay == 0) {
        if (OutputError(CSysNet::SendTo(socket, addr, data, size, connstate), NWriteLog::eError)) {
            if (!ResetSocket() || OutputError(CSysNet::SendTo(socket, addr, data, size, connstate), NWriteLog::eError)) {
                CloseSocket();
                return 0;
            }
        }
        if (connstate != eOkay) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Broadcast Port: lost connection (%s) sending to peer %s", CSysNet::TranslateConnState(connstate), CSysNet::HostNamePort(addr).Ascii()); } while (0);
            SHeader *disheader = (SHeader *)(inbox.GetString() + inbox.Used());
            inbox.Grow((const char *)0, sizeof(SHeader));
            disheader->size = 0;
            disheader->timestamp = CSysTime::GetTick();
            CMemory::Copy(&disheader->addr, &addr, sizeof(addr));
        }
    } else {
        unsigned __int64 begin = outbox.Used();
        outbox.Grow((const char *)0, size + sizeof(SHeader));
        SHeader *disheader = (SHeader *)(outbox.GetString() + begin);
        CMemory::Copy(disheader + 1, data, size);
        disheader->size = size;
        disheader->timestamp = CSysTime::GetTick();
        CMemory::Copy(&disheader->addr, &addr, sizeof(addr));
    }
    return size;
}
}

namespace NRadEngine {
unsigned int CBroadcastPort::Receive(CSysNet::SAddress &addr, char *&data, unsigned __int64 &size)
{
    char initaddr[sizeof(CSysNet::SAddress)];
    CMemory::Fill(initaddr, 0, sizeof(initaddr));
    CMemory::Copy(&addr, initaddr, sizeof(addr));

    data = 0;
    size = 0;

    if (inbox.Used() == read)
        return 0;

    unsigned __int64 tick = CSysTime::GetTick();
    char *buf = inbox.GetString() + read;
    SHeader *header = (SHeader *)buf;

    if (header->size == 0) {
        data = 0;
        CMemory::Copy(&addr, &header->addr, sizeof(addr));
        size = 0;
        read = (read + sizeof(SHeader)) & 0xffffff;
        return 1;
    }

    if (header->timestamp <= tick && header->timestamp + recvdelay > tick)
        return 0;

    data = (char *)(header + 1);
    CMemory::Copy(&addr, &header->addr, sizeof(addr));
    size = header->size;
    read = (read + size + sizeof(SHeader)) & 0xffffff;
    return 1;
}
}

namespace NRadEngine {
static void DefragmentTable(unsigned __int64 consumed, CTable<char> &table)
{
    char *buf = table.GetString();
    unsigned __int64 newsize = table.iused - consumed;
    if (newsize)
        CMemory::Move(buf, buf + consumed, newsize);
    table.SetUsed(newsize, 0);
}

void CBroadcastPort::Defragment()
{
    if (read > 0x1000) {
        DefragmentTable(read, inbox);
        read = 0;
    }
    if (write > 0x1000) {
        DefragmentTable(write, outbox);
        write = 0;
    }
}
}

namespace NRadEngine {
extern const float kBroadcasterMaxUpdateTime;
extern const unsigned __int64 kBroadcasterMTU;

void CBroadcastPort::Update(float maxtime)
{
    if (maxtime == std::numeric_limits<float>::infinity())
        maxtime = kBroadcasterMaxUpdateTime;

    const unsigned __int64 tps = CSysTime::GetTicksPerSecond();
    const unsigned __int64 start = CSysTime::GetTick();
    unsigned __int64 tick = start;
    const unsigned __int64 timeout = start + (unsigned __int64)(maxtime * (float)tps);

    while (write != outbox.Used()) {
        if (!RecoverSocket())
            return;

        char *buf = outbox.GetString() + write;
        SHeader *header = (SHeader *)buf;
        if (header->timestamp <= tick && header->timestamp + senddelay > tick)
            break;

        ENetConnState connstate;
        if (OutputError(CSysNet::SendTo(socket, header->addr, header + 1, header->size, connstate), NWriteLog::eError) &&
            (!ResetSocket() || OutputError(CSysNet::SendTo(socket, header->addr, header + 1, header->size, connstate), NWriteLog::eError))) {
            CloseSocket();
            return;
        } else if (connstate == eBufferFull) {
            break;
        } else if (connstate != eOkay) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Broadcast Port: lost connection (%s) sending to peer %s", CSysNet::TranslateConnState(connstate), CSysNet::HostNamePort(header->addr).Ascii()); } while (0);
            SHeader *disheader = (SHeader *)(inbox.GetString() + inbox.Used());
            inbox.Grow((const char *)0, sizeof(SHeader));
            disheader->addr = header->addr;
            disheader->timestamp = CSysTime::GetTick();
            disheader->size = 0;
        }

        const unsigned __int64 nextwrite = write + sizeof(SHeader) + header->size;
        if (nextwrite >= 0x1000) {
            DefragmentTable(nextwrite, outbox);
            write = 0;
        } else {
            write = nextwrite;
        }

        tick = CSysTime::GetTick();
        if (maxtime != 0.0f && (tick < start || tick >= timeout))
            break;
    }

    unsigned __int64 nextmsg = inbox.Used();
    for (;;) {
        const unsigned __int64 reqsize = nextmsg + (kBroadcasterMTU + sizeof(SHeader));
        const unsigned __int64 used = inbox.Used();
        if (used < reqsize)
            inbox.Grow((const char *)0, reqsize - used);

        SHeader *header = (SHeader *)(inbox.GetString() + nextmsg);
        char *data = (char *)(header + 1);
        header->size = kBroadcasterMTU;

        ENetConnState connstate;
        if (OutputError(CSysNet::ReceiveFrom(socket, header->addr, data, header->size, connstate), NWriteLog::eError)) {
            inbox.SetUsed(nextmsg);
            CSysNet::CloseSocket(socket);
            socket = (unsigned __int64)-1;
            return;
        }

        if (connstate != eOkay) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Broadcast Port: lost connection (%s) receiving from peer %s", CSysNet::TranslateConnState(connstate), CSysNet::HostNamePort(header->addr).Ascii()); } while (0);
            header->size = 0;
        } else if (header->size == 0) {
            break;
        } else if (0.0f != recvloss && CThreadData<CRandom, 0>()->real_() < recvloss) {
            continue;
        }

        header->timestamp = CSysTime::GetTick();
        nextmsg += sizeof(SHeader) + header->size;
        if (maxtime != 0.0f && (header->timestamp < start || header->timestamp >= timeout))
            break;
    }
    inbox.SetUsed(nextmsg);
}
}

namespace NRadEngine {
unsigned short CBroadcastPort::Port() const { return port; }
}
