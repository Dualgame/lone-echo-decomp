#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/cmath.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kHorizontalShaderName = RAD_SYM("gaussianblur_h");
static const CSymbol64 kVerticalShaderName = RAD_SYM("gaussianblur_v");
}

#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine {
struct SGBlurConstants {
public:
    ::NRadEngine::C4Vector gaussiankernel[17];
    ::NRadEngine::C2iVector texturesize;
};
}
static_assert(sizeof(::NRadEngine::SGBlurConstants) == 280, "sizeof NRadEngine::SGBlurConstants");
static_assert(offsetof(::NRadEngine::SGBlurConstants, gaussiankernel) == 0, "offsetof NRadEngine::SGBlurConstants::gaussiankernel");
static_assert(offsetof(::NRadEngine::SGBlurConstants, texturesize) == 272, "offsetof NRadEngine::SGBlurConstants::texturesize");
#include "engine/libs/gs/compute/cggaussianblurcs.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgcomputebarrier.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c2vector.h"

namespace NRadEngine {
static inline float CalcGaussianWeight(__int64 x, float sigma) {
    const float invscale = 1.0f / CMath::Sqrt(6.28318548f * sigma * sigma);
    return invscale * CMath::Exp((float)-(x * x) / (2.0f * sigma * sigma));
}
}

namespace NRadEngine {

int CGGaussianBlurCS::Initialize(CSymbol64 inputtarget, CSymbol64 temptarget, CSymbol64 outputtarget, const char *bufname)
{
    CAllocator &allocator = CMemoryContext::Current();
    CArchive *archive = CGlobal<CArchive>::Instance();
    RAD_RETURN_ON_ERROR(horizontal.Initialize(kHorizontalShaderName, archive, allocator, NULL));
    RAD_RETURN_ON_ERROR(vertical.Initialize(kVerticalShaderName, archive, allocator, NULL));
    inputrt = CGlobal<CGRenderTargetManager>::Instance()->FindRenderTexture(inputtarget);
    temprt = CGlobal<CGRenderTargetManager>::Instance()->FindRenderTexture(temptarget);
    outputrt = CGlobal<CGRenderTargetManager>::Instance()->FindRenderTexture(outputtarget);
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    SGConstantBufferInit cbinit;
    cbinit.slot = 3;
    cbinit.size = sizeof(SGBlurConstants);
    cbinit.dynamic = 1;
    constantbuffer.Initialize(cbinit, gpuallocator);
    return 0;
}
}

namespace NRadEngine {
int CGGaussianBlurCS::Shutdown()
{
    vertical.Shutdown();
    horizontal.Shutdown();
    constantbuffer.Shutdown();
    return 0;
}
}

namespace NRadEngine {

void CGGaussianBlurCS::CalcGaussianWeights(float sigma, float *outvals, unsigned __int64 numvals) {
    float totalweight = 0.0f;
    const __int64 halfcnt = int64_(numvals / 2);
    for (__int64 i = -halfcnt; i <= halfcnt; ++i) {
        totalweight += outvals[i + halfcnt] = CalcGaussianWeight(i, sigma);
    }
    for (unsigned __int64 i = 0; i < numvals; ++i)
        outvals[i] *= 1.0f / totalweight;
}
}

namespace NRadEngine {
void CGGaussianBlurCS::Render(CGSComputeContext &context, SGThreadContext &gfxcontext, unsigned __int64 iterations, unsigned __int64 viewportidx)
{
    if (iterations == 0)
        return;

    SGComputeMarker marker(context, name.Ascii());
    RAD_ASSERT(!label.Valid());
    label.Init(context, 0);
    label.WriteGPU(gfxcontext, CGGPULabel::eImmediate, 1);
    label.WaitGPU(context, 1, CGGPULabel::eEqual);

    const SGTexture inputtex = inputrt->Texture();
    const SGTextureOutput tempoutput = temprt->TextureOutput();
    const SGTexture temptex = temprt->Texture();
    const SGTextureOutput outputtexture = outputrt->TextureOutput();
    CGPixelState::ClearPixelShaderInputs(gfxcontext);

    const CGFullScreenEffectSettings &fssettings = *CGlobal<CGFullScreenEffectSettings>::ConstInstance();
    CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    const C2iVector displaysize = rtmgr->DisplaySize();
    C2iVector vpsize(0);
    const C2Vector vpfraction = CGRenderConfig::ViewportFraction(viewportidx, displaysize, vpsize);
    const C2iVector passvpsize = CGRenderConfig::ComputeFractionalViewportSize(inputrt->Size(), vpsize, displaysize, vpfraction);
    const unsigned int width = passvpsize.x;
    const unsigned int height = passvpsize.y;

    SGBlurConstants constants;
    float buffer[17];
    CalcGaussianWeights(fssettings.bloom.hiqualityspread, buffer, 17);
    for (unsigned __int64 i = 0; i < 17; ++i)
        constants.gaussiankernel[i] = C4Vector(buffer[i]);
    constants.texturesize = passvpsize;
    constantbuffer.MapAndSetData(constants);
    constantbuffer.ConstantBufferBind(gfxcontext, 0x20);
    CGRawInterface::UnbindRenderTargets(gfxcontext, 1);

    for (unsigned __int64 i = 0; i < iterations; ++i) {
        {
            SGComputeMarker horizontalmarker(context, "Horizontal Blur");
            CGComputeBarrierT<CGSComputeContext> barrier(context, tempoutput);
            CGRawInterface::SetComputeShader(context, horizontal.Shader());
            CGRawInterface::SetCSInputTextures(context, inputtex, 0);
            CGRawInterface::SetCSOutputTextures(context, tempoutput, 0);
            const unsigned int groupsx = CGRawInterface::DispatchSize(128, width);
            const unsigned int groupsy = height;
            CGRawInterface::Dispatch(context, groupsx, groupsy, 1);
        }
        {
            SGComputeMarker verticalmarker(context, "Vertical Blur");
            CGComputeBarrierT<CGSComputeContext> barrier(context, outputtexture);
            CGRawInterface::SetComputeShader(context, vertical.Shader());
            CGRawInterface::UnbindCSInputs(context, 1);
            CGRawInterface::UnbindCSOutputs(context, 1);
            CGRawInterface::SetCSInputTextures(context, temptex, 0);
            CGRawInterface::SetCSOutputTextures(context, outputtexture, 0);
            const unsigned int groupsx = width;
            const unsigned int groupsy = CGRawInterface::DispatchSize(128, height);
            CGRawInterface::Dispatch(context, groupsx, groupsy, 1);
            CGRawInterface::UnbindCSInputs(context, 1);
            CGRawInterface::UnbindCSOutputs(context, 1);
        }
    }

    label.Reset();
    label.Init(gfxcontext, 0);
    label.WriteGPU(context, CGGPULabel::eImmediate, 1);
}
}

namespace NRadEngine {
void CGGaussianBlurCS::Sync(SGThreadContext &context) {
    if (label.Valid()) {
        label.WaitGPU(context, 1, CGGPULabel::eEqual);
        label.Reset();
    }
}
}
