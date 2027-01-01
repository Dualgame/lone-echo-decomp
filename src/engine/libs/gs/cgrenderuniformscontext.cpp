#include "essentials/cmemorycontext.h"
#include "gs/cgrenderuniformscontext.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
template <> inline void CGEngineUniforms<SGTransfUniforms>::Initialize(CAllocator &allocator, EBufferLifetime lifetime) {
    SGConstantBufferInit init;
    init.size = sizeof(SGTransfUniforms);
    init.dynamic = 1;
    init.lifetime = lifetime;
    init.slot = eUpdatePerDraw;
    init.data = &uniforms;
    buffer.Initialize(init, allocator);
}
template <> inline void CGEngineUniforms<SGReflectionProbeUniforms>::Initialize(CAllocator &allocator, EBufferLifetime lifetime) {
    SGConstantBufferInit init;
    init.size = sizeof(SGReflectionProbeUniforms);
    init.dynamic = 1;
    init.lifetime = lifetime;
    init.slot = eUpdateReflectionProbes;
    init.data = &uniforms;
    buffer.Initialize(init, allocator);
}
void CGRenderUniformsContext::Initialize(unsigned int reflection)
{
    CAllocator& gpu = CMemoryContext::Gpu();
    transfubuffer.Initialize(gpu, ePersistent);
    enablereflection = static_cast<unsigned short>(reflection);
    if (enablereflection)
        reflectionuniforms.Initialize(gpu, ePersistent);
    reflectionchanged = 1;
    transformchanged = 1;
}
}

namespace NRadEngine {
void CGRenderUniformsContext::Shutdown()
{
    transfubuffer.Shutdown();
    reflectionuniforms.Shutdown();
}
}

namespace NRadEngine {
void CGRenderUniformsContext::UploadDataToGPU()
{
    if (transformchanged) {
        transfubuffer.SetData();
        transformchanged = 0;
    }
    if (enablereflection && reflectionchanged) {
        reflectionuniforms.SetData();
        reflectionchanged = 0;
    }
    transformupdated = 0;
}
}

namespace NRadEngine {
void CGRenderUniformsContext::SetReflectionData(const SGReflectionProbeUniforms &reflection) {
    RAD_ASSERT(enablereflection);
    if (reflectionuniforms.Uniforms() == reflection)
        return;
    reflectionuniforms.Uniforms() = reflection;
    reflectionchanged = 1;
}
}
