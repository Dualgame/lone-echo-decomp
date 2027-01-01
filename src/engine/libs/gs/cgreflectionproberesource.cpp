#include "gs/cgreflectionproberesource.h"
#include "gs/cgsurfacemanager.h"

namespace NRadEngine {
void CGReflectionProbeResource::Reset()
{
    data = 0;
    gpudata = 0;
    CGSurfaceManager::DestroyTexture(cubemaps, 0, 1);
}
}

#include "engine/libs/gs/cgreflectionproberesource.h"
#include "engine/libs/gs/data/cgreflectionprobedata.h"
#include "engine/libs/gs/cgreflectionprobes.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
int CGReflectionProbeResource::Load(SResourceLoadContext &context)
{
    CBinaryStreamInspectorAttach attach(context.data[0]);
    RAD_RETURN_ON_ERROR(attach.Fixup(data));
    const unsigned __int64 gpumemsize = data->metadata.gpumemsize;
    if (gpumemsize) {
        CStream &gpustream = context.data[1];
        RAD_RETURN_ON_ERROR(gpustream.Attach(gpumemsize, gpudata));
    }
    return CGReflectionProbes::InitCubemaps(data->metadata, gpudata, 0, cubemaps);
}
}
