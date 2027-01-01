#pragma once

#include <stddef.h>
namespace NRadEngine { struct SGInitialRenderConfig; }
namespace NRadEngine { struct SGDisplayMode; }
namespace NRadEngine { enum EMSAAMode : unsigned int; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { enum ESplitScreenMode : int; }
namespace NRadEngine { class C4iVector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine { enum ELightQualityLevel : unsigned int; }
namespace NRadEngine { enum EParticleQualityLevel : unsigned int; }
namespace NRadEngine { struct SGParticleConfig; }
namespace NRadEngine {
enum ESplitScreenMode : int { eSplitScreenModeFullScreen = 0, eSplitScreenMode2FullScreen = 1, eSplitScreenMode16_9 = 2, eSplitScreenMode4_3 = 3, eSplitScreenMode2point4 = 4, eSplitScreenModeHorizontal = 5, eSplitScreenModeVertical = 6, eSplitScreenModeVerticalStaggered = 7, eSplitScreenModeInvPyramid = 8, eSplitScreenModeGrid = 9, kNumSplitScreenModes = 10 };
}
namespace NRadEngine {
struct SGParticleConfig {
public:
    unsigned int maxpointspriteparticles = 0x100000;
    unsigned int maxbspriteparticles = 0x32000;
    unsigned int maxmeshparticles = 8192;
    unsigned int maxribbonparticles = 16384;
    unsigned int maxpspritesystems = 1024;
    unsigned int maxbspritesystems = 1024;
    unsigned int maxmeshsystems = 128;
    unsigned int maxribbonsystems = 1024;
    unsigned int maxnewsystemsperframe = 128;
    unsigned int avgdrawspermeshinst = 2;
};
}
static_assert(sizeof(::NRadEngine::SGParticleConfig) == 40, "sizeof NRadEngine::SGParticleConfig");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxpointspriteparticles) == 0, "offsetof NRadEngine::SGParticleConfig::maxpointspriteparticles");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxbspriteparticles) == 4, "offsetof NRadEngine::SGParticleConfig::maxbspriteparticles");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxmeshparticles) == 8, "offsetof NRadEngine::SGParticleConfig::maxmeshparticles");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxribbonparticles) == 12, "offsetof NRadEngine::SGParticleConfig::maxribbonparticles");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxpspritesystems) == 16, "offsetof NRadEngine::SGParticleConfig::maxpspritesystems");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxbspritesystems) == 20, "offsetof NRadEngine::SGParticleConfig::maxbspritesystems");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxmeshsystems) == 24, "offsetof NRadEngine::SGParticleConfig::maxmeshsystems");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxribbonsystems) == 28, "offsetof NRadEngine::SGParticleConfig::maxribbonsystems");
static_assert(offsetof(::NRadEngine::SGParticleConfig, maxnewsystemsperframe) == 32, "offsetof NRadEngine::SGParticleConfig::maxnewsystemsperframe");
static_assert(offsetof(::NRadEngine::SGParticleConfig, avgdrawspermeshinst) == 36, "offsetof NRadEngine::SGParticleConfig::avgdrawspermeshinst");
namespace NRadEngine {
struct SGInitialRenderConfig {
public:
    unsigned int enablevr = 0;
    unsigned int usefpvrtarget = 1;
    unsigned int enableprepass = 1;
    unsigned int enablefullprepass = 1;
    unsigned int usemediumqualitybloom = 0;
    unsigned int enabledynamiclighting = 1;
    unsigned int enableblendshapepass = 1;
    unsigned int enablesolidtransparents = 1;
    unsigned int usehighprecisionevsm = 0;
    unsigned int numshadowcascademaps = 1;
    unsigned int maxviewports = 1;
    unsigned int enablearealightpreview = 0;
    unsigned int enableoutlinerendering = 0;
    unsigned int enabledof = 1;
    unsigned int enablemotionblur = 1;
    unsigned int enablelensflares = 1;
    unsigned int enabledecals = 1;
    ::NRadEngine::SGParticleConfig particleconfig;
    unsigned int padding = 0;
    unsigned int adapteridx = 0;
    unsigned int usewarpdevice = 0;
    unsigned int forcedebuglayer = 0;
    unsigned int winpadding = 0;
};
}
static_assert(sizeof(::NRadEngine::SGInitialRenderConfig) == 128, "sizeof NRadEngine::SGInitialRenderConfig");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enablevr) == 0, "offsetof NRadEngine::SGInitialRenderConfig::enablevr");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, usefpvrtarget) == 4, "offsetof NRadEngine::SGInitialRenderConfig::usefpvrtarget");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enableprepass) == 8, "offsetof NRadEngine::SGInitialRenderConfig::enableprepass");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enablefullprepass) == 12, "offsetof NRadEngine::SGInitialRenderConfig::enablefullprepass");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, usemediumqualitybloom) == 16, "offsetof NRadEngine::SGInitialRenderConfig::usemediumqualitybloom");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enabledynamiclighting) == 20, "offsetof NRadEngine::SGInitialRenderConfig::enabledynamiclighting");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enableblendshapepass) == 24, "offsetof NRadEngine::SGInitialRenderConfig::enableblendshapepass");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enablesolidtransparents) == 28, "offsetof NRadEngine::SGInitialRenderConfig::enablesolidtransparents");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, usehighprecisionevsm) == 32, "offsetof NRadEngine::SGInitialRenderConfig::usehighprecisionevsm");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, numshadowcascademaps) == 36, "offsetof NRadEngine::SGInitialRenderConfig::numshadowcascademaps");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, maxviewports) == 40, "offsetof NRadEngine::SGInitialRenderConfig::maxviewports");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enablearealightpreview) == 44, "offsetof NRadEngine::SGInitialRenderConfig::enablearealightpreview");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enableoutlinerendering) == 48, "offsetof NRadEngine::SGInitialRenderConfig::enableoutlinerendering");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enabledof) == 52, "offsetof NRadEngine::SGInitialRenderConfig::enabledof");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enablemotionblur) == 56, "offsetof NRadEngine::SGInitialRenderConfig::enablemotionblur");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enablelensflares) == 60, "offsetof NRadEngine::SGInitialRenderConfig::enablelensflares");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, enabledecals) == 64, "offsetof NRadEngine::SGInitialRenderConfig::enabledecals");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, particleconfig) == 68, "offsetof NRadEngine::SGInitialRenderConfig::particleconfig");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, padding) == 108, "offsetof NRadEngine::SGInitialRenderConfig::padding");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, adapteridx) == 112, "offsetof NRadEngine::SGInitialRenderConfig::adapteridx");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, usewarpdevice) == 116, "offsetof NRadEngine::SGInitialRenderConfig::usewarpdevice");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, forcedebuglayer) == 120, "offsetof NRadEngine::SGInitialRenderConfig::forcedebuglayer");
static_assert(offsetof(::NRadEngine::SGInitialRenderConfig, winpadding) == 124, "offsetof NRadEngine::SGInitialRenderConfig::winpadding");
namespace NRadEngine {
class CGRenderConfig {
public:
    static void Initialize(const ::NRadEngine::SGInitialRenderConfig &);
    static void InitializeVRSettings(const ::NRadEngine::SGInitialRenderConfig &);
    static const ::NRadEngine::SGDisplayMode & TargetFSDisplayMode();
    static void SetTargetFSDisplayMode(const ::NRadEngine::SGDisplayMode &);
    static unsigned int SyncInterval();
    static void SetSyncInterval(unsigned int);
    static float DisplayGamma();
    static void SetDisplayGamma(float);
    static ::NRadEngine::EMSAAMode MSAAMode();
    static void SetMSAAMode(::NRadEngine::EMSAAMode);
    static unsigned int MSAAEnabled();
    static void SetEnableCustomResolve(unsigned int);
    static unsigned int EnableCustomResolve();
    static void SetEnableTemporalAA(unsigned int);
    static unsigned int EnableTemporalAA();
    static unsigned int EnableFXAA();
    static void SetEnableFXAA(unsigned int);
    static float TemporalAABlendWeight();
    static void SetTemporalAABlendWeight(float);
    static float LowResTemporalAABlendWeight();
    static void SetLowResTemporalAABlendWeight(float);
    static unsigned int EnableBackgroundTAA();
    static void SetEnableBackgroundTAA(unsigned int);
    static float SharpeningAmount();
    static void SetSharpeningAmount(float);
    static unsigned int EnableSDSM();
    static void SetEnableSDSM(unsigned int);
    static unsigned int SDSMReadbackLatency();
    static void SetSDSMReadbackLatency(unsigned int);
    static unsigned int DisableShadowThrottling();
    static void SetDisableShadowThrottling(unsigned int);
    static unsigned int ShadowMapSize();
    static void SetShadowMapSize(unsigned int);
    static unsigned int ShadowCascadeCountOverride(unsigned __int64);
    static void SetShadowCascadeCountOverride(unsigned __int64, unsigned int);
    static void DisableShadowCascadeCountOverride(unsigned __int64);
    static float ShadowCascadeDistanceScale();
    static void SetShadowCascadeDistanceScale(float);
    static unsigned int ShadowCascadeMapSize();
    static void SetShadowCascadeMapSize(unsigned int);
    static unsigned int ScaleCascadeFiltering();
    static void SetScaleCascadeFiltering(unsigned int);
    static unsigned int UseHighPrecisionEVSM();
    static unsigned int NumShadowCascadeMaps();
    static unsigned int StabilizeCascades();
    static void SetStabilizeCascades(unsigned int);
    static float ShadowFilteringScale();
    static void SetShadowFilteringScale(float);
    static float PSSMLambda();
    static void SetPSSMLambda(float);
    static unsigned int BlendCascadeEdges();
    static void SetBlendCascadeEdges(unsigned int);
    static ::NRadEngine::EMSAAMode ShadowMSAAMode();
    static void SetShadowMSAAMode(::NRadEngine::EMSAAMode);
    static unsigned int StaggerCascadeUpdates();
    static void SetStaggerCascadeUpdates(unsigned int);
    static unsigned int EnableSplitscreenSpotlightShadows();
    static void SetEnableSplitscreenSpotlightShadows(unsigned int);
    static unsigned int MinShadowMapSize();
    static unsigned int MaxShadowMapSize();
    static unsigned int MinShadowCascadeMapSize();
    static unsigned int MaxShadowCascadeMapSize();
    static unsigned int MaxViewports();
    static ::NRadEngine::C2iVector BaseViewportSizeFor(unsigned __int64, ::NRadEngine::C2iVector, ::NRadEngine::ESplitScreenMode);
    static ::NRadEngine::C2iVector BaseViewportSize(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C2iVector BaseViewportDisplayOffsetFor(unsigned __int64, ::NRadEngine::C2iVector, ::NRadEngine::ESplitScreenMode);
    static ::NRadEngine::C2iVector BaseViewportDisplayOffset(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::ESplitScreenMode SplitScreenMode();
    static void SetSplitScreenMode(::NRadEngine::ESplitScreenMode);
    static unsigned int NumActiveViewports();
    static unsigned short ActiveViewportMask();
    static ::NRadEngine::C4iVector ViewportDisplayOffsetSize(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C4Vector ViewportDisplayOffsetScale(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C2iVector ViewportDisplayOffset(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C2iVector ViewportDisplaySize(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C2iVector ViewportSize(unsigned __int64, ::NRadEngine::C2iVector);
    static float ViewportAspectRatio(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C2iVector ViewportTargetSize(::NRadEngine::C2iVector);
    static unsigned int IsFractionalViewport(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C2Vector ViewportFraction(unsigned __int64, ::NRadEngine::C2iVector);
    static ::NRadEngine::C2Vector ViewportFraction(unsigned __int64, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector &);
    static float CustomViewportScale(unsigned __int64);
    static void SetCustomViewportScale(unsigned __int64, float);
    static void SetCustomViewportDisplayOffsetScale(unsigned __int64, const ::NRadEngine::C4Vector &);
    static void SetViewportFade(unsigned __int64, float);
    static float ViewportFade(unsigned __int64);
    static ::NRadEngine::C2iVector ComputeFractionalViewportSize(::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector, ::NRadEngine::C2Vector);
    static float ManualResolutionScale();
    static void SetManualResolutionScale(float);
    static unsigned int EnableAutoResolution();
    static void SetEnableAutoResolution(unsigned int);
    static float AutoResolutionScale();
    static void SetAutoResolutionScale(float);
    static float AutoResolutionMinScale();
    static void SetAutoResolutionMinScale(float);
    static float AutoResolutionMaxScale();
    static void SetAutoResolutionMaxScale(float);
    static unsigned int AutoResolutionFrameRate();
    static void SetAutoResolutionFrameRate(unsigned int);
    static float AutoResolutionHeadRoom();
    static void SetAutoResolutionHeadRoom(float);
    static float AutoResolutionChangeSpeed();
    static void SetAutoResolutionChangeSpeed(float);
    static unsigned int AutoResolutionQuantization();
    static void SetAutoResolutionQuantization(unsigned int);
    static unsigned int VREnabled();
    static ::NRadEngine::CQuad TextSafeRenderArea(::NRadEngine::C2Vector);
    static unsigned int EnableMultiResVR();
    static void SetEnableMultiResVR(unsigned int);
    static float VRHiResolutionCutoff();
    static void SetVRHiResolutionCutoff(float);
    static float VRMedResolutionCutoff();
    static void SetVRMedResolutionCutoff(float);
    static unsigned int EnableBackgroundMultiRes();
    static void SetEnableBackgroundMultiRes(unsigned int);
    static float VRDisplayScale();
    static void SetVRDisplayScale(float);
    static float VRDisplayWarp();
    static void SetVRDisplayWarp(float);
    static unsigned int EnableVRVSync();
    static void SetEnableVRVSync(unsigned int);
    static unsigned int ForceVRMonoRender();
    static void SetForceVRMonoRender(unsigned int);
    static unsigned int UseFPVRTarget();
    static unsigned int EnablePrepass();
    static unsigned int EnableFullPrepass();
    static unsigned int EnableMinimalPrepass();
    static unsigned int EnableAltFX();
    static unsigned int EnableDecals();
    static unsigned int EnableAOVolumes();
    static unsigned int EnableAOVolumeRendering();
    static void SetEnableAOVolumeRendering(unsigned int);
    static unsigned int EnableDynamicLighting();
    static unsigned int EnableRefraction();
    static unsigned int CanEnableDepthOfField();
    static unsigned int EnableDepthOfField();
    static void SetEnableDepthOfField(unsigned int);
    static unsigned int EnableDOFNearField();
    static void SetEnableDOFNearField(unsigned int);
    static float DOFMaxBlur();
    static void SetDOFMaxBlur(float);
    static unsigned int CanEnableMotionBlur();
    static unsigned int EnableMotionBlur();
    static void SetEnableMotionBlur(unsigned int);
    static unsigned int EnableAutoExposure();
    static void SetEnableAutoExposure(unsigned int);
    static unsigned int EnableViewportTargetMSAA();
    static unsigned int CanEnableLensFlares();
    static unsigned int EnableLensFlares();
    static void SetEnableLensFlares(unsigned int);
    static unsigned int UseMediumQualityBloom();
    static unsigned int EnableBlendShapePass();
    static unsigned int EnableAreaLightPreview();
    static unsigned int EnableSolidTransparents();
    static unsigned int EnableOutlineRendering();
    static unsigned int EnableVolumetrics();
    static void SetEnableVolumetrics(unsigned int);
    static unsigned int EnableHiQualityVPScaling();
    static void SetEnableHiQualityVPScaling(unsigned int);
    static unsigned int EnableBloom();
    static void SetEnableBloom(unsigned int);
    static ::NRadEngine::ELightQualityLevel LightQualityLevel();
    static void SetLightQualityLevel(::NRadEngine::ELightQualityLevel);
    static unsigned int EnablePanoramicCapture();
    static ::NRadEngine::EParticleQualityLevel ParticleQualityLevel();
    static void SetParticleQualityLevel(::NRadEngine::EParticleQualityLevel);
    static unsigned int ProgrammableSamplePositions();
    static ::NRadEngine::C2iVector ForcedUIResolution();
    static void SetForcedUIResolution(::NRadEngine::C2iVector);
    static const ::NRadEngine::SGParticleConfig & ParticleConfig();
    static unsigned int MaxStreamedTextureMips();
    static void SetMaxStreamedTextureMips(unsigned int);
    static unsigned int MaxHiPriorityStreamedTextureMips();
    static void SetMaxHiPriorityStreamedTextureMips(unsigned int);
    static unsigned __int64 TextureHeapSize();
    static void SetTextureHeapSize(unsigned __int64);
    static float GlobalLODDistanceScale();
    static void SetGlobalLODDistanceScale(float);
    static float GlobalModelDistanceThreshold();
    static void SetGlobalModelDistanceThreshold(float);
    static unsigned int AdapterIndex();
    static unsigned int DisplayIndex();
    static void SetDisplayIndex(unsigned int);
    static unsigned int UseWarpDevice();
    static unsigned int ForceDebugLayer();
    static void InvalidateAdapterIndex();
    static void InvalidateDisplayIndex();
    static void OverrideAdapterIndex(unsigned int);
    static void EnableNVExtensions();
    static unsigned int NVExtensionsEnabled();
    static void EnableAMDExtensions();
    static unsigned int AMDExtensionsEnabled();
};
}
static_assert(sizeof(::NRadEngine::CGRenderConfig) == 1, "sizeof NRadEngine::CGRenderConfig");
