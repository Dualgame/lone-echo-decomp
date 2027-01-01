#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { enum EDebugParticleUsageMode : int; }
namespace NRadEngine { enum EDebugVisMode : int; }
namespace NRadEngine { enum EResourceCategory : int; }
namespace NRadEngine { enum EDebugTextureMode : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { enum EPerformanceKeys : int; }
namespace NRadEngine {
enum EModelDisableFeatures : int { eModelDisableLevel = 1, eModelDisableObject = 2, eModelDisableShadows = 4, eModelDisablePhysics = 8, eModelDisablePhysicsSkinning = 16, eModelDisableJointSkinning = 32, eModelDisableInstance = 64, eModelDisableAdvancedAnimation = 128, eModelDisableInstancesCascade = 256, eModelDisableInstancesShadow = 512, eModelDisableDynamicInstance = 1024, eModelDisableDynInstancesCascade = 2048, eModelDisableDynInstancesShadow = 4096, eModelDisableSkinning = 48 };
}
namespace NRadEngine {
enum EDebugVisMode : int { eDbgVisNone = 0, eDbgVisAmbientDiffuseOnly = 1, eDbgVisLightmapUVs = 2, eDbgVisAreaLightPrevis = 3, eDbgVisDiffuseOnlyNoNM = 4, eDbgVisDiffuseSpecNML = 5, eDbgVisAmbientSpecOnly = 6, eDbgVisForceCubemapSpec = 7, eDbgVisPeaks = 8, eDbgVisDynamicLightsOnly = 9, eDbgVisAlbedoOnly = 10, eDbgVisAlbedoTextureLOD = 11, eDbgVisNormals = 12, eDbgVisAOBuffer = 13, eDbgVisReflectionAO = 14, eDbgVisDirLightBakedShadows = 15, eDbgVisPunLightBakedShadows = 16, eDbgVisVertexAO = 17, eDbgVisAOMaps = 18, eDbgVisVelocity = 19, eDbgVisVelocityTiles = 20, eDbgVisLightOverdraw = 21, eDbgVisLightShaftOverdraw = 22, eDbgVisAltFXMask = 23, eDbgVisDamage = 24, eDbgVisDepth = 25, eDbgVisHTile = 26, eDbgVisSpecAlbedo = 27, eDbgVisNumLayers = 28, eDbgVisExposureSpheres = 29, eDbgVisWorldPositions = 30, eDbgVisAOVolumes = 31, eDbgVisAOVolumeSpecular = 32, eDbgVisAOVolumeOverdraw = 33, eDbgVisVertexNormals = 34, eDbgVisVertexTangents = 35, eDbgVisQuadOvershading = 36, eDbgVisOverdraw = 37, eDbgVisFlowMap = 38, eDbgVisEmissiveOnly = 39, eDbgVisDistanceMetrics = 40, eDbgVisDOF = 41, eDbgVisLODDropOff = 42, kNumDebugVisModes = 43 };
}
namespace NRadEngine {
enum EDebugTextureMode : int { eDebugTextureOff = 0, eDebugTexture1024 = 1, eDebugTextureIntensity100 = 2, eDebugTextureIntensity75 = 3, eDebugTextureIntensity50 = 4, eDebugTextureIntensity25 = 5, kNumDebugTextureModes = 6 };
}
namespace NRadEngine {
enum EModelDisableMode : int { eModelDisableAny = 0, eModelDisableAll = 1, kNumModelDisableModes = 2 };
}
namespace NRadEngine {
enum EDebugParticleUsageMode : int { eDbgParticleUsageAll = 0, eDbgParticleUsageScene = 1, eDbgParticleUsageNodes = 2, eDbgParticleUsageNone = 3, kNumDbgParticleUsageModes = 4 };
}
namespace NRadEngine {
class CGDebugRenderOptions {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> options;
    ::NRadEngine::CFlagsT<unsigned int,1> options2;
    ::NRadEngine::CFlagsT<unsigned int,1> options3;
    ::NRadEngine::CFlagsT<unsigned int,1> options4;
    ::NRadEngine::CFlagsT<unsigned int,1> options5;
    ::NRadEngine::CFlagsT<unsigned int,1> perftypes;
    ::NRadEngine::CFlagsT<unsigned int,1> modeldisablemask;
    unsigned int modeldisablemode;
    unsigned int debugvismode;
    unsigned int debugtexturemode;
    unsigned int armode;
    ::NRadEngine::CColor3f backgroundclr;
    ::NRadEngine::CColor3f gridclr;
    float currexposure[4];
    ::NRadEngine::CFlagsT<unsigned int,1> shaderdbgflags;
    unsigned int debugresourcetrackmode;
    ::NRadEngine::CFlagsT<unsigned int,1> lightgroups;
    unsigned int dbgptlusagemode;
    unsigned int lodoverridemode;
    float ptlmotionscale;
    ::NRadEngine::C4Vector shaderdbgreals;
    float distancemetric;
    CGDebugRenderOptions();
    ~CGDebugRenderOptions();
    void Initialize();
    unsigned int ShowShaderCycles() const;
    unsigned int Wireframe() const;
    unsigned int ShowNormals() const;
    unsigned int ShowTangents() const;
    unsigned int ShowBitangents() const;
    unsigned int DisableFullscreenEffects() const;
    unsigned int DisableToneMapping() const;
    unsigned int RenderLuminanceHistogram() const;
    unsigned int RenderDebugElements() const;
    unsigned int DisableCulling() const;
    unsigned int FreezeCulling() const;
    unsigned int DisableVisibility() const;
    unsigned int RenderDebugLights() const;
    unsigned int RenderSelectedDebugLights() const;
    unsigned int RenderOnlyShadowLights() const;
    unsigned int RenderOnlyLightShafts() const;
    unsigned int ShowFPS() const;
    unsigned int DisableLights() const;
    unsigned int FreezeShadowCascades() const;
    unsigned int ShadowCascadeColors() const;
    unsigned int DisableSSAO() const;
    unsigned int VisualizeIrradiance() const;
    unsigned int DisableShadowFading() const;
    unsigned int EnableCheckerboardFill() const;
    unsigned int DisableShadows() const;
    unsigned int RenderGrid() const;
    unsigned int RenderWorldAxis() const;
    unsigned int VisualizeSpecProbes() const;
    unsigned int ShowToneMapGraph() const;
    unsigned int DisableLightShafts() const;
    unsigned int DisableAirLight() const;
    unsigned int DisableShadowMapRendering() const;
    unsigned int RenderTestDynamicMesh() const;
    unsigned int ModelDisabled(unsigned int) const;
    unsigned int ShowAssetMemory() const;
    unsigned int DepthBiasDebugPrims() const;
    unsigned int ForceAltFX() const;
    unsigned int DisableShadowFade() const;
    unsigned int DisableTransparents() const;
    unsigned int DisableDynamicTransNoZTest() const;
    unsigned int ForceDynamicInstanceZSorting() const;
    unsigned int DisableParticles() const;
    unsigned int DisableLowResTransparents() const;
    unsigned int DisableLowResParticles() const;
    unsigned int DisableAlphaTestShadows() const;
    unsigned int DisableTransparentShadows() const;
    unsigned int DisableStaticLODFade() const;
    unsigned int ShowStaticMeshCulling() const;
    unsigned int ShowLightCulling() const;
    unsigned int ShowActorCulling() const;
    unsigned int ShowActorCascadeBoxes() const;
    unsigned int ShowDynInstanceCulling() const;
    unsigned int ShowVisibilityData() const;
    unsigned int RenderTestDamageDecal() const;
    unsigned int DisableTransparentLighting() const;
    unsigned int DisableParticleLighting() const;
    unsigned int ShowParticleMotion() const;
    float ParticleMotionScale() const;
    unsigned int ShowCurrentExposure() const;
    unsigned int DisableDepthReduction() const;
    unsigned int DisableXYDepthReduction() const;
    unsigned int DisableGPUParticles() const;
    unsigned int ShowCPUParticleUsage() const;
    unsigned int ShowGPUParticleUsage() const;
    unsigned int DumpGPUParticleUsage() const;
    unsigned int ShowGlobalParticleForces() const;
    unsigned int ShowGlobalParticleForceGrid() const;
    unsigned int ShowProfiler() const;
    unsigned int DisableVolumeLighting() const;
    unsigned int RenderCameraFadeSprites() const;
    unsigned int DisplayPolyCount() const;
    unsigned int RenderSelectedCameraFadeSprites() const;
    unsigned int RenderShadowFadeSprites() const;
    unsigned int RenderSelectedShadowFadeSprites() const;
    unsigned int FreezeTextureStreaming() const;
    unsigned int ShowTextureRequestCount() const;
    unsigned int RenderStreamingStats() const;
    unsigned int FreezeStreamingStats() const;
    unsigned int ShowParticleVisBoxes() const;
    unsigned int ShowDirLightVisibility() const;
    unsigned int DisableDirLightVisibility() const;
    unsigned int ShowExposureSheres() const;
    unsigned int DisableExposureSpheres() const;
    unsigned int DisableCascadedShadows() const;
    unsigned int DisableLensDistortion() const;
    unsigned int DisableInstancesRendering() const;
    unsigned int DisableInstancesCascade() const;
    unsigned int DisableInstancesShadow() const;
    unsigned int DisableDynamicInstancesRendering() const;
    unsigned int DisableDynamicInstancesCascade() const;
    unsigned int DisableDynamicInstancesShadow() const;
    unsigned int DisableAOVolumes() const;
    unsigned int ShowAOVolumes() const;
    unsigned int ShowAOVolumeCulling() const;
    unsigned int EnableShaderHotSwapping() const;
    unsigned int RenderTestBloodDecal() const;
    unsigned int RenderTestScorchDecal() const;
    unsigned int DebugColorGrading() const;
    unsigned int EnableMultiThreadedRendering() const;
    unsigned int EnableMultiThreadedParticleUpdate() const;
    unsigned int RunGpuTimings() const;
    ::NRadEngine::EDebugParticleUsageMode DebugParticleUsageMode() const;
    ::NRadEngine::EDebugVisMode DebugVisMode() const;
    ::NRadEngine::EResourceCategory DebugResourceTrackMode() const;
    ::NRadEngine::EDebugTextureMode DebugTextureMode() const;
    const ::NRadEngine::C3Vector & BackgroundColor() const;
    unsigned int OverrideClearColor() const;
    unsigned int DisableUI() const;
    const ::NRadEngine::C3Vector & GridColor() const;
    float CurrentExposure(unsigned __int64) const;
    ::NRadEngine::CFlagsT<unsigned int,1> ShaderDebugFlags() const;
    ::NRadEngine::C4Vector ShaderDebugReals() const;
    ::NRadEngine::CFlagsT<unsigned int,1> EnabledLightGroups() const;
    float DistanceMetric() const;
    unsigned int DisableHexahedronLights() const;
    unsigned int ShowShapePoints() const;
    unsigned int ShowShapeTransforms() const;
    unsigned int ShowShapeBoxes() const;
    unsigned int ShowShapeSpheres() const;
    unsigned int ShowShapeNames() const;
    unsigned int ShowPerformanceGraph() const;
    unsigned int ShowPerformanceGraphCompact() const;
    unsigned int ShowPerformanceGraphType(::NRadEngine::EPerformanceKeys) const;
    unsigned int ShowPerformanceGraphMT() const;
    unsigned int ShowPerformanceGraphPeaks() const;
    unsigned int ShowPerformanceGraphBars() const;
    unsigned int PrintActiveLights() const;
    unsigned int PrintActiveShadowLights() const;
    unsigned int ShowRenderStats() const;
    unsigned int DisableShadowThrottling() const;
    unsigned int ShowGPUTimingBars() const;
    unsigned int ShowGPUSubTimingBars() const;
    unsigned int FreezeLOD() const;
    unsigned int ShowDecalCulling() const;
    unsigned int DisableDecals() const;
    unsigned int RenderTestEmissiveDecal() const;
    unsigned int DisableShadowBakeDirLights() const;
    unsigned int PrintCurrentPrimaryLight() const;
    unsigned int EnablePlayGoVis() const;
    unsigned int DisableSkirts() const;
    unsigned int PhysicsExclusiveRender() const;
    unsigned int ShowGPUClockSpeed() const;
    unsigned int ForceStreamAllHighMips() const;
    unsigned int ForceStreamAllLowMips() const;
    void SetShowShaderCycles(unsigned int);
    void SetShowWireframe(unsigned int);
    void SetShowNormals(unsigned int);
    void SetShowTangents(unsigned int);
    void SetShowBitangents(unsigned int);
    void SetDisableFullscreenEffects(unsigned int);
    void SetDisableToneMapping(unsigned int);
    void SetRenderLuminanceHistogram(unsigned int);
    void SetRenderDebugElements(unsigned int);
    void SetDisableCulling(unsigned int);
    void SetFreezeCulling(unsigned int);
    void SetDisableVisibility(unsigned int);
    void SetRenderDebugLights(unsigned int);
    void SetRenderSelectedDebugLights(unsigned int);
    void SetShowFPS(unsigned int);
    void SetDisableLights(unsigned int);
    void SetFreezeShadowCascades(unsigned int);
    void SetShadowCascadeColors(unsigned int);
    void SetDisableSSAO(unsigned int);
    void SetVisualizeIrradiance(unsigned int);
    void SetDisableShadowFading(unsigned int);
    void SetEnableCheckerboardFill(unsigned int);
    void SetDisableShadows(unsigned int);
    void SetRenderGrid(unsigned int);
    void SetRenderWorldAxis(unsigned int);
    void SetVisualizeSpecProbes(unsigned int);
    void SetShowToneMapGraph(unsigned int);
    void SetDisableShadowMapRendering(unsigned int);
    void SetRenderTestDynamicMesh(unsigned int);
    void SetDisableLightShafts(unsigned int);
    void SetDisableAirLight(unsigned int);
    void SetModelDisableMask(unsigned int);
    void SetShowAssetMemory(unsigned int);
    void SetDepthBiasDebugPrims(unsigned int);
    void SetForceAltFX(unsigned int);
    void SetDisableShadowFade(unsigned int);
    void SetDisableTransparents(unsigned int);
    void SetDisableDynamicTransNoZTest(unsigned int);
    void SetForceDynamicInstanceZSorting(unsigned int);
    void SetDisableParticles(unsigned int);
    void SetDisableLowResTransparents(unsigned int);
    void SetDisableLowResParticles(unsigned int);
    void SetDisableAlphaTestShadows(unsigned int);
    void SetDisableTransparentShadows(unsigned int);
    void SetDisableStaticLODFade(unsigned int);
    void SetShowStaticMeshCulling(unsigned int);
    void SetShowLightCulling(unsigned int);
    void SetShowActorCulling(unsigned int);
    void SetShowActorCascadeBoxes(unsigned int);
    void SetShowDynInstanceCulling(unsigned int);
    void SetShowVisibilityData(unsigned int);
    void SetRenderTestBulletDamage(unsigned int);
    void SetDisableTransparentLighting(unsigned int);
    void SetDisableParticleLighting(unsigned int);
    void SetShowParticleMotion(unsigned int);
    void SetParticleMotionScale(float);
    void SetShowCurrentExposure(unsigned int);
    void SetDisableDepthReduction(unsigned int);
    void SetDisableXYDepthReduction(unsigned int);
    void SetDisableGPUParticles(unsigned int);
    void SetShowCPUParticleUsage(unsigned int);
    void SetShowGPUParticleUsage(unsigned int);
    void SetDumpGPUParticleUsage(unsigned int);
    void SetShowGlobalParticleForces(unsigned int);
    void SetShowGlobalParticleForceGrid(unsigned int);
    void SetShowProfiler(unsigned int);
    void SetDisableVolumeLighting(unsigned int);
    void SetRenderCameraFadeSprites(unsigned int);
    void SetDisplayPolyCount(unsigned int);
    void SetRenderSelectedCameraFadeSprites(unsigned int);
    void SetRenderShadowFadeSprites(unsigned int);
    void SetRenderSelectedShadowFadeSprites(unsigned int);
    void SetFreezeTextureStreaming(unsigned int);
    void SetShowTextureRequestCount(unsigned int);
    void SetRenderStreamingStats(unsigned int);
    void SetFreezeStreamingStats(unsigned int);
    void SetShowParticleVisBoxes(unsigned int);
    void SetShowDirLightVisibility(unsigned int);
    void SetDisableDirLightVisibility(unsigned int);
    void SetShowExposureSpheres(unsigned int);
    void SetDisableExposureSpheres(unsigned int);
    void SetDisableCascadedShadows(unsigned int);
    void SetDisableLensDistortion(unsigned int);
    void SetDisableInstancesRendering(unsigned int);
    void SetDisableInstancesCascade(unsigned int);
    void SetDisableInstancesShadow(unsigned int);
    void SetDisableDynamicInstancesRendering(unsigned int);
    void SetDisableDynamicInstancesCascade(unsigned int);
    void SetDisableDynamicInstancesShadow(unsigned int);
    void SetDisableAOVolumes(unsigned int);
    void SetShowAOVolumes(unsigned int);
    void SetShowAOVolumeCulling(unsigned int);
    void SetEnableShaderHotSwapping(const unsigned int);
    void SetRenderTestBloodDamage(unsigned int);
    void SetRenderTestScorchDamage(unsigned int);
    void SetDebugColorGrading(unsigned int);
    void SetDebugVisMode(::NRadEngine::EDebugVisMode);
    void SetDebugResourceTrackMode(::NRadEngine::EResourceCategory);
    void SetDebugTextureMode(::NRadEngine::EDebugTextureMode);
    void SetBackgroundColor(const ::NRadEngine::C3Vector &);
    void SetOverrideClearColor(unsigned int);
    void SetDisableUI(unsigned int);
    void SetGridColor(const ::NRadEngine::C3Vector &);
    void SetCurrentExposure(unsigned __int64, float);
    void SetShaderDebugFlags(::NRadEngine::CFlagsT<unsigned int,1>);
    void SetShaderDebugReals(const ::NRadEngine::C4Vector &);
    void SetEnabledLightGroups(::NRadEngine::CFlagsT<unsigned int,1>);
    void SetDistanceMetric(float);
    void SetDisableHexahedronLights(unsigned int);
    void SetShowShapePoints(unsigned int);
    void SetShowShapeTransforms(unsigned int);
    void SetShowShapeBoxes(unsigned int);
    void SetShowShapeSpheres(unsigned int);
    void SetShowShapeNames(unsigned int);
    void SetShowPerformanceGraph(unsigned int);
    void SetShowPerformanceGraphCompact(unsigned int);
    void SetShowPerformanceGraphPeaks(unsigned int);
    void SetShowRenderStats(unsigned int);
    void SetEnableMultiThreadedRendering(unsigned int);
    void SetEnableMultiThreadedParticleUpdate(unsigned int);
    void SetDebugParticleUsageMode(::NRadEngine::EDebugParticleUsageMode);
    void SetPrintActiveLights(unsigned int);
    void SetPrintActiveShadowLights(unsigned int);
    void SetFreezeLOD(unsigned int);
    void SetShowDecalCulling(unsigned int);
    void SetDisableDecals(unsigned int);
    void SetRenderTestEmissiveDecal(unsigned int);
    void SetRunGpuTimings(unsigned int);
    void SetDisableShadowBakeDirLights(unsigned int);
    void SetPrintCurrentPrimaryLight(unsigned int);
    void SetPlayGoVis(unsigned int);
    void SetDisableSkirts(unsigned int);
    void ToggleAlbedoOnlyMode();
    void SetPhysicsExclusiveRender(unsigned int);
    void SetShowGPUClockSpeed(unsigned int);
    void SetShowGPUTimingBars(unsigned int);
    void SetShowGPUSubTimingBars(unsigned int);
    void SetForceStreamAllHighMips(unsigned int);
    void SetForceStreamAllLowMips(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGDebugRenderOptions) == 128, "sizeof NRadEngine::CGDebugRenderOptions");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, options) == 0, "offsetof NRadEngine::CGDebugRenderOptions::options");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, options2) == 4, "offsetof NRadEngine::CGDebugRenderOptions::options2");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, options3) == 8, "offsetof NRadEngine::CGDebugRenderOptions::options3");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, options4) == 12, "offsetof NRadEngine::CGDebugRenderOptions::options4");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, options5) == 16, "offsetof NRadEngine::CGDebugRenderOptions::options5");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, perftypes) == 20, "offsetof NRadEngine::CGDebugRenderOptions::perftypes");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, modeldisablemask) == 24, "offsetof NRadEngine::CGDebugRenderOptions::modeldisablemask");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, modeldisablemode) == 28, "offsetof NRadEngine::CGDebugRenderOptions::modeldisablemode");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, debugvismode) == 32, "offsetof NRadEngine::CGDebugRenderOptions::debugvismode");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, debugtexturemode) == 36, "offsetof NRadEngine::CGDebugRenderOptions::debugtexturemode");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, armode) == 40, "offsetof NRadEngine::CGDebugRenderOptions::armode");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, backgroundclr) == 44, "offsetof NRadEngine::CGDebugRenderOptions::backgroundclr");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, gridclr) == 56, "offsetof NRadEngine::CGDebugRenderOptions::gridclr");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, currexposure) == 68, "offsetof NRadEngine::CGDebugRenderOptions::currexposure");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, shaderdbgflags) == 84, "offsetof NRadEngine::CGDebugRenderOptions::shaderdbgflags");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, debugresourcetrackmode) == 88, "offsetof NRadEngine::CGDebugRenderOptions::debugresourcetrackmode");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, lightgroups) == 92, "offsetof NRadEngine::CGDebugRenderOptions::lightgroups");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, dbgptlusagemode) == 96, "offsetof NRadEngine::CGDebugRenderOptions::dbgptlusagemode");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, lodoverridemode) == 100, "offsetof NRadEngine::CGDebugRenderOptions::lodoverridemode");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, ptlmotionscale) == 104, "offsetof NRadEngine::CGDebugRenderOptions::ptlmotionscale");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, shaderdbgreals) == 108, "offsetof NRadEngine::CGDebugRenderOptions::shaderdbgreals");
static_assert(offsetof(::NRadEngine::CGDebugRenderOptions, distancemetric) == 124, "offsetof NRadEngine::CGDebugRenderOptions::distancemetric");

namespace NRadEngine {
inline unsigned int CGDebugRenderOptions::DisableGPUParticles() const { return options.True(536870912); }
inline unsigned int CGDebugRenderOptions::Wireframe() const { return options.True(2); }
inline unsigned int CGDebugRenderOptions::DisableTransparentLighting() const { return 0; }
inline unsigned int CGDebugRenderOptions::DisableParticleLighting() const { return 0; }
}

inline unsigned int NRadEngine::CGDebugRenderOptions::DebugColorGrading() const { return options4.True(2048); }
inline ::NRadEngine::EDebugParticleUsageMode NRadEngine::CGDebugRenderOptions::DebugParticleUsageMode() const { return (::NRadEngine::EDebugParticleUsageMode)dbgptlusagemode; }
inline ::NRadEngine::EDebugVisMode NRadEngine::CGDebugRenderOptions::DebugVisMode() const { return (::NRadEngine::EDebugVisMode)debugvismode; }
inline unsigned int NRadEngine::CGDebugRenderOptions::DepthBiasDebugPrims() const { return options2.True(32768); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableAOVolumes() const { return options2.True(32); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableAirLight() const { return options2.True(8); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableAlphaTestShadows() const { return options2.True(4194304); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableCascadedShadows() const { return options3.True(4096); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableCulling() const { return options.True(512); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableDecals() const { return options2.True(1); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableDepthReduction() const { return options.True(268435456); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableDirLightVisibility() const { return options3.True(512); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableDynamicInstancesCascade() const { return modeldisablemask.True(2048); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableDynamicInstancesRendering() const { return modeldisablemask.True(1024); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableDynamicInstancesShadow() const { return modeldisablemask.True(4096); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableDynamicTransNoZTest() const { return options4.True(262144); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableExposureSpheres() const { return options3.True(2048); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableFullscreenEffects() const { return options.True(32); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableHexahedronLights() const { return options4.True(16384); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableInstancesCascade() const { return modeldisablemask.True(256); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableInstancesRendering() const { return modeldisablemask.True(64); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableInstancesShadow() const { return modeldisablemask.True(512); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableLensDistortion() const { return options3.True(8192); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableLightShafts() const { return options2.True(4); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableLowResParticles() const { return options2.True(2097152); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableLowResTransparents() const { return options2.True(1048576); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableParticles() const { return options2.True(524288); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableShadowBakeDirLights() const { return options3.True(268435456); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableShadowFade() const { return options2.True(131072); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableShadowFading() const { return options.True(524288); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableShadowMapRendering() const { return options.True(134217728); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableShadowThrottling() const { return options4.True(8); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableShadows() const { return options.True(2097152); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableSkirts() const { return options4.True(131072); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableStaticLODFade() const { return options3.True(-2147483648); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableToneMapping() const { return options.True(64); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableTransparentShadows() const { return options3.True(1073741824); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableTransparents() const { return options2.True(262144); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableUI() const { return options4.True(16777216); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableVisibility() const { return options.True(2048); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisableXYDepthReduction() const { return options4.True(4); }
inline unsigned int NRadEngine::CGDebugRenderOptions::DisplayPolyCount() const { return options3.True(4); }
inline float NRadEngine::CGDebugRenderOptions::DistanceMetric() const { return distancemetric; }
inline unsigned int NRadEngine::CGDebugRenderOptions::DumpGPUParticleUsage() const { return options4.True(16); }
inline unsigned int NRadEngine::CGDebugRenderOptions::EnableCheckerboardFill() const { return options.True(1048576); }
inline unsigned int NRadEngine::CGDebugRenderOptions::EnableMultiThreadedParticleUpdate() const { return options2.True(1024); }
inline unsigned int NRadEngine::CGDebugRenderOptions::EnableMultiThreadedRendering() const { return options3.True(128); }
inline unsigned int NRadEngine::CGDebugRenderOptions::EnablePlayGoVis() const { return options4.True(-2147483648); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ForceAltFX() const { return options2.True(65536); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ForceDynamicInstanceZSorting() const { return options4.True(524288); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ForceStreamAllHighMips() const { return options5.True(1); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ForceStreamAllLowMips() const { return options5.True(2); }
inline unsigned int NRadEngine::CGDebugRenderOptions::FreezeCulling() const { return options.True(1024); }
inline unsigned int NRadEngine::CGDebugRenderOptions::FreezeShadowCascades() const { return options.True(32768); }
inline unsigned int NRadEngine::CGDebugRenderOptions::FreezeStreamingStats() const { return options3.True(67108864); }
inline unsigned int NRadEngine::CGDebugRenderOptions::FreezeTextureStreaming() const { return options3.True(16); }
inline unsigned int NRadEngine::CGDebugRenderOptions::OverrideClearColor() const { return options4.True(8388608); }
inline float NRadEngine::CGDebugRenderOptions::ParticleMotionScale() const { return ptlmotionscale; }
inline unsigned int NRadEngine::CGDebugRenderOptions::PhysicsExclusiveRender() const { return options3.True(1); }
inline unsigned int NRadEngine::CGDebugRenderOptions::PrintActiveLights() const { return options4.True(32); }
inline unsigned int NRadEngine::CGDebugRenderOptions::PrintActiveShadowLights() const { return options4.True(65536); }
inline unsigned int NRadEngine::CGDebugRenderOptions::PrintCurrentPrimaryLight() const { return options3.True(536870912); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderCameraFadeSprites() const { return options3.True(2); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderDebugElements() const { return options.True(256); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderDebugLights() const { return options.True(4096); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderGrid() const { return options.True(4194304); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderLuminanceHistogram() const { return options.True(128); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderOnlyLightShafts() const { return options2.True(8192); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderOnlyShadowLights() const { return options2.True(4096); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderSelectedCameraFadeSprites() const { return options3.True(8); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderSelectedDebugLights() const { return options2.True(1073741824); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderSelectedShadowFadeSprites() const { return options4.True(8192); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderShadowFadeSprites() const { return options4.True(4096); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderStreamingStats() const { return options3.True(33554432); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderTestBloodDecal() const { return options2.True(256); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderTestDamageDecal() const { return options2.True(134217728); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderTestDynamicMesh() const { return options2.True(2); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderTestEmissiveDecal() const { return options3.True(134217728); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderTestScorchDecal() const { return options2.True(512); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RenderWorldAxis() const { return options.True(8388608); }
inline unsigned int NRadEngine::CGDebugRenderOptions::RunGpuTimings() const { return options4.True(32768); }
inline void NRadEngine::CGDebugRenderOptions::SetCurrentExposure(unsigned __int64, float) {}
inline void NRadEngine::CGDebugRenderOptions::SetDebugParticleUsageMode(::NRadEngine::EDebugParticleUsageMode a0) { dbgptlusagemode = a0; }
inline void NRadEngine::CGDebugRenderOptions::SetDebugTextureMode(::NRadEngine::EDebugTextureMode a0) { debugtexturemode = a0; }
inline void NRadEngine::CGDebugRenderOptions::SetDepthBiasDebugPrims(unsigned int a0) { options2.SetTo(32768, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetDisableLensDistortion(unsigned int a0) { options3.SetTo(8192, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetDisableShadows(unsigned int a0) { options.SetTo(2097152, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetDisplayPolyCount(unsigned int a0) { options3.SetTo(4, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetDumpGPUParticleUsage(unsigned int a0) { options4.SetTo(16, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetEnableMultiThreadedParticleUpdate(unsigned int a0) { options2.SetTo(1024, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetEnableMultiThreadedRendering(unsigned int a0) { options3.SetTo(128, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetPhysicsExclusiveRender(unsigned int a0) { options3.SetTo(1, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetPrintActiveLights(unsigned int a0) { options4.SetTo(32, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetPrintActiveShadowLights(unsigned int a0) { options4.SetTo(65536, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetRenderDebugLights(unsigned int a0) { options.SetTo(4096, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetRenderGrid(unsigned int a0) { options.SetTo(4194304, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetRenderWorldAxis(unsigned int a0) { options.SetTo(8388608, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetRunGpuTimings(unsigned int a0) { options4.SetTo(32768, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowAssetMemory(unsigned int a0) { options4.SetTo(1, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowBitangents(unsigned int a0) { options.SetTo(16, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowFPS(unsigned int a0) { options.SetTo(8192, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowGPUSubTimingBars(unsigned int a0) { options4.SetTo(128, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowGPUTimingBars(unsigned int a0) { options4.SetTo(64, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowNormals(unsigned int a0) { options.SetTo(4, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowPerformanceGraph(unsigned int a0) { options3.SetTo(262144, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowPerformanceGraphCompact(unsigned int a0) { options3.SetTo(524288, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowPerformanceGraphPeaks(unsigned int a0) { options3.SetTo(2097152, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowProfiler(unsigned int a0) { options4.SetTo(4194304, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowTangents(unsigned int a0) { options.SetTo(8, a0); }
inline void NRadEngine::CGDebugRenderOptions::SetShowWireframe(unsigned int a0) { options.SetTo(2, a0); }
inline ::NRadEngine::C4Vector NRadEngine::CGDebugRenderOptions::ShaderDebugReals() const { return shaderdbgreals; }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShadowCascadeColors() const { return options.True(65536); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowAOVolumeCulling() const { return options2.True(128); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowAOVolumes() const { return options2.True(64); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowActorCascadeBoxes() const { return options2.True(16384); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowActorCulling() const { return options2.True(33554432); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowAssetMemory() const { return options4.True(1); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowCurrentExposure() const { return options2.True(536870912); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowDecalCulling() const { return options.True(33554432); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowDirLightVisibility() const { return options3.True(256); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowDynInstanceCulling() const { return options5.True(4); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowExposureSheres() const { return options3.True(1024); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowFPS() const { return options.True(8192); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowGPUClockSpeed() const { return options3.True(32); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowGPUParticleUsage() const { return options.True(-2147483648); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowGPUSubTimingBars() const { return options4.True(128); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowGPUTimingBars() const { return options4.True(64); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowGlobalParticleForceGrid() const { return options4.True(2097152); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowGlobalParticleForces() const { return options4.True(1048576); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowLightCulling() const { return options2.True(16777216); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowParticleMotion() const { return options4.True(1024); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowParticleVisBoxes() const { return options3.True(16777216); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowPerformanceGraph() const { return options3.True(262144); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowPerformanceGraphBars() const { return options3.True(4194304); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowPerformanceGraphCompact() const { return options3.True(524288); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowPerformanceGraphMT() const { return options3.True(1048576); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowPerformanceGraphPeaks() const { return options3.True(2097152); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowProfiler() const { return options4.True(4194304); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowRenderStats() const { return options4.True(2); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowShapeBoxes() const { return options3.True(65536); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowShapeNames() const { return options2.True(-2147483648); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowShapePoints() const { return options3.True(16384); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowShapeSpheres() const { return options3.True(131072); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowShapeTransforms() const { return options3.True(32768); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowStaticMeshCulling() const { return options2.True(8388608); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowTextureRequestCount() const { return options3.True(8388608); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowToneMapGraph() const { return options.True(67108864); }
inline unsigned int NRadEngine::CGDebugRenderOptions::ShowVisibilityData() const { return options2.True(67108864); }
inline unsigned int NRadEngine::CGDebugRenderOptions::VisualizeIrradiance() const { return options.True(262144); }
inline unsigned int NRadEngine::CGDebugRenderOptions::VisualizeSpecProbes() const { return options.True(16777216); }
