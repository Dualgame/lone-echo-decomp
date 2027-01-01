#include "broadcast/creplicatedvariables.h"
#include "essentials/csymbol64.h"
#include <string.h>
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/containers/csimplekeytable.h"

namespace NRadEngine {
struct SBinaryWriter {
public:
    static unsigned int IsNull();
    template <class T> static void Write(char *&, T);
};
}
static_assert(sizeof(::NRadEngine::SBinaryWriter) == 1, "sizeof NRadEngine::SBinaryWriter");
namespace NRadEngine {
struct SNullWriter {
public:
    static unsigned int IsNull();
    template <class T> static void Write(char *&, T);
};
}
static_assert(sizeof(::NRadEngine::SNullWriter) == 1, "sizeof NRadEngine::SNullWriter");

namespace NRadEngine {
template <class T> inline void SBinaryWriter::Write(char *&iter, T value)
{
    *reinterpret_cast<T *>(iter) = value;
    iter += sizeof(T);
}
}

namespace NRadEngine {
template <class T> inline void SNullWriter::Write(char *&iter, T) { iter += sizeof(T); }
}

namespace NRadEngine {
template <class W, class T> static void Write(char *&iter, T value) { W::Write(iter, value); }
}
namespace NRadEngine {
template <class W> static void WriteCount(char *&iter, unsigned int count) { Write<W>(iter, count); }
}

namespace NRadEngine {
template <class W>
static void WriteModifiedValue(char *&iter, CSymbol64 id, const CReplicatedVariables::SValue &value)
{
    Write<W>(iter, (unsigned __int64)(__int64)id);
    Write<W>(iter, value.value);
}
}

namespace NRadEngine {
template <class T> static void Read(const char *&iter, T &value)
{
    memcpy(&value, iter, sizeof(T));
    iter += sizeof(T);
}
}
namespace NRadEngine {
static void ReadCount(const char *&iter, unsigned int &count) { Read(iter, count); }
}

namespace NRadEngine {
static void ReadModifiedValue(const char *&iter, CSymbol64 &id, unsigned __int64 &value)
{
    unsigned __int64 idvalue;
    Read(iter, idvalue);
    Read(iter, value);
    id = CSymbol64((__int64)idvalue);
}
}

namespace NRadEngine {
static unsigned int ShouldUpdateModifiedVar(const CReplicatedVariables::SValue &value)
{
    const unsigned int shouldupdate = (value.state.True(1) || value.state.True(2)) && value.timesinceupdated >= value.updatefrequency;
    return shouldupdate;
}
}

namespace NRadEngine {
inline void CReplicatedVariables::SetClientFrame(unsigned int clientid, unsigned int f)
{
    unsigned __int64 idx = ClientBitNumber(clientid);
    if (idx == (unsigned __int64)-1)
        return;
    frame[idx] = f;
}
}

namespace NRadEngine {
inline unsigned int SBinaryWriter::IsNull() { return 0; }
inline unsigned int SNullWriter::IsNull() { return 1; }
template <class W> static void WriteCount(char *&iter, unsigned short count) { Write<W>(iter, count); }
template <class W>
static unsigned __int64 WritePacketToStream(CMap<CSymbol64, CReplicatedVariables::SValue> &values, void *buffer, unsigned __int64 maxsz, unsigned int modifiedonly, unsigned int serverframe)
{
    char *iter = static_cast<char *>(buffer);
    values.Prepare();
    unsigned short modifiedcnt = 0;
    for (unsigned __int64 i = 0; i < values.Used(); ++i) {
        const CReplicatedVariables::SValue &value = values.GetValue(i);
        if (ShouldUpdateModifiedVar(value) || !modifiedonly)
            ++modifiedcnt;
    }
    if (modifiedcnt == 0)
        return 0;
    WriteCount<W>(iter, serverframe);
    WriteCount<W>(iter, modifiedcnt);
    for (unsigned __int64 idx = 0, used = values.Used(); idx < used; ++idx) {
        CSimpleKey<CReplicatedVariables::SValue, CSymbol64> *key = values.GetKey(idx);
        CReplicatedVariables::SValue &value = key->Value();
        const CSymbol64 id = key->ID();
        if (ShouldUpdateModifiedVar(value) || !modifiedonly) {
            WriteModifiedValue<W>(iter, id, value);
            if (!W::IsNull() && modifiedonly) {
                value.state.Clear(1);
                value.timesinceupdated = 0.0f;
            }
        }
    }
    return iter - static_cast<char *>(buffer);
}
inline void CReplicatedVariables::RecomputeMask()
{
    allackedmask = 0;
    for (unsigned __int64 i = 0; i < clients.Max(); ++i) {
        if (clients[i] != (unsigned int)-1)
            allackedmask |= 1 << i;
    }
}
inline unsigned __int64 CReplicatedVariables::ClientBitNumber(unsigned int clientid) const
{
    unsigned __int64 idx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < clients.Max(); ++i) {
        if (clients[i] == clientid) {
            idx = i;
            break;
        }
    }
    return idx;
}
void CReplicatedVariables::InitializeAsServer()
{
    repltype = eServer;
    for (unsigned __int64 i = 0; i < 32; ++i) {
        clients.Grow(0xffffffff);
        frame[i] = 0xfffffffe;
    }
    serverframe = 0xfffffffe;
}
void CReplicatedVariables::InitializeAsClient()
{
    repltype = eClient;
    clientframe = 0xfffffffe;
}
}

namespace NRadEngine {
void CReplicatedVariables::Reset()
{
    if (repltype == eServer) {
        clients.RemoveAll();
        InitializeAsServer();
    } else {
        InitializeAsClient();
    }
    allackedmask = 0;
    values.RemoveAll();
}
}

namespace NRadEngine {
void CReplicatedVariables::ConnectClient(unsigned int clientid)
{
    RAD_ASSERT(repltype == eServer);
    unsigned int added = 0;
    for (unsigned __int64 i = 0; i < clients.Max(); ++i) {
        if (clients[i] == (unsigned int)-1) {
            clients[i] = clientid;
            added = 1;
            break;
        }
    }
    RecomputeMask();
    for (unsigned __int64 i = 0, used = values.Used(); i < used; ++i) {
        SValue &v = values.GetValue(i);
        v.state.SetTo(2, 1, 0);
        v.ackedmask = 0;
    }
    RAD_ASSERT(added);
}
}

namespace NRadEngine {
void CReplicatedVariables::DisconnectClient(unsigned int client)
{
    unsigned int found = 0;
    for (unsigned __int64 i = 0; i < clients.Max(); i++)
    {
        if (clients[i] == client)
        {
            clients[i] = 0xffffffff;
            found = 1;
            break;
        }
    }
    if (found)
    {
        RecomputeMask();
        for (unsigned __int64 i = 0, n = values.Used(); i < n; i++)
        {
            SValue &value = values.GetEntry(i)->value;
            if (value.state.True(2) && (value.ackedmask & allackedmask) == allackedmask)
            {
                value.state.Clear(2);
                value.ackedmask = 0;
            }
        }
    }
}
}

namespace NRadEngine {
unsigned int CReplicatedVariables::ClientConnected(unsigned int clientid) const
{
    unsigned int connected = 0;
    for (unsigned __int64 i = 0; i < clients.Max(); ++i) {
        if (clients[i] == clientid) {
            connected = 1;
            break;
        }
    }
    return connected;
}
}

namespace NRadEngine {
void CReplicatedVariables::Update(float dt) {
    for (__int64 i = values.Used() - 1; i >= 0; --i) {
        SValue &value = values.GetValue(i);
        value.timesinceupdated += dt;
        if (value.lifetime > 0) {
            value.lifetime -= dt;
            if (value.lifetime < 0)
                values.RemoveKeyAt(values.GetKeyID(i), i);
        }
    }
    serverframe = (serverframe + 1) % 0xffffffff;
}
}
namespace NRadEngine {
unsigned __int64 CReplicatedVariables::ComputeDeltaPacketSize()
{
    return WritePacketToStream<SNullWriter>(values, 0, 0, 1, serverframe);
}
}
namespace NRadEngine {
void CReplicatedVariables::GenerateDeltaPacket(void *buffer, unsigned __int64 maxsz)
{
    WritePacketToStream<SBinaryWriter>(values, buffer, maxsz, 1, serverframe);
}
}

namespace NRadEngine {
static void ReadCount(const char *&iter, unsigned short &count) { Read(iter, count); }

unsigned int CReplicatedVariables::SerializeFromPacket(const void *buffer, unsigned __int64 sz)
{
    do { } while (0);
    if (sz == 0)
        return 0;
    const char *iter = static_cast<const char *>(buffer);
    unsigned int sframe;
    ReadCount(iter, sframe);
    if (CMath::ModLE(sframe, clientframe, 0xffffffffu))
        return 0;
    clientframe = sframe;
    unsigned short modifiedcount;
    ReadCount(iter, modifiedcount);
    for (unsigned short i = 0; i < modifiedcount; ++i) {
        CSymbol64 id(-1LL);
        unsigned __int64 modifiedvalue;
        ReadModifiedValue(iter, id, modifiedvalue);
        unsigned __int64 idx;
        if (values.FindKey(id, idx)) {
            values.GetValue(idx).value = modifiedvalue;
        } else {
            SValue v;
            v.value = modifiedvalue;
            values.AddKeyAtIndex(id, v, idx);
        }
    }
    do { } while (0);
    return 1;
}
}

namespace NRadEngine {
void CReplicatedVariables::AcknowledgePacket(unsigned int clientid, unsigned int ackedframe)
{
    RAD_ASSERT(repltype == eServer);
    unsigned __int64 idx = ClientBitNumber(clientid);
    if (idx == (unsigned __int64)-1)
        return;
    for (unsigned __int64 i = 0, used = values.Used(); i < used; ++i) {
        SValue &v = values.GetValue(i);
        if (CMath::ModGE(ackedframe, v.frame[idx], 0xffffffffu)) {
            v.ackedmask |= 1 << idx;
            if ((v.ackedmask & allackedmask) == allackedmask) {
                v.state.Clear(2, 0);
                v.ackedmask = 0;
            }
            SetClientFrame(clientid, ackedframe);
        }
    }
}
}

namespace NRadEngine {
void CReplicatedVariables::RemoveVariable(CSymbol64 var) {
    unsigned __int64 idx;
    if (values.FindKey(var, idx))
        values.RemoveKeyAt(var, idx);
}
}
