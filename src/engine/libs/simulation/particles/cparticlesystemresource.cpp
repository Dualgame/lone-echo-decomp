#include "simulation/particles/cparticlesystemresource.h"
#include "simulation/particles/cparticlesystemdata.h"
#include "engine/libs/gs/cgresourcetracker.h"
namespace NRadEngine {
void CParticleSystemResource::Reset() { data = nullptr; }
}

namespace NRadEngine {
int CParticleSystemResource::Load(SResourceLoadContext &context) {
    char *memory = 0;
    int erval = context.data[0].Attach(memory, sizeof(CParticleSystemData));
    if (erval)
        return erval;
    data = (CParticleSystemData *)memory;
    return 0;
}
}
namespace NRadEngine {
void CParticleSystemResource::AddDebugTweaks() {}
}
