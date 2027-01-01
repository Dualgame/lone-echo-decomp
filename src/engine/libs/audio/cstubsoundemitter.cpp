#include "audio/cstubsoundemitter.h"
#include "audio/csound.h"
#include "audio/csoundemitter.h"
#include "audio/cstubsound.h"
#include "audio/csoundplayer.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

namespace NRadEngine {
CStubSoundEmitter::CStubSoundEmitter(const CPresenceTaggedInit &data) : CSoundEmitter(data)
{
}
}

namespace NRadEngine {
void CStubSoundEmitter::OnSimulationAfter(float elapsed) {
    for (unsigned __int64 i = 0; i < sounds.Used(); i++) {
        CStubSound *sound = static_cast<CStubSound *>(sounds[i]->sound);
        if (sound->state == CSound::ePlaying) {
            unsigned __int64 cnt = sound->callbacks.Used();
            sound->state = CSound::eStopped;
            while (cnt) {
                --cnt;
                sound->callbacks[cnt].cb(sound, sound->callbacks[cnt].context);
            }
        }
    }
    CSoundEmitter::OnSimulationAfter(elapsed);
}
}
