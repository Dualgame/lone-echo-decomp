#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgreflectionprobes.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/gs/data/cgreflectionprobemetadata.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
static unsigned int ProbesValid(const SReflectionProbeMetaData &metadata)
{
    unsigned int valid = 1;
    const unsigned __int64 probecount = metadata.NumProbes();
    for (unsigned __int64 i = 0; i < probecount; i++) {
        if (metadata.mipcounts[i] == 0) {
            valid = 0;
            break;
        }
        unsigned __int64 probesize = 0;
        const unsigned __int64 gpuoffset = metadata.GetProbeOffset(i, probesize);
        if (gpuoffset == (unsigned __int64)-1 || probesize == 0) {
            valid = 0;
            break;
        }
    }
    return valid;
}
int CGReflectionProbes::InitCubemaps(const SReflectionProbeMetaData &metadata, char *gpudata, char *cpudata, SGTextureData &cubemaps)
{
    const unsigned __int64 probecount = metadata.NumProbes();
    const ETextureFormat fmt = (ETextureFormat)metadata.textureformat;
    const unsigned int probevalidationcheck = ProbesValid(metadata);
    if (probecount > 0 && probevalidationcheck == 1) {
        unsigned __int64 memsize = 0;
        cubemaps = CGSurfaceManager::CreateCubeTexture(256, fmt, 9, gpudata, memsize, probecount, 1, CMemoryContext::Gpu(), "probe map array");
    }
    return 0;
}
}
