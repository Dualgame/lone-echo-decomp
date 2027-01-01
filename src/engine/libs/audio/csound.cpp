#include "audio/csound.h"
#include "essentials/cmemorycontext.h"
#include "presence/cpresencetagged.h"
#include "error/errormacros.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "audio/symbols/csoundsymbol.h"

namespace NRadEngine {
NRadEngine::CSound::CSound(const NRadEngine::CPresenceTaggedInit& data)
    : CPresenceTagged(data)
    , callbacks(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , name(0)
    , state(eStopped)
    , flags(0)
    , _pad(0)
{
}
}

namespace NRadEngine {
CSound::~CSound() {}
}

namespace NRadEngine {
int CSound::Initialize(const SSoundInit &init) {
    name = init.name;
    if (init.killonfinish != 0) {
        flags.flags[0] |= 2;
        return 0;
    }
    flags.flags[0] &= ~0x2u;
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadEngine::CSound::Play(float rampin, unsigned int restart, unsigned int starttime, unsigned int interpolation)
{
    flags.Set(1);
    switch (state) {
    case ePaused:
        if (!NRadEngine::OutputError(ResumeNotification(rampin, interpolation), NWriteLog::eError)) {
            state = ePlaying;
            break;
        }
        {
            unsigned int sound = name.value;
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error resuming sound %u (%s)", sound, name.String()); } while (0);
        }
        return 0;
    case ePlaying:
        if (restart) {
            if (!NRadEngine::OutputError(RestartNotification(rampin), NWriteLog::eError))
                break;
            {
                unsigned int sound = name.value;
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error restarting sound %u (%s)", sound, name.String()); } while (0);
            }
            return 0;
        }
        break;
    case eStopped:
        if (!NRadEngine::OutputError(PlayNotification(rampin, starttime, interpolation), NWriteLog::eError)) {
            state = ePlaying;
            break;
        }
        {
            unsigned int sound = name.value;
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error playing sound %u (%s)", sound, name.String()); } while (0);
        }
        return 0;
    }
    callbacks.RemoveAll();
    return 1;
}
}

namespace NRadEngine {
void CSound::Pause(float rampout, unsigned int interpolation)
{
    if (state != ePlaying)
        return;
    if (!OutputError(PauseNotification(rampout, interpolation), NWriteLog::eError))
        state = ePaused;
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error pausing sound %u (%s)", (unsigned int)name, name.String()); } while (0);
}
}

namespace NRadEngine {
void CSound::Resume(float rampin, unsigned int interpolation)
{
    if (state != ePaused)
        return;
    if (!OutputError(ResumeNotification(rampin, interpolation), NWriteLog::eError))
        state = ePlaying;
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error resuming sound %u (%s)", (unsigned int)name, name.String()); } while (0);
}
}
namespace NRadEngine {
void CSound::Stop(float fadeout, unsigned int flags_)
{
    if (state != eStopped) {
        int erval = StopNotification(fadeout, flags_);
        if (!OutputError(erval, NWriteLog::eError))
            state = eStopped;
        else
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Error stopping sound %u (%s)", (unsigned int)name, name.String()); } while (0);
    }
}
}
