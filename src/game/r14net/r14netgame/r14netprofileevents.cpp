#include "game/r14net/r14netgame/r14netprofileevents.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/netservice/nstypes.h"
#include <stddef.h>
#include "containers/cstackallocator.h"
#include "threading/cthreaddata.h"
namespace NRadEngine { namespace NRadGame { struct SR14NetLoadout; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetLoadoutBuffer {
public:
    char *buffer;
    unsigned __int64 size;
    SR14NetLoadoutBuffer(const ::NRadEngine::NRadGame::SR14NetLoadout &);
    ~SR14NetLoadoutBuffer();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLoadoutBuffer) == 16, "sizeof NRadEngine::NRadGame::SR14NetLoadoutBuffer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutBuffer, buffer) == 0, "offsetof NRadEngine::NRadGame::SR14NetLoadoutBuffer::buffer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLoadoutBuffer, size) == 8, "offsetof NRadEngine::NRadGame::SR14NetLoadoutBuffer::size");
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/containers/ctable.h"
#include "game/r14net/r14netcommon/sr14netrewards.h"
#include "engine/libs/essentials/safecast.h"
#include "game/r14net/r14netcommon/sr14netmatchstats.h"
#include "engine/libs/json/json.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/game/cgamestats.h"
namespace NRadEngine { namespace NRadGame {
void SR14NetTopAwardsMsg::Send(CR14NetGame &net, SPeer peer, const CTableXT<SR14NetPlayerTopAward> &awards) {
    count = static_cast<unsigned int>(awards.Used());
    unsigned __int64 size = count * sizeof(SR14NetPlayerTopAward);
    char *buffer = CThreadData<CStackAllocator, 0>::Instance()->DirectAlloc(size, 0);
    CSymbol64 *names = (CSymbol64 *)buffer;
    CSymbol64 *stats = names + count;
    __int64 *statvals = (__int64 *)(stats + count);
    unsigned __int64 *slots = (unsigned __int64 *)(statvals + count);
    SR14NetUserId *userids = (SR14NetUserId *)(slots + count);
    char *displaynames = (char *)((unsigned int *)userids + count);
    for (unsigned __int64 i = 0; i < count; ++i) {
        const SR14NetPlayerTopAward &award = awards[i];
        names[i] = award.name;
        stats[i] = award.stat;
        statvals[i] = award.statval;
        slots[i] = award.plretrslot;
        userids[i] = award.userid;
        CMemory::Copy(displaynames + i * 32, award.displayname.Ascii(), 32);
    }
    net.Broadcast(*this, buffer, size, peer, CBroadcaster::kReliable);
    CThreadData<CStackAllocator, 0>::Instance()->DirectFree(buffer, 0);
}
}}
namespace NRadEngine { namespace NRadGame {
void SR14NetReliableStatUpdate::Send(CR14NetGame &net, SPeer peer, const SR14NetMatchStats &stats, const CTable<CSymbol64> &filter) {
    CJson json;
    stats.To(json, filter, "");
    CString text(CMemParmsT<unsigned __int64>(0));
    json.EncodeTo(text, 0, 0, 1);
    if (text.Used() > 0) net.Broadcast(*this, text.Get(), text.Used(), peer, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetReliablePostScoreStats::Send(CR14NetGame &net)
{
    net.Broadcast(*this, SPeer::Mask(4), CBroadcaster::kReliable);
}

void SR14NetReliableTeamStatUpdate::Send(CR14NetGame &net, SPeer peer, const SR14NetMatchStats &stats, const CTable<CSymbol64> &topack)
{
    if (!topack.Used())
        return;
    CTempArray<CGameStats::SBin, 0> data(topack.Used());
    unsigned __int64 size = data.Size();
    stats.To(topack, data.Get(), size);
    net.Broadcast(*this, data.Get(), size, peer, CBroadcaster::kReliable);
}
}}
namespace NRadEngine { namespace NRadGame {
void SR14NetNewUnlocks::Send(CR14NetGame &net, SPeer peer, const CTable<CSymbol64> &unlocks) {
    count = unlocks.Used();
    unsigned __int64 size = count * sizeof(CSymbol64);
    CSymbol64 *buffer = (CSymbol64 *)CThreadData<CStackAllocator, 0>::Instance()->DirectAlloc(size, 0);
    for (unsigned __int64 i = 0; i < unlocks.Used(); ++i) buffer[i] = unlocks[i];
    net.Broadcast(*this, buffer, size, peer, CBroadcaster::kReliable);
    CThreadData<CStackAllocator, 0>::Instance()->DirectFree((const char *)buffer, 0);
}
}}
namespace NRadEngine { namespace NRadGame {
void SR14NetUnreliableStatUpdate::Send(CR14NetGame &net, SPeer peer, const SR14NetMatchStats &stats, const CTable<CSymbol64> &filter, unsigned __int64 flags) {
    if (!filter.Used()) return;
    CTempArray<CGameStats::SBin, 0> buffer(filter.Used());
    unsigned __int64 size = buffer.Size();
    stats.To(filter, buffer.Get(), size);
    net.Broadcast(*this, buffer.Get(), size, peer, flags);
}
}}

namespace NRadEngine {
NRadGame::SR14NetLoadoutBuffer::SR14NetLoadoutBuffer(const NRadGame::SR14NetLoadout &loadout)
{
    const unsigned __int64 itemsize = 16;
    unsigned __int64 numitems = 0;
    unsigned __int64 numinstances = loadout.instances.Used();
    for (unsigned __int64 i = 0; i < numinstances; ++i)
        numitems += loadout.instances[i].items.Used();
    size = itemsize * numitems + numinstances * sizeof(unsigned __int64);
    buffer = CThreadData<CStackAllocator, 0>::Instance()->DirectAlloc(size, 0);
    unsigned __int64 countidx = 0;
    unsigned __int64 symidx = 0;
    unsigned __int64 *counts = (unsigned __int64 *)buffer;
    for (unsigned __int64 i = 0; i < numinstances; ++i)
        counts[countidx++] = loadout.instances[i].items.Used();
    CSymbol64 *syms = (CSymbol64 *)(counts + countidx);
    for (unsigned __int64 i = 0; i < numinstances; ++i) {
        const NRadGame::SR14NetLoadoutInstance &inst = loadout.instances[i];
        for (unsigned __int64 j = 0; j < inst.items.Used(); ++j) {
            syms[symidx++] = inst.items[j].itemslot;
            syms[symidx++] = inst.items[j].item;
        }
    }
}
}

namespace NRadEngine {
NRadEngine::NRadGame::SR14NetLoadoutBuffer::~SR14NetLoadoutBuffer()
{
    NRadEngine::CThreadData<NRadEngine::CStackAllocator, 0>::Instance()->DirectFree(buffer, 0);
}
}

namespace NRadEngine { namespace NRadGame {
void SR14NetSaveLoadoutRequest::Send(CR14NetGame &net, SPeer p, unsigned __int64 slot_, const SR14NetLoadout &loadout) {
    slot = slot_;
    number = loadout.number;
    loadoutcount = loadout.instances.Used();
    SR14NetLoadoutBuffer msgbuffer(loadout);
    net.Broadcast(*this, msgbuffer.buffer, msgbuffer.size, p, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetSaveLoadoutResult::Send(CR14NetGame &net, SPeer p, const SR14NetLoadout &loadout, unsigned __int64 slot_) {
    slot = slot_;
    loadoutcount = loadout.instances.Used();
    SR14NetLoadoutBuffer msgbuffer(loadout);
    net.Broadcast(*this, msgbuffer.buffer, msgbuffer.size, p, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetCurrentLoadoutResult::Send(CR14NetGame &net, SPeer p, const SR14NetLoadout &loadout, unsigned __int64 slot_) {
    slot = slot_;
    loadoutcount = loadout.instances.Used();
    if (loadoutcount == 0)
        return;
    number = loadout.number;
    SR14NetLoadoutBuffer msgbuffer(loadout);
    net.Broadcast(*this, msgbuffer.buffer, msgbuffer.size, p, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetLeaderboardMsg::Send(CR14NetGame &net, SPeer peer, const CJson &json) {
    CString str(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    str.SetAllocator(*CThreadData<CStackAllocator, 0>::Instance());
    json.EncodeTo(str, 0, 0, 1);
    net.Broadcast(*this, str.Ascii(), str.Used(), peer, CBroadcaster::kReliable);
}
}}
