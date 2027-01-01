#include "engine/libs/audio/wwise/cwwisesoundbankresource.h"
#include "engine/libs/audio/wwise/cwwisesoundplayer.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/essentials/padding.h"
#include <AK/SoundEngine/Common/AkQueryParameters.h>
#include <stddef.h>
namespace NRadEngine {
struct SRtpc {
public:
    struct SId;
    struct SId {
    public:
        ::NRadEngine::CSoundSymbol name;
        ::NRadEngine::SPad<4> pad;
        unsigned __int64 goid = 0xffffffffffffffff;
        bool operator==(const ::NRadEngine::SRtpc::SId &);
    };
    ::NRadEngine::SRtpc::SId id;
    unsigned int valid = 0;
    unsigned int hidx = 0xffffffff;
    ::AK::SoundEngine::Query::RTPCValue_type type = ::AK::SoundEngine::Query::RTPCValue_Unavailable;
    float value = 0.0f;
};
}
static_assert(sizeof(::NRadEngine::SRtpc) == 32, "sizeof NRadEngine::SRtpc");
static_assert(offsetof(::NRadEngine::SRtpc, id) == 0, "offsetof NRadEngine::SRtpc::id");
static_assert(offsetof(::NRadEngine::SRtpc, valid) == 16, "offsetof NRadEngine::SRtpc::valid");
static_assert(offsetof(::NRadEngine::SRtpc, hidx) == 20, "offsetof NRadEngine::SRtpc::hidx");
static_assert(offsetof(::NRadEngine::SRtpc, type) == 24, "offsetof NRadEngine::SRtpc::type");
static_assert(offsetof(::NRadEngine::SRtpc, value) == 28, "offsetof NRadEngine::SRtpc::value");
static_assert(sizeof(::NRadEngine::SRtpc::SId) == 16, "sizeof NRadEngine::SRtpc::SId");
static_assert(offsetof(::NRadEngine::SRtpc::SId, name) == 0, "offsetof NRadEngine::SRtpc::SId::name");
static_assert(offsetof(::NRadEngine::SRtpc::SId, pad) == 4, "offsetof NRadEngine::SRtpc::SId::pad");
static_assert(offsetof(::NRadEngine::SRtpc::SId, goid) == 8, "offsetof NRadEngine::SRtpc::SId::goid");
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "engine/libs/archive/carchive.h"
#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/audio/csoundlistener.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/audio/soundtypes.h"
#include "engine/libs/audio/wwise/cwwisesound.h"
#include "engine/libs/audio/wwise/cwwisesoundlistener.h"
#include "engine/libs/audio/wwise/cwwiseaudioinputcallbackregistry.h"
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/audio/wwise/cwwisesoundemitter.h"
#include "engine/libs/audio/wwise/cwwiseutils.h"
#include "engine/libs/audio/wwise/wwiseresulttranslator.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/os/thread/csysfiber.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/threading/cfiber.h"
#include "engine/libs/threading/clockreadwrite.h"
#include "engine/libs/vr/cvr.h"
#include <AK/MusicEngine/Common/AkMusicEngine.h>
#include <AK/SoundEngine/Common/AkModule.h>
#include <AK/SoundEngine/Common/AkSoundEngine.h>
#include "engine/libs/audio/soundgamesyncs.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
inline bool SRtpc::SId::operator==(const SId &rhs) { return name == rhs.name && goid == rhs.goid; }
}
namespace NRadEngine {
static TParamRequestHandle gRtpcHandles[32];
}
namespace NRadEngine {
static SRtpc gRtpcs[32];
}
namespace NRadEngine {
static CLockReadWrite gRtpcLock;
}

namespace NRadEngine {

int CWwiseSoundPlayer::NewBankCb(const CTable<CSymbol64> &names, CSymbol64 archivename, void *cookie) {
    CWwiseSoundPlayer *player = static_cast<CWwiseSoundPlayer *>(cookie);
    for (unsigned __int64 i = 0, count = names.Used(); i < count; ++i)
        RAD_RETURN_ON_ERROR(player->NewBank(names[i], archivename));
    return 0;
}
}

namespace NRadEngine {

int CWwiseSoundPlayer::DeleteBankCb(const CTable<CSymbol64> &names, CSymbol64 archivename, void *cookie) {
    CWwiseSoundPlayer *player = static_cast<CWwiseSoundPlayer *>(cookie);
    for (unsigned __int64 i = 0, count = names.Used(); i < count; ++i)
        RAD_RETURN_ON_ERROR(player->DeleteBank(names[i], archivename));
    CGlobal<CWwiseEngine> engine(0);
    while (engine->AsyncUnloadCount() > 0) {
        if (!CSysFiber::CurrentFiberID())
            CSysThread::YieldThread();
        CFiber::Suspend(0);
    }
    return 0;
}
}

namespace NRadEngine {
int CWwiseSoundPlayer::NewBank(CSymbol64 bankname, CSymbol64 archivename) {
    unsigned __int64 keyindex = 0xffffffffffffffff;
    if (banks.FindKey(bankname, keyindex)) {
        CWWiseSoundBankInstance &bank = banks.GetValue(keyindex);
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Attempting to load a second copy of soundbank '%s' from archive '%s', it was already loaded from archive '%s'",
                            bankname.String(), archivename.String(), bank.Resource()->Archive()->Name().String()); } while (0);
        return 0;
    }
    {
        CSystemAllocatorSelect select;
        banks.AddKeyAtIndex(bankname, keyindex);
    }
    CWWiseSoundBankInstance &bank = banks.GetValue(keyindex);
    RAD_RETURN_ON_ERROR(bank.Load(bankname, 1));
    if (bank.Resource()->Header().IsInitBank()) {
        if (initbankloaded)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 159, RAD_SYM("RAD:DATA ERROR"),
                                              "Attempting to load a second init soundbank named '%s', while another one is already loaded", bankname.String());
        initbankloaded = 1;
        RAD_RETURN_ON_ERROR(bank.Initialize());
        for (unsigned __int64 i = 0; i < keyindex; ++i)
            RAD_RETURN_ON_ERROR(banks.GetValue(i).Initialize());
        for (unsigned __int64 i = keyindex + 1; i < banks.Used(); ++i)
            RAD_RETURN_ON_ERROR(banks.GetValue(i).Initialize());
    } else if (initbankloaded)
        RAD_RETURN_ON_ERROR(bank.Initialize());
    return 0;
}
}

namespace NRadEngine {
int CWwiseSoundPlayer::DeleteBank(CSymbol64 bankname, CSymbol64 archivename) {
    unsigned __int64 keyindex = 0xffffffffffffffff;
    if (!banks.FindKey(bankname, keyindex)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Attempting to unload soundbank '%s' which was never loaded, could also be that this was a duplicate sound bank.",
                            bankname.String()); } while (0);
        return 0;
    }
    CWWiseSoundBankInstance &bank = banks.GetValue(keyindex);
    CArchive *archive = bank.Resource()->Archive();
    if (archive && archive->Name() != archivename) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Skipping delete of bank '%s' from archive '%s'. It was already loaded in archive '%s'.", bankname.String(),
                            archivename.String(), bank.Resource()->Archive()->Name().String()); } while (0);
        return 0;
    }
    if (bank.Resource()->Header().IsInitBank()) {
        for (unsigned __int64 i = 0; i < banks.Used(); ++i) {
            if (banks.GetKeyID(i) != bankname) {
                CWWiseSoundBankInstance &currbank = banks.GetValue(i);
                RAD_RETURN_ON_ERROR(currbank.Shutdown());
            }
        }
        initbankloaded = 0;
    }
    if (bank.Initialized())
        RAD_RETURN_ON_ERROR(bank.Shutdown());
    RAD_RETURN_ON_ERROR(bank.Unload(1));
    banks.Remove(keyindex, 1);
    return 0;
}
}

namespace NRadEngine {
void CWwiseSoundPlayer::OnPanningModeChanged(CSoundPlayer::EPanningMode) {
    AkPanningRule rule = PanningMode() == eHeadphones ? AkPanningRule_Headphones : AkPanningRule_Speakers;
    ::AKRESULT res = AK::SoundEngine::SetPanningRule(rule);
    OutputWwiseError(res);
}
}

namespace NRadEngine {
static AkPanningRule ToWwisePanningRule(CSoundPlayer::EPanningMode mode) {
    switch (mode) {
        case 0: return AkPanningRule_Headphones;
    }
    return AkPanningRule_Speakers;
}
}

namespace NRadEngine {
void CWwiseSoundPlayer::InstallFactories() {
    typedef CFactoryOverrideInstaller<CWwiseSound, CSound, CFactory> SoundFactory;
    typedef CFactoryOverrideInstaller<CWwiseSoundEmitter, CSoundEmitter, CFactory> SoundEmitterFactory;
    typedef CFactoryOverrideInstaller<CWwiseSoundPlayer, CSoundPlayer, CFactory> SoundPlayerFactory;
    typedef CFactoryOverrideInstaller<CWwiseSoundListener, CSoundListener, CFactory> SoundListenerFactory;
    typedef CFactoryOverrideInstaller<CWwiseAudioInputCallbackRegistry, CAudioInputCallbackRegistry, CFactory> AudioInputFactory;
    typedef CFactoryInstaller<CWWiseSoundBankResource, CFactory> SoundBankFactory;
    CSoundPlayer::InstallFactories();
    wwisesound3dfactory = RAD_NEW(SoundFactory)();
    wwisesoundemitterfactory = RAD_NEW(SoundEmitterFactory)();
    wwisesoundplayerfactory = RAD_NEW(SoundPlayerFactory)();
    wwisesoundlistenerfactory = RAD_NEW(SoundListenerFactory)();
    wwiseaudioinputcbregfactory = RAD_NEW(AudioInputFactory)();
    wwisebankresourcefactory = RAD_NEW(SoundBankFactory)();
    CWWiseSoundBankResource::RegisterResourceType();
}
}

namespace NRadEngine {
void CWwiseSoundPlayer::UninstallFactories() {
    if (wwisesound3dfactory) {
        RAD_DELETE(wwisesound3dfactory);
        wwisesound3dfactory = 0;
    }
    if (wwisesoundemitterfactory) {
        RAD_DELETE(wwisesoundemitterfactory);
        wwisesoundemitterfactory = 0;
    }
    if (wwisesoundplayerfactory) {
        RAD_DELETE(wwisesoundplayerfactory);
        wwisesoundplayerfactory = 0;
    }
    if (wwisesoundlistenerfactory) {
        RAD_DELETE(wwisesoundlistenerfactory);
        wwisesoundlistenerfactory = 0;
    }
    if (wwiseaudioinputcbregfactory) {
        RAD_DELETE(wwiseaudioinputcbregfactory);
        wwiseaudioinputcbregfactory = 0;
    }
    if (wwisebankresourcefactory) {
        RAD_DELETE(wwisebankresourcefactory);
        wwisebankresourcefactory = 0;
    }
    CSoundPlayer::UninstallFactories();
}
}

namespace NRadEngine {
CWwiseSoundPlayer::CWwiseSoundPlayer(const CPresenceTaggedInit &init)
    : CSoundPlayer(init), initbankloaded(0), volume(1.0f), musicvolume(1.0f), sfxvolume(1.0f), voicevolume(1.0f), volumefade(1.0f) {
}
}

namespace NRadEngine {
CWwiseSoundPlayer::~CWwiseSoundPlayer() {
    RAD_ASSERT(banks.Used() == 0);
}
}

namespace NRadEngine {
static unsigned int gRtpcUsed;

static void WwiseGlobalCallback(bool lastcall) {
    if (lastcall)
        return;
    CWriteLockerT<CLockReadWrite> lock(gRtpcLock);
    for (unsigned int i = gRtpcUsed - 1; i != 0xffffffff; --i) {
        SRtpc &rtpc = gRtpcs[i];
        AK::SoundEngine::Query::RTPCValue_type type = rtpc.type;
        AKRESULT res = AK::SoundEngine::Query::GetRTPCValue(rtpc.id.name, rtpc.id.goid, rtpc.value, type);
        rtpc.valid = res == AK_Success && type != AK::SoundEngine::Query::RTPCValue_Unavailable;
    }
}

int CWwiseSoundPlayer::Initialize(CFlagsT<unsigned int, 1> flags) {
    RAD_CHECK(CSoundPlayer::Initialize(flags));
    CGlobal<CWwiseEngine>::InitData();
    CGlobal<CWwiseEngine> engine(0);
    RAD_CHECK(engine->Initialize(flags));
    AkInitSettings initSettings;
    AkPlatformInitSettings platformInitSettings;
    AK::SoundEngine::GetDefaultInitSettings(initSettings);
    AK::SoundEngine::GetDefaultPlatformInitSettings(platformInitSettings);
    RAD_CHECK(engine->ApplySettings(initSettings, platformInitSettings));
    RAD_CHECK(engine->ApplyPlatformSettings(platformInitSettings));
    if (flags.True(1))
        initSettings.settingsMainOutput.channelConfig.uChannelMask = AK_SPEAKER_SETUP_STEREO;
    else if (flags.True(2))
        initSettings.settingsMainOutput.channelConfig.uChannelMask = AK_SPEAKER_SETUP_5POINT1;
    CVR::DetectRiftHeadphones(initSettings, platformInitSettings);
    RAD_CHECK_WWISE(AK::SoundEngine::Init(&initSettings, &platformInitSettings), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 374);
    AkMusicSettings musicinit;
    AK::MusicEngine::GetDefaultInitSettings(musicinit);
    RAD_CHECK_WWISE(AK::MusicEngine::Init(&musicinit), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 379);
    RAD_CHECK(engine->RegisterPlugins());
    listener2d = CreatePresence<CSoundListener>(CSoundListener::Identity_(), 0);
    CWwiseSoundListener *listener = static_cast<CWwiseSoundListener *>(listener2d.operator->());
    listener->InitializeAs2D();
    listener->RemoveSpatialization();
    emitter2d = CreatePresence<CSoundEmitter>(CSoundEmitter::Identity_(), 0);
    CSoundEmitter *emitter = emitter2d.operator->();
    emitter->SetSoundPlayer(this);
    emitter->InitializeAs2D();
    AkPanningRule rule = ToWwisePanningRule(panningmode);
    RAD_CHECK_WWISE(AK::SoundEngine::SetPanningRule(rule), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 403);
    SArchiveCb callback;
    callback.load = NewBankCb;
    callback.unload = DeleteBankCb;
    callback.cookie = this;
    CGlobal<CArchiveCallbackRegistry>(0)->RegisterCallback(CWWiseSoundBankResource::AssetType_(ePrimarySubType), callback);
    gRtpcUsed = 0;
    for (unsigned int i = 0; i < 32; ++i)
        gRtpcs[i].hidx = i;
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterGlobalCallback(WwiseGlobalCallback), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 417);
    return 0;
}
}

namespace NRadEngine {
int CWwiseSoundPlayer::Shutdown() {
    RAD_CHECK_WWISE(AK::SoundEngine::UnregisterGlobalCallback(WwiseGlobalCallback), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 427);
    gRtpcUsed = 0;
    RAD_CHECK_RETURN(CSoundPlayer::Shutdown());
    CGlobal<CArchiveCallbackRegistry> callbacks(0);
    callbacks->UnregisterCallback(CWWiseSoundBankResource::AssetType_(ePrimarySubType));
    AK::SoundEngine::StopAll();
    RAD_ASSERT_LOG(emitter2d.Valid());
    if (emitter2d.Valid()) {
        emitter2d->Shutdown();
        ReleasePresence(emitter2d.Instance());
        emitter2d = CCachedTarget<CSoundEmitter>(nullptr);
    }
    RAD_ASSERT_LOG(listener2d.Valid());
    if (listener2d.Valid()) {
        listener2d->Shutdown();
        ReleasePresence(listener2d.Instance());
        listener2d = CCachedTarget<CSoundListener>(nullptr);
    }
    AK::MusicEngine::Term();
    AK::SoundEngine::Term();
    CGlobal<CWwiseEngine> engine(0);
    RAD_CHECK_RETURN(engine->Shutdown());
    CGlobal<CWwiseEngine>::ShutdownData();
    return 0;
}
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::IsParameterValid(TParamRequestHandle handle) const {
    CReadLockerT<CLockReadWrite> lock(gRtpcLock);
    return handle.index < 32 && gRtpcHandles[handle.index].index != 0xffffffff && gRtpcHandles[handle.index].gen == handle.gen;
}
}

namespace NRadEngine {

TParamRequestHandle CWwiseSoundPlayer::RegisterParameterRequest(CSoundSymbol name, unsigned int objectid) {
    SRtpc::SId id;
    id.name = name;
    id.goid = objectid != 0xffffffff ? objectid : AK_INVALID_GAME_OBJECT;
    {
        CReadLockerT<CLockReadWrite> lock(gRtpcLock);
        for (unsigned int i = 0; i < gRtpcUsed; ++i) {
            if (gRtpcs[i].id == id) {
                TParamRequestHandle handle;
                handle.index = gRtpcs[i].hidx;
                handle.gen = gRtpcHandles[gRtpcs[i].hidx].gen;
                return handle;
            }
        }
        if (gRtpcUsed >= 32) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Exhausted available slots for RTPC queries. Fetch a programmer."); } while (0);
            return TParamRequestHandle();
        }
    }
    CWriteLockerT<CLockReadWrite> lock(gRtpcLock);
    SRtpc &rtpc = gRtpcs[gRtpcUsed];
    rtpc.id = id;
    rtpc.value = 0.0f;
    rtpc.valid = 0;
    rtpc.type = objectid != 0xffffffff ? AK::SoundEngine::Query::RTPCValue_GameObject : AK::SoundEngine::Query::RTPCValue_Global;
    gRtpcHandles[rtpc.hidx].index = gRtpcUsed;
    ++gRtpcUsed;
    TParamRequestHandle handle;
    handle.index = rtpc.hidx;
    handle.gen = gRtpcHandles[rtpc.hidx].gen;
    return handle;
}
}

namespace NRadEngine {
void CWwiseSoundPlayer::UnregisterParameterRequest(TParamRequestHandle handle) {
    if (!IsParameterValid(handle)) {
        return;
    }
    CWriteLockerT<CLockReadWrite> lock(gRtpcLock);
    TParamRequestHandle &slot = gRtpcHandles[handle.index];
    --gRtpcUsed;
    if (slot.index != gRtpcUsed) {
        swap(gRtpcs[slot.index], gRtpcs[gRtpcUsed]);
        gRtpcHandles[gRtpcs[slot.index].hidx].index = slot.index;
    }
    slot.index = 0xffffffff;
    ++gRtpcHandles[handle.index].gen;
}
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::RetrieveParameter(TParamRequestHandle handle, float &value) const {
    if (!IsParameterValid(handle)) {
        return 0;
    }
    CReadLockerT<CLockReadWrite> lock(gRtpcLock);
    unsigned int idx = gRtpcHandles[handle.index].index;
    if (!gRtpcs[idx].valid) {
        return 0;
    }
    value = gRtpcs[idx].value;
    return 1;
}
}

namespace NRadEngine {
int CWwiseSoundPlayer::Update(float dt) {
    int result = CSoundPlayer::Update(dt);
    if (result) {
        return result;
    }
    if (emitter2d.Valid()) {
        emitter2d->Update();
    }
    RAD_CHECK_WWISE(AK::SoundEngine::RenderAudio(), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 600);
    return 0;
}
}

namespace NRadEngine {
int CWwiseSoundPlayer::ThreadUpdate() {
    int result = CSoundPlayer::ThreadUpdate();
    if (result) {
        return result;
    }
    RAD_CHECK_WWISE(AK::SoundEngine::RenderAudio(), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundplayer.cpp", 609);
    return 0;
}
}

namespace NRadEngine {
void CWwiseSoundPlayer::SetLanguage(unsigned int id) { CGlobal<CWwiseEngine> engine(0); engine->languageid = id; }
}

namespace NRadEngine {
SSoundHandle *CWwiseSoundPlayer::Play2DSound(CSoundSymbol name, float rampin, unsigned int restart, unsigned int starttime, unsigned int interpolation)
{
    if (!emitter2d.Valid())
        return 0;
    SSoundHandle *handle = emitter2d->CreateSound(name, 1);
    handle->sound->Play(rampin, restart, starttime, interpolation);
    return handle;
}
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::SetState(CSoundSymbol group, CSoundSymbol state) {
    AKRESULT res = AK::SoundEngine::SetState(group, state);
    if (OutputWwiseError(res)) {
        OutputError(SoundSymbolError(group, "setting state", "state group"), NWriteLog::eError);
        OutputError(SoundSymbolError(state, "setting state", "state"), NWriteLog::eError);
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
CSoundSymbol CWwiseSoundPlayer::GetState(CSoundSymbol group) const {
    AkStateID state = 0;
    AKRESULT res = AK::SoundEngine::Query::GetState(group, state);
    if (OutputWwiseError(res)) {
        OutputError(SoundSymbolError(group, "fetching state", "switch group"), NWriteLog::eError);
        return CSoundSymbol(0);
    }
    return CSoundSymbol(state);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::SetParameter(CSoundSymbol parameter, float value, float transition) {
    return SetWwiseParameter(parameter, 0xffffffff, value, transition, 0);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::ResetParameter(CSoundSymbol s, float f) { return ResetWwiseParameter(s, 0xffffffff, f, 0); }
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::SendSoundEvent(CSoundSymbol event, unsigned int) {
    CGlobal<CWwiseEngine> engine(0);
    unsigned int playingid;
    if (OutputError(engine->PostSoundEvent(event, 0, CFlagsT<unsigned int, 1>(0), 0, 0, 0, playingid), NWriteLog::eError))
        return 0;
    return 1;
}
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::SetSwitch2D(CSoundSymbol group, CSoundSymbol switch_) { return emitter2d->SetSwitch(group, switch_); }
}

namespace NRadEngine {
CSoundSymbol CWwiseSoundPlayer::GetSwitch2D(CSoundSymbol name) const { return emitter2d->GetSwitch(name); }
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::ResetSwitch2D(CSoundSymbol group) { return emitter2d->ResetSwitch(group); }
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::SetParameter2D(CSoundSymbol name, float val, float transtime) { return emitter2d->SetParameter(name, val, transtime); }
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::ResetParameter2D(CSoundSymbol name, float transtime) { return emitter2d->ResetParameter(name, transtime); }
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::Trigger2D(CSoundSymbol name) { return emitter2d->Trigger(name); }
}

namespace NRadEngine {
unsigned int CWwiseSoundPlayer::SendSoundEvent2D(CSoundSymbol evnt, unsigned int starttime) { if (evnt == 0u) return 0; return emitter2d->SendSoundEvent(evnt, starttime); }
}

namespace NRadEngine {
void CWwiseSoundPlayer::Pause(CSoundSymbol s) { CSoundPlayer::Pause(s); AK::SoundEngine::PostEvent(s, 0, 0, 0, 0, 0, 0, 0); }
}

namespace NRadEngine {
void CWwiseSoundPlayer::Resume(CSoundSymbol s) { CSoundPlayer::Resume(0u); AK::SoundEngine::PostEvent(s, 0, 0, 0, 0, 0, 0, 0); }
}

namespace NRadEngine {
void CWwiseSoundPlayer::StopAll(CSoundSymbol s, float) { AK::SoundEngine::PostEvent(s, 0, 0, 0, 0, 0, 0, 0); }
}

namespace NRadEngine {
void CWwiseSoundPlayer::SetVolume(float v) { volume = v; SetParameter(SSoundGameSyncs::kMasterVolume, v * volumefade, 0.1f); }
}

namespace NRadEngine {
float CWwiseSoundPlayer::Volume() const { return volume; }
}

namespace NRadEngine {
void CWwiseSoundPlayer::SetMusicVolume(float v) { musicvolume = v; SetParameter(SSoundGameSyncs::kMusicVolume, v * volumefade, 0.1f); }
}

namespace NRadEngine {
float CWwiseSoundPlayer::MusicVolume() const { return musicvolume; }
}

namespace NRadEngine {
void CWwiseSoundPlayer::SetSFXVolume(float v) { sfxvolume = v; SetParameter(SSoundGameSyncs::kSFXVolume, v * volumefade, 0.1f); }
}

namespace NRadEngine {
float CWwiseSoundPlayer::SFXVolume() const { return sfxvolume; }
}

namespace NRadEngine {
void CWwiseSoundPlayer::SetVoiceVolume(float v) { voicevolume = v; SetParameter(SSoundGameSyncs::kVoiceVolume, v * volumefade, 0.1f); }
}

namespace NRadEngine {
float CWwiseSoundPlayer::VoiceVolume() const { return voicevolume; }
}

namespace NRadEngine {
void CWwiseSoundPlayer::SetGlobalRampInVolume(float v) { volumefade = v; SetParameter(SSoundGameSyncs::kMasterVolume, v * volume, 0.0f); }
}

namespace NRadEngine {
float CWwiseSoundPlayer::GlobalRampInVolume() const { return volumefade; }
}

namespace NRadEngine {
void CWwiseSoundPlayer::RestoreDefaultValues() {
    CSoundPlayer::RestoreDefaultValues();
    AkPanningRule rule = ToWwisePanningRule(panningmode);
    AKRESULT res = AK::SoundEngine::SetPanningRule(rule);
    OutputWwiseError(res);
    SetVolume(1.0f);
    SetMusicVolume(1.0f);
    SetVoiceVolume(1.0f);
    SetSFXVolume(1.0f);
}
}

namespace NRadEngine {
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSound,::NRadEngine::CSound,::NRadEngine::CFactory> * CWwiseSoundPlayer::wwisesound3dfactory;
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSoundEmitter,::NRadEngine::CSoundEmitter,::NRadEngine::CFactory> * CWwiseSoundPlayer::wwisesoundemitterfactory;
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSoundPlayer,::NRadEngine::CSoundPlayer,::NRadEngine::CFactory> * CWwiseSoundPlayer::wwisesoundplayerfactory;
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSoundListener,::NRadEngine::CSoundListener,::NRadEngine::CFactory> * CWwiseSoundPlayer::wwisesoundlistenerfactory;
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseAudioInputCallbackRegistry,::NRadEngine::CAudioInputCallbackRegistry,::NRadEngine::CFactory> * CWwiseSoundPlayer::wwiseaudioinputcbregfactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CWWiseSoundBankResource,::NRadEngine::CFactory> * CWwiseSoundPlayer::wwisebankresourcefactory;
}

void NRadEngine::CWwiseSoundPlayer::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CSoundPlayer::Category_(); a1 = ::NRadEngine::CSoundPlayer::Identity_(); } else ::NRadEngine::CSoundPlayer::StaticParentInfo(a0, a1, a2 - 1); }
