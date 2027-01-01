#include "engine/libs/gs/cgvolumetriclightinstance.h"
#include "gs/cgvolumetriclightinstance.h"
#include "numerics/c3vector.h"
#include "numerics/c44matrix.h"
#include "gs/cgscenesetsdata.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgvolumetriclight.h"
#include "numerics/cmath.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CGVolumetricLightInstance::CGVolumetricLightInstance() : flags(0), camfadeposa(0.0f), camfadeposb(0.0f), fadevalue(0.0f), fadespeed(0.0f), intensitymultiplier(1.0f), baseprimarycolor(0.0f) {}

namespace NRadEngine {
CGVolumetricLightInstance::~CGVolumetricLightInstance() {}
}

namespace NRadEngine {
void CGVolumetricLightInstance::StartFade(unsigned int enable, float time)
{
    if (enable) {
        if (flags.False(0x10))
            fadevalue = 0.0f;
        fadespeed = 1.0f / time;
    } else {
        if (flags.False(0x10))
            fadevalue = 1.0f;
        fadespeed = -1.0f / time;
    }
    flags.Set(0x10);
}
}

namespace NRadEngine {
int CGVolumetricLightInstance::Initialize(CAllocator &allocator, const SGVolumetricLightParams &light_)
{
    hexlight = RAD_NEW_IN_(allocator, CGVolumeHexahedronLight)();
    RAD_RETURN_ON_ERROR(hexlight->Initialize(light_));
    baseprimarycolor.x = light_.primarycolor.x;
    baseprimarycolor.y = light_.primarycolor.y;
    baseprimarycolor.z = light_.primarycolor.z;
    flags.Set(0x20);
    return 0;
}
}

namespace NRadEngine {
int NRadEngine::CGVolumetricLightInstance::Shutdown(NRadEngine::CAllocator &allocator)
{
    int erval = hexlight->Shutdown();
    if (erval)
        return erval;

    NRadEngine::CAllocator *previous = NRadEngine::CMemoryContext::CurrentPtr();
    NRadEngine::CMemoryContext::SetCurrent(&allocator);
    allocator.Free(NRadEngine::CMemory::Destruct(hexlight));
    NRadEngine::CMemoryContext::SetCurrent(previous);
    hexlight = nullptr;
    return 0;
}
}

namespace NRadEngine {
void NRadEngine::CGVolumetricLightInstance::Update(const NRadEngine::C44Matrix &scenetranf, const NRadEngine::C3Vector &campos, const NRadEngine::CActiveSceneSets *activesets)
{
    flags.SetTo(1, 1, 0);

    unsigned int enabled = flags.True(0x20);
    if (enabled && intensitymultiplier - 1.1920929e-07f <= 0.0f)
        enabled = 0;

    const NRadEngine::SGVolumetricLightParams &params = hexlight->params;
    if (enabled && activesets && params.scenemask.mincount > 0 && flags.False(0x10))
        enabled = activesets->IsActiveInViewports(params.scenemask, 0xffffffff);

    if (!NRadEngine::CGRenderConfig::EnableVolumetrics())
        enabled = 0;

    flags.SetTo(4, enabled, 0);

    if (enabled) {
        hexlight->Update(scenetranf);
        NRadEngine::CGVolumeHexahedronLight *light = hexlight;
        NRadEngine::C3Vector primarycolor = baseprimarycolor * intensitymultiplier;
        light->params.primarycolor.x = primarycolor.x;
        light->params.primarycolor.y = primarycolor.y;
        light->params.primarycolor.z = primarycolor.z;
    }
}
}

namespace NRadEngine {
void CGVolumetricLightInstance::Update(float elapsedms) {
    intensitymultiplier = 1.0f;
    if (flags.True(0x10)) {
        fadevalue += fadespeed * elapsedms;
        if ((fadespeed > 0.0f && fadevalue > 1.0) || (fadespeed < 0.0f && fadevalue < 0.0f)) {
            fadevalue = 1.0f;
            fadespeed = 0.0f;
            flags.Clear(0x10);
        }
        intensitymultiplier *= fadevalue;
    }
}
}

namespace NRadEngine {
CBox CGVolumetricLightInstance::GetBoundingBox()
{
    return hexlight->BoundingBox();
}
}

namespace NRadEngine {
void CGVolumetricLightInstance::Render(CGRenderer &renderer, CGRenderCollector &rendercollector, unsigned int vpmask)
{
    flags.Clear(1);
    if (flags.False(4))
        return;
    unsigned int drawn = 0;
    hexlight->Render(renderer, rendercollector, vpmask, drawn);
}
}
