#include "engine/libs/audio/cstubsound.h"
namespace NRadEngine {
CStubSound::CStubSound(const CPresenceTaggedInit &data) : CSound(data), progress(0.0f), _pad(0)
{
}
}
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
