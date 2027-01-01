#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SGCutDecalConstants {
public:
    ::NRadEngine::C2Vector k_cd_position;
    ::NRadEngine::C2Vector k_cd_size;
    float k_cd_rotation;
    float k_cd_intensity;
    float k_cd_falloff;
    unsigned int k_cd_texture_idx;
    float k_cd_glow_intensity;
    SGCutDecalConstants();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SGCutDecalConstants) == 36, "sizeof NRadEngine::NRadGame::SGCutDecalConstants");
static_assert(offsetof(::NRadEngine::NRadGame::SGCutDecalConstants, k_cd_position) == 0, "offsetof NRadEngine::NRadGame::SGCutDecalConstants::k_cd_position");
static_assert(offsetof(::NRadEngine::NRadGame::SGCutDecalConstants, k_cd_size) == 8, "offsetof NRadEngine::NRadGame::SGCutDecalConstants::k_cd_size");
static_assert(offsetof(::NRadEngine::NRadGame::SGCutDecalConstants, k_cd_rotation) == 16, "offsetof NRadEngine::NRadGame::SGCutDecalConstants::k_cd_rotation");
static_assert(offsetof(::NRadEngine::NRadGame::SGCutDecalConstants, k_cd_intensity) == 20, "offsetof NRadEngine::NRadGame::SGCutDecalConstants::k_cd_intensity");
static_assert(offsetof(::NRadEngine::NRadGame::SGCutDecalConstants, k_cd_falloff) == 24, "offsetof NRadEngine::NRadGame::SGCutDecalConstants::k_cd_falloff");
static_assert(offsetof(::NRadEngine::NRadGame::SGCutDecalConstants, k_cd_texture_idx) == 28, "offsetof NRadEngine::NRadGame::SGCutDecalConstants::k_cd_texture_idx");
static_assert(offsetof(::NRadEngine::NRadGame::SGCutDecalConstants, k_cd_glow_intensity) == 32, "offsetof NRadEngine::NRadGame::SGCutDecalConstants::k_cd_glow_intensity");
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgdrawdataset.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgmesh.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/gs/data/sgmaterialdata.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/threading/cfiber.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14cuttingrenderer.h"
namespace NRadEngine { namespace NRadGame {
inline SGCutDecalConstants::SGCutDecalConstants()
    : k_cd_position(0.0f), k_cd_size(0.0f), k_cd_rotation(0.0f), k_cd_intensity(0.0f), k_cd_falloff(0.0f), k_cd_texture_idx(0), k_cd_glow_intensity(0.0f)
{
}
}}

namespace NRadEngine {
namespace NRadGame {
static void CleanupContext(SCuttingRenderContext *context)
{
    RAD_ASSERT(context != 0);
    OutputError(context->cutmap.Destroy(), NWriteLog::eError);
    OutputError(context->cutnormalsmap.Destroy(), NWriteLog::eError);
    OutputError(context->scorchmap.Destroy(), NWriteLog::eError);
    OutputError(context->cutdecaltexture.UnloadAndShutdown(), NWriteLog::eError);
    OutputError(context->scorchdecaltexture.UnloadAndShutdown(), NWriteLog::eError);
    if (context->instancebuffer.IsValid())
        context->instancebuffer.Shutdown();
    RAD_DELETE_IN_(CMemoryContext::System(), context);
}
}
}

namespace NRadEngine {
extern const CSymbol64 kMainPassMap;
namespace NRadGame {
CR14CuttingRenderer::CR14CuttingRenderer(const CPresenceInit &init)
    : CGRenderPass(init), padding(0)
{
    rtallocator = 0;
    timedelta = 0.0f;
    name = "R14 Cutting Decal Pass";
    rtstate.rendertargets[0] = kMainPassMap;
    rtstate.depthtarget = kEmptySymbol;
    rtstate.flags.SetTo(0x80, 0);
    rtstate.clearflags = 0;
    SetRenderPriority(ePreViewport);
    SetApplyRTState(0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14CuttingRenderer::~CR14CuttingRenderer()
{
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14CuttingRenderer::Initialize()
{
    RAD_CHECK_RETURN(CGRenderPass::Initialize());
    rtallocator = &CGlobal<CGRenderTargetManager>(0)->RTAllocator();
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGCutDecalConstants);
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = eUpdatePerDraw;
    cbinit.name = "Cutting Render Constant Buffer";
    cutdecalcb.Initialize(cbinit, gpuallocator);
    unsigned short indices[] = { 0, 1, 2, 2, 3, 0 };
    SGIndexBufferInit ibinit;
    ibinit.numelements = 6;
    ibinit.ibtype = eIB_U16;
    ibinit.dynamic = 0;
    ibinit.data = indices;
    ibinit.name = "Cutting Render Index Buffer";
    cutdecalib.Initialize(ibinit, gpuallocator);
    SGBlendStateDesc blenddesc;
    blenddesc.seperateblend = 0;
    SGRTBlendStateDesc &rtblend = blenddesc.rtblends[0];
    rtblend.enable = 1;
    rtblend.coloreq = eEqAdd;
    rtblend.alphaeq = eEqAdd;
    rtblend.colorsrcop = eBlendZero;
    rtblend.colordestop = eConstantColor;
    rtblend.alphadestop = eBlendOne;
    rtblend.alphasrcop = eBlendOne;
    CGRawInterface::CreateBlendState(blenddesc, glowfadeblendstate);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14CuttingRenderer::InitShaders()
{
    CAllocator &cpuallocator = CMemoryContext::System();
    CArchive *archive = CGlobal<CR14Game>(0)->GameDataArchive();
    RAD_CHECK_RETURN(cutdecalvs.Initialize(RAD_SYM("cutdecal_vs"), archive, cpuallocator, 0));
    const CMemBlock *semantics = cutdecalvs.Semantics();
    RAD_CHECK_RETURN(cutdecalps.Initialize(RAD_SYM("cutdecal_ps"), archive, cpuallocator, semantics));
    RAD_CHECK_RETURN(scorchdecalps.Initialize(RAD_SYM("cut_scorch_decal_ps"), archive, cpuallocator, semantics));
    RAD_CHECK_RETURN(glowfadeps.Initialize(RAD_SYM("cut_glow_fade_ps"), archive, cpuallocator, semantics));
    RAD_CHECK_RETURN(cutnormalsvs.Initialize(RAD_SYM("fullscreentri"), archive, cpuallocator, 0));
    RAD_CHECK_RETURN(cutnormalsps.Initialize(RAD_SYM("cutnormals_ps"), archive, cpuallocator, cutnormalsvs.Semantics()));
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14CuttingRenderer::ShutdownShaders() {
    cutdecalvs.Shutdown();
    cutdecalps.Shutdown();
    scorchdecalps.Shutdown();
    cutnormalsvs.Shutdown();
    cutnormalsps.Shutdown();
    glowfadeps.Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14CuttingRenderer::Shutdown()
{
    CGRawInterface::DestroyBlendState(glowfadeblendstate);
    cutdecalcb.Shutdown();
    cutdecalib.Shutdown();
    RAD_ASSERT(rendercontexts.Used() == 0);
    for (unsigned __int64 i = 0; i < rendercontexts.Used(); ++i)
        CleanupContext(rendercontexts[i]);
    rendercontexts.RemoveAll();
    return CGRenderPass::Shutdown();
}
}
}

namespace NRadEngine {
extern const float kCutDecalFalloff;
extern const float kCutDecalSize;
extern const float kCutDecalIntensity;
extern const float kCutGlowFadeAmount;
namespace NRadGame {

void CR14CuttingRenderer::Render(const CGRenderer &renderer, SGThreadContext &threadcontext, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    const unsigned __int64 numrendercontexts = rendercontexts.Used();
    if (numrendercontexts == 0)
        return;
    threadcontext.InvalidateCachedState();
    CGRawInterface::SetDepthStencilState(threadcontext, 0);
    CGRawInterface::SetRasterizerState(threadcontext, eRSNoCull, 0);
    CGRawInterface::UnbindIAResources(threadcontext);
    CGRawInterface::SetPrimitiveType(threadcontext, eTriangles);
    {
        SGMarker marker(threadcontext, "Clear Context Textures");
        for (unsigned __int64 rcidx = 0; rcidx < numrendercontexts; ++rcidx) {
            SCuttingRenderContext *rendercontext = rendercontexts[rcidx];
            RAD_ASSERT(rendercontext != nullptr);
            if (!rendercontext->enabled || !rendercontext->clear)
                continue;
            SGRenderTarget rts[] = { rendercontext->cutmap.RenderTarget(), rendercontext->cutnormalsmap.RenderTarget(), rendercontext->scorchmap.RenderTarget() };
            CGRawInterface::BeginRenderTargets(threadcontext, rts, 3);
            C4Vector clearclr(0.0f);
            CGRawInterface::ClearRenderTarget(threadcontext, rendercontext->cutmap.RenderTarget(), clearclr);
            CGRawInterface::ClearRenderTarget(threadcontext, rendercontext->cutnormalsmap.RenderTarget(), clearclr);
            CGRawInterface::ClearRenderTarget(threadcontext, rendercontext->scorchmap.RenderTarget(), clearclr);
            CGRawInterface::EndRenderTargets(threadcontext, rts, 3);
            rendercontext->clear = 0;
        }
    }
    {
        SGMarker marker(threadcontext, "Cutting Decals");
        for (unsigned __int64 rcidx = 0; rcidx < numrendercontexts; ++rcidx) {
            SCuttingRenderContext *rendercontext = rendercontexts[rcidx];
            RAD_ASSERT(rendercontext != nullptr);
            const unsigned __int64 numdecals = rendercontext->cutdecals.Used();
            if (!rendercontext->enabled || numdecals == 0)
                continue;
            rendertargets.SetRenderTarget(&rendercontext->cutmap, 0);
            rendertargets.Begin(threadcontext, viewportidx);
            const SGTexture *scorchdecaltex = rendercontext->scorchdecaltexture.Texture();
            CGRawInterface::SetPSInputTextures(threadcontext, *scorchdecaltex, 0);
            CGRawInterface::SetPSSamplers(threadcontext, CGRawInterface::LinearClampSampler(), 0);
            CGRawInterface::SetVertexShader(threadcontext, cutdecalvs.Shader());
            CGRawInterface::SetPixelShader(threadcontext, cutdecalps.Shader());
            CGRawInterface::SetBlendMode(threadcontext, eBlendAdditive);
            SGIndexBuffer ib = cutdecalib.IndexBuffer();
            C2Vector sizescale(0.0f);
            sizescale.x = 2.0f * (1.0f / (float)rendercontext->gridsizex);
            sizescale.y = 2.0f * (1.0f / (float)rendercontext->gridsizey);
            SGCutDecalConstants constants;
            constants.k_cd_size = kCutDecalSize * sizescale;
            constants.k_cd_intensity = kCutDecalIntensity * timedelta;
            constants.k_cd_falloff = kCutDecalFalloff;
            for (unsigned __int64 decalidx = 0; decalidx < numdecals; ++decalidx) {
                const SCuttingDecal &decal = rendercontext->cutdecals[decalidx];
                C2Vector cutpos = decal.position * sizescale;
                cutpos -= 1.0f;
                cutpos.y *= -1.0f;
                constants.k_cd_position = cutpos;
                constants.k_cd_rotation = decal.rotation;
                constants.k_cd_texture_idx = decal.textureidx;
                cutdecalcb.MapAndSetData(constants);
                cutdecalcb.ConstantBufferBind(threadcontext, 0x11);
                CGRawInterface::DrawIndexed(threadcontext, 6, ib, 2, 0);
            }
            rendertargets.End(threadcontext);
        }
    }
    {
        SGMarker marker(threadcontext, "Cutting Normals Generation");
        for (unsigned __int64 rcidx = 0; rcidx < numrendercontexts; ++rcidx) {
            SCuttingRenderContext *rendercontext = rendercontexts[rcidx];
            RAD_ASSERT(rendercontext != nullptr);
            if (!rendercontext->enabled)
                continue;
            rendertargets.SetRenderTarget(&rendercontext->cutnormalsmap, 0);
            rendertargets.Begin(threadcontext, viewportidx);
            CGRawInterface::SetPSInputTextures(threadcontext, rendercontext->cutmap.Texture(), 1);
            CGRawInterface::SetVertexShader(threadcontext, cutnormalsvs.Shader());
            CGRawInterface::SetPixelShader(threadcontext, cutnormalsps.Shader());
            CGRawInterface::SetBlendMode(threadcontext, eBlendOpaque);
            CGRawInterface::Draw(threadcontext, 3);
            rendertargets.End(threadcontext);
        }
    }
    {
        SGMarker marker(threadcontext, "Cutting Scorch/Glow Decals");
        const float glowfadefactor = 1.0f - CMath::Saturate(kCutGlowFadeAmount * timedelta);
        for (unsigned __int64 rcidx = 0; rcidx < numrendercontexts; ++rcidx) {
            SCuttingRenderContext *rendercontext = rendercontexts[rcidx];
            RAD_ASSERT(rendercontext != 0);
            if (!rendercontext->enabled)
                continue;
            rendertargets.SetRenderTarget(&rendercontext->scorchmap, 0);
            rendertargets.Begin(threadcontext, viewportidx);
            CGRawInterface::SetBlendState(threadcontext, glowfadeblendstate, C4Vector(1.0f, glowfadefactor, 1.0f, 1.0f));
            CGRawInterface::SetVertexShader(threadcontext, cutnormalsvs.Shader());
            CGRawInterface::SetPixelShader(threadcontext, glowfadeps.Shader());
            CGRawInterface::Draw(threadcontext, 3);
            SCuttingScorchDecal &scorchdecal = rendercontext->scorchdecal;
            if (scorchdecal.scorchintensity <= 1.1920929e-07f && scorchdecal.glowintensity <= 1.1920929e-07f) {
                rendertargets.End(threadcontext);
                continue;
            }
            CGRawInterface::SetPSInputTextures(threadcontext, *rendercontext->cutdecaltexture.Texture(), 0);
            CGRawInterface::SetPSSamplers(threadcontext, CGRawInterface::LinearClampSampler(), 0);
            CGRawInterface::SetVertexShader(threadcontext, cutdecalvs.Shader());
            CGRawInterface::SetPixelShader(threadcontext, scorchdecalps.Shader());
            CGRawInterface::SetBlendMode(threadcontext, eBlendAdditive);
            SGIndexBuffer ib = cutdecalib.IndexBuffer();
            C2Vector sizescale(0.0f);
            sizescale.x = 2.0f * (1.0f / (float)rendercontext->gridsizex);
            sizescale.y = 2.0f * (1.0f / (float)rendercontext->gridsizey);
            SGCutDecalConstants constants;
            constants.k_cd_size = kCutDecalSize * sizescale;
            constants.k_cd_intensity = scorchdecal.scorchintensity * timedelta;
            constants.k_cd_falloff = 0.0f;
            constants.k_cd_glow_intensity = scorchdecal.glowintensity * timedelta;
            constants.k_cd_rotation = scorchdecal.rotation;
            constants.k_cd_texture_idx = scorchdecal.textureidx;
            C2Vector scorchpos = scorchdecal.position * sizescale;
            scorchpos -= 1.0f;
            scorchpos.y *= -1.0f;
            constants.k_cd_position = scorchpos;
            cutdecalcb.MapAndSetData(constants);
            cutdecalcb.ConstantBufferBind(threadcontext, 0x11);
            CGRawInterface::DrawIndexed(threadcontext, 6, ib, 2, 0);
            rendertargets.End(threadcontext);
            rendercontext->scorchdecal.scorchintensity = 0.0f;
            rendercontext->scorchdecal.glowintensity = 0.0f;
        }
    }
    CGRawInterface::UnbindVertexShader(threadcontext, 0);
    CGRawInterface::UnbindPixelShader(threadcontext);
    threadcontext.InvalidateCachedState();
    CGDrawDataBase::ResetCachedState();
}
}
}

namespace NRadEngine {
namespace NRadGame {
SCuttingRenderContext *CR14CuttingRenderer::CreateContext(CModel *boxmodel, unsigned __int64 gridsizex, unsigned __int64 gridsizey, float texeldensity)
{
    RAD_ASSERT(boxmodel != nullptr);
    RAD_ASSERT(gridsizex > 0);
    RAD_ASSERT(gridsizey > 0);
    const unsigned __int64 numinstances = gridsizex * gridsizey;
    if (numinstances == 0)
        return 0;
    if (!boxmodel->Scene().Materials().Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Provided cutting box model has no materials!"); } while (0);
        return 0;
    }
    CAllocator &cpuallocator = CMemoryContext::System();
    CAllocator &gpuallocator = CMemoryContext::Gpu();
    SCuttingRenderContext *newcontext = RAD_NEW_IN_(cpuallocator, SCuttingRenderContext)();
    newcontext->cutdecals.SetAllocator(cpuallocator);
    newcontext->cutdecals.Reserve(64);
    newcontext->gridsizex = (unsigned int)gridsizex;
    newcontext->gridsizey = (unsigned int)gridsizey;
    const CGMaterial &material = boxmodel->Scene().Materials()[0];
    const CTable<SShaderInputData> &auxinputs = material.MaterialData().auxillaryinputs;
    CSymbol64 cutdecalid = kEmptySymbol;
    CSymbol64 scorcedecalid = kEmptySymbol;
    const unsigned __int64 numauxinputs = auxinputs.Used();
    for (unsigned __int64 i = 0; i < numauxinputs; ++i) {
        if (auxinputs[i].inputname == RAD_SYM("cutting_cut_decal"))
            cutdecalid = auxinputs[i].textureassetid;
        else if (auxinputs[i].inputname == RAD_SYM("cutting_scorch_decal"))
            scorcedecalid = auxinputs[i].textureassetid;
    }
    if (cutdecalid == kEmptySymbol || scorcedecalid == kEmptySymbol) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to find decal auxillary inputs on the cuttable material"); } while (0);
        CleanupContext(newcontext);
        return 0;
    }
    CFiber::Suspend(0);
    int err = newcontext->cutdecaltexture.LoadAndInit(cutdecalid, 1);
    if (err) {
        CFixedStringT<2048> errmsg;
        ExtractErrorMessage(err, 1, 0, errmsg);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to load cut decal for cutting render context: %s", errmsg.Ascii()); } while (0);
        CleanupContext(newcontext);
        return 0;
    } else
        do { if (err != 0) do { ProxyHandleError(err); } while (0); } while (0);
    CFiber::Suspend(0);
    err = newcontext->scorchdecaltexture.LoadAndInit(scorcedecalid, 1);
    if (err) {
        CFixedStringT<2048> errmsg;
        ExtractErrorMessage(err, 1, 0, errmsg);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to load scorch decal for cutting render context: %s", errmsg.Ascii()); } while (0);
        CleanupContext(newcontext);
        return 0;
    } else
        do { if (err != 0) do { ProxyHandleError(err); } while (0); } while (0);
    CFiber::Suspend(0);
    const unsigned __int64 texsizex = (unsigned __int64)CMath::Round((float)gridsizex * texeldensity);
    const unsigned __int64 texsizey = (unsigned __int64)CMath::Round((float)gridsizey * texeldensity);
    err = newcontext->cutmap.Initialize(eR16eUNORM, texsizex, texsizey, 1, 1, RAD_SYM("Cut Target"), 0, 0, eMSAANone, eEQAASamples1x, 0, *rtallocator, eRTBucketNone, eRTBucketNone);
    if (err) {
        CFixedStringT<2048> errmsg;
        ExtractErrorMessage(err, 1, 0, errmsg);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create cut target for cutting render context: %s", errmsg.Ascii()); } while (0);
        CleanupContext(newcontext);
        return 0;
    } else
        do { if (err != 0) do { ProxyHandleError(err); } while (0); } while (0);
    CFiber::Suspend(0);
    err = newcontext->cutnormalsmap.Initialize(eR8G8eSNORM, texsizex, texsizey, 1, 1, RAD_SYM("Cut Normals Target"), 0, 0, eMSAANone, eEQAASamples1x, 0, *rtallocator, eRTBucketNone, eRTBucketNone);
    if (err) {
        CFixedStringT<2048> errmsg;
        ExtractErrorMessage(err, 1, 0, errmsg);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create cut normals target for cutting render context: %s", errmsg.Ascii()); } while (0);
        CleanupContext(newcontext);
        return 0;
    } else
        do { if (err != 0) do { ProxyHandleError(err); } while (0); } while (0);
    CFiber::Suspend(0);
    err = newcontext->scorchmap.Initialize(eR16G16eFLOAT, texsizex, texsizey, 1, 1, RAD_SYM("Cutting Scorch Target"), 0, 0, eMSAANone, eEQAASamples1x, 0, *rtallocator, eRTBucketNone, eRTBucketNone);
    if (err) {
        CFixedStringT<2048> errmsg;
        ExtractErrorMessage(err, 1, 0, errmsg);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create scorch target for cutting render context: %s", errmsg.Ascii()); } while (0);
        CleanupContext(newcontext);
        return 0;
    } else
        do { if (err != 0) do { ProxyHandleError(err); } while (0); } while (0);
    CFiber::Suspend(0);
    SGStructuredBufferInit sbinit;
    sbinit.stride = sizeof(SCuttingInstanceData);
    sbinit.numelements = numinstances;
    sbinit.dynamic = 1;
    sbinit.lifetime = ePersistent;
    newcontext->instancebuffer.Initialize(sbinit, gpuallocator);
    const SGBufferInput &bufferinput = newcontext->instancebuffer.BufferInputUnsafe();
    const SGTexture &cutmaptexture = newcontext->cutmap.Texture();
    const SGTexture &cutnormalstexture = newcontext->cutnormalsmap.Texture();
    const SGTexture &scorchmaptexture = newcontext->scorchmap.Texture();
    const CGScene &scene = boxmodel->Scene();
    const unsigned __int64 nummeshes = scene.Meshes().Used();
    for (unsigned __int64 meshidx = 0; meshidx < nummeshes; ++meshidx) {
        const CGMesh &mesh = scene.Meshes()[meshidx];
        const unsigned __int64 numdraws = mesh.DrawDataSets().Used();
        for (unsigned __int64 drawidx = 0; drawidx < numdraws; ++drawidx) {
            CGDrawDataSet &drawset = mesh.DrawDataSets()[drawidx];
            drawset.OverrideInputBuffer(RAD_SYM("k_cutting_instance_buffer"), eVertexShader, &bufferinput);
            drawset.OverrideInputBuffer(RAD_SYM("k_cutting_instance_buffer"), ePixelShader, &bufferinput);
            drawset.OverrideTexture(RAD_SYM("k_cutting_decal_map"), ePixelShader, &cutmaptexture);
            drawset.OverrideTexture(RAD_SYM("k_cutting_normal_map"), ePixelShader, &cutnormalstexture);
            drawset.OverrideTexture(RAD_SYM("k_cutting_scorch_map"), ePixelShader, &scorchmaptexture);
        }
    }
    rendercontexts.Grow(newcontext);
    return newcontext;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14CuttingRenderer::DestroyContext(SCuttingRenderContext *context)
{
    if (!context)
        return;
    unsigned int found = 0;
    const unsigned __int64 numcontexts = rendercontexts.Used();
    for (unsigned __int64 i = 0; i < numcontexts; ++i) {
        if (rendercontexts[i] == context) {
            rendercontexts.Remove(i, 1);
            found = 1;
            break;
        }
    }
    if (!found) {
        RAD_ASSERT(false);
        return;
    }
    CleanupContext(context);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14CuttingRenderer::Update(float dt)
{
    const unsigned __int64 numcontexts = rendercontexts.Used();
    for (unsigned __int64 rcidx = 0; rcidx < numcontexts; ++rcidx) {
        SCuttingRenderContext *rctxt = rendercontexts[rcidx];
        const __int64 numdecals = rctxt->cutdecals.Used();
        for (__int64 decalidx = numdecals - 1; decalidx >= 0; --decalidx) {
            SCuttingDecal &decal = rctxt->cutdecals[decalidx];
            decal.fadetime -= dt;
            if (decal.fadetime <= 0.0f)
                rctxt->cutdecals.Remove(decalidx, 1);
        }
    }
    timedelta = dt;
}
}
}
