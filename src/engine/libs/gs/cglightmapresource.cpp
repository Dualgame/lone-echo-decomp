#include "resource/cresource.h"
#include "gs/data/cglightmapdata.h"
#include "gs/cglightmapresource.h"

namespace NRadEngine {
void CGLightMapResource::Reset()
{
    data.Reset();
}
}

#include "error/errormacros.h"
namespace NRadEngine {
int CGLightMapResource::Load(SResourceLoadContext &context)
{
    RAD_RETURN_ON_ERROR(data.AttachToStream(context.data[0]));
    return 0;
}
}

namespace NRadEngine {
const CGLightMapData &CGLightMapResource::Data() const { return data; }
}
