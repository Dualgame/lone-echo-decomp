#include "engine/libs/numerics/c44matrix.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SGScanRenderingConstants {
public:
    ::NRadEngine::C44Matrix k_scan_render_transform;
    ::NRadEngine::C44Matrix k_scan_capture_inv_proj;
    unsigned int k_scan_grid_width;
    float k_scan_inv_grid_width;
    float k_scan_inv_grid_height;
    float k_scan_point_scale;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SGScanRenderingConstants) == 144, "sizeof NRadEngine::NRadGame::SGScanRenderingConstants");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanRenderingConstants, k_scan_render_transform) == 0, "offsetof NRadEngine::NRadGame::SGScanRenderingConstants::k_scan_render_transform");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanRenderingConstants, k_scan_capture_inv_proj) == 64, "offsetof NRadEngine::NRadGame::SGScanRenderingConstants::k_scan_capture_inv_proj");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanRenderingConstants, k_scan_grid_width) == 128, "offsetof NRadEngine::NRadGame::SGScanRenderingConstants::k_scan_grid_width");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanRenderingConstants, k_scan_inv_grid_width) == 132, "offsetof NRadEngine::NRadGame::SGScanRenderingConstants::k_scan_inv_grid_width");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanRenderingConstants, k_scan_inv_grid_height) == 136, "offsetof NRadEngine::NRadGame::SGScanRenderingConstants::k_scan_inv_grid_height");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanRenderingConstants, k_scan_point_scale) == 140, "offsetof NRadEngine::NRadGame::SGScanRenderingConstants::k_scan_point_scale");
namespace NRadEngine { namespace NRadGame {
struct SGScanCaptureConstants {
public:
    unsigned int k_scan_capture_width;
    unsigned int k_scan_capture_height;
    unsigned int k_scan_inv_sample_rate;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SGScanCaptureConstants) == 12, "sizeof NRadEngine::NRadGame::SGScanCaptureConstants");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanCaptureConstants, k_scan_capture_width) == 0, "offsetof NRadEngine::NRadGame::SGScanCaptureConstants::k_scan_capture_width");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanCaptureConstants, k_scan_capture_height) == 4, "offsetof NRadEngine::NRadGame::SGScanCaptureConstants::k_scan_capture_height");
static_assert(offsetof(::NRadEngine::NRadGame::SGScanCaptureConstants, k_scan_inv_sample_rate) == 8, "offsetof NRadEngine::NRadGame::SGScanCaptureConstants::k_scan_inv_sample_rate");
#include "game/r14/r14utils/cr14scanrenderer.h"
#include "engine/libs/gs/cgrenderpass.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/data/cgshape.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/archive/carchiveinstance.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/gs/cgdepthbuffer.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/vr/cvr.h"

namespace NRadEngine {
extern const CSymbol64 kDefaultDepth;
extern const CSymbol64 kMainPassMap;
namespace NRadGame {
CR14ScanRenderer::CR14ScanRenderer(const CPresenceInit &init)
    : CGRenderPass(init)
    , capture(0)
    , renderscandata(0)
    , scanpointsize(0.85f)
    , invsamplerate(8)
    , scantransform(C3Vector(0.0f), CQuaternion(), 1.0f)
    , capturewidth(0)
    , captureheight(0)
    , rtallocator(nullptr) {
    name = "R14 Scan Pass";
    rtstate.rendertargets[0] = kMainPassMap;
    rtstate.depthtarget = kDefaultDepth;
    rtstate.flags.SetTo(1, 0);
    rtstate.flags.SetTo(2, 0);
    rtstate.flags.Set(0x100);
    rtstate.syncflags.Clear(1);
    rtstate.syncflags.Clear(0x100);
    rtstate.clearflags = 0;
    SetMultiThreaded(1);
}
}}

namespace NRadEngine {
NRadGame::CR14ScanRenderer::~CR14ScanRenderer() {}
}

namespace NRadEngine {
extern const CSymbol64 kNonMSAADepth;
extern const CSymbol64 kViewportTarget;
namespace NRadGame {
int CR14ScanRenderer::Initialize()
{
    RAD_RETURN_ON_ERROR(CGRenderPass::Initialize());
    CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    rtallocator = &rtmanager->RTAllocator();
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGScanRenderingConstants);
    cbinit.dynamic = 1;
    cbinit.lifetime = (EBufferLifetime)1;
    cbinit.slot = 3;
    cbinit.name = "Scan Rendering Constants";
    cbuffer.Initialize(cbinit, gpuallocator);
    cbinit.size = sizeof(SGScanCaptureConstants);
    cbinit.name = "Scan Capture Constants";
    capturecbuffer.Initialize(cbinit, gpuallocator);
    C3Vector verts[8];
    unsigned short indices[36] = {0};
    unsigned short numverts = 0;
    unsigned short numindices = 0;
    CGShape::SetupIndexedSolidBox(numverts, numindices, verts, indices);
    for (unsigned int i = 0; i < 8; ++i)
        verts[i] -= C3Vector(0.5f);
    SGStructuredBufferInit vbinit;
    vbinit.stride = sizeof(C3Vector);
    vbinit.numelements = 8;
    vbinit.dynamic = 0;
    vbinit.gpuwritable = 0;
    vbinit.data = verts;
    vbinit.name = "Scan Rendering Mesh Vertices";
    meshvertices.Initialize(vbinit, gpuallocator);
    meshindices.Initialize(CGRawIndexBuffer::eU16, 36, 0, RAD_SYM("Scan_Rendering_Mesh_Indices"), indices, 0, gpuallocator);
    displayrt = rtmanager->FindRenderTexture(kViewportTarget);
    nonmsaadepth = rtmanager->FindDepthBuffer(kNonMSAADepth);
    RAD_ASSERT(displayrt != 0);
    RAD_ASSERT(nonmsaadepth != 0);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ScanRenderer::Shutdown() {
    cbuffer.Shutdown();
    capturecbuffer.Shutdown();
    meshvertices.Shutdown();
    meshindices.Shutdown(RAD_SYM("Scan_Rendering_Mesh_Indices"));
    RAD_RETURN_ON_ERROR(colorcapture.Destroy());
    RAD_RETURN_ON_ERROR(depthcapture.Destroy());
    return CGRenderPass::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanRenderer::InitShaders() {
    CArchive *archive = CGlobal<CR14Game>(nullptr)->GameDataArchive();
    CAllocator &allocator = CMemoryContext::System();
    CSymbol64 vsname = CGRenderConfig::VREnabled() ? RAD_SYM("scanrender_stereo_vs") : RAD_SYM("scanrender_vs");
    RAD_RETURN_ON_ERROR(scanrendervs.Initialize(vsname, archive, allocator, 0));
    RAD_RETURN_ON_ERROR(scanrenderps.Initialize(RAD_SYM("scanrender_ps"), archive, allocator, &scanrendervs.resource->shaderdata->semantics));
    RAD_RETURN_ON_ERROR(scancapturecs.Initialize(RAD_SYM("scancapture_cs"), archive, allocator, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanRenderer::ShutdownShaders() {
    scanrendervs.Shutdown();
    scanrenderps.Shutdown();
    scancapturecs.Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14ScanRenderer::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    if (capture) {
        unsigned int srcwidth = (unsigned int)displayrt->Width();
        unsigned int srcheight = (unsigned int)displayrt->Height();
        if (CGRenderConfig::VREnabled())
            srcwidth = srcwidth / 2;
        capturewidth = srcwidth / invsamplerate;
        captureheight = srcheight / invsamplerate;
        if (colorcapture.Width() != capturewidth || colorcapture.Height() != captureheight) {
            OutputError(colorcapture.Destroy(), NWriteLog::eError);
            OutputError(colorcapture.Initialize((ETextureFormat)9, capturewidth, captureheight, 1, 1, RAD_SYM("Scan Color Capture"), 1, 0, (EMSAAMode)0, (EEQAASamples)0, 0, *rtallocator, (ERenderTargetBucket)0, (ERenderTargetBucket)0), NWriteLog::eError);
        }
        if (depthcapture.Width() != capturewidth || depthcapture.Height() != captureheight) {
            OutputError(depthcapture.Destroy(), NWriteLog::eError);
            OutputError(depthcapture.Initialize((ETextureFormat)0x23, capturewidth, captureheight, 1, 1, RAD_SYM("Scan Depth Capture"), 1, 0, (EMSAAMode)0, (EEQAASamples)0, 0, *rtallocator, (ERenderTargetBucket)0, (ERenderTargetBucket)0), NWriteLog::eError);
        }
        SGScanCaptureConstants constants;
        constants.k_scan_capture_width = capturewidth;
        constants.k_scan_capture_height = captureheight;
        constants.k_scan_inv_sample_rate = invsamplerate;
        capturecbuffer.MapAndSetData(constants);
        SGTexture srccolor = displayrt->Texture();
        if (CGRenderConfig::VREnabled())
            srccolor = CVR::RenderTargetTexture();
        CGRawInterface::SetComputeShader(context, scancapturecs.Shader());
        capturecbuffer.ConstantBufferBind(context, 0x20);
        CGRawInterface::SetCSInputTextures(context, srccolor, nonmsaadepth->Texture(), 0);
        CGRawInterface::SetCSOutputTextures(context, colorcapture.TextureOutput(), depthcapture.TextureOutput(), 0);
        const unsigned int dispatchx = CGRawInterface::DispatchSize(8, capturewidth);
        const unsigned int dispatchy = CGRawInterface::DispatchSize(8, captureheight);
        CGRawInterface::Dispatch(context, dispatchx, dispatchy, 1);
        CGRawInterface::UnbindCSInputs(context, 2);
        CGRawInterface::UnbindCSOutputs(context, 2);
        captureinvproj = renderer.GetProjInv(0, (ERenderView)0);
        capture = 0;
    }
    if (renderscandata && capturewidth > 0) {
        CGRawInterface::UnbindIAResources(context);
        CGRawInterface::SetPrimitiveType(context, (EPrimType)4);
        SGScanRenderingConstants constants;
        constants.k_scan_render_transform = scantransform;
        constants.k_scan_capture_inv_proj = captureinvproj;
        constants.k_scan_grid_width = capturewidth;
        constants.k_scan_inv_grid_width = 1.0f / (float)capturewidth;
        constants.k_scan_inv_grid_height = 1.0f / (float)captureheight;
        constants.k_scan_point_scale = scanpointsize;
        cbuffer.MapAndSetData(constants);
        cbuffer.ConstantBufferBind(context, 0x11);
        CGRawInterface::SetVSInputTextures(context, colorcapture.Texture(), depthcapture.Texture(), 0, 0, 0);
        CGRawInterface::SetVSInputBuffers(context, meshvertices.BufferInput(), 2, 0, 0);
        CGRawInterface::SetVertexShader(context, scanrendervs.Shader());
        CGRawInterface::SetPixelShader(context, scanrenderps.Shader());
        CGRawInterface::SetDepthStencilState(context, 2);
        CGRawInterface::SetRasterizerState(context, (ERasterizerState)0, 0);
        CGRawInterface::SetBlendMode(context, (EBlendMode)0);
        const unsigned int multiplier = CGRenderConfig::VREnabled() ? 2 : 1;
        const unsigned int instancecount = capturewidth * captureheight * multiplier;
        CGRawInterface::DrawIndexedInstanced(context, (unsigned int)meshindices.Count(), meshindices.Internal(), meshindices.ElemSize(), instancecount, 0);
        context.InvalidateCachedState();
        CGDrawDataBase::ResetCachedState();
        CGRawInterface::UnbindIAResources(context);
    }
}
}

}
