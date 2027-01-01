#pragma once

#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGPerViewUniforms; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
class CGDof {
public:
    enum EDOFSampleTier : int { eDOFTierHi = 0, eDOFTierMed = 1, eDOFTierLow = 2, kNumDOFSampleTiers = 3 };
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> fullscreentrivs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> downscale[3][2][2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> downscalefaronly[3];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> gather[8][3][2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> floodfill[2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> composite[3][2][2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> compositefaronly[3];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> computenearmask;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> dilatenearmask;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> nearmaskblurh;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> nearmaskblurv;
    const ::NRadEngine::CGRenderTexture *inputmap = nullptr;
    const ::NRadEngine::SGTexture *altfxmap = nullptr;
    const ::NRadEngine::SGTexture *fogramp = nullptr;
    const ::NRadEngine::CGDepthBuffer *depthmap = nullptr;
    const ::NRadEngine::CGRenderTexture *downscalenearmap = nullptr;
    const ::NRadEngine::CGRenderTexture *downscalefarmap = nullptr;
    const ::NRadEngine::CGRenderTexture *nearmask = nullptr;
    const ::NRadEngine::CGRenderTexture *nearmasktemp = nullptr;
    const ::NRadEngine::CGRenderTexture *gathernearmap = nullptr;
    const ::NRadEngine::CGRenderTexture *gatherfarmap = nullptr;
    const ::NRadEngine::CGRenderTexture *floodfillnearmap = nullptr;
    const ::NRadEngine::CGRenderTexture *floodfillfarmap = nullptr;
    const ::NRadEngine::CGRenderTexture *outputmap = nullptr;
    ::NRadEngine::CGBuffer cbuffer;
protected:
    void Downscale(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> &, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2Vector);
    void ComputeNearMask(::NRadEngine::SGThreadContext &, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2Vector);
    void Gather(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> &, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2Vector);
    void FloodFill(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> &, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2Vector);
    void Composite(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> &, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2Vector);
public:
    int Initialize();
    int Shutdown();
    void Render(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerViewUniforms> &, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGDof) == 2888, "sizeof NRadEngine::CGDof");
static_assert(offsetof(::NRadEngine::CGDof, fullscreentrivs) == 0, "offsetof NRadEngine::CGDof::fullscreentrivs");
static_assert(offsetof(::NRadEngine::CGDof, downscale) == 48, "offsetof NRadEngine::CGDof::downscale");
static_assert(offsetof(::NRadEngine::CGDof, downscalefaronly) == 432, "offsetof NRadEngine::CGDof::downscalefaronly");
static_assert(offsetof(::NRadEngine::CGDof, gather) == 528, "offsetof NRadEngine::CGDof::gather");
static_assert(offsetof(::NRadEngine::CGDof, floodfill) == 2064, "offsetof NRadEngine::CGDof::floodfill");
static_assert(offsetof(::NRadEngine::CGDof, composite) == 2128, "offsetof NRadEngine::CGDof::composite");
static_assert(offsetof(::NRadEngine::CGDof, compositefaronly) == 2512, "offsetof NRadEngine::CGDof::compositefaronly");
static_assert(offsetof(::NRadEngine::CGDof, computenearmask) == 2608, "offsetof NRadEngine::CGDof::computenearmask");
static_assert(offsetof(::NRadEngine::CGDof, dilatenearmask) == 2640, "offsetof NRadEngine::CGDof::dilatenearmask");
static_assert(offsetof(::NRadEngine::CGDof, nearmaskblurh) == 2672, "offsetof NRadEngine::CGDof::nearmaskblurh");
static_assert(offsetof(::NRadEngine::CGDof, nearmaskblurv) == 2704, "offsetof NRadEngine::CGDof::nearmaskblurv");
static_assert(offsetof(::NRadEngine::CGDof, inputmap) == 2736, "offsetof NRadEngine::CGDof::inputmap");
static_assert(offsetof(::NRadEngine::CGDof, altfxmap) == 2744, "offsetof NRadEngine::CGDof::altfxmap");
static_assert(offsetof(::NRadEngine::CGDof, fogramp) == 2752, "offsetof NRadEngine::CGDof::fogramp");
static_assert(offsetof(::NRadEngine::CGDof, depthmap) == 2760, "offsetof NRadEngine::CGDof::depthmap");
static_assert(offsetof(::NRadEngine::CGDof, downscalenearmap) == 2768, "offsetof NRadEngine::CGDof::downscalenearmap");
static_assert(offsetof(::NRadEngine::CGDof, downscalefarmap) == 2776, "offsetof NRadEngine::CGDof::downscalefarmap");
static_assert(offsetof(::NRadEngine::CGDof, nearmask) == 2784, "offsetof NRadEngine::CGDof::nearmask");
static_assert(offsetof(::NRadEngine::CGDof, nearmasktemp) == 2792, "offsetof NRadEngine::CGDof::nearmasktemp");
static_assert(offsetof(::NRadEngine::CGDof, gathernearmap) == 2800, "offsetof NRadEngine::CGDof::gathernearmap");
static_assert(offsetof(::NRadEngine::CGDof, gatherfarmap) == 2808, "offsetof NRadEngine::CGDof::gatherfarmap");
static_assert(offsetof(::NRadEngine::CGDof, floodfillnearmap) == 2816, "offsetof NRadEngine::CGDof::floodfillnearmap");
static_assert(offsetof(::NRadEngine::CGDof, floodfillfarmap) == 2824, "offsetof NRadEngine::CGDof::floodfillfarmap");
static_assert(offsetof(::NRadEngine::CGDof, outputmap) == 2832, "offsetof NRadEngine::CGDof::outputmap");
static_assert(offsetof(::NRadEngine::CGDof, cbuffer) == 2840, "offsetof NRadEngine::CGDof::cbuffer");
