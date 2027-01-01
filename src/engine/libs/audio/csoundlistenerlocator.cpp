#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "audio/csoundplayer.h"
#include "engine/cengine.h"
#include "essentials/cglobal.h"
#include "audio/csoundlistenerlocator.h"

namespace NRadEngine {
CSoundListenerLocator::CSoundListenerLocator(const CPresenceTaggedInit &init) : CSoundObject(init) {
    name = RAD_SYM("ListenerLocator");
}
}

namespace NRadEngine {
CSoundListenerLocator::~CSoundListenerLocator() {
    CSoundPlayer *player = CGlobal<CEngine, 0>::Instance()->SoundSystem();
    if (player)
        player->RemoveListenerLocator(this);
}
}

namespace NRadEngine {
void CSoundListenerLocator::Initialize() {
    CSoundObject::Initialize();
    SetNoParentDelete(1);
}
}

namespace NRadEngine {
void CSoundListenerLocator::Shutdown()
{
    CSoundObject::Shutdown();
    if (CSoundPlayer *player = CGlobal<CEngine>::Instance()->SoundSystem())
        player->RemoveListenerLocator(this);
}
}

namespace NRadEngine {
SUpdateIdx CSoundListenerLocator::AddToUpdateList() { return UpdateLists().AddNode(this); }
}

namespace NRadEngine {
void CSoundListenerLocator::OnSimulationAfter(float) {
    UpdateNodePosition();
    if (flags.True(4))
        nodeposition = pos;
}
}
