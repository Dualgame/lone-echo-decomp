#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
void CEngineConfig::InitPlatformDefaults() {
    const __int64 numlogicalcores = CSysInfo::GetNumberOfProcessors();
    const __int64 numphysicalcores = CSysInfo::GetNumPhysicalProcessors();
    if (numlogicalcores > numphysicalcores)
        numtaskthreads = (unsigned int)CMath::Max<__int64>(1, numphysicalcores - 1);
    else
        numtaskthreads = (unsigned int)CMath::Max<__int64>(1, numphysicalcores - 2);
}
}
