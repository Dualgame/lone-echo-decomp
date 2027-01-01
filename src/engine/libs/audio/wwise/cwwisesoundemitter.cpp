#include "engine/libs/audio/wwise/cwwisesoundemitter.h"
#include "engine/libs/audio/csoundplayer.h"
#include "audio/wwise/cwwisesoundemitter.h"
#include "numerics/c34matrix.h"
#include "numerics/c44matrix.h"
#include "nodes/cnode3d.h"
#include "presence/cpresencetagged.h"
#include "audio/csoundemitter.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "scene/c3dscenegraph.h"
#include "audio/soundgamesyncs.h"
#include "engine/libs/audio/soundgamesyncs.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/audio/soundtypes.h"
#include "engine/libs/audio/wwise/cwwiseutils.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/audio/wwise/wwiseresulttranslator.h"
#include "engine/libs/gs/cgsceneresource.h"
#include <AK/SoundEngine/Common/AkSoundEngine.h>

namespace NRadEngine {
int CWwiseSoundEmitter::RegisterGameObject(const char *name, unsigned int listenermask) {
    RAD_ASSERT_LOG(objectid == 0xffffffff);
    CGlobal<CWwiseEngine> engine(0);
    objectid = engine->NextGameObjectId();
    const AkGameObjectID wwiseobjectid = objectid;
    AKRESULT res;
#ifdef GoldMaster_
    res = AK::SoundEngine::RegisterGameObj(wwiseobjectid, 1);
#else
    if (name)
        res = AK::SoundEngine::RegisterGameObj(wwiseobjectid, name);
    else
        res = AK::SoundEngine::RegisterGameObj(wwiseobjectid, "<Unnamed object>");
#endif
    RAD_CHECK_WWISE(res, RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundemitter.cpp", 56);
    RAD_CHECK_WWISE(AK::SoundEngine::SetActiveListeners(wwiseobjectid, listenermask),
                    RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundemitter.cpp", 65);
    return 0;
}
}
namespace NRadEngine {
int CWwiseSoundEmitter::SetListenerMask(unsigned int listenermask) {
    if (objectid != 0xffffffff) {
        AkGameObjectID wwiseobjectid = objectid;
        RAD_CHECK_WWISE(AK::SoundEngine::SetActiveListeners(wwiseobjectid, listenermask),
                        RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundemitter.cpp", 76);
    }
    return 0;
}
}

namespace NRadEngine {
int CWwiseSoundEmitter::UnregisterGameObject() {
    if (objectid != 0xffffffff) {
        RAD_CHECK_WWISE(AK::SoundEngine::UnregisterGameObj(stcast_<AkGameObjectID>(objectid)),
                        RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/wwise/cwwisesoundemitter.cpp", 87);
        objectid = 0xffffffff;
    }
    return 0;
}
}

namespace NRadEngine {
void CWwiseSoundEmitter::ApplyEmitterState(const C44Matrix &mat) {
    AKRESULT res;
    const C3Vector &orientation = mat.Row2AsVec3();
    if (interpolated) {
        AkSoundPosition akpositions[5];
        for (unsigned __int64 i = 0; i < interpolatedpositions.Used(); ++i) {
            ToWwiseVector(akpositions[i].Orientation, orientation);
            ToWwiseVector(akpositions[i].Position, interpolatedpositions[i]);
        }
        res = AK::SoundEngine::SetMultiplePositions(objectid, akpositions, (AkUInt16)interpolatedpositions.Used(),
                                                    AK::SoundEngine::MultiPositionType_MultiDirections);
    } else {
        AkSoundPosition akposition;
        ToWwiseVector(akposition.Orientation, orientation.Normalized());
        ToWwiseVector(akposition.Position, mat.Row3AsVec3());
        res = AK::SoundEngine::SetPosition(objectid, akposition);
    }
    OutputWwiseError(res);
}
}

namespace NRadEngine {
void CWwiseSoundEmitter::OnAttach() {
    if (parent->Category() == Category()) {
        C34Matrix mat;
        static_cast<CNode3D *>(parent)->ComputeLocalToWorld(mat);
        mat = C34Matrix(ToLocal()) * mat;
        ApplyEmitterState(mat);
    }
}
}

namespace NRadEngine {
CWwiseSoundEmitter::CWwiseSoundEmitter(const CPresenceTaggedInit &data)
    : CSoundEmitter(data)
    , switchvalues()
{
    interpolated = 0;
}
}

namespace NRadEngine {
void CWwiseSoundEmitter::Initialize(const char *name, unsigned int unmanaged, unsigned int listenermask) {
    CSoundEmitter::Initialize(name, unmanaged, listenermask);
    do {
        do { (void)!OutputError(RegisterGameObject(name, listenermask), NWriteLog::eError); } while (0);
    } while (0);
}
}

namespace NRadEngine {

void CWwiseSoundEmitter::Shutdown() {
    CSoundEmitter::Shutdown();
    OutputError(UnregisterGameObject(), NWriteLog::eError);
    switchvalues.Reset();
}
}

namespace NRadEngine {
void CWwiseSoundEmitter::OnSimulationAfter(float elapsed)
{
    ApplyEmitterState(C44Matrix(FlattenedWorldTransform()));
    return CSoundEmitter::OnSimulationAfter(elapsed);
}
}

namespace NRadEngine {
void CWwiseSoundEmitter::InitializeAs2D() {
    CSoundEmitter::InitializeAs2D();
    const char *pname = 0;
    CSoundEmitter::Initialize(pname, 0, CWwiseEngine::k2DListenerMask);
    do {
        do { (void)!OutputError(RegisterGameObject(pname, CWwiseEngine::k2DListenerMask), NWriteLog::eError); } while (0);
    } while (0);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::SetSwitch(CSoundSymbol group, CSoundSymbol val) {
    if (val == 0u)
        return ResetSwitch(group);
    AKRESULT res = AK_Success;
    unsigned __int64 keyindex;
    if (!switchvalues.FindKey(group, keyindex)) {
        switchvalues.AddKeyAtIndex(group, val, keyindex);
        res = AK::SoundEngine::SetSwitch(group, val, objectid);
    } else if ((unsigned int)switchvalues.GetValue(keyindex) != (unsigned int)val) {
        switchvalues.GetValue(keyindex) = val;
        res = AK::SoundEngine::SetSwitch(group, val, objectid);
    }
    if (OutputWwiseError(res)) {
        OutputError(SoundSymbolError(group, "setting switch", "switch group"), NWriteLog::eError);
        OutputError(SoundSymbolError(val, "setting switch", "switch"), NWriteLog::eError);
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
CSoundSymbol CWwiseSoundEmitter::GetSwitch(CSoundSymbol group) const {
    unsigned __int64 index;
    if (switchvalues.FindKey(group, index)) {
        return switchvalues.GetValue(index);
    }
    return CSoundSymbol(0);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::ResetSwitch(CSoundSymbol group) {
    AKRESULT res = AK_Success;
    unsigned __int64 keyindex;
    if (!switchvalues.FindKey(group, keyindex)) {
        switchvalues.AddKeyAtIndex(group, CSoundSymbol(0), keyindex);
        res = AK::SoundEngine::SetSwitch(group, 0, objectid);
    } else if ((unsigned int)switchvalues.GetValue(keyindex) != 0) {
        switchvalues.GetValue(keyindex) = CSoundSymbol(0);
        res = AK::SoundEngine::SetSwitch(group, 0, objectid);
    }
    if (OutputWwiseError(res)) {
        OutputError(SoundSymbolError(group, "resetting switch", "switch group"), NWriteLog::eError);
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::Trigger(CSoundSymbol trigger) {
    AKRESULT res = AK::SoundEngine::PostTrigger(trigger, objectid);
    if (OutputWwiseError(res)) {
        OutputError(SoundSymbolError(trigger, "playing trigger", "trigger"), NWriteLog::eError);
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::SetParameter(CSoundSymbol name, float val, float transtime) {
    return SetWwiseParameter(name, objectid, val, transtime, 0);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::ResetParameter(CSoundSymbol s, float t) { return ResetWwiseParameter(s, objectid, t, 0); }
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::SetAuxSendValues(const CTable<SReverbBusInfo> &values) {
    AkAuxSendValue akvalues[4];
    for (unsigned __int64 i = 0; i < values.Used(); ++i) {
        akvalues[i].auxBusID = values[i].bus;
        akvalues[i].fControlValue = values[i].controlvalue * reverbinfluence;
    }
    AKRESULT res = AK::SoundEngine::SetGameObjectAuxSendValues(objectid, akvalues, (AkUInt32)values.Used());
    return !OutputWwiseError(res);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::SetAuxSendValues(const CTable<SSoundAuxSend> &values, unsigned int blended) {
    AkAuxSendValue akvalues[4];
    for (unsigned __int64 i = 0; i < values.Used(); ++i) {
        akvalues[i].auxBusID = values[i].bus;
        if (blended)
            akvalues[i].fControlValue = values[i].blendedcontrolvalue * reverbinfluence;
        else
            akvalues[i].fControlValue = values[i].controlvalue * reverbinfluence;
    }
    AKRESULT res = AK::SoundEngine::SetGameObjectAuxSendValues(objectid, akvalues, (AkUInt32)values.Used());
    return !OutputWwiseError(res);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::ResetAuxSendValues() {
    AKRESULT res = AK::SoundEngine::SetGameObjectAuxSendValues(objectid, 0, 0);
    return !OutputWwiseError(res);
}
}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::SetObstructionOcclusion(float _obstruction, float _occlusion) {
    AKRESULT res = AK::SoundEngine::SetObjectObstructionAndOcclusion(objectid, listenermask, _obstruction, _occlusion);
    obstruction = _obstruction;
    occlusion = _occlusion;
    return !OutputWwiseError(res);
}
}

namespace NRadEngine {

unsigned int CWwiseSoundEmitter::SetVolume(float val) {
    return SetParameter(SSoundGameSyncs::kMasterVolume, val, 0.0f);
}

}

namespace NRadEngine {
unsigned int CWwiseSoundEmitter::SendSoundEvent(CSoundSymbol event, unsigned int externalid) {
    if (objectid == 0xffffffff) {
        return 1;
    }
    CGlobal<CWwiseEngine> engine(0);
    unsigned int playingid;
    OutputError(engine->PostSoundEvent(event, objectid, CFlagsT<unsigned int,1>(1), 0, 0, externalid, playingid), NWriteLog::eError);
    if (playingid == 0xffffffff) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error sending sound event %s", event.String()); } while (0);
        return 1;
    }
    return 0;
}
}
