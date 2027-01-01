#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cflags.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/ccone.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include <stddef.h>
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CGLight; }
namespace NRadEngine { class CGLightShaft; }
namespace NRadEngine { class CGAirLight; }
namespace NRadEngine { struct SSceneSetMask; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { struct SGForwardLight; }
namespace NRadEngine { class C33Matrix; }
namespace NRadEngine { class CActiveSceneSets; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CCone; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CGLightInstance {
public:
    const ::NRadEngine::CGScene * parentscene;
    ::NRadEngine::CGLight * light;
    ::NRadEngine::CGLightShaft * lshaft;
    ::NRadEngine::CGAirLight * airlight;
    ::NRadEngine::CTransfQS lighttransf;
    ::NRadEngine::C44Matrix shadowvp;
    unsigned int shadowmapidx;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float shadowstrength;
    ::NRadEngine::C3Vector originalpos;
    ::NRadEngine::C3Vector originaldir;
    ::NRadEngine::CSphere boundingsphere;
    ::NRadEngine::CCone cone;
    ::NRadEngine::CSphere boundingspherews;
    ::NRadEngine::CCone conews;
    float meshscale;
    float shadowresolution;
    ::NRadEngine::C3Vector camfadeposa;
    ::NRadEngine::C3Vector camfadeposb;
    unsigned int fademask;
    const ::NRadEngine::SSceneSetMask * scenemask;
    float cachedpenumbra;
    float cachedpenumbraacos;
    float cachedpenumbratan;
    float intensitymultiplier;
    ::NRadEngine::C3Vector baseprimarycolor;
    unsigned int dirlightidx;
    ::NRadEngine::CQuantizerInstance intensityq;
    unsigned __int64 lastrenderedframe;
    float fadevalue;
    float fadespeed;
protected:
    void SetupSpotShadowMatrix(const ::NRadEngine::C44Matrix &);
    void ComputeBoundingSphere();
public:
    static ::NRadEngine::C44Matrix CreateScaleBiasMatrix(float, unsigned int, float);
    CGLightInstance();
    ~CGLightInstance();
    int Initialize(::NRadEngine::CAllocator &, ::NRadEngine::CGLight *);
    int Shutdown(::NRadEngine::CAllocator &);
    void Render(::NRadEngine::CGRenderer &, ::NRadEngine::CGRenderCollector &, ::NRadEngine::SGForwardLight *, unsigned int, unsigned int, unsigned int);
    void UpdateBounds(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C33Matrix &, const ::NRadEngine::CActiveSceneSets *);
    void Update(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &, unsigned int);
    void Update(float);
    void UpdateLightParams(float);
    void CalculateWorldTransform(::NRadEngine::CTransfQS &);
    float CalcCameraDistanceFade(const ::NRadEngine::C3Vector &) const;
    const ::NRadEngine::CGLight & Light() const;
    ::NRadEngine::CGLight & Light();
    void SetShadowMapIndex(unsigned int);
    unsigned int ShadowMapIndex() const;
    const ::NRadEngine::C44Matrix & ShadowViewProj() const;
    ::NRadEngine::C44Matrix SpotlightShadowMatrix() const;
    float ShadowStrength() const;
    float ShadowNearClip() const;
    float ShadowFarClip() const;
    const ::NRadEngine::CSphere & BoundingSphere() const;
    const ::NRadEngine::CCone & BoundingCone() const;
    const ::NRadEngine::CTransfQS & Transform() const;
    const ::NRadEngine::CSphere & BoundingSphereWS() const;
    const ::NRadEngine::CCone & BoundingConeWS() const;
    const ::NRadEngine::CGScene * ParentScene() const;
    void SetParentScene(const ::NRadEngine::CGScene *);
    unsigned int NeedsShadowDraw() const;
    void SetNeedsShadowDraw();
    float ShadowResolution() const;
    unsigned int CurrentlyEnabled() const;
    void SetupIntensityQuantizer(::NRadEngine::CSymbol64);
    void ShutdownIntensityQuantizer();
    void SetPrimaryColor(const ::NRadEngine::C3Vector &);
    void SetSecondaryColor(const ::NRadEngine::C3Vector &);
    void SetLightSelected(unsigned int);
    void SetUseVisibility(unsigned int);
    unsigned int UseVisibility() const;
    unsigned int EnableShadowThrottling() const;
    void SetLastRenderedFrame(unsigned __int64);
    unsigned __int64 LastRenderedFrame() const;
    void ApplyIntensityMultiplier(float);
    void StartFade(unsigned int, float);
    const ::NRadEngine::C3Vector & OriginalDirection() const;
    unsigned int DirLightIndex() const;
    void SetDirLightIndex(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGLightInstance) == 392, "sizeof NRadEngine::CGLightInstance");
static_assert(offsetof(::NRadEngine::CGLightInstance, parentscene) == 0, "offsetof NRadEngine::CGLightInstance::parentscene");
static_assert(offsetof(::NRadEngine::CGLightInstance, light) == 8, "offsetof NRadEngine::CGLightInstance::light");
static_assert(offsetof(::NRadEngine::CGLightInstance, lshaft) == 16, "offsetof NRadEngine::CGLightInstance::lshaft");
static_assert(offsetof(::NRadEngine::CGLightInstance, airlight) == 24, "offsetof NRadEngine::CGLightInstance::airlight");
static_assert(offsetof(::NRadEngine::CGLightInstance, lighttransf) == 32, "offsetof NRadEngine::CGLightInstance::lighttransf");
static_assert(offsetof(::NRadEngine::CGLightInstance, shadowvp) == 80, "offsetof NRadEngine::CGLightInstance::shadowvp");
static_assert(offsetof(::NRadEngine::CGLightInstance, shadowmapidx) == 144, "offsetof NRadEngine::CGLightInstance::shadowmapidx");
static_assert(offsetof(::NRadEngine::CGLightInstance, flags) == 148, "offsetof NRadEngine::CGLightInstance::flags");
static_assert(offsetof(::NRadEngine::CGLightInstance, shadowstrength) == 152, "offsetof NRadEngine::CGLightInstance::shadowstrength");
static_assert(offsetof(::NRadEngine::CGLightInstance, originalpos) == 156, "offsetof NRadEngine::CGLightInstance::originalpos");
static_assert(offsetof(::NRadEngine::CGLightInstance, originaldir) == 168, "offsetof NRadEngine::CGLightInstance::originaldir");
static_assert(offsetof(::NRadEngine::CGLightInstance, boundingsphere) == 180, "offsetof NRadEngine::CGLightInstance::boundingsphere");
static_assert(offsetof(::NRadEngine::CGLightInstance, cone) == 196, "offsetof NRadEngine::CGLightInstance::cone");
static_assert(offsetof(::NRadEngine::CGLightInstance, boundingspherews) == 228, "offsetof NRadEngine::CGLightInstance::boundingspherews");
static_assert(offsetof(::NRadEngine::CGLightInstance, conews) == 244, "offsetof NRadEngine::CGLightInstance::conews");
static_assert(offsetof(::NRadEngine::CGLightInstance, meshscale) == 276, "offsetof NRadEngine::CGLightInstance::meshscale");
static_assert(offsetof(::NRadEngine::CGLightInstance, shadowresolution) == 280, "offsetof NRadEngine::CGLightInstance::shadowresolution");
static_assert(offsetof(::NRadEngine::CGLightInstance, camfadeposa) == 284, "offsetof NRadEngine::CGLightInstance::camfadeposa");
static_assert(offsetof(::NRadEngine::CGLightInstance, camfadeposb) == 296, "offsetof NRadEngine::CGLightInstance::camfadeposb");
static_assert(offsetof(::NRadEngine::CGLightInstance, fademask) == 308, "offsetof NRadEngine::CGLightInstance::fademask");
static_assert(offsetof(::NRadEngine::CGLightInstance, scenemask) == 312, "offsetof NRadEngine::CGLightInstance::scenemask");
static_assert(offsetof(::NRadEngine::CGLightInstance, cachedpenumbra) == 320, "offsetof NRadEngine::CGLightInstance::cachedpenumbra");
static_assert(offsetof(::NRadEngine::CGLightInstance, cachedpenumbraacos) == 324, "offsetof NRadEngine::CGLightInstance::cachedpenumbraacos");
static_assert(offsetof(::NRadEngine::CGLightInstance, cachedpenumbratan) == 328, "offsetof NRadEngine::CGLightInstance::cachedpenumbratan");
static_assert(offsetof(::NRadEngine::CGLightInstance, intensitymultiplier) == 332, "offsetof NRadEngine::CGLightInstance::intensitymultiplier");
static_assert(offsetof(::NRadEngine::CGLightInstance, baseprimarycolor) == 336, "offsetof NRadEngine::CGLightInstance::baseprimarycolor");
static_assert(offsetof(::NRadEngine::CGLightInstance, dirlightidx) == 348, "offsetof NRadEngine::CGLightInstance::dirlightidx");
static_assert(offsetof(::NRadEngine::CGLightInstance, intensityq) == 352, "offsetof NRadEngine::CGLightInstance::intensityq");
static_assert(offsetof(::NRadEngine::CGLightInstance, lastrenderedframe) == 376, "offsetof NRadEngine::CGLightInstance::lastrenderedframe");
static_assert(offsetof(::NRadEngine::CGLightInstance, fadevalue) == 384, "offsetof NRadEngine::CGLightInstance::fadevalue");
static_assert(offsetof(::NRadEngine::CGLightInstance, fadespeed) == 388, "offsetof NRadEngine::CGLightInstance::fadespeed");

namespace NRadEngine {
inline const CGLight &CGLightInstance::Light() const { RAD_ASSERT(light != 0); return *light; }
}

inline ::NRadEngine::CGLight & NRadEngine::CGLightInstance::Light() { RAD_ASSERT(light != 0); return *light; }

inline unsigned int NRadEngine::CGLightInstance::NeedsShadowDraw() const { return flags.True(2) && shadowstrength > 0.0f; }

#include "engine/libs/gs/cglight.h"
namespace NRadEngine {
inline void CGLightInstance::SetPrimaryColor(const C3Vector &color) {
    RAD_ASSERT(light != 0);
    light->SetPrimaryColor(color);
    baseprimarycolor = color;
}
}

inline unsigned __int64 NRadEngine::CGLightInstance::LastRenderedFrame() const { return lastrenderedframe; }
#include "engine/libs/gs/cglight.h"
inline void NRadEngine::CGLightInstance::SetLastRenderedFrame(unsigned __int64 frame) { lastrenderedframe = frame; }
inline float NRadEngine::CGLightInstance::ShadowNearClip() const { return light->ShadowNearClip(); }

#include "engine/libs/gs/cglight.h"
namespace NRadEngine {
float ComputeCameraDistanceFade(const C3Vector &, const C3Vector &, const C3Vector &, const SGLightParams::SFadeParams &);
inline float CGLightInstance::CalcCameraDistanceFade(const C3Vector &campos) const {
    return ComputeCameraDistanceFade(campos, camfadeposa, camfadeposb, Light().FadeParams());
}
}

namespace NRadEngine {
inline void CGLightInstance::StartFade(unsigned int fadein, float fadetime)
{
    RAD_ASSERT(time != 0.0f);
    RAD_ASSERT(time > 0.0f);
    if (fadein) {
        if (flags.False(0x100))
            fadevalue = 0.0f;
        fadespeed = 1.0f / fadetime;
    } else {
        if (flags.False(0x100))
            fadevalue = 1.0f;
        fadespeed = -1.0f / fadetime;
    }
    flags.Set(0x100);
}
}

inline float NRadEngine::CGLightInstance::ShadowFarClip() const { return light->FarPlane(); }

inline void NRadEngine::CGLightInstance::ApplyIntensityMultiplier(float mult) { intensitymultiplier *= mult; }
namespace NRadEngine { inline unsigned int CGLightInstance::DirLightIndex() const { return dirlightidx; } }

namespace NRadEngine {
inline void CGLightInstance::SetDirLightIndex(unsigned int idx) { dirlightidx = idx; }
}

inline const ::NRadEngine::CCone & NRadEngine::CGLightInstance::BoundingConeWS() const { return conews; }
inline const ::NRadEngine::CSphere & NRadEngine::CGLightInstance::BoundingSphereWS() const { return boundingspherews; }
inline unsigned int NRadEngine::CGLightInstance::CurrentlyEnabled() const { return flags.True(4); }
inline unsigned int NRadEngine::CGLightInstance::EnableShadowThrottling() const { return flags.True(128); }
inline const ::NRadEngine::C3Vector & NRadEngine::CGLightInstance::OriginalDirection() const { return originaldir; }
inline const ::NRadEngine::CGScene * NRadEngine::CGLightInstance::ParentScene() const { return parentscene; }
inline void NRadEngine::CGLightInstance::SetNeedsShadowDraw() { flags.SetTo(2, 1); }
inline void NRadEngine::CGLightInstance::SetParentScene(const ::NRadEngine::CGScene *a0) { parentscene = a0; }
inline void NRadEngine::CGLightInstance::SetShadowMapIndex(unsigned int a0) { shadowmapidx = a0; }
inline void NRadEngine::CGLightInstance::SetUseVisibility(unsigned int a0) { flags.SetTo(64, a0); }
inline unsigned int NRadEngine::CGLightInstance::ShadowMapIndex() const { return shadowmapidx; }
inline float NRadEngine::CGLightInstance::ShadowResolution() const { return shadowresolution; }
inline float NRadEngine::CGLightInstance::ShadowStrength() const { return shadowstrength; }
inline const ::NRadEngine::C44Matrix & NRadEngine::CGLightInstance::ShadowViewProj() const { return shadowvp; }
inline const ::NRadEngine::CTransfQS & NRadEngine::CGLightInstance::Transform() const { return lighttransf; }
inline unsigned int NRadEngine::CGLightInstance::UseVisibility() const { return flags.True(64); }
