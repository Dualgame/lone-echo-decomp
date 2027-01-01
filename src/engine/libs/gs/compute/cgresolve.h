#pragma once

#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/numerics/c2ivector.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGTextureData; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine { struct SGTextureOutput; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGPerViewUniforms; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine {
class CGResolve {
public:
    ::NRadEngine::CGRenderTexture *mainpassmap = nullptr;
    ::NRadEngine::CGRenderTexture *resolvemap = nullptr;
    ::NRadEngine::CGRenderTexture *velocitymap = nullptr;
    ::NRadEngine::CGRenderTexture *prevframemaps[4] = {};
    const ::NRadEngine::SGBufferInput *exposurebuffer = nullptr;
    ::NRadEngine::CGDepthBuffer *depthmap = nullptr;
    ::NRadEngine::C2iVector prevvpsizes[4];
    unsigned __int64 prevvpframes[4];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> fullscreentrivs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> multiresinnervs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> multiresouttervs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> customresolve[3];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> customresolvemultires[3];
    ::NRadEngine::CGBuffer resolvecb;
    ::NRadEngine::CGBuffer multiresmaskcb;
    ::NRadEngine::CGBuffer multiresoffsets;
protected:
    void Resolve(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTextureData &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::SGTextureOutput &, const ::NRadEngine::SGRenderTarget &, unsigned int, const ::NRadEngine::SGTexture &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> &, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, unsigned __int64);
public:
    int Initialize();
    void Shutdown();
    void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGResolve) == 616, "sizeof NRadEngine::CGResolve");
static_assert(offsetof(::NRadEngine::CGResolve, mainpassmap) == 0, "offsetof NRadEngine::CGResolve::mainpassmap");
static_assert(offsetof(::NRadEngine::CGResolve, resolvemap) == 8, "offsetof NRadEngine::CGResolve::resolvemap");
static_assert(offsetof(::NRadEngine::CGResolve, velocitymap) == 16, "offsetof NRadEngine::CGResolve::velocitymap");
static_assert(offsetof(::NRadEngine::CGResolve, prevframemaps) == 24, "offsetof NRadEngine::CGResolve::prevframemaps");
static_assert(offsetof(::NRadEngine::CGResolve, exposurebuffer) == 56, "offsetof NRadEngine::CGResolve::exposurebuffer");
static_assert(offsetof(::NRadEngine::CGResolve, depthmap) == 64, "offsetof NRadEngine::CGResolve::depthmap");
static_assert(offsetof(::NRadEngine::CGResolve, prevvpsizes) == 72, "offsetof NRadEngine::CGResolve::prevvpsizes");
static_assert(offsetof(::NRadEngine::CGResolve, prevvpframes) == 104, "offsetof NRadEngine::CGResolve::prevvpframes");
static_assert(offsetof(::NRadEngine::CGResolve, fullscreentrivs) == 136, "offsetof NRadEngine::CGResolve::fullscreentrivs");
static_assert(offsetof(::NRadEngine::CGResolve, multiresinnervs) == 184, "offsetof NRadEngine::CGResolve::multiresinnervs");
static_assert(offsetof(::NRadEngine::CGResolve, multiresouttervs) == 232, "offsetof NRadEngine::CGResolve::multiresouttervs");
static_assert(offsetof(::NRadEngine::CGResolve, customresolve) == 280, "offsetof NRadEngine::CGResolve::customresolve");
static_assert(offsetof(::NRadEngine::CGResolve, customresolvemultires) == 376, "offsetof NRadEngine::CGResolve::customresolvemultires");
static_assert(offsetof(::NRadEngine::CGResolve, resolvecb) == 472, "offsetof NRadEngine::CGResolve::resolvecb");
static_assert(offsetof(::NRadEngine::CGResolve, multiresmaskcb) == 520, "offsetof NRadEngine::CGResolve::multiresmaskcb");
static_assert(offsetof(::NRadEngine::CGResolve, multiresoffsets) == 568, "offsetof NRadEngine::CGResolve::multiresoffsets");
