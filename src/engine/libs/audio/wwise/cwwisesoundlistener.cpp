#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "audio/wwise/cwwisesoundlistener.h"
#include "engine/libs/events/ceventreg.h"
#include "audio/csoundlistener.h"
#include "essentials/csymbol64.h"
#include "audio/wwise/cwwiseengine.h"
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/audio/wwise/cwwisesoundlistener.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/wwise/cwwiseutils.h"
#include "engine/libs/audio/wwise/wwiseresulttranslator.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c44matrix.h"
#include <AK/SoundEngine/Common/AkSoundEngine.h>

namespace NRadEngine {
CWwiseSoundListener::CWwiseSoundListener(const CPresenceTaggedInit &data)
    : CSoundListener(data),
      index(0xffffffff),
      previoustransform(C3Vector(0.0f), CQuaternion(), 1.0f),
      positionspring(0.0f),
      orientationspring(0.0f),
      pad(0) {
    framestointerpolate = 0;
}
}

namespace NRadEngine {
static unsigned int GrabWwiseListenerIndex(::NRadEngine::CWwiseEngine *engine)
{
    for (unsigned int i = 0; i < 7; ++i)
    {
        unsigned int mask = 1u << i;
        if (engine->activelisteners.False(mask))
        {
            engine->activelisteners.Set(mask);
            return i;
        }
    }
    return (unsigned int)-1;
}

void CWwiseSoundListener::Initialize()
{
    CSoundListener::Initialize();

    if (index == (unsigned int)-1)
        index = GrabWwiseListenerIndex(CGlobal<CWwiseEngine>(0).operator->());

    framestointerpolate = 0;

    if (CGlobal<CEventReg>::Valid())
    {
        CSymbol64 context = RAD_SYM("SoundListenerCameraCut");
        CSymbol64 event = RAD_SYM("camera_cut");
        CGlobal<CEventReg>(0)->CreateEventTarget(event, this, context);
    }
}
}

namespace NRadEngine {
void CWwiseSoundListener::Shutdown() {
    if (index != 0xffffffff) {
        CGlobal<CWwiseEngine> engine(0);
        engine->ReleaseListenerIndex(index);
        index = 0xffffffff;
    }
    if (CGlobal<CEventReg>::Valid())
        CGlobal<CEventReg>(0)->DeleteEventTarget(RAD_SYM("camera_cut"), this, RAD_SYM("SoundListenerCameraCut"));
    CSoundListener::Shutdown();
}
}

namespace NRadEngine {
void CWwiseSoundListener::Event(const CEvent &, const CEventParms &, CSymbol64 context) {
    if (context == RAD_SYM("SoundListenerCameraCut")) {
        CSoundPlayer *soundsystem = CGlobal<CEngine>::Instance()->SoundSystem();
        if (soundsystem)
            framestointerpolate = soundsystem->FramesToInterpolate();
        positionspring.Reset(previoustransform.T());
        orientationspring.Reset(previoustransform.R());
        positionspring.SetSmoothTime(framestointerpolate * 33.0f * 0.001f);
        orientationspring.SetSmoothTime(framestointerpolate * 33.0f * 0.001f);
    }
}
}

namespace NRadEngine {
void CWwiseSoundListener::OnSimulationAfter(float elapsed) {
    RAD_ASSERT_LOG(index != (unsigned int)-1);
    CSoundListener::OnSimulationAfter(elapsed);
    if (framestointerpolate != 0xffffffff) {
        CTransfQ trans(C3Vector(0.0f), CQuaternion(), 1.0f);
        trans.From(FlattenedWorldTransform());
        positionspring.SetGoal(trans.T());
        orientationspring.SetGoal(trans.R());
        positionspring.TimeStep(CGlobal<CClock>::Instance()->TimeDelta());
        orientationspring.TimeStep(CGlobal<CClock>::Instance()->TimeDelta());
        --framestointerpolate;
        AkListenerPosition akposition;
        ToWwiseVector(akposition.Position, positionspring.Current());
        ToWwiseVector(akposition.OrientationTop, orientationspring.Current().LeftMultUnitY());
        ToWwiseVector(akposition.OrientationFront, orientationspring.Current().LeftMultUnitZ());
        AKRESULT res = AK::SoundEngine::SetListenerPosition(akposition, index);
        OutputWwiseError(res);
        RAD_ASSERT(!OutputWwiseError(res));
        CSoundPlayer *soundsystem = CGlobal<CEngine>::Instance()->SoundSystem();
        if (soundsystem && soundsystem->PrintListenerPosition()) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "    INTERP POS %f\t%f\t%f", positionspring.Current().x, positionspring.Current().y, positionspring.Current().z); } while (0);
        }
        if (soundsystem && soundsystem->PrintListenerOrientation()) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "    INTERP ORI %f\t%f\t%f", orientationspring.Current().LeftMultUnitZ().x,
                                orientationspring.Current().LeftMultUnitZ().y, orientationspring.Current().LeftMultUnitZ().z); } while (0);
        }
    } else {
        const C44Matrix &mat = FlattenedWorldTransform();
        AkListenerPosition akposition;
        ToWwiseVector(akposition.Position, GetPosition());
        ToWwiseVector(akposition.OrientationTop, mat.Row1AsVec3());
        ToWwiseVector(akposition.OrientationFront, mat.Row2AsVec3());
        AKRESULT res = AK::SoundEngine::SetListenerPosition(akposition, index);
        OutputWwiseError(res);
        RAD_ASSERT(!OutputWwiseError(res));
        CSoundPlayer *soundsystem = CGlobal<CEngine>::Instance()->SoundSystem();
        if (soundsystem && soundsystem->PrintListenerPosition()) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "           POS %f\t%f\t%f", GetPosition().x, GetPosition().y, GetPosition().z); } while (0);
        }
        if (soundsystem && soundsystem->PrintListenerOrientation()) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "           ORI %f\t%f\t%f", mat.Row2AsVec3().x,
                                mat.Row2AsVec3().y, mat.Row2AsVec3().z); } while (0);
        }
    }
    previoustransform.From(FlattenedWorldTransform());
}
}

namespace NRadEngine {
void CWwiseSoundListener::InitializeAs2D()
{
    CSoundListener::Initialize();
    index = 7;
}
}

namespace NRadEngine {
void CWwiseSoundListener::RemoveSpatialization()
{
    AK::SoundEngine::SetListenerSpatialization(index, false, AkChannelConfig());
}
}
