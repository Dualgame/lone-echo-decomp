#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
#include "numerics/c2vector.h"
#include "numerics/c2ivector.h"
#include "gs/compute/cglensflares.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "gs/cgrendertexture.h"
#include "essentials/cmemory.h"
#include "gs/gstypes_win7.h"
#include "engine/libs/gs/compute/cglensflares.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
namespace NRadEngine {
struct SGLensFlareConstants {
public:
    ::NRadEngine::C2iVector vpsize;
    ::NRadEngine::C2Vector invrtsize;
    ::NRadEngine::C2Vector vpfraction;
    ::NRadEngine::C2Vector uvclamp;
};
}
static_assert(sizeof(::NRadEngine::SGLensFlareConstants) == 32, "sizeof NRadEngine::SGLensFlareConstants");
static_assert(offsetof(::NRadEngine::SGLensFlareConstants, vpsize) == 0, "offsetof NRadEngine::SGLensFlareConstants::vpsize");
static_assert(offsetof(::NRadEngine::SGLensFlareConstants, invrtsize) == 8, "offsetof NRadEngine::SGLensFlareConstants::invrtsize");
static_assert(offsetof(::NRadEngine::SGLensFlareConstants, vpfraction) == 16, "offsetof NRadEngine::SGLensFlareConstants::vpfraction");
static_assert(offsetof(::NRadEngine::SGLensFlareConstants, uvclamp) == 24, "offsetof NRadEngine::SGLensFlareConstants::uvclamp");
namespace NRadEngine {
struct SGFlareBlurConstants {
public:
    ::NRadEngine::C4Vector blurweights[256];
};
}
static_assert(sizeof(::NRadEngine::SGFlareBlurConstants) == 4096, "sizeof NRadEngine::SGFlareBlurConstants");
static_assert(offsetof(::NRadEngine::SGFlareBlurConstants, blurweights) == 0, "offsetof NRadEngine::SGFlareBlurConstants::blurweights");
namespace NRadEngine {
struct SGFlareSplatConstants {
public:
    ::NRadEngine::C4Vector tintscales[4];
};
}
static_assert(sizeof(::NRadEngine::SGFlareSplatConstants) == 64, "sizeof NRadEngine::SGFlareSplatConstants");
static_assert(offsetof(::NRadEngine::SGFlareSplatConstants, tintscales) == 0, "offsetof NRadEngine::SGFlareSplatConstants::tintscales");
#include "essentials/callocatorselect.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgstandaloneshader.h"
#include "containers/cfixedstring.h"
#include "essentials/cglobal.h"
#include "archive/carchive.h"
#include "gs/cgdrawdata.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgrendertargetmanager.h"
#include "gs/cgs.h"
#include "gs/compute/cggaussianblurcs.h"
namespace NRadEngine {
static const CSymbol64 kFullScreenTriName = RAD_SYM("fullscreentri");
}
namespace NRadEngine {
static const CSymbol64 kDownsampleName = RAD_SYM("flaredownsample");
}
namespace NRadEngine {
static const CSymbol64 kPentagonGatherName = RAD_SYM("pentagongather");
}
namespace NRadEngine {
static const CSymbol64 kFloodFillName = RAD_SYM("floodfill");
}
namespace NRadEngine {
static const CSymbol64 kHBlur65Name = RAD_SYM("gatherh65");
}
namespace NRadEngine {
static const CSymbol64 kVBlur65Name = RAD_SYM("gatherv65");
}
namespace NRadEngine {
static const CSymbol64 kHBlur129Name = RAD_SYM("gatherh129");
}
namespace NRadEngine {
static const CSymbol64 kVBlur5Name = RAD_SYM("gatherv5");
}
namespace NRadEngine {
static const CSymbol64 kHBlur33Name = RAD_SYM("gatherh33");
}
namespace NRadEngine {
static const CSymbol64 kVBlur17Name = RAD_SYM("gatherv17");
}

namespace NRadEngine {
void CGLensFlares::RenderGaussianBlur(SGThreadContext &context, const SGPixelShader &blurshader, const SGTexture &intexture, const SGRenderTarget &outtarget, float spread, unsigned __int64 samplecount, const SGLensFlareConstants *)
{
    float buffer[256];
    SGFlareBlurConstants blurcbdata;
    CGGaussianBlurCS::CalcGaussianWeights(spread, buffer, samplecount);
    for (unsigned __int64 i = 0; i < samplecount; ++i)
        blurcbdata.blurweights[i] = C4Vector(buffer[i]);
    CGRawInterface::SetPixelShader(context, blurshader);
    CGRawInterface::SetPSInputTextures(context, intexture, 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearBorderSampler(), 0);
    blurconstants.MapAndSetData(blurcbdata);
    blurconstants.ConstantBufferBind(context, 16);
    CGRawInterface::BeginRenderTarget(context, outtarget);
    CGRawInterface::SetRenderTarget(context, outtarget);
    CGRawInterface::Draw(context, 3);
}
}

namespace NRadEngine {
void CGLensFlares::SplatShapes(SGThreadContext &context, const SGTexture &, const SGRenderTarget &outputtarget, const C3Vector *clrs, unsigned __int64 numsplats, const float *scales, const SGLensFlareConstants *)
{
    RAD_ASSERT(numsplats > 0 && numsplats <= 4);
    SGFlareSplatConstants constants;
    for (unsigned __int64 i = 0; i < numsplats; ++i) {
        const float w = scales == nullptr ? 1.0f : scales[i];
        constants.tintscales[i] = C4Vector(clrs[i].x, clrs[i].y, clrs[i].z, w);
    }
    const SGPixelShader &splatshader = flaresplatps[numsplats - 1].Shader();
    CGRawInterface::SetPSInputTextures(context, splattarget->Texture(), 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearBorderSampler(), 0);
    splatconstants.MapAndSetData(constants);
    splatconstants.ConstantBufferBind(context, 16);
    CGRawInterface::SetRenderTarget(context, outputtarget);
    CGRawInterface::SetPixelShader(context, splatshader);
    CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::Draw(context, 3);
}
}

namespace NRadEngine {
const SGLensFlareConstants * CGLensFlares::SetLensFlareCB(SGThreadContext & context, const CGRenderTexture * input, const CGRenderTexture * output, C2Vector vpfraction, C2iVector vpsize, C2iVector displaysize)
{
    const C2iVector passvpsize = output->Size();
    SGLensFlareConstants cbdata;
    cbdata.vpsize = passvpsize;
    cbdata.invrtsize = C2Vector(1.0f) / C2Vector(output->Size());
    cbdata.vpfraction = C2Vector(1.0f);
    cbdata.uvclamp = C2Vector(1.0f);
    flareconstants.MapAndSetData(cbdata);
    flareconstants.ConstantBufferBind(context, 16);
    return 0;
}
}

namespace NRadEngine {

extern const float kLargeStreakIntensity;
extern const float kLargeStreakColorR;
extern const float kLargeStreakColorG;
extern const float kLargeStreakColorB;
extern const float kLargeStreakSpreadX;
extern const float kLargeStreakSpreadY;
extern const float kSmallStreakIntensity;
extern const float kSmallStreakColorR;
extern const float kSmallStreakColorG;
extern const float kSmallStreakColorB;
extern const float kSmallStreakSpreadX;
extern const float kSmallStreakSpreadY;
extern const float kCircleIntensity;
extern const float kCircleColorR;
extern const float kCircleColorG;
extern const float kCircleColorB;
extern const float kCircleSpreadX;
extern const float kCircleSpreadY;

int CGLensFlares::Initialize(CSymbol64 inputmap, CSymbol64 tmpmap, CSymbol64 splatmap, CSymbol64 outputmap)
{
    CAllocator &allocator = CMemoryContext::System();
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    CArchive *archive = CGlobal<CArchive>::Instance();
    CSystemAllocatorSelect select_;
    RAD_RETURN_ON_ERROR(fullscreentrivs.Initialize(kFullScreenTriName, archive, allocator, nullptr));
    const CMemBlock *semantics = fullscreentrivs.Semantics();
    RAD_RETURN_ON_ERROR(pentagongatherps.Initialize(kPentagonGatherName, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(downsampleps.Initialize(kDownsampleName, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(floodfillps.Initialize(kFloodFillName, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(hblur65.Initialize(kHBlur65Name, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(vblur65.Initialize(kVBlur65Name, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(hblur129.Initialize(kHBlur129Name, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(vblur5.Initialize(kVBlur5Name, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(hblur33.Initialize(kHBlur33Name, archive, allocator, semantics));
    RAD_RETURN_ON_ERROR(vblur17.Initialize(kVBlur17Name, archive, allocator, semantics));
    for (unsigned int i = 0; i < 4; ++i) {
        CFixedStringT<64> shadername;
        shadername.SPrintF("%s_%u", "flaresplat", i + 1);
        RAD_RETURN_ON_ERROR(flaresplatps[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, semantics));
    }

    CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    inputtexture = rtmanager->FindRenderTexture(inputmap);
    tmptarget = rtmanager->FindRenderTexture(tmpmap);
    outputtarget = rtmanager->FindRenderTexture(outputmap);
    splattarget = rtmanager->FindRenderTexture(splatmap);
    RAD_ASSERT(inputtexture && outputtarget && splattarget && tmptarget);

    SGConstantBufferInit cbinit;
    cbinit.dynamic = 1;
    cbinit.size = sizeof(SGFlareSplatConstants);
    cbinit.slot = 3;
    cbinit.lifetime = eTemporary;
    splatconstants.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SGFlareBlurConstants);
    cbinit.slot = 3;
    blurconstants.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SGLensFlareConstants);
    cbinit.slot = 4;
    flareconstants.Initialize(cbinit, gpuallocator);

    largestreakintensity = kLargeStreakIntensity;
    smallstreakintensity = kSmallStreakIntensity;
    circleintensity = kCircleIntensity;
    largestreakspread = C2Vector(kLargeStreakSpreadX, kLargeStreakSpreadY);
    smallstreakspread = C2Vector(kSmallStreakSpreadX, kSmallStreakSpreadY);
    circlespread = C2Vector(kCircleSpreadX, kCircleSpreadY);
    largestreakcolor = C3Vector(kLargeStreakColorR, kLargeStreakColorG, kLargeStreakColorB);
    smallstreakcolor = C3Vector(kSmallStreakColorR, kSmallStreakColorG, kSmallStreakColorB);
    circlecolor = C3Vector(kCircleColorR, kCircleColorG, kCircleColorB);
    initialized = 1;
    return 0;
}
}

namespace NRadEngine {
int CGLensFlares::Shutdown()
{
    if (initialized) {
        CSystemAllocatorSelect select_;
        for (unsigned __int64 i = 0; i < 4; ++i)
            flaresplatps[i].Shutdown();
        pentagongatherps.Shutdown();
        downsampleps.Shutdown();
        floodfillps.Shutdown();
        hblur65.Shutdown();
        vblur65.Shutdown();
        hblur129.Shutdown();
        vblur5.Shutdown();
        hblur33.Shutdown();
        vblur17.Shutdown();
        fullscreentrivs.Shutdown();
        blurconstants.Shutdown();
        splatconstants.Shutdown();
        flareconstants.Shutdown();
        initialized = 0;
    }
    return 0;
}
}

namespace NRadEngine {
void CGLensFlares::Render(SGThreadContext &context, unsigned __int64 viewportidx)
{
    RAD_ASSERT(initialized);
    const CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    const C2iVector displaysize = rtmanager->DisplaySize();
    C2iVector passvpsize(0);
    const C2Vector vpfraction = CGRenderConfig::ViewportFraction(viewportidx, displaysize, passvpsize);

    SGMarker marker_(context, "Lens Flares");
    CGRawInterface::UnbindRenderTargets(context, 8);
    CGPixelState::ClearPixelShaderInputs(context);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);

    const SGLensFlareConstants *flarecb = nullptr;
    const C2iVector targetsize = tmptarget->Size();
    CGRawInterface::SetViewport(context, 0, 0, targetsize.x, targetsize.y, 0.0f, 1.0f);
    flarecb = SetLensFlareCB(context, inputtexture, tmptarget, vpfraction, passvpsize, displaysize);
    CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());

    {
        SGMarker marker_(context, "Circular Streak HGather");
        RenderGaussianBlur(context, hblur65.Shader(), inputtexture->Texture(), tmptarget->RenderTarget(), circlespread.x, 23, flarecb);
    }
    CGRawInterface::EndRenderTarget(context, tmptarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);

    flarecb = SetLensFlareCB(context, tmptarget, splattarget, vpfraction, passvpsize, displaysize);
    {
        SGMarker marker_(context, "Circular Streak VGather");
        RenderGaussianBlur(context, vblur65.Shader(), tmptarget->Texture(), splattarget->RenderTarget(), circlespread.y, 65, flarecb);
    }
    CGRawInterface::EndRenderTarget(context, splattarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);

    flarecb = SetLensFlareCB(context, splattarget, outputtarget, vpfraction, passvpsize, displaysize);
    CGRawInterface::BeginRenderTarget(context, outputtarget->RenderTarget());
    {
        SGMarker marker_(context, "Flare Splatting");
        const C3Vector clrs[] = { circlecolor * circleintensity };
        SplatShapes(context, splattarget->Texture(), outputtarget->RenderTarget(), clrs, 1, nullptr, flarecb);
    }

    flarecb = SetLensFlareCB(context, inputtexture, tmptarget, vpfraction, passvpsize, displaysize);
    {
        SGMarker marker_(context, "Large Streak HGather");
        RenderGaussianBlur(context, hblur129.Shader(), inputtexture->Texture(), tmptarget->RenderTarget(), largestreakspread.x, 51, flarecb);
    }
    CGRawInterface::EndRenderTarget(context, tmptarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);
    {
        SGMarker marker_(context, "Large Streak VGather");
        RenderGaussianBlur(context, vblur5.Shader(), tmptarget->Texture(), splattarget->RenderTarget(), largestreakspread.y, 3, flarecb);
    }
    CGRawInterface::EndRenderTarget(context, splattarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);
    CGRawInterface::SetBlendMode(context, eBlendAdditive);
    {
        SGMarker marker_(context, "Flare Splatting");
        const C3Vector clrs[] = { largestreakcolor * largestreakintensity };
        SplatShapes(context, splattarget->Texture(), outputtarget->RenderTarget(), clrs, 1, nullptr, flarecb);
    }
    CGRawInterface::SetBlendMode(context, eBlendOpaque);

    {
        SGMarker marker_(context, "Medium Streak HGather");
        RenderGaussianBlur(context, hblur33.Shader(), inputtexture->Texture(), tmptarget->RenderTarget(), smallstreakspread.x, 33, flarecb);
    }
    CGRawInterface::EndRenderTarget(context, tmptarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);
    {
        SGMarker marker_(context, "Medium  Streak VGather");
        RenderGaussianBlur(context, vblur17.Shader(), tmptarget->Texture(), splattarget->RenderTarget(), smallstreakspread.y, 17, flarecb);
    }
    CGRawInterface::EndRenderTarget(context, splattarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);
    CGRawInterface::SetBlendMode(context, eBlendAdditive);
    {
        SGMarker marker_(context, "Flare Splatting");
        const C3Vector clrs[] = { smallstreakcolor * smallstreakintensity };
        SplatShapes(context, splattarget->Texture(), outputtarget->RenderTarget(), clrs, 1, nullptr, flarecb);
    }
    CGRawInterface::SetBlendMode(context, eBlendOpaque);

    {
        SGMarker marker_(context, "Pentagon Gather");
        const SGPixelShader &shader = pentagongatherps.Shader();
        CGRawInterface::SetPixelShader(context, shader);
        flarecb = SetLensFlareCB(context, inputtexture, tmptarget, vpfraction, passvpsize, displaysize);
        CGRawInterface::SetPSInputTextures(context, inputtexture->Texture(), 0);
        CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearBorderSampler(), 0);
        CGRawInterface::BeginRenderTarget(context, tmptarget->RenderTarget());
        CGRawInterface::SetRenderTarget(context, tmptarget->RenderTarget());
        CGRawInterface::Draw(context, 3);
    }
    CGRawInterface::EndRenderTarget(context, tmptarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);

    {
        SGMarker marker_(context, "Flood fill");
        const SGPixelShader &shader = floodfillps.Shader();
        CGRawInterface::SetPixelShader(context, shader);
        flarecb = SetLensFlareCB(context, tmptarget, splattarget, vpfraction, passvpsize, displaysize);
        CGRawInterface::SetPSInputTextures(context, tmptarget->Texture(), 0);
        CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearBorderSampler(), 0);
        CGRawInterface::BeginRenderTarget(context, splattarget->RenderTarget());
        CGRawInterface::SetRenderTarget(context, splattarget->RenderTarget());
        CGRawInterface::Draw(context, 3);
    }
    CGRawInterface::EndRenderTarget(context, splattarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);
    CGRawInterface::SetBlendMode(context, eBlendAdditive);

    {
        SGMarker marker_(context, "Flare Splatting");
        const C3Vector clrs[] = {
            C3Vector(1.0f, 1.0f, 1.0f) * 0.6f,
            C3Vector(1.0f, 0.68235f, 0.23921f) * 0.74f,
            C3Vector(0.26666f, 0.09019f, 0.11372f) * 4.17f,
            C3Vector(1.0f, 0.72941f, 0.29803f) * 0.82f,
        };
        const float scales[] = { -1.8f, -0.84f, -0.56f, -1.21f };
        flarecb = SetLensFlareCB(context, splattarget, outputtarget, vpfraction, passvpsize, displaysize);
        SplatShapes(context, splattarget->Texture(), outputtarget->RenderTarget(), clrs, 4, scales, flarecb);
    }
    CGRawInterface::EndRenderTarget(context, outputtarget->RenderTarget());
    CGRawInterface::UnbindRenderTargets(context, 8);
    CGPixelState::ClearPixelShaderInputs(context);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
}
}
