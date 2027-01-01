#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/cgdebugrenderoptions.h"
#include "engine/libs/gs/cgdecalrenderer.h"
#include "engine/libs/gs/cgdynamicvb.h"
#include "engine/libs/gs/cgdyninstancemanager.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cglevelcache.h"
#include "engine/libs/gs/cgparticlerenderer.h"
#include "engine/libs/gs/cgparticlesysteminstance.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/gs/compute/cgcomputeanimation.h"
#include "engine/libs/gs/compute/cgcomputeblendshape.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cggpupsystemrenderer.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderPass; }
namespace NRadEngine { class CCanvas; }
namespace NRadEngine { class CEngineConfig; }
namespace NRadEngine { class CGRenderTarget; }
namespace NRadEngine { class CNodeUI; }
namespace NRadEngine { class CCameraNode; }
namespace NRadEngine { enum EWindowMode : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGDynamicVBManager; }
namespace NRadEngine { class CGRenderTargetManager; }
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { class CGDebugRenderOptions; }
namespace NRadEngine { class CGLevelCache; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class CGDisplay; }
namespace NRadEngine { class CGAutoExposureCS; }
namespace NRadEngine { class CGGPUPSystemRenderer; }
namespace NRadEngine { class CGDynInstanceManager; }
namespace NRadEngine {
class CCanvas {
public:
    ::NRadEngine::CGRenderer renderer;
    ::NRadEngine::CGDynamicVBManager vbmanager;
    ::NRadEngine::CGRenderTargetManager rtmanager;
    ::NRadEngine::CGEngineResources engineresources;
    ::NRadEngine::CGParticleRenderer particlerenderer;
    ::NRadEngine::CGParticleSystemUpdate prupdater;
    ::NRadEngine::CGShadowMapPool shadowmappool;
    ::NRadEngine::CGDecalRenderer decalrenderer;
    ::NRadEngine::CGFullScreenEffectSettings fssettings;
    ::NRadEngine::CGDebugRenderOptions dbgrenderopts;
    ::NRadEngine::CGComputeLighting computelighting;
    ::NRadEngine::CGLevelCache levelcache;
    ::NRadEngine::CGComputeAnimation computeanimation;
    ::NRadEngine::CGComputeBlendShape computeblendshape;
    ::NRadEngine::CTable<::NRadEngine::CGRenderPass *> renderpasses;
    ::NRadEngine::CGAutoExposureCS autoexposure;
    ::NRadEngine::CGGPUPSystemRenderer gpuparticlerenderer;
    ::NRadEngine::CGDynInstanceManager dyninstmanager;
    unsigned __int64 displaywidth;
    unsigned __int64 displayheight;
    ::NRadEngine::CFixedStringT<512> imagedisplaypath;
protected:
    virtual int InitializeDisplay(int *, const ::NRadEngine::CEngineConfig &, ::NRadEngine::CGRenderTarget * &) = 0;
    virtual int DestroyDisplay() = 0;
    static ::NRadEngine::CCanvas * current_;
public:
    CCanvas() {}
    virtual ~CCanvas() {}
    int Initialize(int *, const ::NRadEngine::CEngineConfig &);
    virtual int Destroy();
    void FlattenSceneGraph();
    void BeforeUpdate();
    void SimulationBefore(float, ::NRadEngine::CNodeUI *);
    void Simulation(float);
    void SimulationAfter(float);
    void RenderSceneGraph(::NRadEngine::CNodeUI *, ::NRadEngine::CCameraNode * *);
    void SubmitToGPU();
    virtual int BeforeResize();
    virtual int Resize(unsigned __int64 &, unsigned __int64 &, ::NRadEngine::EWindowMode);
    virtual unsigned int NeedsResize(unsigned __int64, unsigned __int64, ::NRadEngine::EWindowMode);
    int LoadLensFlare(::NRadEngine::CSymbol64);
    int UnloadLensFlare();
    ::NRadEngine::CSymbol64 CurrentLensFlareAsset();
    int LoadFogRamps(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void GetFogRampAssetIDs(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &);
    void DisplayImage(const char *);
    const ::NRadEngine::CGRenderer & Renderer() const;
    ::NRadEngine::CGRenderer & Renderer();
    const ::NRadEngine::CGDynamicVBManager & VertexBufferManager() const;
    ::NRadEngine::CGDynamicVBManager & VertexBufferManager();
    const ::NRadEngine::CGRenderTargetManager & RenderTargetManager() const;
    ::NRadEngine::CGRenderTargetManager & RenderTargetManager();
    const ::NRadEngine::CGFullScreenEffectSettings & FSEffectSettings() const;
    ::NRadEngine::CGFullScreenEffectSettings & FSEffectSettings();
    const ::NRadEngine::CGDebugRenderOptions & DebugRenderOpts() const;
    ::NRadEngine::CGDebugRenderOptions & DebugRenderOpts();
    const ::NRadEngine::CGLevelCache & LevelCache() const;
    ::NRadEngine::CGLevelCache & LevelCache();
    const unsigned __int64 DisplayWidth() const;
    const unsigned __int64 DisplayHeight() const;
    ::NRadEngine::C2iVector DisplaySize() const;
    virtual ::NRadEngine::CGDisplay * Display();
    ::NRadEngine::CGAutoExposureCS & AutoExposure();
    ::NRadEngine::CGGPUPSystemRenderer & GPUParticleRenderer();
    ::NRadEngine::CGDynInstanceManager & DynInstanceManager();
    static ::NRadEngine::CCanvas * Current();
    static ::NRadEngine::CCanvas & Current_();
};
}
static_assert(sizeof(::NRadEngine::CCanvas) == 60696, "sizeof NRadEngine::CCanvas");
static_assert(offsetof(::NRadEngine::CCanvas, renderer) == 8, "offsetof NRadEngine::CCanvas::renderer");
static_assert(offsetof(::NRadEngine::CCanvas, vbmanager) == 2976, "offsetof NRadEngine::CCanvas::vbmanager");
static_assert(offsetof(::NRadEngine::CCanvas, rtmanager) == 3232, "offsetof NRadEngine::CCanvas::rtmanager");
static_assert(offsetof(::NRadEngine::CCanvas, engineresources) == 5352, "offsetof NRadEngine::CCanvas::engineresources");
static_assert(offsetof(::NRadEngine::CCanvas, particlerenderer) == 10424, "offsetof NRadEngine::CCanvas::particlerenderer");
static_assert(offsetof(::NRadEngine::CCanvas, prupdater) == 19192, "offsetof NRadEngine::CCanvas::prupdater");
static_assert(offsetof(::NRadEngine::CCanvas, shadowmappool) == 19208, "offsetof NRadEngine::CCanvas::shadowmappool");
static_assert(offsetof(::NRadEngine::CCanvas, decalrenderer) == 21856, "offsetof NRadEngine::CCanvas::decalrenderer");
static_assert(offsetof(::NRadEngine::CCanvas, fssettings) == 25168, "offsetof NRadEngine::CCanvas::fssettings");
static_assert(offsetof(::NRadEngine::CCanvas, dbgrenderopts) == 26320, "offsetof NRadEngine::CCanvas::dbgrenderopts");
static_assert(offsetof(::NRadEngine::CCanvas, computelighting) == 26448, "offsetof NRadEngine::CCanvas::computelighting");
static_assert(offsetof(::NRadEngine::CCanvas, levelcache) == 42584, "offsetof NRadEngine::CCanvas::levelcache");
static_assert(offsetof(::NRadEngine::CCanvas, computeanimation) == 42808, "offsetof NRadEngine::CCanvas::computeanimation");
static_assert(offsetof(::NRadEngine::CCanvas, computeblendshape) == 43624, "offsetof NRadEngine::CCanvas::computeblendshape");
static_assert(offsetof(::NRadEngine::CCanvas, renderpasses) == 43720, "offsetof NRadEngine::CCanvas::renderpasses");
static_assert(offsetof(::NRadEngine::CCanvas, autoexposure) == 43776, "offsetof NRadEngine::CCanvas::autoexposure");
static_assert(offsetof(::NRadEngine::CCanvas, gpuparticlerenderer) == 48912, "offsetof NRadEngine::CCanvas::gpuparticlerenderer");
static_assert(offsetof(::NRadEngine::CCanvas, dyninstmanager) == 58312, "offsetof NRadEngine::CCanvas::dyninstmanager");
static_assert(offsetof(::NRadEngine::CCanvas, displaywidth) == 60168, "offsetof NRadEngine::CCanvas::displaywidth");
static_assert(offsetof(::NRadEngine::CCanvas, displayheight) == 60176, "offsetof NRadEngine::CCanvas::displayheight");
static_assert(offsetof(::NRadEngine::CCanvas, imagedisplaypath) == 60184, "offsetof NRadEngine::CCanvas::imagedisplaypath");

#include "engine/libs/numerics/c2ivector.h"
namespace NRadEngine {
inline CCanvas &CCanvas::Current_() { return *current_; }
inline C2iVector CCanvas::DisplaySize() const { return C2iVector((int)displaywidth, (int)displayheight); }
}

inline ::NRadEngine::CCanvas *NRadEngine::CCanvas::Current() { return current_; }

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CGGPUPSystemRenderer &CCanvas::GPUParticleRenderer() { return gpuparticlerenderer; }
inline CGRenderTargetManager &CCanvas::RenderTargetManager() { return rtmanager; }
inline const CGRenderTargetManager &CCanvas::RenderTargetManager() const { return rtmanager; }
}

namespace NRadEngine {
inline ::NRadEngine::CGDisplay *CCanvas::Display() { return nullptr; }
}

inline ::NRadEngine::CGRenderer & NRadEngine::CCanvas::Renderer() { return renderer; }
