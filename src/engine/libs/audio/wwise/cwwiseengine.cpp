#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "engine/libs/audio/caudioinputcallbackregistry.h"
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/audio/wwise/cwwisesoundbankresource.h"
#include "engine/libs/audio/wwise/cwwiselowlevelio.h"
#include "engine/libs/audio/wwise/cwwiseutils.h"
#include "engine/libs/audio/wwise/wwiseresulttranslator.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemoryelephant.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/os/csysmodule.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/threading/cthreaddata.h"
#include <AK/Plugin/AkAudioInputSourceFactory.h>
#include <AK/Plugin/AkCompressorFXFactory.h>
#include <AK/Plugin/AkFlangerFXFactory.h>
#include <AK/Plugin/AkGuitarDistortionFXFactory.h>
#include <AK/Plugin/AkHarmonizerFXFactory.h>
#include <AK/Plugin/AkMeterFXFactory.h>
#include <AK/Plugin/AkParametricEQFXFactory.h>
#include <AK/Plugin/AkPeakLimiterFXFactory.h>
#include <AK/Plugin/AkRoomVerbFXFactory.h>
#include <AK/Plugin/AkSilenceSourceFactory.h>
#include <AK/Plugin/AkSineSourceFactory.h>
#include <AK/Plugin/AkToneSourceFactory.h>
#include <AK/Plugin/AkTremoloFXFactory.h>
#include <AK/Plugin/AkVorbisFactory.h>
#include <AK/SoundEngine/Common/AkMemoryMgr.h>
#include <AK/SoundEngine/Common/AkModule.h>
#include <AK/SoundEngine/Common/AkSoundEngine.h>
#include <AK/SoundEngine/Common/AkStreamMgrModule.h>

namespace NRadEngine {
extern CWwiseLowLevelIO lowlevelio;
}
namespace NRadEngine {
CWwiseLowLevelIO lowlevelio;
}
namespace NRadEngine {
void AsyncBankLoadCB(AkUInt32, const void *, AKRESULT, AkMemPoolId, void *cookie) { CSysThread::AtomicDecrementVariable64((volatile __int64 *)cookie); }
}
namespace NRadEngine {
extern const unsigned __int64 kWwiseMemory;
}
namespace NRadEngine {
void AsyncBankUnloadCB(AkUInt32, const void *, AKRESULT, AkMemPoolId, void *cookie) { CSysThread::AtomicDecrementVariable64((volatile __int64 *)cookie); }
}

namespace NRadEngine {
int CWwiseEngine::InitMemory()
{
    AkMemSettings memSettings;
    memSettings.uMaxNumPools = 20;
    RAD_CHECK_WWISE(AK::MemoryMgr::Init(&memSettings), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 208);
    flags.Set(1);
    return 0;
}
}

namespace NRadEngine {
int CWwiseEngine::ShutdownMemory() {
    if (flags.True(1)) {
        flags.Clear(1);
        AK::MemoryMgr::Term();
    }
    return 0;
}
}

namespace NRadEngine {
CWwiseEngine::CWwiseEngine() : nextgameobjectid(1), activelisteners(0), flags(0), languageid(0), asyncloadcount(0), asyncunloadcount(0)
{
}
}

namespace NRadEngine {
CWwiseEngine::~CWwiseEngine()
{
    do { do { if (!OutputError(Shutdown(), NWriteLog::eError)) { } } while (0); } while (0);
}
}

namespace NRadEngine {

int CWwiseEngine::Initialize(CFlagsT<unsigned int, 1>)
{
    void *audiomem = CMemoryContext::System().Alloc(kWwiseMemory);
    allocator.Initialize(&CMemoryContext::System(), audiomem, kWwiseMemory, "Sys.Wwise", SElephantHeapSettings());
    RAD_RETURN_ON_ERROR(InitMemory());
    RAD_RETURN_ON_ERROR(InitStreaming());
    nextgameobjectid = 1;
    activelisteners = CFlagsT<unsigned int, 1>(0);
    CResource::RegisterAssetType(kEmptySymbol, CWWiseSoundBankResource::kStreamedFileResource, CWWiseSoundBankResource::Version_(), ePrimarySubType);
    return 0;
}
}

namespace NRadEngine {

int CWwiseEngine::Shutdown() {
    RAD_RETURN_ON_ERROR(ShutdownStreaming());
    RAD_RETURN_ON_ERROR(ShutdownMemory());
    CGlobal<CAudioInputCallbackRegistry>::ShutdownData();
    void *audiomem = allocator.Memory();
    allocator.Shutdown();
    CMemoryContext::System().Free(audiomem);
    return 0;
}
}

namespace NRadEngine {
#define RAD_REGISTER_WWISE_CODEC(id, name, file, line) \
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterCodec(AKCOMPANYID_AUDIOKINETIC, id, Create##name##FilePlugin, Create##name##BankPlugin), file, line)

int CWwiseEngine::RegisterPlugins() {
    if (flags.True(4))
        return 0;
    RAD_REGISTER_WWISE_CODEC(AKCODECID_VORBIS, Vorbis, RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 306);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeSource, AKCOMPANYID_AUDIOKINETIC, AKSOURCEID_SILENCE, CreateSilenceSource, CreateSilenceSourceParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 307);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeSource, AKCOMPANYID_AUDIOKINETIC, AKSOURCEID_SINE, CreateSineSource, CreateSineSourceParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 308);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeSource, AKCOMPANYID_AUDIOKINETIC, AKSOURCEID_TONE, CreateToneSource, CreateToneSourceParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 309);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_COMPRESSOR, CreateCompressorFX, CreateCompressorFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 310);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_METER, CreateMeterFX, CreateMeterFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 311);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_PARAMETRICEQ, CreateParametricEQFX, CreateParametricEQFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 312);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_PEAKLIMITER, CreatePeakLimiterFX, CreatePeakLimiterFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 313);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_ROOMVERB, CreateRoomVerbFX, CreateRoomVerbFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 314);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_TREMOLO, CreateTremoloFX, CreateTremoloFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 315);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_FLANGER, CreateFlangerFX, CreateFlangerFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 316);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_GUITARDISTORTION, CreateGuitarDistortionFX, CreateGuitarDistortionFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 318);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, AKEFFECTID_HARMONIZER, CreateHarmonizerFX, CreateHarmonizerFXParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 319);
    RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeSource, AKCOMPANYID_AUDIOKINETIC, AKSOURCEID_AUDIOINPUT, CreateAudioInputSource, CreateAudioInputSourceParams),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 323);
    CGlobal<CAudioInputCallbackRegistry>::InitData(CreatePresence<CAudioInputCallbackRegistry>(CAudioInputCallbackRegistry::Identity_(), 0));
    RAD_CHECK(LoadOculusSpatializerPlugin());
    return 0;
}
}
namespace NRadEngine {
extern const unsigned __int64 kWwiseDefaultMemPoolSize;
}
namespace NRadEngine {
extern const unsigned __int64 kWwiseLowLevelMemPoolSize;
}
namespace NRadEngine {
int CWwiseEngine::ApplySettings(AkInitSettings &settings, AkPlatformInitSettings &psettings)
{
    settings.uDefaultPoolSize = (unsigned int)kWwiseDefaultMemPoolSize;
    psettings.uLEngineDefaultPoolSize = (unsigned int)kWwiseLowLevelMemPoolSize;
    return 0;
}
}

namespace NRadEngine {
unsigned int CWwiseEngine::ComputeSoundHash(const char *name) { return AK::SoundEngine::GetIDFromString(name); }
}

namespace NRadEngine {
int CWwiseEngine::LoadOculusSpatializerPlugin() {
    const AkUInt32 AKEFFECTID_OCULUS = 266;
    const AkUInt32 AKEFFECTID_OCULUS_SPATIALIZER = 146;
    const AkUInt32 AKEFFECTID_OCULUS_SPATIALIZER_ATTACHMENT = 501;
    CFixedStringT<512> path;
    CSysInfo::GetExecutableDirectory(path);
    path += "/OculusSpatializer.dll";
    CFileSp::ResolvePathSeparator(path, 0);
    unsigned __int64 library = CSysModule::Load(path, 0, 1, 1);
    if (library) {
        typedef bool (*GetSoundEngineCallbacks)(unsigned short, unsigned short, AkCreatePluginCallback &, AkCreateParamCallback &);
        GetSoundEngineCallbacks getcallbacks;
        if (CSysModule::FindMethod(getcallbacks, library, "AkGetSoundEngineCallbacks")) {
            AkCreatePluginCallback CreateOculusFX;
            AkCreateParamCallback CreateOculusFXParams;
            getcallbacks(AKEFFECTID_OCULUS, AKEFFECTID_OCULUS_SPATIALIZER, CreateOculusFX, CreateOculusFXParams);
            RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeMixer, AKEFFECTID_OCULUS, AKEFFECTID_OCULUS_SPATIALIZER, CreateOculusFX, CreateOculusFXParams),
                            RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 383);
            getcallbacks(AKEFFECTID_OCULUS, AKEFFECTID_OCULUS_SPATIALIZER_ATTACHMENT, CreateOculusFX, CreateOculusFXParams);
            RAD_CHECK_WWISE(AK::SoundEngine::RegisterPlugin(AkPluginTypeEffect, AKEFFECTID_OCULUS, AKEFFECTID_OCULUS_SPATIALIZER_ATTACHMENT, 0, CreateOculusFXParams),
                            RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 388);
        } else
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 391, RAD_SYM("RAD:CODE ERROR"),
                                              "Oculus audio plugin failed to resolve callbacks address");
    }
    return 0;
}
}

namespace NRadEngine {
extern const unsigned __int64 kWwiseStreamingBufferSize;

int CWwiseEngine::InitStreaming()
{
    AkStreamMgrSettings stmSettings;
    AK::StreamMgr::GetDefaultSettings(stmSettings);
    AK::IAkStreamMgr *streamman = AK::StreamMgr::Create(stmSettings);
    RAD_ASSERT_LOG(streamman != 0);
    AkDeviceSettings settings;
    AK::StreamMgr::GetDefaultDeviceSettings(settings);
    settings.uSchedulerTypeFlags = AK_SCHEDULER_DEFERRED_LINED_UP;
    settings.uGranularity = 0x10000;
    settings.uIOMemorySize = (AkUInt32)kWwiseStreamingBufferSize;
    AKRESULT result = lowlevelio.Initialize(settings, 0);
    if (result != AK_Success)
        return TranslateWwiseResult("lowlevelio.Initialize(settings)", result, RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 427);
    flags.Set(2);
    return 0;
}
}
namespace NRadEngine {

int CWwiseEngine::ShutdownStreaming() {
    if (flags.True(2)) {
        flags.Clear(2);
        CGlobal<CStreamingIOProcessor> streaming(0);
        if (CGlobal<CStreamingIOProcessor>::Valid())
            streaming->WaitBarrier(eStreamingAudio);
        lowlevelio.Shutdown();
        if (AK::IAkStreamMgr::Get())
            AK::IAkStreamMgr::Get()->Destroy();
    }
    return 0;
}
}

namespace NRadEngine {
typedef void *vpointer;

int CWwiseEngine::LoadBank(CWWiseSoundBankResource &resource, CMemBlockA<16> *) {
    const CMemBlockA<16> &data = resource.Data();
    unsigned int bankid = resource.Header().bankid;
    const void *bankptr = data.Get();
    unsigned __int64 banksize = data.Size();
    CSysThread::AtomicIncrementVariable64(&asyncloadcount);
    AkBankID outbankid;
    RAD_CHECK_WWISE(AK::SoundEngine::LoadBank( bankptr, AkUInt32(banksize), AsyncBankLoadCB, (vpointer)&asyncloadcount, outbankid ),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 544);
    if (outbankid != bankid)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 548, RAD_SYM("RAD:DATA ERROR"),
                                          "Wwise sound bank ID mismatch, something went wrong");
    return 0;
}
}

namespace NRadEngine {
int CWwiseEngine::UnloadBank(CWWiseSoundBankResource &resource, CMemBlockA<16> *externalbank)
{
    const void *bankptr = resource.Data().Get();
    CSysThread::AtomicIncrementVariable64(&asyncunloadcount);
    OutputError(TranslateWwiseResult("AK::SoundEngine::UnloadBank( resource.Header().bankid, bankptr, AsyncBankUnloadCB, (vpointer)&asyncunloadcount )", AK::SoundEngine::UnloadBank(resource.Header().bankid, bankptr, AsyncBankUnloadCB, (void *)&asyncunloadcount), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 574), NWriteLog::eError);
    return 0;
}
}

namespace NRadEngine {
int CWwiseEngine::PostSoundEvent(CSoundSymbol name, unsigned int emitterid, CFlagsT<unsigned int, 1> eventflags, void (*callback)(int, void *), void *userdata,
                                 unsigned int starttime, unsigned int &playid) {
    playid = AK::SoundEngine::PostEvent(name, emitterid, eventflags.Flags(), (AkCallbackFunc)callback, userdata);
    if (playid == 0) {
        if (asyncloadcount > 0) {
            CThreadData<CTaskKernel, 0> kernel;
            while (asyncloadcount > 0) {
                if (kernel.Valid())
                    kernel->ExecuteTask(0);
            }
            playid = AK::SoundEngine::PostEvent(name, emitterid, eventflags.Flags(), (AkCallbackFunc)callback, userdata);
        }
        if (playid == 0) {
            playid = 0xffffffff;
            int erval = SoundSymbolError(name, "playing sound", "event");
            if (erval != 0)
                return erval;
        }
    }
    if (starttime)
        RAD_CHECK_WWISE(AK::SoundEngine::SeekOnEvent( name, emitterid, AkTimeMs(starttime), false), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwiseengine.cpp", 630);
    return 0;
}
}
