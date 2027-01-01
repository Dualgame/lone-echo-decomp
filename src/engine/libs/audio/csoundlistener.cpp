#include "audio/csoundlistener.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"

namespace NRadEngine {
CSoundListener::CSoundListener(const CPresenceTaggedInit &i) : CSoundObject(i), pos(0.0f) {}
}

#include "audio/csoundplayer.h"
#include "engine/cengine.h"
#include "essentials/cglobal.h"

namespace NRadEngine {
CSoundListener::~CSoundListener()
{
    CSoundPlayer *player = CGlobal<CEngine>::Instance()->SoundSystem();
    if (player)
        player->RemoveListener(this);
}
}

namespace NRadEngine {
void CSoundListener::Initialize() { status.flags[0] |= 4; }
}
namespace NRadEngine {
void CSoundListener::Shutdown()
{
    CSoundObject::Shutdown();
    if (CSoundPlayer *player = CGlobal<CEngine>::Instance()->SoundSystem())
        player->RemoveListener(this);
}
}

#include "engine/libs/audio/csoundlistener.h"
#include "engine/libs/scene/cupdatelists.h"
namespace NRadEngine {
SUpdateIdx CSoundListener::AddToUpdateList() { return UpdateLists().AddNode(this); }
}

namespace NRadEngine {
void CSoundListener::OnSimulationAfter(float elapsed) {
    UpdateNodePosition();
    if (flags.True(4))
        nodeposition = pos;
}
}
