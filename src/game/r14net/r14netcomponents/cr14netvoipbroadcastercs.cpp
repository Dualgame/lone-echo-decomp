#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "game/r14net/r14netcomponents/cr14netvoipbroadcastercs.h"
#include "components/ccomponentsystem.h"
#include "error/cerrmsg.h"
#include "components/cinputcs.h"
#include "components/cactorlodcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/containers/ctemparray.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/input/data/sinputdata.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/vr/cvr.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/sr14gamesettings.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14netuserevents.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
extern const unsigned __int64 kVoipEnabled;
extern const unsigned __int64 kVoipLogging;
namespace NRadGame {
static const unsigned short kVoipFrameInvalid = 0x3ff;
static const unsigned __int64 kVoipMailboxesPerUser = 1024;
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetVoipBroadcasterCS::InitCI(SR14NetVoipBroadcasterCI &ci, const SR14NetVoipBroadcasterCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = uint16_(dataidx);
    ci.userid = SR14NetUserId::kInvalid;
    ci.voipframe = kVoipFrameInvalid;
    if (kVoipEnabled) {
        const CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
        const unsigned __int64 maxscraps = CNSProvider::VoipPacketSize(net.VoipProvider()) - 1;
        ci.micscrapsbuf = (float *)mspace->Alloc(maxscraps * sizeof(float));
        ci.micscrapsused = 0;
    }
    ci.input.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.input.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netvoipbroadcastercs.cpp", 0x39, RAD_SYM("RAD:DATA ERROR"), "Couldn't find input component on actor %s!", gamespace->ActorName(compid.actor).String());
    CTableXT<SInputActionData> inputs;
    SInputActionData idata;
    const SInputBindingData bdata1(RAD_SYM("MC"), RAD_SYM("FaceButton1"));
    const SInputBindingData bdata2(RAD_SYM("MC"), RAD_SYM("FaceButton3"));
    idata.bindings.Grow(bdata1);
    idata.bindings.Grow(bdata2);
    idata.action = RAD_SYM("PushToTalk");
    inputs.Grow(idata);
    ci.input.ComponentSystem<CInputCS>()->GetST()->BindInputs(ci.input.Component(), (unsigned __int64)this, inputs, 0);
    ci.inputbinding = 0;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipBroadcasterCS::OnEnabledAfterComponents()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    if (kVoipEnabled) {
        waswearingheadset = CVR::WearingHeadset();
        if (waswearingheadset)
            CNSProvider::MicStart(net.NSProvider());
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipBroadcasterCS::OnDisabledBeforeComponents()
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    if (kVoipEnabled)
        CNSProvider::MicStop(net.NSProvider());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipBroadcasterCS::OnComponentDisabled(SCompactPoolHandle hcomp) { components.Get(hcomp).micscrapsused = 0; }
}}

namespace NRadEngine { namespace NRadGame {
CR14NetVoipBroadcasterCS::CR14NetVoipBroadcasterCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetVoipBroadcasterCS::~CR14NetVoipBroadcasterCS() {}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipBroadcasterCS::Connect(SActor actor, SR14NetUserId userid)
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    SR14NetVoipBroadcasterCI &ci = components.Get(Component(actor, kEmptySymbol));
    ci.userid = userid;
    if (net.UserId() == userid) {
        if (kVoipEnabled) {
            hadmic = CVR::HeadsetConnected() && CNSProvider::MicDetected(net.NSProvider());
            if (hadmic)
                OutputError(CNSProvider::MicCreate(net.NSProvider()), NWriteLog::eError);
        }
        if (net.VoipEnabled() && !OutputError(CNSProvider::VoipCreateEncoder(net.VoipProvider()), NWriteLog::eError))
            ci.voipframe = 0;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipBroadcasterCS::Disconnect(SActor actor)
{
    CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
    SR14NetVoipBroadcasterCI &ci = components.Get(Component(actor, kEmptySymbol));
    if (net.UserId() == ci.userid) {
        if (net.VoipEnabled()) {
            ci.voipframe = kVoipFrameInvalid;
            CNSProvider::VoipDestroyEncoder(net.VoipProvider());
        }
        if (kVoipEnabled)
            CNSProvider::MicDestroy(net.NSProvider());
    }
    ci.userid = SR14NetUserId::kInvalid;
}
}}

namespace NRadEngine {
int NRadEngine::NRadGame::CR14NetVoipBroadcasterCS::Initialize()
{
    int erval = NRadEngine::CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    erval = InitializeComponentsFromData(datatable, components, &CR14NetVoipBroadcasterCS::InitCI, nullptr);
    if (erval != 0)
        return erval;
    inputcs = GameSpaceMT()->GetST()->FindComponentSystem<CInputCS>()->GetMT();
    if (inputcs == nullptr)
        return NRadEngine::CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netvoipbroadcastercs.cpp", 174, RAD_SYM("RAD:CODE ERROR"), "CInputCS not found in game space during Initialize");
    voipmailboxid = (unsigned __int64)-1;
    hadmic = 0;
    waswearingheadset = 0;
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14NetVoipBroadcasterCS::Finalize()
{
    RAD_CHECK_RETURN(CComponentSystem::Finalize());
    if (kVoipEnabled && voipmailboxid == (unsigned __int64)-1) {
        CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
        voipmailboxid = net.AllocMailboxRange(15 * kVoipMailboxesPerUser);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetVoipBroadcasterCS::Shutdown()
{
    if (kVoipEnabled) {
        for (unsigned short i = 0; i < components.numitems; ++i) {
            SR14NetVoipBroadcasterCI &ci = components.entries[i];
            mspace->Free(ci.micscrapsbuf);
        }
        if (voipmailboxid != (unsigned __int64)-1) {
            CR14NetGame &net = *gamespace->GameMT<CR14Game>()->NetGame();
            net.FreeMailboxRange(voipmailboxid, 15 * kVoipMailboxesPerUser);
            voipmailboxid = (unsigned __int64)-1;
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetVoipBroadcasterCS::UpdateEncode()
{
    CR14Game::MT &game = *gamespace->GameMT<CR14Game>();
    CR14NetGameMT &net = *game.NetGameMT();
    if (kVoipEnabled) {
        const unsigned int hasmic = CVR::HeadsetConnected() && CNSProvider::MicDetected(net.NSProvider());
        if (hadmic != hasmic) {
            if (hasmic)
                OutputError(CNSProvider::MicCreate(net.NSProvider()), NWriteLog::eError);
            else {
                CNSProvider::MicDestroy(net.NSProvider());
                waswearingheadset = 0;
            }
            hadmic = hasmic;
        }
        if (hasmic) {
            const unsigned int wearingheadset = CVR::WearingHeadset();
            if (waswearingheadset != wearingheadset) {
                if (wearingheadset)
                    CNSProvider::MicStart(net.NSProvider());
                else
                    CNSProvider::MicStop(net.NSProvider());
                waswearingheadset = wearingheadset;
            }
        }
    }
    if (!net.VoipEnabled() && !net.IsDedicated())
        return;
    if (!net.NumRemoteUsers())
        return;
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14NetVoipBroadcasterCI &ci = components.entries[entryidx];
        const SR14GameSettings &settings = game.GameSettings();
        const unsigned int disabled = !settings.VOIPAlwaysOn() && !settings.VOIPPushToTalk() && !settings.VOIPPushToMute();
        if (disabled)
            return;
        if (!settings.VOIPAlwaysOn()) {
            const unsigned int inputdown = inputcs->Digital(ci.input.Component(), (unsigned __int64)this, ci.inputbinding, nullptr) != 0.0f;
            if (settings.VOIPPushToTalk() && !inputdown)
                return;
            if (settings.VOIPPushToMute() && inputdown)
                return;
        }
        if (net.IsGhost(ci.userid))
            continue;
        if (ci.voipframe == kVoipFrameInvalid || game.LoadingLevels())
            continue;
        CThreadData<CStackAllocator, 0> stkalloc;
        const unsigned __int64 maxsamples = CNSProvider::MicAvailable(net.NSProvider());
        if (ci.micscrapsused + maxsamples > 0) {
            CTempArray<float, 0> micdata(ci.micscrapsused + maxsamples);
            CMemory::Copy(micdata.Get(), ci.micscrapsbuf, ci.micscrapsused * sizeof(float));
            unsigned __int64 nsamples = ci.micscrapsused;
            nsamples += CNSProvider::MicPcmFloat32(net.NSProvider(), micdata.Get() + ci.micscrapsused, maxsamples);
            if (kVoipLogging && nsamples - ci.micscrapsused > 0)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Captured %llu new samples (total %llu)", game.FrameCount(), nsamples - ci.micscrapsused, nsamples); } while (0);
            if (nsamples > 0) {
                const unsigned __int64 dst = voipmailboxid + net.UserSlot(ci.userid) * kVoipMailboxesPerUser;
                const unsigned __int64 voippacketsz = CNSProvider::VoipPacketSize(net.VoipProvider());
                unsigned __int64 nencoded = 0;
                while (nsamples - nencoded >= voippacketsz) {
                    char encoded[256];
                    const unsigned __int64 encodedsz = CNSProvider::VoipEncodePcmFloat32(net.VoipProvider(), &micdata[nencoded], voippacketsz, encoded, sizeof(encoded));
                    nencoded += voippacketsz;
                    SR14NetUserVoipEvent voip;
                    voip.userid = ci.userid;
                    voip.frame = ci.voipframe;
                    voip.fpmsg = uint16_(CNSProvider::MicCaptureSize(net.NSProvider()) / CNSProvider::VoipPacketSize(net.VoipProvider()));
                    ++ci.voipframe;
                    ci.voipframe = ci.voipframe % kVoipFrameInvalid;
                    if (net.IsServer()) {
                        for (SPeer p = net.NextPeer(SPeer::kSelf); p != SPeer::kInvalidPeer; p = net.NextPeer(p)) {
                            if (!net.VoipCanTalk(ci.userid, net.UserId(p)))
                                continue;
                            voip.Send(net, encoded, encodedsz, p, dst);
                        }
                    } else
                        voip.Send(net, encoded, encodedsz, net.Server(), dst);
                }
                if (kVoipLogging)
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[VOIP] Frame %llu: Broadcast %llu samples (%llu left)", game.FrameCount(), nencoded, nsamples - nencoded); } while (0);
                ci.micscrapsused = nsamples - nencoded;
                CMemory::Copy(ci.micscrapsbuf, micdata.Get() + nencoded, ci.micscrapsused * sizeof(float));
            }
        }
    }
}
}}

NRadEngine::NRadGame::SR14NetVoipBroadcasterCD::SProperties::SProperties() {}
