#include "game/r14/r14utils/cr14starrenderer.h"
#include "engine/libs/gs/cgrenderpass.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderpasses.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgrenderer.h"
#include "game/r14/r14game/cr14game.h"

namespace NRadEngine {
extern const float kR14StarSizefalloff;
extern const float kR14StarSizeMin;
extern const float kR14StarSizeMax;
extern const float kR14StarIntensityFalloff;
extern const float kR14StarBrightness;
extern const float kR14StarIntensity;
namespace NRadGame {
static const SStarInstanceData kStarData[15448] = {
#include "kStarData.inc"
};
int CR14StarRenderer::CreateContext(SStarRenderingContext &context) {
    CAllocator &allocator = CMemoryContext::GpuStack();
    context.constants.sizefalloff = kR14StarSizefalloff;
    context.constants.sizemin = kR14StarSizeMin;
    context.constants.sizemax = kR14StarSizeMax;
    context.constants.intensityfalloff = kR14StarIntensityFalloff;
    context.constants.intensitymax = kR14StarBrightness;
    context.constants.intensity = kR14StarIntensity;
    SGConstantBufferInit cbinit;
    cbinit.size = 0x18;
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = 3;
    cbinit.name = "Star Rendering Constant Buffer";
    context.starcb.Initialize(cbinit, allocator);
    SGStructuredBufferInit instanceinit;
    instanceinit.stride = sizeof(SStarInstanceData);
    instanceinit.numelements = 15448;
    instanceinit.lifetime = (EBufferLifetime)0;
    instanceinit.data = (void *)kStarData;
    context.instancebuffer.Initialize(instanceinit, allocator);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StarRenderer::DestroyContext(SStarRenderingContext &context)
{
    context.starcb.Shutdown();
    context.instancebuffer.Shutdown();
    return 0;
}
}}

namespace NRadEngine {
extern const CSymbol64 kDefaultDepth;
extern const CSymbol64 kMainPassMap;
namespace NRadGame {
CR14StarRenderer::CR14StarRenderer(const CPresenceInit &init) : CGRenderPass(init), mainpass(nullptr) {
    name = "R14 Star Pass";
    rtstate.rendertargets[0] = kMainPassMap;
    rtstate.depthtarget = kDefaultDepth;
    rtstate.flags.Clear(0x80);
    rtstate.flags.Set(0x100);
    rtstate.syncflags.Clear(1);
    rtstate.syncflags.Clear(0x100);
    rtstate.clearflags = 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14StarRenderer::~CR14StarRenderer() {
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StarRenderer::Initialize()
{
    RAD_RETURN_ON_ERROR(CGRenderPass::Initialize());
    priority = eViewport;
    CAllocator &allocator = CMemoryContext::GpuStack();
    unsigned short indices[6] = {0, 1, 2, 2, 3, 0};
    SGIndexBufferInit ibinit;
    ibinit.numelements = 6;
    ibinit.ibtype = eIB_U16;
    ibinit.dynamic = 0;
    ibinit.data = indices;
    ibinit.name = "Star Render Index Buffer";
    ibuffer.Initialize(ibinit, allocator);
    RAD_RETURN_ON_ERROR(CreateContext(rendercontext));
    mainpass = static_cast<CGRenderPassMain *>(CGlobal<CGRenderer>::Instance()->FindFirstRenderPass(CGRenderPassMain::Identity_()));
    RAD_ASSERT(mainpass);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StarRenderer::InitShaders()
{
    CArchive *archive = CGlobal<CR14Game>::Instance()->GameDataArchive();
    RAD_ASSERT(archive);
    CArchiveSelect a_(archive);
    CAllocator &cpuallocator = CMemoryContext::System();
    if (CGRenderConfig::VREnabled())
        RAD_RETURN_ON_ERROR(vshader.Initialize(RAD_SYM("star_stereo_vs"), archive, cpuallocator, 0));
    else
        RAD_RETURN_ON_ERROR(vshader.Initialize(RAD_SYM("star_vs"), archive, cpuallocator, 0));
    RAD_RETURN_ON_ERROR(pshader.Initialize(RAD_SYM("star_ps"), archive, cpuallocator, vshader.Semantics()));
    RAD_RETURN_ON_ERROR(texture.LoadAndInit(RAD_SYM("vst_starfield_star_a"), 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StarRenderer::Shutdown()
{
    RAD_RETURN_ON_ERROR(DestroyContext(rendercontext));
    ibuffer.Shutdown();
    return CGRenderPass::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14StarRenderer::ShutdownShaders() {
    vshader.Shutdown();
    pshader.Shutdown();
    RAD_RETURN_ON_ERROR(texture.UnloadAndShutdown());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14StarRenderer::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx) {
    if (rendercontext.constants.intensity <= 1.1920929e-07f)
        return;
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::SetVSInputBuffers(context, rendercontext.instancebuffer.BufferInput(), 0, 0, 0);
    CGRawInterface::SetPSInputTextures(context, *texture.Texture(), 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetVertexShader(context, vshader.Shader());
    CGRawInterface::SetPixelShader(context, pshader.Shader());
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetDepthStencilState(context, mainpass->DepthTestState());
    rendercontext.starcb.MapAndSetData(rendercontext.constants);
    rendercontext.starcb.ConstantBufferBind(context, 17);
    CGRawInterface::SetBlendMode(context, eBlendAdditive);
    const unsigned int stars = CGRenderConfig::VREnabled() ? 30896 : 15448;
    SGIndexBuffer indices = ibuffer.IndexBuffer();
    CGRawInterface::DrawIndexedInstanced(context, 6, indices, 2, stars, 0);
    context.InvalidateCachedState();
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(context);
}
}}
