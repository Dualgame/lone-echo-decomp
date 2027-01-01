#pragma once

#include "engine/libs/gs/cgengineuniforms.h"
#include <stddef.h>
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { struct SGReflectionProbeUniforms; }
namespace NRadEngine { struct SGTransfUniforms; }
namespace NRadEngine {
class CGRenderUniformsContext {
public:
    ::NRadEngine::CGEngineUniforms<::NRadEngine::SGTransfUniforms> transfubuffer;
    ::NRadEngine::CGEngineUniforms<::NRadEngine::SGReflectionProbeUniforms> reflectionuniforms;
    unsigned short enablereflection = 0;
    unsigned short transformchanged = 1;
    unsigned short transformupdated = 0;
    unsigned short reflectionchanged = 1;
    void Initialize(unsigned int);
    void Shutdown();
    void UploadDataToGPU();
    void SetWorldTransform(const C44Matrix &transform, const C44Matrix &prevtransform, unsigned int primarydirlightidx) {
        if (transformupdated)
            return;
        transformupdated = 1;
        SGTransfUniforms &uniforms = transfubuffer.Uniforms();
        if (uniforms.k_transform != transform || uniforms.k_prev_transform != prevtransform || uniforms.k_primary_dir_light_idx != primarydirlightidx) {
            uniforms.k_transform = transform;
            uniforms.k_prev_transform = prevtransform;
            uniforms.k_primary_dir_light_idx = primarydirlightidx;
            transformchanged = 1;
        }
    }
    void SetReflectionData(const ::NRadEngine::SGReflectionProbeUniforms &);
    const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGTransfUniforms> & TransformUniforms() const;
    const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGReflectionProbeUniforms> & ReflectionProbesUniforms() const;
    unsigned int IsReflectionEnabled() const;
};
}
static_assert(sizeof(::NRadEngine::CGRenderUniformsContext) == 256, "sizeof NRadEngine::CGRenderUniformsContext");
static_assert(offsetof(::NRadEngine::CGRenderUniformsContext, transfubuffer) == 0, "offsetof NRadEngine::CGRenderUniformsContext::transfubuffer");
static_assert(offsetof(::NRadEngine::CGRenderUniformsContext, reflectionuniforms) == 184, "offsetof NRadEngine::CGRenderUniformsContext::reflectionuniforms");
static_assert(offsetof(::NRadEngine::CGRenderUniformsContext, enablereflection) == 248, "offsetof NRadEngine::CGRenderUniformsContext::enablereflection");
static_assert(offsetof(::NRadEngine::CGRenderUniformsContext, transformchanged) == 250, "offsetof NRadEngine::CGRenderUniformsContext::transformchanged");
static_assert(offsetof(::NRadEngine::CGRenderUniformsContext, transformupdated) == 252, "offsetof NRadEngine::CGRenderUniformsContext::transformupdated");
static_assert(offsetof(::NRadEngine::CGRenderUniformsContext, reflectionchanged) == 254, "offsetof NRadEngine::CGRenderUniformsContext::reflectionchanged");

namespace NRadEngine {
inline const CGEngineUniforms<SGTransfUniforms> &CGRenderUniformsContext::TransformUniforms() const { return transfubuffer; }
inline const CGEngineUniforms<SGReflectionProbeUniforms> &CGRenderUniformsContext::ReflectionProbesUniforms() const { return reflectionuniforms; }
}

#include "engine/libs/numerics/c44matrix.h"
namespace NRadEngine {
}
