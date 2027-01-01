#include "engine/libs/essentials/cstream.h"
#include "engine/libs/gs/data/cglightmapdata.h"

namespace NRadEngine {
int CGLightMapData::AttachToStream(CStream &stream) {
    RAD_RETURN_ON_ERROR(lightmaps.AttachToStream(stream));
    return 0;
}
}

namespace NRadEngine {
void CGLightMapData::Reset() { lightmaps.Reset(); }
}
