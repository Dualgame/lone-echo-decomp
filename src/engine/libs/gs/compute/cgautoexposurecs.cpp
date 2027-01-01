#include "archive/carchive.h"
#include "error/errormacros.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "essentials/csymbol64.h"
#include "gs/cgdepthbuffer.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgrenderer.h"
#include "gs/cgrendertargetallocator.h"
#include "gs/cgrendertargetmanager.h"
#include "gs/cgrendertexture.h"
#include "numerics/c44matrix.h"
#include "numerics/cmath.h"
#include "numerics/halfvectors.h"
#include "essentials/cmemory.h"
#include "essentials/safecast.h"
#include "gs/cgbuffer.h"
#include "gs/cgcomputebarrier.h"
#include "gs/cgdrawdata.h"
#include "gs/cgs.h"
#include "gs/cgstandaloneshader.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "simulation/cclock.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
}

#include <stddef.h>
namespace NRadEngine {
struct SGConstants {
public:
    float timedelta;
    float adaptationrate;
    unsigned int enableadaptation;
    float autoexposuremin;
    float autoexposuremax;
    float keyvalue;
    unsigned int exposurereadidx;
    unsigned int exposurewriteidx;
    unsigned int numspheres;
    unsigned int viewportidx;
};
}
static_assert(sizeof(::NRadEngine::SGConstants) == 40, "sizeof NRadEngine::SGConstants");
static_assert(offsetof(::NRadEngine::SGConstants, timedelta) == 0, "offsetof NRadEngine::SGConstants::timedelta");
static_assert(offsetof(::NRadEngine::SGConstants, adaptationrate) == 4, "offsetof NRadEngine::SGConstants::adaptationrate");
static_assert(offsetof(::NRadEngine::SGConstants, enableadaptation) == 8, "offsetof NRadEngine::SGConstants::enableadaptation");
static_assert(offsetof(::NRadEngine::SGConstants, autoexposuremin) == 12, "offsetof NRadEngine::SGConstants::autoexposuremin");
static_assert(offsetof(::NRadEngine::SGConstants, autoexposuremax) == 16, "offsetof NRadEngine::SGConstants::autoexposuremax");
static_assert(offsetof(::NRadEngine::SGConstants, keyvalue) == 20, "offsetof NRadEngine::SGConstants::keyvalue");
static_assert(offsetof(::NRadEngine::SGConstants, exposurereadidx) == 24, "offsetof NRadEngine::SGConstants::exposurereadidx");
static_assert(offsetof(::NRadEngine::SGConstants, exposurewriteidx) == 28, "offsetof NRadEngine::SGConstants::exposurewriteidx");
static_assert(offsetof(::NRadEngine::SGConstants, numspheres) == 32, "offsetof NRadEngine::SGConstants::numspheres");
static_assert(offsetof(::NRadEngine::SGConstants, viewportidx) == 36, "offsetof NRadEngine::SGConstants::viewportidx");
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/gs/cgrendertexture.h"

namespace NRadEngine {
static const CSymbol64 kReductionShader = RAD_SYM("luminancereduction");
static const CSymbol64 kReductionShaderInitial = RAD_SYM("luminancereduction_firstpass");
static const CSymbol64 kReductionShaderInitialSpheres = RAD_SYM("luminancereduction_firstpass_spheres");
static const CSymbol64 kReductionShaderInitialSpheresMSAA = RAD_SYM("luminancereduction_firstpass_spheres_msaa");
static const CSymbol64 kReductionShaderFinal = RAD_SYM("luminancereduction_finalpass");
static const CSymbol64 kDownscaleMaterial = RAD_SYM("fs_luminancedownsample");
static const CSymbol64 kReductionTargetNames[4] = { RAD_SYM("k_luminance_reduction_target0"), RAD_SYM("k_luminance_reduction_target1"),
                                                    RAD_SYM("k_luminance_reduction_target2"), RAD_SYM("k_luminance_reduction_target3") };

int CGAutoExposureCS::CreateReductionTargets()
{
    CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    CGRenderTargetAllocator &rtallocator = rtmanager->RTAllocator();
    SGRTAllocator bucket = rtallocator.BucketAllocator(eRTBucketNone);
    unsigned int w = (unsigned int)rtmanager->VPTargetWidth();
    unsigned int h = (unsigned int)rtmanager->VPTargetHeight();
    if (CGRenderConfig::VREnabled())
        w /= 2;
    w = CGRawInterface::DispatchSize(16, w);
    h = CGRawInterface::DispatchSize(16, h);
    while (w > 1 || h > 1) {
        const unsigned __int64 idx = reductiontargets.Used();
        reductiontargets.Grow();
        CGRenderTexture &rt = reductiontargets.GetLast();
        RAD_RETURN_ON_ERROR(rt.Initialize(eR32eFLOAT, w, h, 1, 1, kReductionTargetNames[idx], 1, 0, (EMSAAMode)0, eEQAASamples1x, 0, bucket, bucket));
        w = CGRawInterface::DispatchSize(16, w);
        h = CGRawInterface::DispatchSize(16, h);
    }
    return 0;
}
}

namespace NRadEngine {
int CGAutoExposureCS::ShutdownReductionTargets()
{
    for (unsigned __int64 i = 0; i < reductiontargets.Used(); ++i)
        RAD_RETURN_ON_ERROR(reductiontargets[i].Destroy());
    reductiontargets.RemoveAll();
    return 0;
}
}

namespace NRadEngine {
extern const CSymbol64 kDefaultDepth;
extern const CSymbol64 kResolveMap;

int CGAutoExposureCS::Initialize()
{
    CAllocator &allocator = CMemoryContext::System();
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    inputrt = rtmanager->FindRenderTexture(kResolveMap);
    depthbuffer = rtmanager->FindDepthBuffer(kDefaultDepth);
    RAD_ASSERT(inputrt && depthbuffer);
    RAD_RETURN_ON_ERROR(CreateReductionTargets());

    CArchive *archive = CGlobal<CArchive>::Instance();
    RAD_RETURN_ON_ERROR(reduction.Initialize(kReductionShader, archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(reductioninitial.Initialize(kReductionShaderInitial, archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(reductioninitialspheres.Initialize(kReductionShaderInitialSpheres, archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(reductioninitialspheresmsaa.Initialize(kReductionShaderInitialSpheresMSAA, archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(reductionfinal.Initialize(kReductionShaderFinal, archive, allocator, nullptr));

    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGConstants);
    cbinit.slot = 3;
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    constantbuffer.Initialize(cbinit, gpuallocator);

    const unsigned int maxviewports = CGRenderConfig::MaxViewports();
    SGTypedBufferInit exposureinit;
    exposureinit.numelements = maxviewports * 256;
    exposureinit.format = eR32eFLOAT;
    exposureinit.computetarget = 1;
    exposureinit.name = "Exposure sample buffer";
    exposuresamplebuffer.Initialize(exposureinit, gpuallocator);
    exposureinit.numelements = maxviewports;
    exposureinit.name = "Exposure buffer";
    exposurebuffer.Initialize(exposureinit, gpuallocator);
    exposureinit.name = "Adapted luminance buffer";
    adaptedluminancebuffer.Initialize(exposureinit, gpuallocator);

    SGStructuredBufferInit exposuresphereinit(nullptr, sizeof(SGExposureSphere), 256, 1, 0, 0, 0, 0, "Exposure sphere buffer");
    exposurespherebuffer.Initialize(exposuresphereinit, gpuallocator);
    rtmanager->RegisterBuffer(kExposureBuffer, &exposurebuffer);
    return 0;
}
}

namespace NRadEngine {
int CGAutoExposureCS::Shutdown() {
    RAD_RETURN_ON_ERROR(ShutdownReductionTargets());
    reductionfinal.Shutdown();
    reductioninitialspheresmsaa.Shutdown();
    reductioninitialspheres.Shutdown();
    reductioninitial.Shutdown();
    reduction.Shutdown();
    constantbuffer.Shutdown();
    exposurebuffer.Shutdown();
    exposuresamplebuffer.Shutdown();
    adaptedluminancebuffer.Shutdown();
    exposurespherebuffer.Shutdown();
    return 0;
}
}

namespace NRadEngine {
void CGAutoExposureCS::Render(unsigned __int64 viewportidx, SGThreadContext &context)
{
    SGMarker marker(context, "Auto Exposure");
    if (!CGRenderConfig::EnableAutoExposure() || reductiontargets.Used() == 0)
        return;

    SGTexture inputtexture = inputrt->Texture();
    CGPixelState::ClearPixelShaderInputs(context);
    const CGFullScreenEffectSettings &fssettings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    CGlobal<CClock> clock(nullptr);
    const float timedelta = CGlobal<CClock>::Instance() ? clock->RealTimeDelta() : 0.0333f;

    SGConstants constants;
    constants.timedelta = timedelta;
    constants.adaptationrate = fssettings.exposure.adaptationrate;
    constants.enableadaptation = fssettings.exposure.EnableAdaptation();
    constants.autoexposuremin = fssettings.exposure.autoexposuremin;
    constants.autoexposuremax = fssettings.exposure.autoexposuremax;
    constants.keyvalue = fssettings.exposure.autoexposurekeyvalue;
    constants.numspheres = uint32_(exposurespheres.Used());
    constants.viewportidx = uint32_(viewportidx);

    const CGlobal<CGRenderer> renderer(nullptr);
    unsigned __int64 currvpframe = renderer->CameraCut(viewportidx, 0xfffffffd) ? 0 : currframe[viewportidx];
    constants.exposurewriteidx = (unsigned int)(currvpframe % 256 + viewportidx * 256);
    const unsigned int offset = 256 - fssettings.exposure.exposuredelay;
    constants.exposurereadidx = (unsigned int)((currvpframe + offset) % 256 + viewportidx * 256);
    if (currvpframe < 256)
        constants.exposurereadidx = constants.exposurewriteidx;
    if (currvpframe == 0)
        constants.enableadaptation = 0;
    constantbuffer.MapAndSetData(constants);
    constantbuffer.ConstantBufferBind(context, 32);
    CGRawInterface::UnbindRenderTargets(context, 1);

    {
        CGComputeBarrierT<SGThreadContext> barrier(context, reductiontargets[0].TextureOutput());
        const SGComputeShader *initialcs = nullptr;
        if (exposurespheres.Used() > 0) {
            if (viewportidx == 0) {
                void *buffermem = exposurespherebuffer.Map();
                CMemory::Copy(buffermem, exposurespheres.DataPointer(), exposurespheres.Used() * sizeof(SGExposureSphere));
                exposurespherebuffer.Unmap();
            }
            if (CGRenderConfig::MSAAEnabled())
                initialcs = &reductioninitialspheresmsaa.Shader();
            else
                initialcs = &reductioninitialspheres.Shader();
        } else {
            initialcs = &reductioninitial.Shader();
        }
        exposurespheres.RemoveAll();
        CGRawInterface::SetComputeShader(context, *initialcs);
        CGRawInterface::SetCSInputTextures(context, inputtexture, 0);
        CGRawInterface::SetCSInputTextures(context, depthbuffer->Texture(), 1);
        CGRawInterface::SetCSInputBuffers(context, exposurespherebuffer.BufferInput(), 2);
        CGRawInterface::SetCSOutputTextures(context, reductiontargets[0].TextureOutput(), 0);
        CGRawInterface::Dispatch(context, (unsigned int)reductiontargets[0].Width(), (unsigned int)reductiontargets[0].Height(), 1);
        CGRawInterface::UnbindCSInputs(context, 4);
        CGRawInterface::UnbindCSOutputs(context, 1);
    }

    for (unsigned __int64 i = 1; i < reductiontargets.Used(); ++i) {
        CGComputeBarrierT<SGThreadContext> barrier(context, reductiontargets[i].TextureOutput());
        CGRawInterface::SetComputeShader(context, reduction.Shader());
        CGRawInterface::SetCSInputTextures(context, reductiontargets[i - 1].Texture(), 0);
        CGRawInterface::SetCSOutputTextures(context, reductiontargets[i].TextureOutput(), 0);
        CGRawInterface::Dispatch(context, (unsigned int)reductiontargets[i].Width(), (unsigned int)reductiontargets[i].Height(), 1);
        CGRawInterface::UnbindCSInputs(context, 2);
        CGRawInterface::UnbindCSOutputs(context, 1);
    }

    {
        SGBufferOutput outbuffers[3] = { adaptedluminancebuffer.BufferOutput(), exposurebuffer.BufferOutput(), exposuresamplebuffer.BufferOutput() };
        CGComputeBarrierT<SGThreadContext> barrier(context, outbuffers, 3);
        CGRawInterface::SetComputeShader(context, reductionfinal.Shader());
        CGRawInterface::SetCSInputTextures(context, reductiontargets.GetLast().Texture(), 0);
        CGRawInterface::SetCSOutputBuffers(context, outbuffers, 3, 1, 0);
        CGRawInterface::Dispatch(context, 1, 1, 1);
        CGRawInterface::UnbindCSInputs(context, 2);
        CGRawInterface::UnbindCSOutputs(context, 4);
    }
    currframe[viewportidx] = currvpframe + 1;
}
}

namespace NRadEngine {
int CGAutoExposureCS::BeforeResize() {
    RAD_RETURN_ON_ERROR(ShutdownReductionTargets());
    return 0;
}
int CGAutoExposureCS::OnResize() {
    RAD_RETURN_ON_ERROR(CreateReductionTargets());
    return 0;
}
}

namespace NRadEngine {
void CGAutoExposureCS::AddExposureSphere(const C3Vector &pos, float radius, float intensity)
{
    if (CMath::FuzzyCmpEQ(intensity, 0.0f, 4.76837158e-07f))
        return;
    if (exposurespheres.Used() == 256)
        return;

    CGlobal<CGRenderer> renderer(nullptr);
    static const float eps = CMath::Log(1e-7f);
    const float falloff = CMath::Sqrt(CMath::Log(CMath::Abs(intensity) - eps)) / radius;
    exposurespheres.Grow();
    SGExposureSphere &sphere = exposurespheres.GetLast();
    sphere.position = pos * renderer->GetView(0, eRenderViewMono);
    sphere.falloff = falloff;
    sphere.intensity = intensity;
    sphere.radius = radius;
}
}
