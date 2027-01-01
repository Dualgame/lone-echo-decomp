#include "gs/cglensflareresource.h"
#include "engine/libs/numerics/srbftypes.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
void CGLensFlareResource::Reset() { flaredata = nullptr; }
}

namespace NRadEngine {
int CGLensFlareResource::Load(SResourceLoadContext& context) {
    char* data = nullptr;
    int err = context.data[0].Attach(data, 0xad8);
    if (err) return err;
    flaredata = reinterpret_cast<CGLensFlareData*>(data);
    return 0;
}
}

namespace NRadEngine {
void CGLensFlareResource::AddDebugTweaks() {}
}
