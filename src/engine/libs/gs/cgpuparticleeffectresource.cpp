#include "resource/cresource.h"
#include "essentials/cstream.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"
#include "gs/cgpuparticleeffectresource.h"
#include "essentials/callocatorselect.h"
#include "gs/cgbuffer.h"

namespace NRadEngine {
void CGPUParticleEffectResource::Reset()
{
    for (unsigned __int64 i = 0; i < shapeoffsets.Used(); ++i)
        shapeoffsets[i].Shutdown();
    {
        CAllocatorSelect sel_(shapeoffsets.allocator);
        shapeoffsets.iused = 0;
    }
    data.Shutdown();
}
}

namespace NRadEngine {
int CGPUParticleEffectResource::Load(SResourceLoadContext &context)
{
    CStream &stream = context.data[0];
    char *mem = 0;
    RAD_RETURN_ON_ERROR(stream.Attach(mem, 0));
    RAD_RETURN_ON_ERROR(data.AttachToStream(stream));
    const unsigned __int64 numsystems = data.systems.Used();
    shapeoffsets.Grow((const CGBuffer *)0, numsystems);
    for (unsigned __int64 i = 0; i < numsystems; ++i) {
        SGTypedBufferInit bspriteshapeoffsinit;
        bspriteshapeoffsinit.numelements = 64;
        bspriteshapeoffsinit.format = eR32eUINT;
        bspriteshapeoffsinit.dynamic = 0;
        bspriteshapeoffsinit.name = "GPU bsprite shape offsets";
        bspriteshapeoffsinit.data = data.systems[i].billboard.shapeoffsets;
        shapeoffsets[i].Initialize(bspriteshapeoffsinit, CMemoryContext::Gpu());
    }
    return 0;
}
}

namespace NRadEngine {
void CGPUParticleEffectResource::AddDebugTweaks() {}
}
