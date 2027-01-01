#include "engine/libs/containers/cstring.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "gs/cgdepthbuffer.h"
namespace NRadEngine {
static const CSymbol64 kReductionTargetNames[] = {
    RAD_SYM("k_depth_reduction_target0"),
    RAD_SYM("k_depth_reduction_target1"),
    RAD_SYM("k_depth_reduction_target2"),
    RAD_SYM("k_depth_reduction_target3"),
};
}

#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
#include "gs/cgrenderconfig.h"
#include "gs/cgrenderer.h"
#include "gs/cgshadowmappool.h"
#include "numerics/cmath.h"
#include "gs/cgrendertargetmanager.h"
#include "gs/gstypes.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdepthstencilstate.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/numerics/c44matrix.h"
namespace NRadEngine {
struct SGReductionConstants {
public:
    ::NRadEngine::C4Vector projectionmin;
    ::NRadEngine::C4Vector invprojectionsize;
    unsigned int texturesizex;
    unsigned int texturesizey;
    unsigned int numgroupsx;
};
}
static_assert(sizeof(::NRadEngine::SGReductionConstants) == 44, "sizeof NRadEngine::SGReductionConstants");
static_assert(offsetof(::NRadEngine::SGReductionConstants, projectionmin) == 0, "offsetof NRadEngine::SGReductionConstants::projectionmin");
static_assert(offsetof(::NRadEngine::SGReductionConstants, invprojectionsize) == 16, "offsetof NRadEngine::SGReductionConstants::invprojectionsize");
static_assert(offsetof(::NRadEngine::SGReductionConstants, texturesizex) == 32, "offsetof NRadEngine::SGReductionConstants::texturesizex");
static_assert(offsetof(::NRadEngine::SGReductionConstants, texturesizey) == 36, "offsetof NRadEngine::SGReductionConstants::texturesizey");
static_assert(offsetof(::NRadEngine::SGReductionConstants, numgroupsx) == 40, "offsetof NRadEngine::SGReductionConstants::numgroupsx");
namespace NRadEngine {
struct SGEVSMConstants {
public:
    ::NRadEngine::C3Vector cascadescale;
    float filtersizeu;
    float filtersizev;
    unsigned int arrayidx;
    float proja;
    float projb;
    float nearclip;
    float farclip;
    unsigned int linearizedepth;
    float texturewidth;
    float textureheight;
    unsigned int htilewidth;
    unsigned int htileheight;
    unsigned int neomode;
    unsigned int linearhtile;
};
}
static_assert(sizeof(::NRadEngine::SGEVSMConstants) == 68, "sizeof NRadEngine::SGEVSMConstants");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, cascadescale) == 0, "offsetof NRadEngine::SGEVSMConstants::cascadescale");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, filtersizeu) == 12, "offsetof NRadEngine::SGEVSMConstants::filtersizeu");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, filtersizev) == 16, "offsetof NRadEngine::SGEVSMConstants::filtersizev");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, arrayidx) == 20, "offsetof NRadEngine::SGEVSMConstants::arrayidx");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, proja) == 24, "offsetof NRadEngine::SGEVSMConstants::proja");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, projb) == 28, "offsetof NRadEngine::SGEVSMConstants::projb");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, nearclip) == 32, "offsetof NRadEngine::SGEVSMConstants::nearclip");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, farclip) == 36, "offsetof NRadEngine::SGEVSMConstants::farclip");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, linearizedepth) == 40, "offsetof NRadEngine::SGEVSMConstants::linearizedepth");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, texturewidth) == 44, "offsetof NRadEngine::SGEVSMConstants::texturewidth");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, textureheight) == 48, "offsetof NRadEngine::SGEVSMConstants::textureheight");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, htilewidth) == 52, "offsetof NRadEngine::SGEVSMConstants::htilewidth");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, htileheight) == 56, "offsetof NRadEngine::SGEVSMConstants::htileheight");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, neomode) == 60, "offsetof NRadEngine::SGEVSMConstants::neomode");
static_assert(offsetof(::NRadEngine::SGEVSMConstants, linearhtile) == 64, "offsetof NRadEngine::SGEVSMConstants::linearhtile");

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/simd/constants.h"
#include "engine/libs/simd/creal4.h"
#include "engine/libs/simd/intrin.h"
#include "engine/libs/gs/cgcomputebarrier.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/gs/cglight.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {
static C4Vector LogarithmicSplits(float nearclip, float farclip, float mindepth, float maxdepth, unsigned __int64 numcascades, float lambda)
{
    const float cliprange = farclip - nearclip;
    const float minz = nearclip + mindepth * cliprange;
    const float maxz = nearclip + maxdepth * cliprange;
    const float range = maxz - minz;
    const float ratio = maxz / minz;

    C4Vector splits(0.0f);
    for (unsigned __int64 i = 0; i < numcascades; ++i)
    {
        const float p = (float)(i + 1) / (float)numcascades;
        const float logsplit = minz * CMath::Pow(ratio, p);
        const float uniformsplit = minz + range * p;
        const float d = lambda * (logsplit - uniformsplit) + uniformsplit;
        splits[i] = (d - nearclip) / cliprange;
    }
    for (unsigned __int64 i = numcascades; i < 4; ++i)
        splits[i] = splits[i - 1] + 1.1920929e-07f;
    return splits;
}
}

namespace NRadEngine {
static unsigned __int64 CalcCascadeViewProjIndex(unsigned __int64 viewportidx, unsigned __int64 shadowmapidx, unsigned __int64 cascadeidx)
{
    return cascadeidx + shadowmapidx * 4 + viewportidx * CGRenderConfig::NumShadowCascadeMaps() * 4;
}
}

namespace NRadEngine {
static ETextureFormat EVSMTextureFormat()
{
    const unsigned int highprecision = CGRenderConfig::UseHighPrecisionEVSM();
    return highprecision ? eR32G32B32A32eFLOAT : eR16G16B16A16eUNORM;
}
}

namespace NRadEngine {
unsigned int CGShadowMapPool::FindShadowLightCache(const CGLightInstance *light) const
{
    for (unsigned __int64 i = 0; i < cachedshadowlights.Used(); ++i)
    {
        if (light == cachedshadowlights[i])
            return (unsigned int)i;
    }
    return 0xffffffff;
}

void CGShadowMapPool::ThrottleShadowLights(CFlagsT<unsigned int, 1> &usedmask)
{
    if (CGRenderConfig::DisableShadowThrottling())
        return;

    CFlagsT<unsigned int, 1> forcedflags(0);
    CFixedTable<CGLightInstance *, 16> newlist;
    for (unsigned __int64 i = 0; i < shadowlights.Used(); ++i)
    {
        CGLightInstance *light = shadowlights[i];
        if (!light->EnableShadowThrottling() || FindShadowLightCache(light) == 0xffffffff)
        {
            newlist.Grow(light);
            forcedflags.Set(1 << i);
        }
    }

    unsigned __int64 max = 5;
    const unsigned __int64 firstrr = newlist.Used();
    if (firstrr >= 5)
        max = firstrr + 1;

    CFixedTable<CGLightInstance *, 16> deferred;
    for (unsigned __int64 i = 0; i < shadowlights.Used(); ++i)
    {
        CGLightInstance *light = shadowlights[i];
        if (forcedflags.True(1 << i))
            continue;
        if (newlist.Used() < max)
        {
            newlist.Grow(light);
        }
        else
        {
            unsigned __int64 evict = (unsigned __int64)-1;
            unsigned __int64 evictlast = light->LastRenderedFrame();
            for (unsigned __int64 j = firstrr; j < max; ++j)
            {
                const unsigned __int64 otherlast = newlist[j]->LastRenderedFrame();
                if (otherlast > evictlast)
                {
                    evict = j;
                    evictlast = otherlast;
                }
            }
            if (evict != (unsigned __int64)-1)
            {
                deferred.Grow(newlist[evict]);
                newlist[evict] = light;
            }
            else
            {
                deferred.Grow(light);
            }
        }
    }

    for (unsigned __int64 i = 0; i < deferred.Used(); ++i)
    {
        CGLightInstance *light = deferred[i];
        const unsigned int cacheslot = FindShadowLightCache(light);
        light->SetShadowMapIndex(cacheslot);
        if (cacheslot != 0xffffffff)
            usedmask.Set(1 << cacheslot);
    }

    for (unsigned __int64 i = 0; i < newlist.Used(); ++i)
        shadowlights[i] = newlist[i];
    shadowlights.SetUsed(newlist.Used());
}
}

namespace NRadEngine {
void CGShadowMapPool::ReadbackReducedDepth(unsigned __int64 viewportidx, C3Vector &minpos, C3Vector &maxpos)
{
    minpos = C3Vector(0.0f);
    maxpos = C3Vector(1.0f);

    const CGFullScreenEffectSettings &fsfx = *CGlobal<CGFullScreenEffectSettings>::Instance();
    if (!SDSMEnabled(fsfx))
        return;

    unsigned int reducedepth = 1;
    unsigned int reducexy = !CGRenderConfig::VREnabled();
    reducedepth = reducedepth && fsfx.shadow.AutoFitCascades();
    reducexy = reducexy && fsfx.shadow.AutoFitCascadesXY();
    if (!reducedepth)
        return;

    const unsigned __int64 latency = CurrentReadbackLatency();
    if (currframe + 1 < latency)
        return;
    if (cascadelights.Used() == 0)
        return;

    const unsigned __int64 bufferidx = (currframe + 1) % latency;
    SReductionBuffer &buff = reductionbuffers[viewportidx];
    const CReal4 *cur = (const CReal4 *)CGSurfaceManager::Lock(buff.readbackbuffers[bufferidx]);

    const unsigned __int64 numcomponents = reducexy ? 3 : 1;
    for (unsigned __int64 compidx = 0; compidx < numcomponents; ++compidx)
    {
        CReal4 min(1.0f);
        CReal4 max(0.0f);
        for (unsigned __int64 i = 0; i < 2; ++i)
            min = Min(min, *cur++);
        for (unsigned __int64 i = 0; i < 2; ++i)
            max = Max(max, *cur++);

        using namespace NRadSimd;
        min = Min(Min(min, CReal4(o32_swizzle<eLY, eLZ, eLW, eLX>(min.bits))),
                  Min(CReal4(o32_swizzle<eLZ, eLW, eLX, eLY>(min.bits)), CReal4(o32_swizzle<eLW, eLX, eLY, eLZ>(min.bits))));
        max = Max(Max(max, CReal4(o32_swizzle<eLY, eLZ, eLW, eLX>(max.bits))),
                  Max(CReal4(o32_swizzle<eLZ, eLW, eLX, eLY>(max.bits)), CReal4(o32_swizzle<eLW, eLX, eLY, eLZ>(max.bits))));

        if (min.X() != 1.0f || max.X() != 0.0f)
        {
            const unsigned __int64 outcompidx = compidx == 0 ? 2 : compidx - 1;
            minpos[outcompidx] = CMath::Saturate(min.X());
            maxpos[outcompidx] = CMath::Saturate(max.X());
        }
    }
    CGSurfaceManager::Unlock(buff.readbackbuffers[bufferidx]);
}
}

namespace NRadEngine {
void CGShadowMapPool::CalculateCascadePartitions(unsigned __int64 viewportidx, C4Vector &cascadesplits, C4Vector &splitdepths,
                                                 C3Vector &cascademin, C3Vector &cascademax)
{
    const CGlobal<CGRenderer> renderer(nullptr);
    const float nearclip = renderer->GetNearClip(viewportidx);
    const float farclip = renderer->GetFarClip(viewportidx);
    const float clipdist = farclip - nearclip;
    const unsigned __int64 numcascades = CascadeCountForViewport(viewportidx);

    const CGFullScreenEffectSettings &fsfx = *CGlobal<CGFullScreenEffectSettings>::Instance();
    float cascadedistance = fsfx.shadow.cascadedistance;
    cascadedistance *= CGRenderConfig::ShadowCascadeDistanceScale();
    cascadedistance = CMath::Saturate((cascadedistance - nearclip) / clipdist);

    ReadbackReducedDepth(viewportidx, cascademin, cascademax);
    cascademax.z = CMath::Min(cascademax.z, cascadedistance);

    const float lambda = SDSMEnabled(*CGlobal<CGFullScreenEffectSettings>::Instance()) ? 1.0f : CGRenderConfig::PSSMLambda();
    cascadesplits = LogarithmicSplits(nearclip, farclip, cascademin.z, cascademax.z, numcascades, lambda);
    splitdepths = C4Vector(nearclip) + C4Vector(clipdist) * cascadesplits;
}
}

namespace NRadEngine {
void CGShadowMapPool::ResizeShadowMaps() {
    const unsigned __int64 cascademapsize = CGRenderConfig::ShadowCascadeMapSize();
    const unsigned __int64 mapsz = CGRenderConfig::ShadowMapSize();
    const EMSAAMode shadowmsaamode = CGRenderConfig::ShadowMSAAMode();

    OutputError(CGlobal<CGRenderTargetManager, 0>::Instance()->ResizeFixedDepthTarget(kShadowDepthMap0, mapsz, mapsz, shadowmsaamode), NWriteLog::eError);
    OutputError(CGlobal<CGRenderTargetManager, 0>::Instance()->ResizeFixedTarget(kShadowMap, mapsz, mapsz, eMSAANone, eEQAASamplesDefault), NWriteLog::eError);
    OutputError(CGlobal<CGRenderTargetManager, 0>::Instance()->ResizeFixedTarget(kTempEVSMTexture, mapsz, mapsz, eMSAANone, eEQAASamplesDefault), NWriteLog::eError);
    OutputError(CGlobal<CGRenderTargetManager, 0>::Instance()->ResizeFixedDepthTarget(kCascadeDepthMap0, cascademapsize, cascademapsize, shadowmsaamode), NWriteLog::eError);
    OutputError(CGlobal<CGRenderTargetManager, 0>::Instance()->ResizeFixedTarget(kShadowMapCascade, cascademapsize, cascademapsize, eMSAANone, eEQAASamplesDefault), NWriteLog::eError);
    OutputError(CGlobal<CGRenderTargetManager, 0>::Instance()->ResizeFixedTarget(kTempCascadeEVSMTexture, cascademapsize, cascademapsize, eMSAANone, eEQAASamplesDefault), NWriteLog::eError);
}
}

namespace NRadEngine {
void CGShadowMapPool::ReduceDepthBufferPriv(CGSComputeContext &context, unsigned __int64 viewportidx, unsigned __int64 bufferidx, unsigned __int64 latency)
{
    SReductionBuffer &buff = reductionbuffers[viewportidx];
    SGBufferOutput output = buff.buffer.BufferOutput();

    unsigned int reducexy = !CGRenderConfig::VREnabled();
    const CGlobal<CGFullScreenEffectSettings> fsfx(nullptr);
    reducexy = reducexy && fsfx->shadow.AutoFitCascadesXY();

    SGReductionConstants *constants = reductioncbuffer.Map<SGReductionConstants>();
    unsigned int w = (unsigned int)depthbuffer->Width();
    unsigned int h = (unsigned int)depthbuffer->Height();
    if (CGRenderConfig::VREnabled())
        w /= 2;
    constants->texturesizex = w;
    constants->texturesizey = h;
    constants->numgroupsx = CGRawInterface::DispatchSize(8, w);

    const CGlobal<CGRenderer> renderer(nullptr);
    const C44Matrix &projinv = renderer->GetProjInv(viewportidx, eRenderViewMono);
    const float nearclip = renderer->GetNearClip(viewportidx);
    C4Vector maxextent = C4Vector(1.0f, 1.0f, 1.0f, 1.0f) * projinv;
    maxextent /= maxextent.w;
    C4Vector minextent = C4Vector(-1.0f, -1.0f, 1.0f, 1.0f) * projinv;
    minextent /= minextent.w;
    minextent.z = nearclip;
    constants->projectionmin = minextent;
    C3Vector extentsize = maxextent.To3D() - minextent.To3D();
    constants->invprojectionsize = C4Vector(C3Vector(1.0f) / extentsize, 1.0f);
    reductioncbuffer.Unmap();
    reductioncbuffer.ConstantBufferBind(context);

    const unsigned int numcleargroups = (reducexy ? 6 : 2) * 8;
    {
        CGComputeBarrierT<CGSComputeContext> barrier(context, reductionimmbuffer.BufferOutput());

        const SGComputeShader &clearcs = depthreductionclearcs[reducexy].Shader();
        CGRawInterface::SetComputeShader(context, clearcs);
        CGRawInterface::SetCSInputTextures(context, depthbuffer->Texture(), 0);
        CGRawInterface::SetCSOutputBuffers(context, reductionimmbuffer.BufferOutput(), 0, 0);
        CGRawInterface::Dispatch(context, numcleargroups, 1, 1);
        barrier.SyncBetweenComputeAndCompute();

        const unsigned __int64 msaamode = CGRenderConfig::MSAAMode();
        const unsigned __int64 lagged = latency > 1 ? 1 : 0;
        const SGComputeShader &reductioncs = depthreductioncs[msaamode][lagged][reducexy].Shader();
        CGRawInterface::SetComputeShader(context, reductioncs);
        const unsigned int dispatchx = CGRawInterface::DispatchSize(8, (unsigned int)depthbuffer->Width());
        const unsigned int dispatchy = CGRawInterface::DispatchSize(8, (unsigned int)depthbuffer->Height());
        CGRawInterface::Dispatch(context, dispatchx, dispatchy, 1);
        CGRawInterface::UnbindCSInputs(context, 1);
        CGRawInterface::UnbindCSOutputs(context, 1);
    }
    {
        CGComputeBarrierT<CGSComputeContext> barrier(context, output);

        const SGComputeShader &finalcs = depthreductionfinalpass.Shader();
        CGRawInterface::SetComputeShader(context, finalcs);
        CGRawInterface::SetCSInputBuffers(context, reductionimmbuffer.BufferInput(), 0);
        CGRawInterface::SetCSOutputBuffers(context, output, 0, 0);
        CGRawInterface::Dispatch(context, numcleargroups, 1, 1);
        CGRawInterface::UnbindCSInputs(context, 1);
        CGRawInterface::UnbindCSOutputs(context, 1);
    }
}
}

namespace NRadEngine {
void CGShadowMapPool::ConvertToEVSM(SGThreadContext &context, CGSComputeContext &, CGDepthBuffer *srcdepthmap, CGRenderTexture *outputmap, CGRenderTexture *tempmap,
                                    const C3Vector &scale, unsigned int arrayidx, float filtersize, float shadowresolution, float proja, float projb, float nearclip,
                                    float farclip, unsigned int linearizedepth)
{
    C2Vector filterscale = CGRenderConfig::ScaleCascadeFiltering() ? scale : C3Vector(1.0f);
    filterscale *= CGRenderConfig::ShadowFilteringScale();
    const float filtersizeu = CMath::Clamp(filtersize * filterscale.x, 1.0f, 9.0f);
    const float filtersizev = CMath::Clamp(filtersize * filterscale.y, 1.0f, 9.0f);
    const EMSAAMode shadowmsaamode = CGRenderConfig::ShadowMSAAMode();

    SGEVSMConstants *constants = nullptr;
    constants = evsmconstants.Map<SGEVSMConstants>();
    constants->cascadescale = scale;
    constants->filtersizeu = filtersizeu;
    constants->filtersizev = filtersizev;
    constants->arrayidx = arrayidx;
    constants->proja = proja;
    constants->projb = projb;
    constants->nearclip = nearclip;
    constants->farclip = farclip;
    constants->linearizedepth = linearizedepth;
    constants->texturewidth = (float)outputmap->Width();
    constants->textureheight = (float)outputmap->Height();
    const unsigned int htilewidth = (unsigned int)((srcdepthmap->Width() + 7) / 8);
    const unsigned int htileheight = (unsigned int)((srcdepthmap->Height() + 7) / 8);
    constants->htilewidth = htilewidth;
    constants->htileheight = htileheight;
    constants->neomode = CGS::NeoMode() ? 1 : 0;
    constants->linearhtile = 0;
    evsmconstants.Unmap();

    CGPixelState::ClearPixelShaderInputs(context);
    const unsigned int outputsz = (unsigned int)CMath::Ceil((float)outputmap->Width() * shadowresolution);
    evsmconstants.ConstantBufferBind(context, 16);
    rsstate.Apply(context);
    dsstate.Apply(context);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindGeometryShader(context);
    CGRawInterface::UnbindTessellationShaders(context);

    const SGVertexShader &vs = fullscreentrivs.Shader();
    const SGPixelShader &convertps = evsmconvert[shadowmsaamode].Shader();
    CGRawInterface::SetVertexShader(context, vs);
    CGRawInterface::SetPixelShader(context, convertps);
    const SGRenderTarget &rt = outputmap->RTArraySlices(arrayidx);
    CGRawInterface::BeginRenderTarget(context, rt);
    CGRawInterface::SetRenderTarget(context, rt);
    CGRawInterface::SetPSInputTextures(context, srcdepthmap->Texture(), 0);
    CGRawInterface::SetViewport(context, 0, 0, outputsz, outputsz, 0.0f, 1.0f);
    CGRawInterface::Draw(context, 3);
    CGRawInterface::EndRenderTarget(context, rt);
    CGRawInterface::UnbindRenderTargets(context, 1);
    CGRawInterface::UnbindPSInputs(context, 2);

    if (filtersizeu > 1.0f || filtersizev > 1.0f)
    {
        const unsigned int sampleradiusu = (unsigned int)(filtersizeu / 2.0f + 0.499f);
        const SGPixelShader &blurhps = evsmblurh[sampleradiusu].Shader();
        CGRawInterface::SetPixelShader(context, blurhps);
        CGRawInterface::BeginRenderTarget(context, tempmap->RenderTarget());
        CGRawInterface::SetRenderTarget(context, tempmap->RenderTarget());
        CGRawInterface::SetPSInputTextures(context, outputmap->Texture(), 0);
        CGRawInterface::Draw(context, 3);
        CGRawInterface::EndRenderTarget(context, tempmap->RenderTarget());
        CGRawInterface::UnbindPSInputs(context, 2);

        const unsigned int sampleradiusv = (unsigned int)(filtersizev / 2.0f + 0.499f);
        const SGPixelShader &blurvps = evsmblurv[sampleradiusv].Shader();
        CGRawInterface::SetPixelShader(context, blurvps);
        CGRawInterface::BeginRenderTarget(context, rt);
        CGRawInterface::SetRenderTarget(context, rt);
        CGRawInterface::SetPSInputTextures(context, tempmap->Texture(), 0);
        CGRawInterface::Draw(context, 3);
        CGRawInterface::EndRenderTarget(context, rt);
        CGRawInterface::UnbindPSInputs(context, 2);
    }

    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
}
}

namespace NRadEngine {
CGShadowMapPool::CGShadowMapPool()
    : cascademap(nullptr)
    , shadowmap(nullptr)
    , activeshadowmapmask(0)
    , lastprimarydirection(0.0f)
    , primarydirlightchanged(0)
    , padding(0)
{
    currframe = 0;
    nextframe = 0;
    depthbuffer = nullptr;
    for (unsigned __int64 i = 0; i < 1; ++i)
    {
        cascadedepthmap[i] = nullptr;
        shadowdepthmap[i] = nullptr;
    }
    tempcascadeevsm = nullptr;
    tempevsm = nullptr;
    cascademap = nullptr;
    shadowmap = nullptr;
    totalnumshadowlights = 0;
    totalnumcascadelights = 0;
    warningframecounter = 0;
    for (unsigned __int64 i = 0; i < 16; ++i)
    {
        tempshadowlights[i] = nullptr;
        tempcascadelights[i] = nullptr;
    }
}
}

namespace NRadEngine {

extern const CSymbol64 kDefaultDepth;

int CGShadowMapPool::Initialize(CGRenderTargetManager &rtmgr)
{
    static const char *kMSAASuffix[] = {"", "_msaa2x", "_msaa4x"};
    CAllocator &allocator = CMemoryContext::System();
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    CArchive *archive = CGlobal<CArchive>::Instance();

    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    uniforms.InitConstruct(maxviewports, 0, &allocator);
    for (unsigned __int64 i = 0; i < maxviewports; ++i)
        uniforms[i].Initialize(gpuallocator, ePersistent);

    const unsigned __int64 cascadearraysize = CGRenderConfig::NumShadowCascadeMaps() * 4;
    const unsigned __int64 cascademapsize = CGRenderConfig::ShadowCascadeMapSize();
    const unsigned __int64 mapsz = CGRenderConfig::ShadowMapSize();
    const EMSAAMode shadowmsaamode = CGRenderConfig::ShadowMSAAMode();
    const unsigned __int64 numviewproj = CGRenderConfig::NumShadowCascadeMaps() * 4 * CGRenderConfig::MaxViewports();
    cascadeviewproj.InitConstruct(numviewproj, 0, &allocator);
    invcascademats.InitConstruct(numviewproj, 0, &allocator);

    const ETextureFormat evsmformat = EVSMTextureFormat();

    RAD_RETURN_ON_ERROR(rtmgr.CreateFixedSizeDepthTarget(kShadowDepthMap0, mapsz, mapsz, 1, eD32eFLOAT, 1, shadowmsaamode, 1, 0, eRTBucketFastMemVolatileShadow));
    shadowdepthmap[0] = rtmgr.FindDepthBuffer(kShadowDepthMap0);
    RAD_RETURN_ON_ERROR(rtmgr.CreateFixedSizeTarget(kShadowMap, mapsz, mapsz, 16, evsmformat, 0, 0, eMSAANone, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    shadowmap = rtmgr.FindRenderTexture(kShadowMap);
    RAD_RETURN_ON_ERROR(rtmgr.CreateFixedSizeTarget(kTempEVSMTexture, mapsz, mapsz, 1, evsmformat, 0, 0, eMSAANone, 0, eRTBucketTempShadowMaps, eRTBucketNone, eEQAASamplesDefault));
    tempevsm = rtmgr.FindRenderTexture(kTempEVSMTexture);

    RAD_RETURN_ON_ERROR(rtmgr.CreateFixedSizeDepthTarget(kCascadeDepthMap0, cascademapsize, cascademapsize, 1, eD32eFLOAT, 1, shadowmsaamode, 1, 0, eRTBucketFastMemVolatileCascade));
    cascadedepthmap[0] = rtmgr.FindDepthBuffer(kCascadeDepthMap0);
    RAD_RETURN_ON_ERROR(rtmgr.CreateFixedSizeTarget(kShadowMapCascade, cascademapsize, cascademapsize, cascadearraysize, evsmformat, 0, 0, eMSAANone, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    cascademap = rtmgr.FindRenderTexture(kShadowMapCascade);
    RAD_RETURN_ON_ERROR(rtmgr.CreateFixedSizeTarget(kTempCascadeEVSMTexture, cascademapsize, cascademapsize, 1, evsmformat, 0, 0, eMSAANone, 0, eRTBucketTempShadowMaps, eRTBucketNone, eEQAASamplesDefault));
    tempcascadeevsm = rtmgr.FindRenderTexture(kTempCascadeEVSMTexture);

    depthbuffer = rtmgr.FindDepthBuffer(kDefaultDepth);

    RAD_RETURN_ON_ERROR(depthreductionclearcs[0].Initialize(RAD_SYM("depthreduction_clear"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[0][0][0].Initialize(RAD_SYM("depthreduction"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[0][1][0].Initialize(RAD_SYM("depthreduction_lag"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductionclearcs[1].Initialize(RAD_SYM("depthreduction_clear_xy"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[0][0][1].Initialize(RAD_SYM("depthreduction_xy"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[0][1][1].Initialize(RAD_SYM("depthreduction_lag_xy"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductionfinalpass.Initialize(RAD_SYM("depthreduction_finalpass"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[1][0][0].Initialize(RAD_SYM("depthreduction_msaa2x"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[2][0][0].Initialize(RAD_SYM("depthreduction_msaa4x"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[1][1][0].Initialize(RAD_SYM("depthreduction_msaa2x_lag"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[2][1][0].Initialize(RAD_SYM("depthreduction_msaa4x_lag"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[1][0][1].Initialize(RAD_SYM("depthreduction_msaa2x_xy"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[2][0][1].Initialize(RAD_SYM("depthreduction_msaa4x_xy"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[1][1][1].Initialize(RAD_SYM("depthreduction_msaa2x_lag_xy"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(depthreductioncs[2][1][1].Initialize(RAD_SYM("depthreduction_msaa4x_lag_xy"), archive, allocator, nullptr));

    SGTypedBufferInit redbuffinit;
    redbuffinit.numelements = 3072;
    redbuffinit.format = eR32eUINT;
    redbuffinit.computetarget = 1;
    redbuffinit.gpuwritable = 1;
    redbuffinit.name = "Depth reduction atomic buffer";
    reductionimmbuffer.Initialize(redbuffinit, gpuallocator);

    redbuffinit.numelements = 48;
    redbuffinit.name = "Depth reduction final buffer";
    reductionbuffers.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 vpidx = 0; vpidx < maxviewports; ++vpidx)
    {
        SReductionBuffer &buff = reductionbuffers[vpidx];
        buff.buffer.Initialize(redbuffinit, gpuallocator);
        buff.readbackbuffers.SetUsed(2);
        for (unsigned __int64 i = 0; i < 2; ++i)
            buff.readbackbuffers[i] = CGSurfaceManager::CreateReadbackBuffer(redbuffinit.numelements * 4, "Depth reduction readback");
    }

    SGConstantBufferInit reductioncbinit;
    reductioncbinit.size = sizeof(SGReductionConstants);
    reductioncbinit.slot = 3;
    reductioncbinit.dynamic = 1;
    reductioncbinit.lifetime = eTemporary;
    reductioncbuffer.Initialize(reductioncbinit, gpuallocator);

    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGEVSMConstants);
    cbinit.slot = 3;
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    evsmconstants.Initialize(cbinit, gpuallocator);

    RAD_RETURN_ON_ERROR(fullscreentrivs.Initialize(RAD_SYM("evsmconvert_vs"), archive, allocator, nullptr));
    const CMemBlock *semantics = fullscreentrivs.Semantics();

    for (unsigned __int64 i = 0; i < 3; ++i)
    {
        CFixedStringT<64> shadername("evsmconvert");
        shadername += kMSAASuffix[i];
        RAD_RETURN_ON_ERROR(evsmconvert[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, semantics));
        shadername = "evsmconvert_cs";
        shadername += kMSAASuffix[i];
        RAD_RETURN_ON_ERROR(evsmconvertcs[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, nullptr));
    }

    for (unsigned int i = 0; i <= 4; ++i)
    {
        CFixedStringT<64> shadername;
        shadername.SPrintF("evsmblur_horizontal_%u", i);
        RAD_RETURN_ON_ERROR(evsmblurh[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, semantics));
        shadername.SPrintF("evsmblur_cs_horizontal_%u", i);
        RAD_RETURN_ON_ERROR(evsmblurcsh[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, nullptr));
        shadername.SPrintF("evsmblur_vertical_%u", i);
        RAD_RETURN_ON_ERROR(evsmblurv[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, semantics));
        shadername.SPrintF("evsmblur_cs_vertical_%u", i);
        RAD_RETURN_ON_ERROR(evsmblurcsv[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, nullptr));
    }

    SGDepthStencilStateDesc dsdesc;
    dsdesc.depthtest = 0;
    dsdesc.depthwrite = 0;
    dsdesc.stencilmode = SGDepthStencilStateDesc::eStencilOff;
    dsstate.Initialize(dsdesc);

    SGRasterizerStateDesc rsdesc(SGRasterizerStateDesc::eCW, 0, 0, 0);
    rsdesc.cullmode = SGRasterizerStateDesc::eCullNone;
    rsstate.Initialize(rsdesc);

    cachedshadowlights.SetUsed(16);
    for (unsigned __int64 i = 0; i < 16; ++i)
        cachedshadowlights[i] = nullptr;
    return 0;
}
}

namespace NRadEngine {

int CGShadowMapPool::Shutdown()
{
    for (unsigned __int64 i = 0; i < uniforms.Used(); ++i)
        uniforms[i].Shutdown();
    uniforms.Reset(0);

    evsmconstants.Shutdown();
    for (__int64 i = 4; i >= 0; --i)
    {
        evsmblurcsv[i].Shutdown();
        evsmblurv[i].Shutdown();
        evsmblurcsh[i].Shutdown();
        evsmblurh[i].Shutdown();
    }
    for (__int64 i = 2; i >= 0; --i)
    {
        evsmconvertcs[i].Shutdown();
        evsmconvert[i].Shutdown();
    }
    fullscreentrivs.Shutdown();
    dsstate.Shutdown();
    rsstate.Shutdown();

    depthreductionclearcs[0].Shutdown();
    depthreductionclearcs[1].Shutdown();
    depthreductionfinalpass.Shutdown();
    for (unsigned __int64 i = 0; i < 3; ++i)
    {
        depthreductioncs[i][1][0].Shutdown();
        depthreductioncs[i][0][0].Shutdown();
        depthreductioncs[i][1][1].Shutdown();
        depthreductioncs[i][0][1].Shutdown();
    }

    reductionimmbuffer.Shutdown();
    for (unsigned __int64 vpidx = 0; vpidx < reductionbuffers.Used(); ++vpidx)
    {
        SReductionBuffer &buff = reductionbuffers[vpidx];
        for (unsigned __int64 i = 0; i < buff.readbackbuffers.Used(); ++i)
        {
            CGSurfaceManager::DestroyReadbackBuffer(buff.readbackbuffers[i]);
            buff.readbackbuffers[i] = SGReadbackBuffer();
        }
        buff.buffer.Shutdown();
        CMemory::Destruct(&buff);
    }
    reductionbuffers.Reset(0);
    reductioncbuffer.Shutdown();

    cachedshadowlights.SetUsed(0);
    cascadeviewproj.Reset(0);
    return 0;
}
}

namespace NRadEngine {
void CGShadowMapPool::SubmitBegin()
{
    shadowlights.SetUsed(0);
    cascadelights.SetUsed(0);
    for (unsigned __int64 i = 0; i < 16; ++i) {
        tempshadowlights[i] = 0;
        tempcascadelights[i] = 0;
    }
    totalnumshadowlights = 0;
    totalnumcascadelights = 0;
    activeshadowmapmask = 0;
}
}

namespace NRadEngine {
void CGShadowMapPool::SubmitEnd() {
    if (warningframecounter > 0)
        --warningframecounter;
    if (warningframecounter == 0) {
        if (totalnumshadowlights > 16)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Too many shadow-casting spotlights in scene (%u, limit is %u) - disabling shadows for spotlights", totalnumshadowlights, 16); } while (0);
        const int maxcascades = CGRenderConfig::NumShadowCascadeMaps();
        if (totalnumcascadelights > maxcascades)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Too many shadow-casting directional lights in scene (%u, limit is %u) - disabling shadows for directional lights", totalnumcascadelights, maxcascades); } while (0);
        warningframecounter = 165;
    }
    totalnumshadowlights = 0;
    totalnumcascadelights = 0;
    currframe = nextframe;
}
}

namespace NRadEngine {
void CGShadowMapPool::ReduceDepthBuffer(CGSComputeContext &context, unsigned __int64 viewportidx)
{
    const unsigned int maxlatency = CMath::Clamp(CGRenderConfig::SDSMReadbackLatency(), 1u, 2u);
    const unsigned __int64 latency = CurrentReadbackLatency();

    const CGFullScreenEffectSettings &fsfx = *CGlobal<CGFullScreenEffectSettings>::Instance();
    if (!SDSMEnabled(fsfx))
        return;
    if (cascadelights.Used() == 0)
        return;

    SGComputeMarker marker(context, "Depth Buffer Reduction");

    const unsigned __int64 bufferidx = currframe % latency;
    ReduceDepthBufferPriv(context, viewportidx, bufferidx, latency);
    SReductionBuffer &buff = reductionbuffers[viewportidx];
    CGRawInterface::CopyToReadbackBuffer(context, buff.readbackbuffers[bufferidx], buff.buffer.Buffer());
    nextframe = currframe + 1;

    if (latency == 1 && maxlatency > 1)
    {
        ReduceDepthBufferPriv(context, viewportidx, 1, latency);
        CGRawInterface::CopyToReadbackBuffer(context, buff.readbackbuffers[1], buff.buffer.Buffer());
        nextframe = 1;
    }
}
}

namespace NRadEngine {
unsigned int CGShadowMapPool::AddShadowLight(CGLightInstance &light)
{
    if (!CGRenderConfig::EnableDynamicLighting() && !light.Light().UseLightShaftShadows())
        return 0;
    const unsigned __int64 shadowidx = CSysThread::AtomicIncrementVariable32(&totalnumshadowlights);
    if (shadowidx >= 16)
        return 0;
    tempshadowlights[shadowidx] = &light;
    return 1;
}
}

namespace NRadEngine {
unsigned int CGShadowMapPool::AddCascadeLight(CGLightInstance &light)
{
    const unsigned __int64 idx = CSysThread::AtomicIncrementVariable32(&totalnumcascadelights);
    if (idx < 16) {
        tempcascadelights[idx] = &light;
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CGShadowMapPool::AssignShadowMapsToLights(const CGLightInstance *primarydirlight)
{
    for (unsigned __int64 i = 0; i < CMath::Min((unsigned __int64)totalnumshadowlights, (unsigned __int64)16); ++i)
        shadowlights.Grow(tempshadowlights[i]);
    for (unsigned __int64 i = 0; i < CMath::Min((unsigned __int64)totalnumcascadelights, (unsigned __int64)16); ++i)
        cascadelights.Grow(tempcascadelights[i]);

    const unsigned __int64 maxcascadelights = CGRenderConfig::NumShadowCascadeMaps();
    if (primarydirlight == nullptr)
    {
        const unsigned __int64 num = CMath::Min(cascadelights.Used(), maxcascadelights);
        for (unsigned __int64 i = 0; i < num; ++i)
            cascadelights[i]->SetShadowMapIndex((unsigned int)i);
        cascadelights.SetUsed(num);
    }
    else
    {
        totalnumcascadelights = 0;
        const unsigned __int64 num = cascadelights.Used();
        for (unsigned __int64 i = 0; i < num; ++i)
        {
            if (cascadelights[i] == primarydirlight)
            {
                cascadelights[i]->SetShadowMapIndex(0);
                cascadelights[0] = cascadelights[i];
                totalnumcascadelights = 1;
                break;
            }
        }
        cascadelights.SetUsed(totalnumcascadelights);
    }

    C3Vector primarydir(0.0f);
    if (cascadelights.Used() > 0)
        primarydir = cascadelights[0]->Light().Direction();
    primarydirlightchanged = lastprimarydirection.Dot(primarydir) < 0.999f;
    lastprimarydirection = primarydir;

    CFlagsT<unsigned int, 1> usedmask((__int64)0);
    if (shadowlights.Used() > 5)
        ThrottleShadowLights(usedmask);

    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 i = 0; i < shadowlights.Used(); ++i)
    {
        CGLightInstance *light = shadowlights[i];
        unsigned int shadowmapidx = FindShadowLightCache(light);
        if (shadowmapidx == 0xffffffff)
            shadowmapidx = FirstBitSet(~usedmask.Flags());
        light->SetShadowMapIndex(shadowmapidx);
        light->SetLastRenderedFrame(CGS::CurrentFrame());

        for (unsigned __int64 viewportidx = 0; viewportidx < numviewports; ++viewportidx)
        {
            SGShadowUniforms &su = uniforms[viewportidx].Uniforms();
            su.k_shadow_mats[shadowmapidx] = light->SpotlightShadowMatrix().Transpose();
            su.k_shadow_near_clip[shadowmapidx] = C4Vector(light->ShadowNearClip());
        }

        cachedshadowlights[shadowmapidx] = light;
        usedmask.Set(1 << shadowmapidx);
    }

    for (unsigned int i = 0; i < 16; ++i)
    {
        if (usedmask.False(1 << i))
            cachedshadowlights[i] = nullptr;
    }
    activeshadowmapmask = usedmask.Flags();
}
}

namespace NRadEngine {

void CGShadowMapPool::SetupDirectionalShadow(unsigned __int64 viewportidx, const CGLightInstance &lightinst)
{
    const unsigned __int64 shadowmapidx = lightinst.ShadowMapIndex();
    if (shadowmapidx == 0xffffffff)
        return;

    const unsigned int sdsm = SDSMEnabled(*CGlobal<CGFullScreenEffectSettings>::Instance());
    const unsigned int stabilize = CGRenderConfig::StabilizeCascades() && sdsm == 0;

    C4Vector cascadesplits(0.0f);
    C4Vector splitdepths(0.0f);
    C3Vector cascademin(0.0f);
    C3Vector cascademax(0.0f);
    CalculateCascadePartitions(viewportidx, cascadesplits, splitdepths, cascademin, cascademax);

    const CGLight &light = lightinst.Light();

    const float smapsize = (float)CGRenderConfig::ShadowCascadeMapSize();
    const float halfsmapsize = smapsize / 2.0f;

    C3Vector cascadeoffsets[4];
    C4Vector cascadescales[4];
    C44Matrix shadowmat;

    const CGlobal<CGRenderer> renderer(nullptr);
    const C44Matrix &projinv = renderer->GetProjInv(viewportidx, eRenderViewMono);
    const C44Matrix &viewinv = renderer->GetViewInv(viewportidx, eRenderViewMono);

    C4Vector corners[8] = {
        C4Vector(1.0f, -1.0f, 0.0f, 1.0f),
        C4Vector(-1.0f, -1.0f, 0.0f, 1.0f),
        C4Vector(1.0f, 1.0f, 0.0f, 1.0f),
        C4Vector(-1.0f, 1.0f, 0.0f, 1.0f),
        C4Vector(1.0f, -1.0f, 1.0f, 1.0f),
        C4Vector(-1.0f, -1.0f, 1.0f, 1.0f),
        C4Vector(1.0f, 1.0f, 1.0f, 1.0f),
        C4Vector(-1.0f, 1.0f, 1.0f, 1.0f),
    };
    for (unsigned __int64 i = 0; i < 8; ++i)
    {
        corners[i] = corners[i] * projinv;
        corners[i] /= corners[i].w;
    }

    const C2Vector farsize = corners[6].To2D() - corners[5].To2D();
    const float maxx = corners[5].x + farsize.x * cascademin.x;
    const float miny = corners[5].y + farsize.y * cascademin.y;
    const float minx = corners[5].x + farsize.x * cascademax.x;
    const float maxy = corners[5].y + farsize.y * cascademax.y;

    const C3Vector cornerrays[4] = {
        corners[4].To3D() - corners[0].To3D(),
        corners[5].To3D() - corners[1].To3D(),
        corners[6].To3D() - corners[2].To3D(),
        corners[7].To3D() - corners[3].To3D(),
    };

    const C3Vector lightdir = -light.Direction();
    C3Vector up = -viewinv.Row0AsVec3();
    if (stabilize)
        up = C3Vector(0.0f, 1.0f, 0.0f);

    C33Matrix lightrot;
    lightrot.Row0() = C3Vector::Normalize(C3Vector::Cross(lightdir, up));
    lightrot.Row1() = C3Vector::Normalize(C3Vector::Cross(lightrot.Row0(), lightdir));
    lightrot.Row2() = -lightdir;

    C3Vector cascade0extents(0.0f);
    const unsigned __int64 viewprojoffset = CalcCascadeViewProjIndex(viewportidx, shadowmapidx, 0);
    unsigned int staggered = 0;

    for (unsigned __int64 cascadeidx = 0; cascadeidx < 4; ++cascadeidx)
    {
        const float prevsplitdist = cascadeidx == 0 ? cascademin.z : cascadesplits[cascadeidx - 1];
        const float splitdist = cascadesplits[cascadeidx];

        C3Vector splitcorners[8];
        for (unsigned __int64 i = 0; i < 4; ++i)
        {
            const C3Vector corner = corners[i].To3D();
            const C3Vector nearoffset = cornerrays[i] * prevsplitdist;
            const C3Vector faroffset = cornerrays[i] * splitdist;
            splitcorners[i] = corner + nearoffset;
            splitcorners[i + 4] = corner + faroffset;

            if (splitcorners[i].x <= minx)
            {
                splitcorners[i].x = minx;
                splitcorners[i + 4].x = minx;
            }
            else if (splitcorners[i].x >= maxx)
            {
                splitcorners[i].x = maxx;
                splitcorners[i + 4].x = maxx;
            }

            if (splitcorners[i].y <= miny)
            {
                splitcorners[i].y = miny;
                splitcorners[i + 4].y = miny;
            }
            else if (splitcorners[i].y >= maxy)
            {
                splitcorners[i].y = maxy;
                splitcorners[i + 4].y = maxy;
            }

            splitcorners[i] *= viewinv;
            splitcorners[i + 4] *= viewinv;
        }

        C3Vector splitcenter(0.0f);
        for (unsigned __int64 i = 0; i < 8; ++i)
            splitcenter += splitcorners[i];
        splitcenter /= 8.0f;

        const C3Vector lightcampos = splitcenter;
        const C44Matrix lview = C44Matrix::InverseRotationTranslation(lightrot, lightcampos);

        C3Vector minextents(3.402823466e+38f);
        C3Vector maxextents(-3.402823466e+38f);
        if (stabilize)
        {
            float sphereradius = 0.0f;
            for (unsigned __int64 i = 0; i < 8; ++i)
            {
                const float dist = (splitcorners[i] - splitcenter).Mag();
                sphereradius = CMath::Max(sphereradius, dist);
            }
            sphereradius = CMath::Ceil(sphereradius * 16.0f) / 16.0f;
            maxextents = C3Vector(sphereradius, sphereradius, sphereradius);
            minextents = -maxextents;
        }
        else
        {
            for (unsigned __int64 i = 0; i < 8; ++i)
            {
                const C3Vector lcorner = splitcorners[i] * lview;
                minextents = C3Vector::Min(minextents, lcorner);
                maxextents = C3Vector::Max(maxextents, lcorner);
            }
        }

        const float filterradius = (light.ShadowFilterSize() + 1.0f) * 0.5f * CGRenderConfig::ShadowFilteringScale();
        const float filterscale = (halfsmapsize + filterradius) / halfsmapsize;
        minextents.x *= filterscale;
        minextents.y *= filterscale;
        maxextents.x *= filterscale;
        maxextents.y *= filterscale;

        const C3Vector scampos = splitcenter + lightdir * -minextents.z;
        C44Matrix lworld(lightrot);
        lworld.Row3AsVec3() = scampos;
        const C44Matrix shadowview = C44Matrix::InverseRotationTranslation(lightrot, scampos);

        const C3Vector cascadeextents = maxextents - minextents;
        C44Matrix proj;
        proj.Ortho(minextents.x, maxextents.x, minextents.y, maxextents.y, 0.0f, cascadeextents.z);

        if (stabilize)
        {
            const C44Matrix shadowmatrix = shadowview * proj;
            C3Vector shadoworigin(0.0f, 0.0f, 0.0f);
            shadoworigin = shadoworigin * shadowmatrix;
            shadoworigin *= halfsmapsize;
            const C3Vector roundedorigin(CMath::Round(shadoworigin.x), CMath::Round(shadoworigin.y), CMath::Round(shadoworigin.z));
            C3Vector roundoffset = roundedorigin - shadoworigin;
            roundoffset *= 1.0f / halfsmapsize;
            roundoffset.z = 0.0f;
            proj.Row3AsVec3() += roundoffset;
        }

        const C44Matrix linvproj = C44Matrix::InverseScaleTranslation(proj);
        C44Matrix cascademat = shadowview * proj;
        cascadeviewproj[viewprojoffset + cascadeidx] = cascademat;

        const C44Matrix scalebiasmat = CGLightInstance::CreateScaleBiasMatrix(0.0f, 1, 1.0f);
        const C44Matrix invscalebiasmat = scalebiasmat.Inverse();
        cascademat *= scalebiasmat;

        if (cascadeidx == 0)
        {
            shadowmat = cascademat;
            cascadeoffsets[0] = C3Vector(0.0f, 0.0f, 0.0f);
            cascadescales[0] = C4Vector(1.0f, 1.0f, 1.0f, filterscale);
            cascade0extents = cascadeextents;
        }
        else
        {
            C44Matrix invcascademat = invscalebiasmat * linvproj * lworld;
            if (!ShouldUpdateCascade(cascadeidx))
            {
                invcascademat = invcascademats[viewprojoffset + cascadeidx];
                staggered |= 1 << (unsigned int)cascadeidx;
            }

            C3Vector mincorner = C3Vector(0.0f, 0.0f, 0.0f) * invcascademat;
            mincorner = mincorner * shadowmat;
            C3Vector maxcorner = C3Vector(1.0f, 1.0f, 1.0f) * invcascademat;
            maxcorner = maxcorner * shadowmat;
            const C3Vector cascadescale = C3Vector(1.0f, 1.0f, 1.0f) / (maxcorner - mincorner);
            cascadeoffsets[cascadeidx] = -mincorner;
            cascadescales[cascadeidx] = C4Vector(cascadescale, filterscale);
            invcascademats[viewprojoffset + cascadeidx] = invcascademat;
        }
    }

    SGShadowUniforms &shadowuniforms = uniforms[viewportidx].Uniforms();
    shadowuniforms.k_cascade_mats[shadowmapidx] = shadowmat.Transpose();
    shadowuniforms.k_cascade_staggered = staggered;
    shadowuniforms.k_cascade_num_cascades = uint32_(CascadeCountForViewport(viewportidx));
    for (unsigned __int64 i = 0; i < 4; ++i)
    {
        shadowuniforms.k_cascade_splits[i] = splitdepths[i];
        const unsigned __int64 offsetidx = i + shadowmapidx * 4;
        shadowuniforms.k_cascade_offsets[offsetidx] = C4Vector(cascadeoffsets[i], 0.0f);
        shadowuniforms.k_cascade_scales[offsetidx] = cascadescales[i];
    }
}
}

namespace NRadEngine {
void CGShadowMapPool::ConvertCascadeToEVSM(SGThreadContext &context, CGSComputeContext &computectx, unsigned __int64 viewportidx,
                                           unsigned int cascadeidx, unsigned int smidx, float filtersize, unsigned __int64 depthmapidx)
{
    SGMarker marker(context, "Cascade EVSM Conversion");
    const unsigned int arrayidx = cascadeidx + smidx * 4;
    const SGShadowUniforms &shadowuniforms = uniforms[viewportidx].Uniforms();
    C3Vector cascadescale = shadowuniforms.k_cascade_scales[cascadeidx].To3D();
    ConvertToEVSM(context, computectx, cascadedepthmap[depthmapidx], cascademap, tempcascadeevsm, cascadescale, arrayidx, filtersize,
                  1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0);
}
}

namespace NRadEngine {
void CGShadowMapPool::ConvertShadowMapToEVSM(SGThreadContext &ctx, CGSComputeContext &computectx, unsigned int cascade, unsigned int mip, float exponentpos, float exponentneg, float nearz, float farz) {
    float scale = farz / (farz - nearz);
    float bias = -farz * nearz / (farz - nearz);
    ConvertToEVSM(ctx, computectx, shadowdepthmap[0], shadowmap, tempevsm, C3Vector(1.0f), mip, exponentpos, exponentneg, scale, bias, nearz, farz, 1);
}
}

namespace NRadEngine {
unsigned __int64 CGShadowMapPool::CurrentReadbackLatency() {
    unsigned __int64 latency = CGRenderConfig::SDSMReadbackLatency();
    const CGRenderer *renderer = CGlobal<CGRenderer, 0>::Instance();
    unsigned int anycut = 0;
    for (unsigned __int64 i = 0; i < renderer->viewports.Used(); ++i) {
        if (renderer->viewports[i].cameracut & 0xffffffffu) {
            anycut = 1;
            break;
        }
    }
    if (anycut)
        latency = 1;
    return CMath::Max(latency, (unsigned __int64)1);
}
}

namespace NRadEngine {
unsigned int CGShadowMapPool::ShouldUpdateCascade(unsigned __int64 cascadeidx)
{
    const CGlobal<CGRenderer> renderer(nullptr);
    if (renderer->AnyCameraCut(0xffffffff) || !CGRenderConfig::StaggerCascadeUpdates())
        return 1;

    CGlobal<CGShadowMapPool> shadowpool(nullptr);
    if (shadowpool->primarydirlightchanged)
        return 1;
    if (SDSMEnabled(*CGlobal<CGFullScreenEffectSettings>::Instance()))
        return 1;
    if (CGRenderConfig::NumActiveViewports() > 1)
        return 1;

    const unsigned __int64 currframe = CGS::CurrentFrame();
    if (currframe == 0)
        return 1;
    const unsigned __int64 numcascades = CascadeCountForViewport(0);
    if (numcascades <= 2)
        return 1;
    const unsigned __int64 staggerstartidx = numcascades - 2;
    if (cascadeidx >= staggerstartidx && currframe % 2 == cascadeidx % 2)
        return 0;
    return 1;
}

unsigned int CGShadowMapPool::SDSMEnabled(const CGFullScreenEffectSettings &fsfx)
{
    return CGRenderConfig::EnableSDSM() && fsfx.shadow.AutoFitCascades();
}
}

void NRadEngine::CGShadowMapPool::UpdateBuffers() {}

namespace NRadEngine {
void CGShadowMapPool::UpdateUniforms(unsigned __int64 viewportidx)
{
    uniforms[viewportidx].SetData();
}
}

namespace NRadEngine {
unsigned int CGShadowMapPool::CheckForResize()
{
    const unsigned __int64 shadowmapsize = CGRenderConfig::ShadowMapSize();
    const unsigned __int64 cascademapsize = CGRenderConfig::ShadowCascadeMapSize();
    const EMSAAMode msaamode = CGRenderConfig::ShadowMSAAMode();
    if (shadowmapsize != shadowmap->Width() || cascademapsize != cascademap->Width() || msaamode != shadowdepthmap[0]->MSAAMode()) {
        ResizeShadowMaps();
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
const C44Matrix &CGShadowMapPool::CascadeViewProj(unsigned __int64 viewportidx, unsigned __int64 smidx, unsigned __int64 cascadeidx) const
{
    return cascadeviewproj[CalcCascadeViewProjIndex(viewportidx, smidx, cascadeidx)];
}
}

namespace NRadEngine {
const unsigned __int64 CGShadowMapPool::CascadeCountForViewport(unsigned __int64 viewportidx)
{
    unsigned __int64 numcascades = CGRenderConfig::ShadowCascadeCountOverride(viewportidx);
    if (numcascades == 0)
        numcascades = CGlobal<CGFullScreenEffectSettings>::Instance()->shadow.maxshadowcascades;
    numcascades = CMath::Clamp(numcascades, (unsigned __int64)1, (unsigned __int64)4);
    return numcascades;
}
}

namespace NRadEngine {
const float CGShadowMapPool::kMaxFilterSize = 9.0f;
}
