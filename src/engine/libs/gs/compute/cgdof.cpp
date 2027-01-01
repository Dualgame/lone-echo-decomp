#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine {
struct SGBindRenderTargets {
public:
    ::NRadEngine::SGThreadContext & context;
    ::NRadEngine::SGRenderTarget rts[2];
    unsigned __int64 numrts;
    ::NRadEngine::C2iVector vpsize;
    SGBindRenderTargets(::NRadEngine::SGThreadContext &, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2Vector, const ::NRadEngine::CGRenderTexture *, const ::NRadEngine::CGRenderTexture *);
    ~SGBindRenderTargets();
};
}
static_assert(sizeof(::NRadEngine::SGBindRenderTargets) == 40, "sizeof NRadEngine::SGBindRenderTargets");
static_assert(offsetof(::NRadEngine::SGBindRenderTargets, rts) == 8, "offsetof NRadEngine::SGBindRenderTargets::rts");
static_assert(offsetof(::NRadEngine::SGBindRenderTargets, numrts) == 24, "offsetof NRadEngine::SGBindRenderTargets::numrts");
static_assert(offsetof(::NRadEngine::SGBindRenderTargets, vpsize) == 32, "offsetof NRadEngine::SGBindRenderTargets::vpsize");
namespace NRadEngine {
struct SGDOFConstants {
public:
    ::NRadEngine::C2iVector viewportsize;
    ::NRadEngine::C2Vector uvclamp;
    ::NRadEngine::C2Vector invrtsize;
};
}
static_assert(sizeof(::NRadEngine::SGDOFConstants) == 24, "sizeof NRadEngine::SGDOFConstants");
static_assert(offsetof(::NRadEngine::SGDOFConstants, viewportsize) == 0, "offsetof NRadEngine::SGDOFConstants::viewportsize");
static_assert(offsetof(::NRadEngine::SGDOFConstants, uvclamp) == 8, "offsetof NRadEngine::SGDOFConstants::uvclamp");
static_assert(offsetof(::NRadEngine::SGDOFConstants, invrtsize) == 16, "offsetof NRadEngine::SGDOFConstants::invrtsize");
#include "gs/compute/cgdof.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "gs/cgstandaloneshader.h"
#include "error/errormacros.h"
#include "essentials/cglobal.h"
#include "gs/cgcomputebarrier.h"
#include "gs/cgdepthbuffer.h"
#include "gs/cgdrawdata.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgrendertargetmanager.h"
#include "gs/cgrendertexture.h"
#include "gs/cgs.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/cmath.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgbuffer.h"

namespace NRadEngine {
SGBindRenderTargets::SGBindRenderTargets(SGThreadContext &ctxt, C2iVector vpsize_, C2iVector displaysize, C2Vector vpfraction, const CGRenderTexture *rt0_, const CGRenderTexture *rt1_)
    : context(ctxt)
    , numrts(1)
    , vpsize(0)
{
    RAD_ASSERT(rt0_ != nullptr);
    rts[0] = rt0_->RenderTarget();
    if (rt1_ != nullptr) {
        rts[1] = rt1_->RenderTarget();
        ++numrts;
    }
    vpsize = CGRenderConfig::ComputeFractionalViewportSize(rt0_->Size(), vpsize_, displaysize, vpfraction);
    CGRawInterface::BeginRenderTargets(context, rts, (unsigned int)numrts);
    CGRawInterface::SetRenderTargets(context, rts[0], rts[1]);
    CGRawInterface::SetViewport(context, 0, 0, vpsize.x, vpsize.y, 0.0f, 1.0f);
}
}

namespace NRadEngine {
SGBindRenderTargets::~SGBindRenderTargets()
{
    CGRawInterface::EndRenderTargets(context, rts, (unsigned int)numrts);
}
}

namespace NRadEngine {
static unsigned int MSAAPermutation()
{
    return CGRenderConfig::MSAAMode();
}
}

namespace NRadEngine {
static unsigned int UseAltFXPermutation()
{
    const CGlobal<CGEngineUniforms<SGPerFrameUniforms>> frameuniforms(nullptr);
    return frameuniforms->Uniforms().k_enable_alt_fx ? 1 : 0;
}
}

namespace NRadEngine {
static unsigned int UseFogBlurPermutation()
{
    const CGlobal<CGEngineUniforms<SGPerFrameUniforms>> frameuniforms(nullptr);
    return frameuniforms->Uniforms().k_fog_blur_amount > 0.0f || frameuniforms->Uniforms().k_alt_fog_blur_amount > 0.0f;
}
}

namespace NRadEngine {
static unsigned int UseFarOnlyPermutation()
{
    return CGRenderConfig::EnableDOFNearField() ? 0 : 1;
}
}

namespace NRadEngine {
void CGDof::Downscale(SGThreadContext &context, const CGEngineUniforms<SGPerViewUniforms> &, C2iVector vpsize, C2iVector displaysize, C2Vector vpfraction)
{
    SGMarker marker_(context, "Downscale");
    SGBindRenderTargets binding(context, vpsize, displaysize, vpfraction, downscalefarmap, downscalenearmap);
    const unsigned int msaa = MSAAPermutation();
    const unsigned int altfx = UseAltFXPermutation();
    const unsigned int fogblur = UseFogBlurPermutation();
    const unsigned int faronly = UseFarOnlyPermutation();
    const SGPixelShader &pixelshader = faronly ? downscalefaronly[msaa].Shader() : downscale[msaa][altfx][fogblur].Shader();
    CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
    CGRawInterface::SetPixelShader(context, pixelshader);
    SGTexture textures[] = {inputmap->Texture(), depthmap->Texture(), *altfxmap, *fogramp};
    CGRawInterface::SetPSInputTextures(context, textures, 4, 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearBorderSampler(), 0);
    CGRawInterface::Draw(context, 3);
    CGRawInterface::UnbindPSInputs(context, 4);
    CGRawInterface::UnbindRenderTargets(context, 2);
}
}

namespace NRadEngine {
void CGDof::ComputeNearMask(SGThreadContext &context, C2iVector vpsize, C2iVector displaysize, C2Vector vpfraction)
{
    C2iVector srcsize = downscalenearmap->Size();
    C2iVector dstsize = nearmasktemp->Size();
    C2iVector srcvpsize = CGRenderConfig::ComputeFractionalViewportSize(srcsize, vpsize, displaysize, vpfraction);
    SGDOFConstants cbdata;
    cbdata.viewportsize = CGRenderConfig::ComputeFractionalViewportSize(dstsize, vpsize, displaysize, vpfraction);
    cbdata.uvclamp = (C2Vector(cbdata.viewportsize) - 0.5f) / C2Vector(dstsize);
    cbdata.invrtsize = 1.0f / C2Vector(dstsize);
    cbuffer.MapAndSetData(cbdata);
    cbuffer.ConstantBufferBind(context, 0x30);
    {
        SGMarker marker_(context, "Compute Near Mask");
        const SGComputeShader &computeshader = computenearmask.Shader();
        CGRawInterface::SetComputeShader(context, computeshader);
        CGComputeBarrierT<SGThreadContext> barrier(context, nearmasktemp->TextureOutput());
        CGRawInterface::SetCSInputTextures(context, downscalenearmap->Texture(), 0);
        CGRawInterface::SetCSOutputTextures(context, nearmasktemp->TextureOutput(), 0);
        const unsigned int threadgroupsize = 16;
        const unsigned int groupsx = CGRawInterface::DispatchSize(threadgroupsize, srcvpsize.x);
        const unsigned int groupsy = CGRawInterface::DispatchSize(threadgroupsize, srcvpsize.y);
        CGRawInterface::Dispatch(context, groupsx, groupsy, 1);
        CGRawInterface::UnbindCSInputs(context, 1);
        CGRawInterface::UnbindCSOutputs(context, 1);
    }
    {
        SGMarker marker_(context, "Dilate Near Mask");
        CGComputeBarrierT<SGThreadContext> barrier(context, nearmask->TextureOutput());
        const SGComputeShader &computeshader = dilatenearmask.Shader();
        CGRawInterface::SetComputeShader(context, computeshader);
        CGRawInterface::SetCSInputTextures(context, nearmasktemp->Texture(), 0);
        CGRawInterface::SetCSOutputTextures(context, nearmask->TextureOutput(), 0);
        const unsigned int threadgroupsize = 8;
        const unsigned int groupsx = CGRawInterface::DispatchSize(threadgroupsize, cbdata.viewportsize.x);
        const unsigned int groupsy = CGRawInterface::DispatchSize(threadgroupsize, cbdata.viewportsize.y);
        CGRawInterface::Dispatch(context, groupsx, groupsy, 1);
        CGRawInterface::UnbindCSInputs(context, 1);
        CGRawInterface::UnbindCSOutputs(context, 1);
    }
    CGRawInterface::FlushGPUCaches(context, 1);
    {
        SGMarker marker_(context, "Near Mask Blur H");
        SGBindRenderTargets binding(context, vpsize, displaysize, vpfraction, nearmasktemp, nullptr);
        const SGPixelShader &pixelshader = nearmaskblurh.Shader();
        CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
        CGRawInterface::SetPixelShader(context, pixelshader);
        CGRawInterface::SetPSInputTextures(context, nearmask->Texture(), 0);
        CGRawInterface::Draw(context, 3);
        CGRawInterface::UnbindPSInputs(context, 1);
    }
    {
        SGMarker marker_(context, "Near Mask Blur V");
        SGBindRenderTargets binding(context, vpsize, displaysize, vpfraction, nearmask, nullptr);
        const SGPixelShader &pixelshader = nearmaskblurv.Shader();
        CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
        CGRawInterface::SetPixelShader(context, pixelshader);
        CGRawInterface::SetPSInputTextures(context, nearmasktemp->Texture(), 0);
        CGRawInterface::Draw(context, 3);
        CGRawInterface::UnbindPSInputs(context, 1);
    }
}
}

namespace NRadEngine {
void CGDof::Gather(SGThreadContext &context, const CGEngineUniforms<SGPerViewUniforms> &, C2iVector vpsize, C2iVector displaysize, C2Vector vpfraction)
{
    SGMarker marker_(context, "Gather");
    SGBindRenderTargets binding(context, vpsize, displaysize, vpfraction, gatherfarmap, gathernearmap);
    const CGlobal<CGFullScreenEffectSettings> fssettings(nullptr);
    RAD_ASSERT(fssettings->lensbokeh.type < kNumBokehTypes);
    const CGlobal<CGEngineUniforms<SGPerFrameUniforms>> frameuniforms(nullptr);
    float bluramount = frameuniforms->Uniforms().k_blur_amount;
    bluramount = CMath::Max(frameuniforms->Uniforms().k_alt_blur_amount, bluramount);
    EDOFSampleTier tier = eDOFTierLow;
    if (bluramount > 0.6f)
        tier = eDOFTierHi;
    else if (bluramount > 0.3f)
        tier = eDOFTierMed;
    const unsigned int faronly = UseFarOnlyPermutation();
    const unsigned int bokehtype = fssettings->lensbokeh.type;
    const SGPixelShader &pixelshader = gather[bokehtype][tier][faronly].Shader();
    CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
    CGRawInterface::SetPixelShader(context, pixelshader);
    SGDOFConstants cbdata;
    cbdata.viewportsize = binding.vpsize;
    cbdata.uvclamp = (C2Vector(cbdata.viewportsize) - 0.5f) / C2Vector(gatherfarmap->Size());
    cbdata.invrtsize = 1.0f / C2Vector(gatherfarmap->Size());
    cbuffer.MapAndSetData(cbdata);
    cbuffer.ConstantBufferBind(context, 0x10);
    CGRawInterface::SetPSInputTextures(context, downscalenearmap->Texture(), downscalefarmap->Texture(), nearmask->Texture(), 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::Draw(context, 3);
    CGRawInterface::UnbindPSInputs(context, 3);
}
}

namespace NRadEngine {
void CGDof::FloodFill(SGThreadContext &context, const CGEngineUniforms<SGPerViewUniforms> &, C2iVector vpsize, C2iVector displaysize, C2Vector vpfraction)
{
    SGMarker marker_(context, "Flood Fill");
    SGBindRenderTargets binding(context, vpsize, displaysize, vpfraction, floodfillfarmap, floodfillnearmap);
    const unsigned int faronly = UseFarOnlyPermutation();
    const SGPixelShader &pixelshader = floodfill[faronly].Shader();
    CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
    CGRawInterface::SetPixelShader(context, pixelshader);
    SGDOFConstants cbdata;
    cbdata.viewportsize = binding.vpsize;
    cbdata.uvclamp = (C2Vector(cbdata.viewportsize) - 0.5f) / C2Vector(floodfillfarmap->Size());
    cbdata.invrtsize = 1.0f / C2Vector(floodfillfarmap->Size());
    cbuffer.MapAndSetData(cbdata);
    cbuffer.ConstantBufferBind(context, 0x10);
    CGRawInterface::SetPSInputTextures(context, gathernearmap->Texture(), gatherfarmap->Texture(), 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::Draw(context, 3);
    CGRawInterface::UnbindPSInputs(context, 2);
}
}

namespace NRadEngine {
void CGDof::Composite(SGThreadContext &context, const CGEngineUniforms<SGPerViewUniforms> &, C2iVector vpsize, C2iVector displaysize, C2Vector vpfraction)
{
    SGMarker marker_(context, "Composite");
    SGBindRenderTargets binding(context, vpsize, displaysize, vpfraction, outputmap, nullptr);
    const unsigned int msaa = MSAAPermutation();
    const unsigned int altfx = UseAltFXPermutation();
    const unsigned int fogblur = UseFogBlurPermutation();
    const unsigned int faronly = UseFarOnlyPermutation();
    const SGPixelShader &pixelshader = faronly ? compositefaronly[msaa].Shader() : composite[msaa][altfx][fogblur].Shader();
    CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
    CGRawInterface::SetPixelShader(context, pixelshader);
    SGTexture textures[] = {floodfillnearmap->Texture(), floodfillfarmap->Texture(), inputmap->Texture(), depthmap->Texture(), *altfxmap, nearmask->Texture(), *fogramp};
    CGRawInterface::SetPSInputTextures(context, textures, 7, 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::Draw(context, 3);
    CGRawInterface::UnbindPSInputs(context, 7);
    CGRawInterface::UnbindRenderTargets(context, 2);
}
}

namespace NRadEngine {
static const char *kDOFTierNames[] = {"hi", "med", "low"};
static const unsigned int kMSAASampleCounts[] = {1, 2, 4};
}

namespace NRadEngine {
extern const CSymbol64 kDOFSrc;
extern const CSymbol64 kAltFXMap;
extern const CSymbol64 kSolidTransparentDepth;
extern const CSymbol64 kDOFDownscaleNear;
extern const CSymbol64 kDOFDownscaleFar;
extern const CSymbol64 kDOFNearMask;
extern const CSymbol64 kDOFNearMaskTemp;
extern const CSymbol64 kDOFGatherNear;
extern const CSymbol64 kDOFGatherFar;
extern const CSymbol64 kDOFFloodFillNear;
extern const CSymbol64 kDOFFloodFillFar;
extern const CSymbol64 kDOF;

int CGDof::Initialize()
{
    const CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    inputmap = rtmgr->FindRenderTexture(kDOFSrc);
    altfxmap = rtmgr->FindTexture(kAltFXMap);
    fogramp = rtmgr->FindTexture(RAD_SYM("k_fog_ramp"));
    depthmap = rtmgr->FindDepthBuffer(kSolidTransparentDepth);
    downscalenearmap = rtmgr->FindRenderTexture(kDOFDownscaleNear);
    downscalefarmap = rtmgr->FindRenderTexture(kDOFDownscaleFar);
    nearmask = rtmgr->FindRenderTexture(kDOFNearMask);
    nearmasktemp = rtmgr->FindRenderTexture(kDOFNearMaskTemp);
    gathernearmap = rtmgr->FindRenderTexture(kDOFGatherNear);
    gatherfarmap = rtmgr->FindRenderTexture(kDOFGatherFar);
    floodfillnearmap = rtmgr->FindRenderTexture(kDOFFloodFillNear);
    floodfillfarmap = rtmgr->FindRenderTexture(kDOFFloodFillFar);
    outputmap = rtmgr->FindRenderTexture(kDOF);

    CAllocator &allocator = CMemoryContext::System();
    CArchive *archive = CGlobal<CArchive>::Instance();

    RAD_RETURN_ON_ERROR(fullscreentrivs.Initialize(RAD_SYM("dof_vs"), archive, allocator, nullptr));
    const CMemBlock *vssemantics = fullscreentrivs.Semantics();

    for (unsigned int msaa = 0; msaa < 3; ++msaa)
    {
        for (unsigned int altfx = 0; altfx <= 1; ++altfx)
        {
            for (unsigned int fogblur = 0; fogblur <= 1; ++fogblur)
            {
                CFixedStringT<64> suffix;
                if (msaa > 0)
                    suffix.Append(MakeTStrPrintF<512>("_msaa%ux", kMSAASampleCounts[msaa]).Ascii());
                if (altfx)
                    suffix.Append("_altfx");
                if (fogblur)
                    suffix.Append("_fogblur");

                CFixedStringT<64> downscalename("dofdownscale_ps");
                downscalename.Append(suffix);
                CFixedStringT<64> compositename("dofcomposite_ps");
                compositename.Append(suffix);

                CGStandaloneShader<SGPixelShader> &downscaleshader = downscale[msaa][altfx][fogblur];
                RAD_RETURN_ON_ERROR(downscaleshader.Initialize(downscalename.ToSymbol(1, 0), archive, allocator, vssemantics));
                CGStandaloneShader<SGPixelShader> &compositeshader = composite[msaa][altfx][fogblur];
                RAD_RETURN_ON_ERROR(compositeshader.Initialize(compositename.ToSymbol(1, 0), archive, allocator, vssemantics));
            }
        }

        CFixedStringT<64> suffix;
        if (msaa > 0)
            suffix.Append(MakeTStrPrintF<512>("_msaa%ux", kMSAASampleCounts[msaa]).Ascii());
        suffix.Append("_faronly");

        CFixedStringT<64> downscalename("dofdownscale_ps");
        downscalename.Append(suffix);
        CFixedStringT<64> compositename("dofcomposite_ps");
        compositename.Append(suffix);

        CGStandaloneShader<SGPixelShader> &downscaleshader = downscalefaronly[msaa];
        RAD_RETURN_ON_ERROR(downscaleshader.Initialize(downscalename.ToSymbol(1, 0), archive, allocator, vssemantics));
        CGStandaloneShader<SGPixelShader> &compositeshader = compositefaronly[msaa];
        RAD_RETURN_ON_ERROR(compositeshader.Initialize(compositename.ToSymbol(1, 0), archive, allocator, vssemantics));
    }

    RAD_RETURN_ON_ERROR(computenearmask.Initialize(RAD_SYM("computenearmask_cs"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(dilatenearmask.Initialize(RAD_SYM("dilatenearmask_cs"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(nearmaskblurh.Initialize(RAD_SYM("nearmaskblur_h_ps"), archive, allocator, vssemantics));
    RAD_RETURN_ON_ERROR(nearmaskblurv.Initialize(RAD_SYM("nearmaskblur_v_ps"), archive, allocator, vssemantics));
    RAD_RETURN_ON_ERROR(floodfill[0].Initialize(RAD_SYM("floodfilldof_ps"), archive, allocator, vssemantics));
    RAD_RETURN_ON_ERROR(floodfill[1].Initialize(RAD_SYM("floodfilldof_ps_faronly"), archive, allocator, vssemantics));

    for (unsigned int ringcount = 0; ringcount < 8; ++ringcount)
    {
        for (unsigned int tier = 0; tier < kNumDOFSampleTiers; ++tier)
        {
            for (unsigned int faronly = 0; faronly <= 1; ++faronly)
            {
                CFixedStringT<64> shadername;
                shadername.SPrintF("dofgather_ps_%02u_%s", ringcount, kDOFTierNames[tier]);
                if (faronly)
                    shadername.Append("_faronly");
                RAD_RETURN_ON_ERROR(gather[ringcount][tier][faronly].Initialize(shadername.ToSymbol(1, 0), archive, allocator, vssemantics));
            }
        }
    }

    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGDOFConstants);
    cbinit.slot = 3;
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbuffer.Initialize(cbinit, CMemoryContext::GpuStack());
    return 0;
}
}

namespace NRadEngine {
int CGDof::Shutdown()
{
    fullscreentrivs.Shutdown();
    computenearmask.Shutdown();
    dilatenearmask.Shutdown();
    nearmaskblurh.Shutdown();
    nearmaskblurv.Shutdown();
    for (unsigned __int64 i = 0; i < 2; ++i)
        floodfill[i].Shutdown();
    for (unsigned __int64 i = 0; i < 4; ++i) {
        for (unsigned __int64 j = 0; j < 2; ++j) {
            for (unsigned __int64 k = 0; k < 2; ++k) {
                downscale[i][j][k].Shutdown();
                composite[i][j][k].Shutdown();
            }
        }
        downscalefaronly[i].Shutdown();
        compositefaronly[i].Shutdown();
    }
    for (unsigned __int64 i = 0; i < 8; ++i)
        for (unsigned __int64 j = 0; j < 3; ++j)
            for (unsigned __int64 k = 0; k < 2; ++k)
                gather[i][j][k].Shutdown();
    cbuffer.Shutdown();
    return 0;
}
}

namespace NRadEngine {
void CGDof::Render(SGThreadContext &context, const CGEngineUniforms<SGPerViewUniforms> &viewuniforms, unsigned __int64 viewportidx)
{
    SGMarker marker_(context, "Depth of Field");
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    CGRawInterface::SetDepthStencilState(context, 0);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::UnbindRenderTargets(context, 8);
    const CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    C2iVector displaysize = rtmgr->DisplaySize();
    C2iVector vpsize(0);
    C2Vector vpfraction = CGRenderConfig::ViewportFraction(viewportidx, displaysize, vpsize);
    Downscale(context, viewuniforms, vpsize, displaysize, vpfraction);
    if (!UseFarOnlyPermutation())
        ComputeNearMask(context, vpsize, displaysize, vpfraction);
    Gather(context, viewuniforms, vpsize, displaysize, vpfraction);
    FloodFill(context, viewuniforms, vpsize, displaysize, vpfraction);
    Composite(context, viewuniforms, vpsize, displaysize, vpfraction);
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    context.InvalidateCachedState();
}
}
