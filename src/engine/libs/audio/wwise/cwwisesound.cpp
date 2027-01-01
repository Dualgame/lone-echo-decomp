#include "engine/libs/audio/wwise/cwwisesound.h"
#include "engine/libs/audio/csoundplayer.h"
#include "audio/wwise/cwwisesound.h"
#include "audio/symbols/csoundsymbol.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/audio/wwise/cwwisesoundemitter.h"
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/audio/wwise/cwwiseutils.h"
#include "engine/libs/audio/wwise/wwiseresulttranslator.h"
#include "engine/libs/essentials/cglobal.h"
#include <AK/SoundEngine/Common/AkSoundEngine.h>

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kErrorCode = RAD_SYM("CWwiseSound:");
}

namespace NRadEngine {
int CWwiseSound::PlayNotification(float rampin, unsigned int starttime, unsigned int interpolation) {
    if (emitterid == 0xffffffff || playid != 0xffffffff)
        return 0;
    CGlobal<CWwiseEngine> engine(0);
    int erval = engine->PostSoundEvent(name, emitterid, eventflags, SoundEventCB, this, starttime, playid);
    if (erval != 0)
        return erval;
    if (rampin > 0.0f) {
        RAD_CHECK_WWISE(AK::SoundEngine::ExecuteActionOnEvent( name, AK::SoundEngine::AkActionOnEventType_Pause, AkGameObjectID(emitterid), ToWwiseTimeMs(0.0f),
                            ToWwiseCurveInterpolation(interpolation) , playid ), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesound.cpp", 49);
        RAD_CHECK_WWISE(AK::SoundEngine::ExecuteActionOnEvent( name, AK::SoundEngine::AkActionOnEventType_Resume, AkGameObjectID(emitterid), ToWwiseTimeMs(rampin),
                            ToWwiseCurveInterpolation(interpolation) , playid ), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesound.cpp", 58);
    }
    return 0;
}
}

namespace NRadEngine {
int CWwiseSound::RestartNotification(float) {
    if (emitterid == 0xffffffff || playid == 0xffffffff)
        return 0;
    RAD_CHECK_WWISE(AK::SoundEngine::SeekOnEvent( name, AkGameObjectID(emitterid), 0.0f, false ),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesound.cpp", 76);
    return 0;
}
}

namespace NRadEngine {
int CWwiseSound::StopNotification(float rampout, unsigned int interpolation) {
    if (emitterid == 0xffffffff || playid == 0xffffffff)
        return 0;
    CancelSoundEventCallback();
    FinishedNotification();
    AK::SoundEngine::ExecuteActionOnEvent(name, AK::SoundEngine::AkActionOnEventType_Stop, AkGameObjectID(emitterid), ToWwiseTimeMs(rampout),
                                          ToWwiseCurveInterpolation(interpolation), playid);
    playid = 0xffffffff;
    return 0;
}
}

namespace NRadEngine {
int CWwiseSound::PauseNotification(float rampin, unsigned int interpolation) {
    if (emitterid == 0xffffffff || playid == 0xffffffff)
        return 0;
    RAD_CHECK_WWISE(AK::SoundEngine::ExecuteActionOnEvent( name, AK::SoundEngine::AkActionOnEventType_Pause, AkGameObjectID(emitterid), ToWwiseTimeMs(rampin),
                        ToWwiseCurveInterpolation(interpolation) , playid ), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesound.cpp", 129);
    return 0;
}
}

namespace NRadEngine {
int CWwiseSound::ResumeNotification(float rampin, unsigned int interpolation) {
    if (emitterid == 0xffffffff || playid == 0xffffffff)
        return 0;
    RAD_CHECK_WWISE(AK::SoundEngine::ExecuteActionOnEvent( name, AK::SoundEngine::AkActionOnEventType_Resume, AkGameObjectID(emitterid), ToWwiseTimeMs(rampin),
                        ToWwiseCurveInterpolation(interpolation) , playid ), RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesound.cpp", 149);
    return 0;
}
}

namespace NRadEngine {
void CWwiseSound::SoundEventCB(int type, void *info) {
    CWwiseSound *sound = static_cast<CWwiseSound *>(static_cast<AkCallbackInfo *>(info)->pCookie);
    switch (type) {
    case AK_EndOfEvent:
        sound->FinishedNotification();
        break;
    case AK_Duration:
        sound->durationinms = static_cast<AkDurationCallbackInfo *>(info)->fEstimatedDuration;
        break;
    }
}
}

namespace NRadEngine {
CWwiseSound::CWwiseSound(const CPresenceTaggedInit &data) : CSound(data), eventflags(0), durationinms(-1.0f) {
    playid = (unsigned int)-1;
    eventflags.Set(0x1);
    eventflags.Set(0x100000);
    eventflags.Set(0x8);
    emitterid = 0;
}
}

namespace NRadEngine {
void CWwiseSound::CancelSoundEventCallback() { AK::SoundEngine::CancelEventCallback(playid); }
}

namespace NRadEngine {
int CWwiseSound::Initialize(const SSoundInit &init) {
    int result = CSound::Initialize(init);
    if (result) {
        return result;
    }
    emitter = CCachedTarget<CWwiseSoundEmitter>(static_cast<CWwiseSoundEmitter *>(init.emitter));
    emitterid = emitter->ObjectID();
    playid = 0xffffffff;
    return 0;
}
}

namespace NRadEngine {
unsigned int CWwiseSound::QueryPlayTime(float &playtime, float &duration) {
    if (playid == (unsigned int)-1)
        return 0;
    __int64 playtimems = 0;
    __int64 durationms = 0;
    if (QueryPlayTimeInMs(playtimems, durationms))
    {
        playtime = playtimems / 1000.0f;
        duration = durationms / 1000.0f;
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CWwiseSound::QueryPlayTimeInMs(__int64 &playtimems, __int64 &extrapolatedptms) {
    if (playid == 0xffffffff)
        return 0;
    AkTimeMs extrapolatedptinms;
    AKRESULT res = AK::SoundEngine::GetSourcePlayPosition(playid, &extrapolatedptinms, true);
    if (res != AK_Success)
        return 0;
    AkTimeMs playtimeinms;
    res = AK::SoundEngine::GetSourcePlayPosition(playid, &playtimeinms, false);
    if (res != AK_Success)
        return 0;
    playtimems = playtimeinms;
    extrapolatedptms = extrapolatedptinms;
    return 1;
}
}

namespace NRadEngine {
unsigned int CWwiseSound::QueryDuration(float &duration)
{
    if (QueryDurationInMs(duration))
    {
        duration *= 0.001f;
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CWwiseSound::QueryDurationInMs(float& out) { if (durationinms < 0.0f) return 0; out = durationinms; return 1; }
}

namespace NRadEngine {
unsigned int CWwiseSound::SetParameter(CSoundSymbol name, float val, float transtime)
{
    return emitter.cache->SetParameter(name, val, transtime);
}
}

namespace NRadEngine {
unsigned int CWwiseSound::ResetParameter(CSoundSymbol name, float transtime)
{
    return emitter.cache->ResetParameter(name, transtime);
}
}

namespace NRadEngine {
unsigned int CWwiseSound::GetPlayID() { return playid; }
}
