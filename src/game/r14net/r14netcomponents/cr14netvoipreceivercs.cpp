#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "components/ccomponentsystem.h"
#include "essentials/cmemorycontext.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "engine/libs/audio/caudioinputcallbackregistry.h"
#include "engine/libs/audio/csound.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14netuserevents.h"
#include <math.h>
#include <new>
#undef PlaySound

namespace NRadEngine {
extern const unsigned __int64 kVoipLogging;
namespace NRadGame {
static const CSoundSymbol kVoipPlayEvent = RAD_SOUND_SYM("play_voip");
static const unsigned short kVoipFrameInvalid = 0x3ff;
static const unsigned short kVoipBufferSamples = 0x2000;

static unsigned __int64 VoipKey(SCompactPoolHandle hcomp, unsigned short frame) { return ((unsigned __int64)hcomp.AsUint32() << 16) | frame; }
}}

namespace NRadEngine {
int NRadGame::CR14NetVoipReceiverCS::InitCI(SR14NetVoipReceiverCI &ci, const SR14NetVoipReceiverCD::SProperties &props, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 idx, void *context)
{
    ci.hsound = sound->Component(compid.actor, kEmptySymbol);
    if (!ci.hsound.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netvoipreceivercs.cpp", 0x36, RAD_SYM("RAD:DATA ERROR"), "R14RemotePlayer requires ncaSound");
    ci.dataidx = uint16_(idx);
    ci.userid = SR14NetUserId::kInvalid;
    ci.voipframe = kVoipFrameInvalid;
    ci.voipframetimeoutms = INFINITY;
    ci.voiplastrcvdtime = 0.0f;
    ci.voipfpmsg = 0;
    ci.voipsound = nullptr;
    ci.voipwriteidx = 0;
    ci.voipreadidx = 0;
    ci.voipbuffer = (short *)CMemoryContext::System().Alloc(kVoipBufferSamples * sizeof(short));
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipReceiverCS::OnComponentDisabled(SCompactPoolHandle hcomp) {
    SR14NetVoipReceiverCI &ci = components.Get(hcomp);
    ci.voipframe = 0x3ff;
    ci.voipfpmsg = 0;
    ci.voipframetimeoutms = INFINITY;
    ci.voiplastrcvdtime = 0.0f;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipReceiverCS::OnComponentRecycled(SCompactPoolHandle hcomp) {
    SR14NetVoipReceiverCI &ci = components.Get(hcomp);
    ci.hsound.generation++;
}
}}

namespace NRadEngine {
void NRadGame::CR14NetVoipReceiverCS::UserVoipCB(const SMsg<SR14NetUserVoipEvent> &rec)
{
    CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    RAD_ASSERT(components.numenabled <= net.NumRemoteUsers());
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14NetVoipReceiverCI &ci = components.entries[i];
        if (ci.userid != rec->userid)
            continue;
        if (net.VoipCanTalk(rec->userid, net.UserId()))
            ReceiveVoip(components.HandleFromCompactIndex(i), *rec, rec.buf, uint32_(rec.size));
        if (net.IsServer()) {
            for (SPeer p = net.NextPeer(SPeer::kSelf); p != SPeer::kInvalidPeer; p = net.NextPeer(p)) {
                if (p == rec.sender)
                    continue;
                if (!net.VoipCanTalk(rec->userid, net.UserId(p)))
                    continue;
                net.Broadcast(*rec, rec.buf, rec.size, p, rec.dst);
            }
        }
        break;
    }
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14NetVoipReceiverCS::OnEnabledAfterComponents() {
    CR14NetGame *net = gamespace->GameMT<CR14Game>()->NetGame();
    net->Listen(this, &CR14NetVoipReceiverCS::UserVoipCB);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipReceiverCS::OnDisabledBeforeComponents() { gamespace->GameMT<CR14Game>()->GetST()->NetGame()->UnlistenAll(this); }
}}

namespace NRadEngine {
void NRadGame::CR14NetVoipReceiverCS::ReceiveVoip(SCompactPoolHandle hcomp, const SR14NetUserVoipEvent &rec, const void *buf, unsigned int size)
{
    RAD_ASSERT(components.Enabled(hcomp));
    SR14NetVoipReceiverCI &ci = components.Get(hcomp);
    if (!ci.voipsound)
        return;
    CGlobal<CAudioInputCallbackRegistry> audioinput(0);
    if (!audioinput.Valid() || !audioinput->Ready(ci.voipsound->sound->GetPlayID()))
        return;
    const CR14Game::MT &game = *gamespace->GameMT<CR14Game>();
    if (game.LoadingLevels())
        return;

    const float rcvdtime = GameSpaceClock()->TotalTimeSeconds();
    if (ci.voipframe == kVoipFrameInvalid) {
        ci.voipframe = rec.frame;
        ci.voipfpmsg = rec.fpmsg;
        if (kVoipLogging)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Connection with '%s' established", game.FrameCount(), game.NetGameMT()->UserName(ci.userid)); } while (0);
    } else if (rcvdtime - ci.voiplastrcvdtime > 0.5f) {
        ci.voipframe = rec.frame;
        if (kVoipLogging)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Connection with '%s' refreshed", game.FrameCount(), game.NetGameMT()->UserName(ci.userid)); } while (0);
    }

    if (CMath::ModGE<unsigned short>(rec.frame, ci.voipframe, kVoipFrameInvalid)) {
        ci.voiplastrcvdtime = rcvdtime;
        const unsigned short kVoipMaxFrameLead = voipfps / 2;
        if (rec.frame == ci.voipframe) {
            ci.voipframetimeoutms = voipmspf + 50.0f;
        } else if (CMath::ModSub<unsigned short>(rec.frame, ci.voipframe, kVoipFrameInvalid) >= kVoipMaxFrameLead) {
            const unsigned short jumptoframe = CMath::ModSub<unsigned short>(rec.frame, kVoipMaxFrameLead - 1, kVoipFrameInvalid);
            if (kVoipLogging)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Connection with '%s' jumped forward by %hu frames", game.FrameCount(), game.NetGameMT()->UserName(ci.userid), CMath::ModSub<unsigned short>(jumptoframe, ci.voipframe, kVoipFrameInvalid)); } while (0);
            ci.voipframe = jumptoframe;
            ci.voipframetimeoutms = voipmspf + 50.0f;
        }

        if (voipdata.Used() + sizeof(SVoipIncomingInfo) + size > voipdata.Allocated()) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[VOIP] Frame %llu: Ran out of room for incoming VoIP data, increase buffer size", game.FrameCount()); } while (0);
            return;
        }
        const unsigned int idx = uint32_(voipdata.Used());
        voipdata.Grow(nullptr, sizeof(SVoipIncomingInfo) + size);
        char *voipmem = &voipdata[idx];
        SVoipIncomingInfo &info = *(SVoipIncomingInfo *)voipmem;
        voipmem += sizeof(SVoipIncomingInfo);
        info.hcomp = hcomp;
        info.frame = rec.frame;
        info.size = size;
        CMemory::Copy(voipmem, buf, size);
        voipincoming.FindOrCreate(VoipKey(hcomp, rec.frame)) = idx;
    }
}
}

namespace NRadEngine {
unsigned __int64 NRadGame::CR14NetVoipReceiverCS::VoipInput(void *buf, unsigned __int64 numsamples, unsigned __int64 context)
{
    const SCompactPoolHandle hcomp((unsigned int)context);
    SR14NetVoipReceiverCI &ci = components.Get(hcomp);
    if (ci.VoipBufferUsed() == 0)
        return 0;

    CSpinLocker l_(*voiplocks[hcomp.index], 0, 1);
    const unsigned short nwanted = uint16_(numsamples);
    unsigned short nread = 0;
    while (nread < nwanted && ci.VoipBufferUsed() > 0) {
        const unsigned short ncopy = CMath::Min<unsigned short>(ci.VoipBufferUsed(), kVoipBufferSamples - ci.VoipReadIndex(), nwanted - nread);
        CMemory::Copy((short *)buf + nread, ci.voipbuffer + ci.VoipReadIndex(), ncopy * sizeof(short));
        nread += ncopy;
        ci.voipreadidx += ncopy;
    }
    if (kVoipLogging) {
        const CR14Game::MT &game = *gamespace->GameMT<CR14Game>();
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Audio wanted %hu, fed %hu (%hu remaining)", game.FrameCount(), nwanted, nread, ci.VoipBufferUsed()); } while (0);
    }
    return nread;
}
}

namespace NRadEngine {
void NRadGame::CR14NetVoipReceiverCS::Connect(SActor actor, SR14NetUserId userid)
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->GetST()->NetGame();
    const SCompactPoolHandle hcomp = Component(actor, kEmptySymbol);
    SR14NetVoipReceiverCI &ci = components.Get(hcomp);
    ci.userid = userid;

    CGlobal<CAudioInputCallbackRegistry> audioinput(0);
    if (audioinput.Valid()) {
        const int e = CNSProvider::VoipCreateDecoder(net.VoipProvider(), UserAccountID(userid.slotidx));
        if (!e) {
            do { do { if (e) ProxyHandleError(e); } while (0); } while (0);
            ci.voipframe = kVoipFrameInvalid;
            ci.voipframetimeoutms = INFINITY;
            ci.voiplastrcvdtime = 0.0f;
            ci.voipfpmsg = 0;
            ci.voipsound = sound->GetST()->PlaySound(ci.hsound, kVoipPlayEvent, 0.0f, 0.0f);
            const CAudioInputCallback cb = CAudioInputCallback::Create<CR14NetVoipReceiverCS, &CR14NetVoipReceiverCS::VoipInput>(this, hcomp.AsUint32());
            SAudioInputFormat format;
            format.samplerate = uint32_(CNSProvider::VoipSampleRate(net.VoipProvider()));
            format.bitspersample = 16;
            format.datatype = SAudioInputFormat::eInt;
            audioinput->Register(ci.voipsound->sound->GetPlayID(), cb, format);
        } else {
            OutputError(e, NWriteLog::eError);
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14NetVoipReceiverCS::Disconnect(SActor actor)
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    SR14NetVoipReceiverCI &ci = components.Get(Component(actor, kEmptySymbol));
    if (ci.voipsound) {
        CNSProvider::VoipDestroyDecoder(net.VoipProvider(), UserAccountID(ci.userid.slotidx));
        CGlobal<CAudioInputCallbackRegistry> audioinput(0);
        RAD_ASSERT(audioinput.Valid());
        audioinput->Unregister(ci.voipsound->sound->GetPlayID());
        ci.voipsound->sound->Stop(0.0f, 0);
        ci.voipsound = nullptr;
        ci.voipframe = kVoipFrameInvalid;
        ci.voipframetimeoutms = INFINITY;
        ci.voiplastrcvdtime = 0.0f;
        ci.voipfpmsg = 0;
    }
    ci.userid = SR14NetUserId::kInvalid;
}
}

namespace NRadEngine {
int NRadGame::CR14NetVoipReceiverCS::Initialize()
{
    sound = gamespace->FindComponentSystemMT<CSoundCS>();
    if (!sound)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netvoipreceivercs.cpp", 0x15a, RAD_SYM("RAD:CODE ERROR"), "R14NetVoipReceiver requires ncaSound");
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14NetVoipReceiverCS::InitCI, 0));

    const CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    voipfps = uint16_(CNSProvider::VoipSampleRate(net.VoipProvider()) / CNSProvider::VoipPacketSize(net.VoipProvider()));
    voipmspf = 1000 / voipfps;
    voiplocks = (CSpinLock **)CMemoryContext::System().Alloc(components.numitems * sizeof(CSpinLock *));
    for (unsigned short i = 0; i < components.numitems; ++i)
        voiplocks[i] = new (CMemoryContext::System().AllocAligned(0x40, 0x40)) CSpinLock();
    const unsigned __int64 kMaxVoipFrames = 0x2800;
    const unsigned __int64 kMaxVoipFrameSize = 0x100;
    voipincoming.Setup(CMemParmsT<unsigned __int64>(kMaxVoipFrames, 0, &CMemoryContext::System()));
    voipdata.Setup(CMemParmsT<unsigned __int64>(kMaxVoipFrames * kMaxVoipFrameSize, 0, &CMemoryContext::System()));
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14NetVoipReceiverCS::RemoveReferences() { return 0; }
}}
namespace NRadEngine {
namespace NRadGame {

int CR14NetVoipReceiverCS::Shutdown()
{
    for (unsigned short entryidx = 0; entryidx < components.numitems; entryidx++)
    {
        SR14NetVoipReceiverCI &ci = components.entries[entryidx];
        const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(entryidx);
        SActor owner = ComponentOwner(hcomp);
        Disconnect(owner);
        CMemoryContext::System().Free(ci.voipbuffer);
        if (voiplocks)
        {
            CMemoryContext::System().FreeAligned(voiplocks[entryidx]);
            voiplocks[entryidx] = nullptr;
        }
    }
    components.Shutdown();
    CMemoryContext::System().Free(voiplocks);
    voiplocks = nullptr;
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}

}
}

namespace NRadEngine { extern const unsigned __int64 kVoipDecodeMT; }

void NRadEngine::NRadGame::CR14NetVoipReceiverCS::UpdateDecode() {
    if (NRadEngine::kVoipDecodeMT) {
        TaskedUpdate(static_cast<void (NRadEngine::CComponentSystem::*)(unsigned int, unsigned int)>(&NRadEngine::NRadGame::CR14NetVoipReceiverCS::UpdateDecodeInstance),
                     components.numenabled, 1, "CR14NetVoipReceiverCS::UpdateDecodeInstance");
    } else {
        UpdateDecodeInstance(0, components.numenabled);
    }
}

namespace NRadEngine {
void NRadGame::CR14NetVoipReceiverCS::UpdateDecodeInstance(unsigned int start, unsigned int end)
{
    const CR14Game::MT &game = *gamespace->GameMT<CR14Game>();
    const CR14NetGameMT &net = *game.NetGameMT();
    for (unsigned int entryidx = start; entryidx < end; ++entryidx) {
        SR14NetVoipReceiverCI &ci = components.entries[entryidx];
        if (ci.voipframe == kVoipFrameInvalid)
            continue;
        if (GameSpaceClock()->TotalTimeSeconds() - ci.voiplastrcvdtime > 1.0f) {
            ci.voipframe = kVoipFrameInvalid;
            ci.voipframetimeoutms = INFINITY;
            ci.voiplastrcvdtime = 0.0f;
            ci.voipfpmsg = 0;
            if (kVoipLogging)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Connection with '%s' has timed out", game.FrameCount(), net.UserName(ci.userid)); } while (0);
            continue;
        }

        const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(uint16_(entryidx));
        if (!voipincoming.Exists(VoipKey(hcomp, ci.voipframe))) {
            ci.voipframetimeoutms -= GameSpaceClock()->TimeDeltaUs() * 0.001f;
            if (0.0f >= ci.voipframetimeoutms) {
                if (kVoipLogging)
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: VoIP frame %hu too slow, skipping", game.FrameCount(), ci.voipframe); } while (0);
                unsigned short skip = ci.voipfpmsg;
                while (skip-- > 0) {
                    CNSProvider::VoipDecode(net.VoipProvider(), UserAccountID(ci.userid.slotidx), nullptr, 0);
                    ++ci.voipframe;
                    ci.voipframe = ci.voipframe % kVoipFrameInvalid;
                    if (voipincoming.Exists(VoipKey(hcomp, ci.voipframe)))
                        break;
                }
                ci.voipframetimeoutms = voipmspf + 50.0f;
            }
        }

        while (unsigned int *idx = voipincoming.Resolve(VoipKey(hcomp, ci.voipframe))) {
            char *voipmem = &voipdata[*idx];
            SVoipIncomingInfo &info = *(SVoipIncomingInfo *)voipmem;
            voipmem += sizeof(SVoipIncomingInfo);
            CNSProvider::VoipDecode(net.VoipProvider(), UserAccountID(ci.userid.slotidx), voipmem, info.size);
            info.frame = kVoipFrameInvalid;
            ++ci.voipframe;
            ci.voipframe = ci.voipframe % kVoipFrameInvalid;
            ci.voipframetimeoutms = voipmspf + 50.0f;
        }

        const unsigned __int64 maxsamples = CNSProvider::VoipSampleRate(net.VoipProvider()) / 20;
        CTempArray<short, 0> voipsamples(maxsamples);
        const unsigned __int64 numsamples = CNSProvider::VoipDecodedPcmInt16(net.VoipProvider(), UserAccountID(ci.userid.slotidx), voipsamples.Get(), maxsamples);
        if (numsamples > 0) {
            const unsigned short ndecoded = uint16_(numsamples);
            unsigned short nwritten = 0;
            if (ndecoded + ci.VoipBufferUsed() > kVoipBufferSamples) {
                const unsigned short noverflow = ndecoded + ci.VoipBufferUsed() - kVoipBufferSamples;
                if (kVoipLogging)
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[VOIP] Frame %llu: Buffer is full, overwriting the oldest %hu samples", game.FrameCount(), noverflow); } while (0);
                CSpinLocker l_(*voiplocks[hcomp.index], 0, 1);
                ci.voipreadidx += noverflow;
            }
            while (nwritten < ndecoded) {
                const unsigned short nwrite = CMath::Min<unsigned short>(kVoipBufferSamples - ci.VoipWriteIndex(), ndecoded - nwritten);
                CMemory::Copy(ci.voipbuffer + ci.VoipWriteIndex(), &voipsamples[nwritten], nwrite * sizeof(short));
                ci.voipwriteidx += nwrite;
                nwritten += nwrite;
            }
            if (kVoipLogging)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Decoded %hu (total %hu)", game.FrameCount(), nwritten, ci.VoipBufferUsed()); } while (0);
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14NetVoipReceiverCS::UpdateCleanup()
{
    if (voipdata.Used() > 0) {
        voipincoming.DiscardAll();
        char *base = voipdata.Get();
        const char *end = base + voipdata.Used();
        char *src = base;
        char *dst = base;
        SVoipIncomingInfo info;
        while (src < end) {
            info = *(const SVoipIncomingInfo *)src;
            if (info.frame != kVoipFrameInvalid && components.IsValidHandle(info.hcomp) && components.Enabled(info.hcomp) && CMath::ModGE<unsigned short>(info.frame, components.Get(info.hcomp).voipframe, kVoipFrameInvalid)) {
                if (src != dst)
                    CMemory::Move(dst, src, info.size + sizeof(SVoipIncomingInfo));
                const unsigned int idx = (unsigned int)(dst - base);
                voipincoming.FindOrCreate(VoipKey(info.hcomp, info.frame)) = idx;
                dst += sizeof(SVoipIncomingInfo) + info.size;
            }
            src += sizeof(SVoipIncomingInfo) + info.size;
        }
        voipdata.SetUsed(dst - base);
    }
}
}
