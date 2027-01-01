#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "scene/ccanvas.h"
#include "gs/cgs.h"
#include "gs/cgrenderconfig.h"
#include "vr/cvr.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "numerics/c2vector.h"
#include "gs/cgdisplay.h"
#include "gs/cgsurfacemanager.h"
#include "os/csysstring.h"
#include "essentials/cmemory.h"
#include "engine/cengine.h"
#include "essentials/cglobal.h"
#include "gs/cgparticlesysteminstance.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderpasses.h"
#include "gui/gui.h"
#include "nodes/ccameranode.h"
#include "nodesui/cnodeui.h"
#include "numerics/c2ivector.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/c44matrix.h"
#include "numerics/cmath.h"
#include "scene/c3dscenegraph.h"
#include "scene/cupdatelists.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static void UpdateBoneCaches() { CGS::UnlockBoneCaches(); }
}

namespace NRadEngine {
extern const CSymbol64 kBackBuffer;
extern const unsigned __int64 kMaxDynamicInstances;
extern const unsigned __int64 kMaxDynamicInstanceSlots;
extern const unsigned __int64 kMaxDynamicInstanceMeshes;
extern const unsigned __int64 kMaxDynamicInstanceRegions;
int CCanvas::Initialize(int *hwnd, const CEngineConfig &config) {
    RAD_ASSERT(current_ == 0);
    RAD_RETURN_ON_ERROR(Destroy());
    current_ = this;
    RAD_RETURN_ON_ERROR(CGRawInterface::InitializeResources());

    CGRenderTarget *display = 0;
    RAD_RETURN_ON_ERROR(InitializeDisplay(hwnd, config, display));
    displaywidth = display->Width();
    displayheight = display->Height();
    RAD_RETURN_ON_ERROR(rtmanager.Initialize(displaywidth, displayheight));
    CGlobal<CGRenderTargetManager>::SelectInstance(&rtmanager);
    if (!CGRenderConfig::VREnabled())
        rtmanager.RegisterTarget(kBackBuffer, display, 1);
    if (CGRenderConfig::VREnabled())
        RAD_RETURN_ON_ERROR(CVR::InitGraphics(rtmanager, Display()));
    RAD_RETURN_ON_ERROR(shadowmappool.Initialize(rtmanager));
    RAD_RETURN_ON_ERROR(engineresources.Initialize());
    CGlobal<CGEngineResources>::SelectInstance(&engineresources);
    dbgrenderopts.Initialize();
    renderer.Initialize(config.renderconfig.enablevr);
    vbmanager.Initialize(0x800000, CMemoryContext::GpuStack());
    fssettings.SetDefaults();
    CGlobal<CGFullScreenEffectSettings>::SelectInstance(&fssettings);
    if (config.flags.True(0x400)) {
        dbgrenderopts.SetDisplayPolyCount(1);
        dbgrenderopts.SetDisableShadows(1);
    }
    CGlobal<CGDebugRenderOptions>::SelectInstance(&dbgrenderopts);

    CAllocator &allocator = CMemoryContext::System();
    renderpasses.SetAllocator(allocator);
    const CGRenderTargetState *decalrtstate = 0;
    const CGRenderTargetState *transparentrtstate = 0;
    if (CGRenderConfig::EnableBlendShapePass()) {
        CGRenderPass *computepass = RAD_NEW_IN_(allocator, CGRenderComputeBlendShape)(CGRenderComputeBlendShape::DefaultInit());
        renderpasses.Grow(computepass);
        renderer.AddRenderPass(computepass, kEmptySymbol);
    }
    CGRenderPass *shadows = RAD_NEW_IN_(allocator, CGRenderPassShadows)(CGRenderPassShadows::DefaultInit());
    renderpasses.Grow(shadows);
    renderer.AddRenderPass(shadows, kEmptySymbol);
    if (CGRenderConfig::EnableRefraction()) {
        CGRenderPass *prepass = RAD_NEW_IN_(allocator, CGRenderPassPrepass)(CGRenderPassPrepass::DefaultInit());
        renderpasses.Grow(prepass);
        renderer.AddRenderPass(prepass, kEmptySymbol);
    }
    if (CGRenderConfig::EnableAltFX()) {
        CGRenderPass *altfx = RAD_NEW_IN_(allocator, CGRenderPassAltFX)(CGRenderPassAltFX::DefaultInit());
        renderpasses.Grow(altfx);
        renderer.AddRenderPass(altfx, kEmptySymbol);
    }
    if (CGRenderConfig::EnableDecals()) {
        CGRenderPassDecals *decals = RAD_NEW_IN_(allocator, CGRenderPassDecals)(CGRenderPassDecals::DefaultInit());
        renderpasses.Grow(decals);
        renderer.AddRenderPass(decals, kEmptySymbol);
        decalrtstate = &decals->RenderTargetState();
    }
    CGRenderPass *cascadeshadows = RAD_NEW_IN_(allocator, CGRenderPassCascadeShadows)(CGRenderPassCascadeShadows::DefaultInit());
    renderpasses.Grow(cascadeshadows);
    renderer.AddRenderPass(cascadeshadows, kEmptySymbol);
    CGRenderPass *main = RAD_NEW_IN_(allocator, CGRenderPassMain)(CGRenderPassMain::DefaultInit());
    renderpasses.Grow(main);
    renderer.AddRenderPass(main, kEmptySymbol);
    CGRenderPassLowresTransparents *lowres = RAD_NEW_IN_(allocator, CGRenderPassLowresTransparents)(CGRenderPassLowresTransparents::DefaultInit());
    lowres->SetParticleRenderer(&gpuparticlerenderer);
    renderpasses.Grow(lowres);
    renderer.AddRenderPass(lowres, kEmptySymbol);
    CGRenderPass *transparents = RAD_NEW_IN_(allocator, CGRenderPassTransparents)(CGRenderPassTransparents::DefaultInit());
    renderpasses.Grow(transparents);
    renderer.AddRenderPass(transparents, kEmptySymbol);
    transparentrtstate = &transparents->RenderTargetState();
    if (CGRenderConfig::EnableOutlineRendering()) {
        CGRenderPass *outlines = RAD_NEW_IN_(allocator, CGRenderPassOutlines)(CGRenderPassOutlines::DefaultInit());
        renderpasses.Grow(outlines);
        renderer.AddRenderPass(outlines, kEmptySymbol);
    } else {
        CGRenderPassOutlines::AddDummyRenderPoolStates();
    }
    CGRenderPass *fsfx = RAD_NEW_IN_(allocator, CGRenderPassFullscreenEffects)(CGRenderPassFullscreenEffects::DefaultInit());
    renderpasses.Grow(fsfx);
    renderer.AddRenderPass(fsfx, kEmptySymbol);
    CGRenderPass *vpcomposite = RAD_NEW_IN_(allocator, CGRenderPassViewport)(CGRenderPassViewport::DefaultInit());
    renderpasses.Grow(vpcomposite);
    renderer.AddRenderPass(vpcomposite, kEmptySymbol);
    CGRenderPass *pass2d = RAD_NEW_IN_(allocator, CGRenderPass2D)(CGRenderPass2D::DefaultInit());
    renderpasses.Grow(pass2d);
    renderer.AddRenderPass(pass2d, kEmptySymbol);
    CGRenderPass *passdbg2d = RAD_NEW_IN_(allocator, CGRenderPassDebug2D)(CGRenderPassDebug2D::DefaultInit());
    renderpasses.Grow(passdbg2d);
    renderer.AddRenderPass(passdbg2d, kEmptySymbol);
    for (unsigned __int64 i = 0; i < config.customrenderpasses.Used(); ++i) {
        const SCustomRenderPass &custompass = config.customrenderpasses[i];
        renderer.AddRenderPass(custompass.pass, custompass.insertafter);
    }

    CGlobal<CGRenderer>::SelectInstance(&renderer);
    CGlobal<CGRenderTargetManager>::SelectInstance(&rtmanager);
    CGlobal<CGEngineResources>::SelectInstance(&engineresources);
    CGlobal<CGParticleSystemUpdate> globalprupdater(0);
    if (!prupdater.IsInitialized()) {
        prupdater.Initialize();
        CGlobal<CGParticleSystemUpdate>::SelectInstance(&prupdater);
    }
    RAD_RETURN_ON_ERROR(particlerenderer.Initialize());
    RAD_RETURN_ON_ERROR(computelighting.Initialize());
    RAD_RETURN_ON_ERROR(computeanimation.Initialize());
    RAD_RETURN_ON_ERROR(computeblendshape.Initialize());
    RAD_RETURN_ON_ERROR(autoexposure.Initialize());
    RAD_RETURN_ON_ERROR(gpuparticlerenderer.Initialize());
    RAD_RETURN_ON_ERROR(dyninstmanager.Initialize((unsigned int)kMaxDynamicInstances, (unsigned int)kMaxDynamicInstanceSlots, (unsigned int)kMaxDynamicInstanceMeshes,
                                                  (unsigned int)kMaxDynamicInstanceRegions, CMemoryContext::GpuStack()));
    RAD_RETURN_ON_ERROR(renderer.InitializeRenderPasses());
    if (CGRenderConfig::EnableDecals())
        RAD_RETURN_ON_ERROR(decalrenderer.Initialize(*decalrtstate, *transparentrtstate));

    CGlobal<CGDisplay>::SelectInstance(Display());
    CGlobal<CGRenderer>::SelectInstance(&renderer);
    CGlobal<CGDynamicVBManager>::SelectInstance(&vbmanager);
    CGlobal<CGRenderTargetManager>::SelectInstance(&rtmanager);
    CGlobal<CGEngineResources>::SelectInstance(&engineresources);
    CGlobal<CGParticleRenderer>::SelectInstance(&particlerenderer);
    CGlobal<CGShadowMapPool>::SelectInstance(&shadowmappool);
    CGlobal<CGDecalRenderer>::SelectInstance(&decalrenderer);
    CGlobal<CGFullScreenEffectSettings>::SelectInstance(&fssettings);
    CGlobal<CGDebugRenderOptions>::SelectInstance(&dbgrenderopts);
    CGlobal<CGComputeLighting>::SelectInstance(&computelighting);
    CGlobal<CGLevelCache>::SelectInstance(&levelcache);
    CGlobal<CGComputeAnimation>::SelectInstance(&computeanimation);
    CGlobal<CGComputeBlendShape>::SelectInstance(&computeblendshape);
    CGlobal<CGGPUPSystemRenderer>::SelectInstance(&gpuparticlerenderer);
    CGlobal<CGDynInstanceManager>::SelectInstance(&dyninstmanager);
    CGlobal<CGAutoExposureCS>::SelectInstance(&autoexposure);
    return 0;
}
}

namespace NRadEngine {
int CCanvas::Destroy() {
    RAD_RETURN_ON_ERROR(renderer.ShutdownRenderPasses());
    CAllocator &allocator = CMemoryContext::System();
    for (unsigned __int64 i = 0, iused = renderpasses.Used(); i < iused; ++i)
        RAD_DELETE_IN_(allocator, renderpasses[i]);
    renderpasses.RemoveAll();
    RAD_RETURN_ON_ERROR(decalrenderer.Shutdown());
    RAD_RETURN_ON_ERROR(gpuparticlerenderer.Shutdown());
    RAD_RETURN_ON_ERROR(dyninstmanager.Shutdown());
    RAD_RETURN_ON_ERROR(autoexposure.Shutdown());
    RAD_RETURN_ON_ERROR(computeblendshape.Shutdown());
    RAD_RETURN_ON_ERROR(computeanimation.Shutdown());
    RAD_RETURN_ON_ERROR(computelighting.Shutdown());
    RAD_RETURN_ON_ERROR(particlerenderer.Shutdown());
    prupdater.Shutdown();
    RAD_RETURN_ON_ERROR(engineresources.Shutdown());
    vbmanager.Shutdown();
    renderer.Shutdown();
    RAD_RETURN_ON_ERROR(shadowmappool.Shutdown());
    RAD_RETURN_ON_ERROR(rtmanager.Shutdown());
    if (CVR::Initialized())
        CVR::ShutdownGraphics();
    RAD_RETURN_ON_ERROR(DestroyDisplay());
    CGlobal<CGGPUPSystemRenderer>::UnselectInstance();
    CGlobal<CGEngineResources>::UnselectInstance();
    CGlobal<CGRenderTargetManager>::UnselectInstance();
    CGlobal<CGRenderer>::UnselectInstance();
    CGlobal<CGDynamicVBManager>::UnselectInstance();
    CGlobal<CGParticleRenderer>::UnselectInstance();
    CGlobal<CGShadowMapPool>::UnselectInstance();
    CGlobal<CGDecalRenderer>::UnselectInstance();
    CGlobal<CGComputeLighting>::UnselectInstance();
    CGlobal<CGLevelCache>::UnselectInstance();
    CGlobal<CGComputeAnimation>::UnselectInstance();
    CGlobal<CGAutoExposureCS>::UnselectInstance();
    RAD_RETURN_ON_ERROR(CGRawInterface::ShutdownResources());
    current_ = 0;
    return 0;
}
}

namespace NRadEngine {
void CCanvas::SubmitToGPU() {
    vbmanager.End();
    renderer.Finished();
    shadowmappool.SubmitEnd();
    computelighting.SubmitEnd();
    renderer.Begin(displaywidth, displayheight);
    gpuparticlerenderer.UpdateFinished();
    dyninstmanager.UpdateInstanceBuffer();
    CGDisplay *display = Display();
    SGDisplay *sgdisplay = display ? &display->display : 0;
    renderer.Render(sgdisplay);
    rtmanager.AllCapturesFinished();
    if (CSysString::Length(imagedisplaypath.Ascii(), 512) && display) {
        CGSurfaceManager::CopyImageToTarget(display->rt, imagedisplaypath.Ascii());
        CMemory::Fill(&imagedisplaypath, 0, 512);
    }
    renderer.End(sgdisplay);
    if (display)
        display->Present();
    computelighting.EndFrame();
}
}

namespace NRadEngine {
void CCanvas::FlattenSceneGraph() {
    CGlobal<C3DSceneGraph> scenegraph(0);
    if (!scenegraph.Instance())
        return;
    scenegraph->FlattenGraph();
    scenegraph->UnlockWorldTransform();
}
}

namespace NRadEngine {
void CCanvas::BeforeUpdate() {
    renderer.Reset();
    vbmanager.Begin();
    particlerenderer.Begin();
    shadowmappool.SubmitBegin();
    computelighting.SubmitBegin();
}
}

namespace NRadEngine {
void CCanvas::SimulationBefore(float elapsed, CNodeUI *root2d) {
    if (elapsed > 1.1920929e-07f) {
        CGlobal<C3DSceneGraph> scenegraph(0);
        if (scenegraph.Instance()) {
            CUpdateLists &updatelists = scenegraph->UpdateLists();
            updatelists.OnSimulationBefore(elapsed);
            if (root2d)
                root2d->OnSimulationBefore(elapsed);
        }
    }
}
}

namespace NRadEngine {
void CCanvas::Simulation(float elapsed) {
    if (elapsed < 1.1920929e-07f)
        return;
    CGlobal<C3DSceneGraph> scenegraph(0);
    if (scenegraph.Instance()) {
        CUpdateLists &updatelists = scenegraph->UpdateLists();
        updatelists.OnSimulation(elapsed);
    }
    gpuparticlerenderer.OnSimulation(elapsed);
}
}

namespace NRadEngine {
void CCanvas::SimulationAfter(float elapsed) {
    if (elapsed < 1.1920929e-07f)
        return;
    CGlobal<C3DSceneGraph> scenegraph(0);
    if (scenegraph.Instance()) {
        CUpdateLists &updatelists = scenegraph->UpdateLists();
        updatelists.OnSimulationAfter(elapsed);
    }
    gpuparticlerenderer.OnSimulationAfter();
}
}

namespace NRadEngine {
extern const float kForceVRMonoFOV;
static void UpdateCameras(CGRenderer &renderer, CCameraNode **camnodes) {
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    RAD_ASSERT(camnodes);
    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
        RAD_ASSERT(camnodes[vpidx]);
        camnodes[vpidx]->Apply(vpidx);
    }

    if (CGRenderConfig::VREnabled()) {
        const C44Matrix mviewinv = renderer.GetViewInv(0, eRenderViewMono);
        const C3Vector mpos = mviewinv.Row3AsVec3();
        const C33Matrix mrot = mviewinv;
        const C3Vector loffset = CVR::EyeOffset(eLeftEye) * mrot;
        const C3Vector roffset = CVR::EyeOffset(eRightEye) * mrot;
        const C3Vector lpos = mpos + loffset;
        const C3Vector rpos = mpos + roffset;
        C44Matrix lview(mrot);
        C44Matrix rview(mrot);
        C44Matrix mview = renderer.GetView(0, eRenderViewMono);
        lview = C44Matrix::InverseRotationTranslation(mrot, lpos);
        rview = C44Matrix::InverseRotationTranslation(mrot, rpos);

        const float znear = renderer.GetNearClip(0);
        const float zfar = renderer.GetFarClip(0);
        C44Matrix lproj = CVR::Projection(eLeftEye, znear, zfar);
        C44Matrix rproj = CVR::Projection(eRightEye, znear, zfar);
        C44Matrix mproj = CVR::CombinedProjection(znear, zfar);
        if (CGRenderConfig::ForceVRMonoRender()) {
            const C2Vector rtsize = CVR::LeftRTSize();
            const float fovy = (float)(2.0 * CMath::ArcTan(CMath::Tan(kForceVRMonoFOV * 0.0174532924f * 0.5) * rtsize.y / rtsize.x));
            mproj.Perspective(fovy, rtsize.x / rtsize.y, znear, zfar);
            lview = rview = mview;
            lproj = rproj = mproj;
        }
        renderer.SetViewProj(0, lview, lproj, rview, rproj, mview, mproj, znear, zfar);
    }
}
}

namespace NRadEngine {

void CCanvas::RenderSceneGraph(CNodeUI *root2d, CCameraNode **camnodes) {
    gpuparticlerenderer.UploadConstants();
    levelcache.FrameBegin();
    CGlobal<CGParticleSystemUpdate> particleupdate(0);
    particleupdate->SyncTasks();

    CGlobal<C3DSceneGraph> scenegraph(0);
    if (CGlobal<C3DSceneGraph>::Instance()) {
        scenegraph->UnlockWorldTransform();
        UpdateCameras(renderer, camnodes);
        CUpdateLists &updatelists = scenegraph->UpdateLists();
        const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            SCullContext context;
            context.viewportidx = vpidx;
            context.renderer = &renderer;
            context.viewproj = renderer.GetViewProj(vpidx, eRenderViewMono);
            const C44Matrix &viewinv = renderer.GetViewInv(vpidx, eRenderViewMono);
            context.campos = viewinv.Row3AsVec3();
            context.camnearplanepos = context.campos + viewinv.Row2AsVec3() * renderer.GetNearClip(vpidx);
            context.culler.Prepare(context.viewproj, 1);
            updatelists.AddCullingContext(context);
        }
        updatelists.Render(renderer);
        NRadGui::EndFrame();

        SRenderContext guictxt;
        guictxt.renderer = &renderer;
        guictxt.collector = renderer.GetRenderCollector();
        if (root2d)
            root2d->Render(guictxt);
        UpdateBoneCaches();
        scenegraph->LockWorldTransform();
    }
}
}
namespace NRadEngine {
int CCanvas::BeforeResize() {
    CGS::FlushGPU();
    RAD_RETURN_ON_ERROR(computelighting.BeforeResize());
    RAD_RETURN_ON_ERROR(autoexposure.BeforeResize());
    if (CGRenderConfig::VREnabled()) {
        if (CVR::DisplayLost() && CVR::DeviceAvailable()) {
            CVR::ShutdownGraphics();
            CVR::Shutdown();
            OutputError(CVR::Init(), NWriteLog::eError);
        } else {
            CVR::BeforeResize();
        }
    }
    RAD_RETURN_ON_ERROR(rtmanager.BeforeResize());
    return 0;
}
}

namespace NRadEngine {
int CCanvas::Resize(unsigned __int64 &width, unsigned __int64 &height, EWindowMode mode) {
    int err = rtmanager.Resize(width, height);
    if (err)
        return err;
    displaywidth = width;
    displayheight = height;
    err = renderer.OnResize();
    if (err)
        return err;
    err = computelighting.OnResize();
    if (err)
        return err;
    err = autoexposure.OnResize();
    if (err)
        return err;
    if (CGRenderConfig::VREnabled()) {
        if (CVR::DisplayLost() && CVR::DeviceAvailable()) {
            err = CVR::InitGraphics(rtmanager, Display());
            if (err)
                return err;
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Recovered from VR lost display"); } while (0);
        } else {
            err = CVR::Resize(C2iVector((int)displaywidth, (int)displayheight));
            if (err)
                return err;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CCanvas::NeedsResize(unsigned __int64 width, unsigned __int64 height, EWindowMode mode) {
    const unsigned int needs = shadowmappool.CheckForResize() || rtmanager.NeedsResize();
    if (CVR::Initialized() && CVR::DisplayLost() && CVR::DeviceAvailable()) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Attempting to recover from VR lost display"); } while (0);
        return 1;
    }
    return needs;
}
}

namespace NRadEngine {
::NRadEngine::CCanvas * CCanvas::current_;
}
namespace NRadEngine {
int CCanvas::LoadLensFlare(CSymbol64) { return 0; }
}
namespace NRadEngine {
int CCanvas::UnloadLensFlare() { return 0; }
}

namespace NRadEngine {
int CCanvas::LoadFogRamps(CSymbol64 fogramp, CSymbol64 heightfogramp) { return engineresources.fog.LoadFogRamps(fogramp, heightfogramp); }
}
