#pragma once
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/csignaltransform.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { enum ELightAttenuation : int; }
namespace NRadEngine { enum ELightType : int; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { struct SGLightParams; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
struct SGLightParams {
    struct SLightShaftProps;
    struct SFadeParams;
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CFlagsT<unsigned int,1> options;
    unsigned int lighttype;
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3Vector primarycolor;
    ::NRadEngine::C3Vector secondarycolor;
    ::NRadEngine::C4Vector attenuation;
    ::NRadEngine::CQuaternion orientation;
    float fovy;
    float nearp;
    float farp;
    float filtersize;
    ::NRadEngine::C3Vector direction;
    ::NRadEngine::C2Vector penumbra;
    float falloff;
    float attenmethod;
    float bias;
    float shadowfadestart;
    float shadowfadeend;
    float shadowthrottledist;
    struct SFadeParams {
    public:
        float proximityend;
        float proximitystart;
        float proximityintensity;
        float distantstart;
        float distantend;
        float distantintensity;
        unsigned int fadetype;
        ::NRadEngine::SPad<4> _pad;
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::SGLightParams::SFadeParams fadeparams;
    float shadowresolution;
    float shadowoffsetscale;
    float lightoffsetstart;
    float lightoffsetdist;
    struct SLightShaftProps {
    public:
        float intensity;
        float startoffset;
        float fadeinlen;
        float offset;
        int slices;
        unsigned int padding;
        ::NRadEngine::CSymbol64 goboassetid;
        SLightShaftProps();
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::SGLightParams::SLightShaftProps lightshaft;
    float airlightminradius;
    unsigned int lightmask;
    unsigned int visindex;
    unsigned int qualitylevel;
    ::NRadEngine::CSymbol64 quantizer;
    ::NRadEngine::CSignalTransform s;
    ::NRadEngine::C2Vector shadowangularfade;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::SSceneSetMask scenemask;
    unsigned int shadowqualitylevel;
    ::NRadEngine::SPad<4> padding;
    unsigned int cachedjointidx;
    unsigned int jointoffsetidx;
    SGLightParams();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGLightParams) == 352, "sizeof NRadEngine::SGLightParams");
static_assert(offsetof(::NRadEngine::SGLightParams, options) == 0, "offsetof NRadEngine::SGLightParams::options");
static_assert(offsetof(::NRadEngine::SGLightParams, lighttype) == 4, "offsetof NRadEngine::SGLightParams::lighttype");
static_assert(offsetof(::NRadEngine::SGLightParams, pos) == 8, "offsetof NRadEngine::SGLightParams::pos");
static_assert(offsetof(::NRadEngine::SGLightParams, primarycolor) == 20, "offsetof NRadEngine::SGLightParams::primarycolor");
static_assert(offsetof(::NRadEngine::SGLightParams, secondarycolor) == 32, "offsetof NRadEngine::SGLightParams::secondarycolor");
static_assert(offsetof(::NRadEngine::SGLightParams, attenuation) == 44, "offsetof NRadEngine::SGLightParams::attenuation");
static_assert(offsetof(::NRadEngine::SGLightParams, orientation) == 60, "offsetof NRadEngine::SGLightParams::orientation");
static_assert(offsetof(::NRadEngine::SGLightParams, fovy) == 76, "offsetof NRadEngine::SGLightParams::fovy");
static_assert(offsetof(::NRadEngine::SGLightParams, nearp) == 80, "offsetof NRadEngine::SGLightParams::nearp");
static_assert(offsetof(::NRadEngine::SGLightParams, farp) == 84, "offsetof NRadEngine::SGLightParams::farp");
static_assert(offsetof(::NRadEngine::SGLightParams, filtersize) == 88, "offsetof NRadEngine::SGLightParams::filtersize");
static_assert(offsetof(::NRadEngine::SGLightParams, direction) == 92, "offsetof NRadEngine::SGLightParams::direction");
static_assert(offsetof(::NRadEngine::SGLightParams, penumbra) == 104, "offsetof NRadEngine::SGLightParams::penumbra");
static_assert(offsetof(::NRadEngine::SGLightParams, falloff) == 112, "offsetof NRadEngine::SGLightParams::falloff");
static_assert(offsetof(::NRadEngine::SGLightParams, attenmethod) == 116, "offsetof NRadEngine::SGLightParams::attenmethod");
static_assert(offsetof(::NRadEngine::SGLightParams, bias) == 120, "offsetof NRadEngine::SGLightParams::bias");
static_assert(offsetof(::NRadEngine::SGLightParams, shadowfadestart) == 124, "offsetof NRadEngine::SGLightParams::shadowfadestart");
static_assert(offsetof(::NRadEngine::SGLightParams, shadowfadeend) == 128, "offsetof NRadEngine::SGLightParams::shadowfadeend");
static_assert(offsetof(::NRadEngine::SGLightParams, shadowthrottledist) == 132, "offsetof NRadEngine::SGLightParams::shadowthrottledist");
static_assert(offsetof(::NRadEngine::SGLightParams, fadeparams) == 136, "offsetof NRadEngine::SGLightParams::fadeparams");
static_assert(offsetof(::NRadEngine::SGLightParams, shadowresolution) == 168, "offsetof NRadEngine::SGLightParams::shadowresolution");
static_assert(offsetof(::NRadEngine::SGLightParams, shadowoffsetscale) == 172, "offsetof NRadEngine::SGLightParams::shadowoffsetscale");
static_assert(offsetof(::NRadEngine::SGLightParams, lightoffsetstart) == 176, "offsetof NRadEngine::SGLightParams::lightoffsetstart");
static_assert(offsetof(::NRadEngine::SGLightParams, lightoffsetdist) == 180, "offsetof NRadEngine::SGLightParams::lightoffsetdist");
static_assert(offsetof(::NRadEngine::SGLightParams, lightshaft) == 184, "offsetof NRadEngine::SGLightParams::lightshaft");
static_assert(offsetof(::NRadEngine::SGLightParams, airlightminradius) == 216, "offsetof NRadEngine::SGLightParams::airlightminradius");
static_assert(offsetof(::NRadEngine::SGLightParams, lightmask) == 220, "offsetof NRadEngine::SGLightParams::lightmask");
static_assert(offsetof(::NRadEngine::SGLightParams, visindex) == 224, "offsetof NRadEngine::SGLightParams::visindex");
static_assert(offsetof(::NRadEngine::SGLightParams, qualitylevel) == 228, "offsetof NRadEngine::SGLightParams::qualitylevel");
static_assert(offsetof(::NRadEngine::SGLightParams, quantizer) == 232, "offsetof NRadEngine::SGLightParams::quantizer");
static_assert(offsetof(::NRadEngine::SGLightParams, s) == 240, "offsetof NRadEngine::SGLightParams::s");
static_assert(offsetof(::NRadEngine::SGLightParams, shadowangularfade) == 280, "offsetof NRadEngine::SGLightParams::shadowangularfade");
static_assert(offsetof(::NRadEngine::SGLightParams, name) == 288, "offsetof NRadEngine::SGLightParams::name");
static_assert(offsetof(::NRadEngine::SGLightParams, scenemask) == 296, "offsetof NRadEngine::SGLightParams::scenemask");
static_assert(offsetof(::NRadEngine::SGLightParams, shadowqualitylevel) == 336, "offsetof NRadEngine::SGLightParams::shadowqualitylevel");
static_assert(offsetof(::NRadEngine::SGLightParams, padding) == 340, "offsetof NRadEngine::SGLightParams::padding");
static_assert(offsetof(::NRadEngine::SGLightParams, cachedjointidx) == 344, "offsetof NRadEngine::SGLightParams::cachedjointidx");
static_assert(offsetof(::NRadEngine::SGLightParams, jointoffsetidx) == 348, "offsetof NRadEngine::SGLightParams::jointoffsetidx");
static_assert(sizeof(::NRadEngine::SGLightParams::SLightShaftProps) == 32, "sizeof NRadEngine::SGLightParams::SLightShaftProps");
static_assert(offsetof(::NRadEngine::SGLightParams::SLightShaftProps, intensity) == 0, "offsetof NRadEngine::SGLightParams::SLightShaftProps::intensity");
static_assert(offsetof(::NRadEngine::SGLightParams::SLightShaftProps, startoffset) == 4, "offsetof NRadEngine::SGLightParams::SLightShaftProps::startoffset");
static_assert(offsetof(::NRadEngine::SGLightParams::SLightShaftProps, fadeinlen) == 8, "offsetof NRadEngine::SGLightParams::SLightShaftProps::fadeinlen");
static_assert(offsetof(::NRadEngine::SGLightParams::SLightShaftProps, offset) == 12, "offsetof NRadEngine::SGLightParams::SLightShaftProps::offset");
static_assert(offsetof(::NRadEngine::SGLightParams::SLightShaftProps, slices) == 16, "offsetof NRadEngine::SGLightParams::SLightShaftProps::slices");
static_assert(offsetof(::NRadEngine::SGLightParams::SLightShaftProps, padding) == 20, "offsetof NRadEngine::SGLightParams::SLightShaftProps::padding");
static_assert(offsetof(::NRadEngine::SGLightParams::SLightShaftProps, goboassetid) == 24, "offsetof NRadEngine::SGLightParams::SLightShaftProps::goboassetid");
static_assert(sizeof(::NRadEngine::SGLightParams::SFadeParams) == 32, "sizeof NRadEngine::SGLightParams::SFadeParams");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, proximityend) == 0, "offsetof NRadEngine::SGLightParams::SFadeParams::proximityend");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, proximitystart) == 4, "offsetof NRadEngine::SGLightParams::SFadeParams::proximitystart");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, proximityintensity) == 8, "offsetof NRadEngine::SGLightParams::SFadeParams::proximityintensity");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, distantstart) == 12, "offsetof NRadEngine::SGLightParams::SFadeParams::distantstart");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, distantend) == 16, "offsetof NRadEngine::SGLightParams::SFadeParams::distantend");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, distantintensity) == 20, "offsetof NRadEngine::SGLightParams::SFadeParams::distantintensity");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, fadetype) == 24, "offsetof NRadEngine::SGLightParams::SFadeParams::fadetype");
static_assert(offsetof(::NRadEngine::SGLightParams::SFadeParams, _pad) == 28, "offsetof NRadEngine::SGLightParams::SFadeParams::_pad");
namespace NRadEngine {
class CGLight {
public:
    ::NRadEngine::SGLightParams params;
    unsigned int lshaftinitialized;
    unsigned int lightshaftrefs;
    CGLight();
    void Reset();
    void SetupPointLight(const ::NRadEngine::C3Vector &, float, ::NRadEngine::ELightAttenuation);
    void SetType(::NRadEngine::ELightType);
    void SetPosition(const ::NRadEngine::C3Vector &);
    void SetPrimaryColor(const ::NRadEngine::C3Vector &);
    void SetSecondaryColor(const ::NRadEngine::C3Vector &);
    void SetAttenuation(float, float, float, float);
    void SetShadowCaster(unsigned int);
    void SetBias(float);
    void SetCastLevelShadows(unsigned int);
    void SetCastAllLevelShadows(unsigned int);
    void SetCastActorShadows(unsigned int);
    void SetCastOpaqueShadows(unsigned int);
    void SetCastAlphaTestShadows(unsigned int);
    void SetCastTransparentShadows(unsigned int);
    void SetLightMask(unsigned int);
    void SetAirLightMinRadius(float);
    void SetLightShaftInitialized(unsigned int);
    void SetOrientation(const ::NRadEngine::CQuaternion &);
    void SetFoVY(float);
    void SetNearPlane(float);
    void SetFarPlane(float);
    void SetLightDirection(const ::NRadEngine::C3Vector &);
    void SetLightPenumbra(float, float);
    void SetFalloff(float);
    void SetLightParams(const ::NRadEngine::SGLightParams &);
    void SetEnabled(unsigned int);
    void EnableDiffuse(unsigned int);
    void EnableSpecular(unsigned int);
    void SetLightAttenuation(::NRadEngine::ELightAttenuation);
    void SetShadowFadeDistance(float, float);
    void SetShadowResolution(float);
    void SetShadowOffsetScale(float);
    void SetShadowFilterSize(float);
    void SetLightOffsetStart(float);
    void SetLightOffsetFadeDist(float);
    void SetShadowAngularFade(float, float);
    void SetTransparentLight(unsigned int);
    void SetOpaqueLight(unsigned int);
    void SetParticleLight(unsigned int);
    void SetName(::NRadEngine::CSymbol64);
    void SetPrimaryDirLight(unsigned int);
    void SetQualityLevel(unsigned int);
    void SetShadowQualityLevel(unsigned int);
    const ::NRadEngine::SGLightParams & LightParams() const;
    ::NRadEngine::SGLightParams & LightParams();
    ::NRadEngine::CSphere BoundingSphere() const;
    unsigned int DiffuseEnabled() const;
    unsigned int SpecularEnabled() const;
    ::NRadEngine::ELightType Type() const;
    ::NRadEngine::C3Vector Position() const;
    ::NRadEngine::C3Vector PrimaryColor() const;
    ::NRadEngine::C3Vector SecondaryColor() const;
    float InnerRadius() const;
    float CenterRadius() const;
    float OuterRadius() const;
    float MaxFadeDistance() const;
    const ::NRadEngine::C4Vector & Attenuation() const;
    unsigned int ShadowCaster() const;
    unsigned int BakedShadows() const;
    float Bias() const;
    unsigned int CastLevelShadows() const;
    unsigned int CastAllLevelShadows() const;
    unsigned int CastActorShadows() const;
    unsigned int CastOpaqueShadows() const;
    unsigned int CastAlphaTestShadows() const;
    unsigned int CastTransparentShadows() const;
    unsigned int ShadowDrawMask() const;
    unsigned int LightMask() const;
    float AirLightMinRadius() const;
    unsigned int UseLightShaft() const;
    unsigned int UseLightShaftShadows() const;
    unsigned int UseFog() const;
    unsigned int UseNonUniformFog() const;
    unsigned int UseInVolumetricSim() const;
    void EnableLightShaft(unsigned int);
    void EnableFog(unsigned int);
    void EnableNonUniformFog(unsigned int);
    unsigned int LightShaftInitialized() const;
    ::NRadEngine::CQuaternion Orientation() const;
    float FoVY() const;
    float NearPlane() const;
    float FarPlane() const;
    unsigned int Enabled() const;
    ::NRadEngine::C3Vector Direction() const;
    float InnerPenumbra() const;
    float OuterPenumbra() const;
    float Falloff() const;
    ::NRadEngine::ELightAttenuation AttenuationMethod() const;
    static ::NRadEngine::ELightAttenuation DetermineAttenuationMethod(float);
    unsigned int CameraIntersectsLight(const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &, float) const;
    unsigned int CameraInLight(const ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector *);
    float ShadowFadeStart() const;
    float ShadowFadeEnd() const;
    float ShadowThrottleDistance() const;
    float ShadowResolution() const;
    float ShadowOffsetScale() const;
    float ShadowFilterSize() const;
    float ShadowNearClip() const;
    const ::NRadEngine::SGLightParams::SFadeParams & FadeParams() const;
    float LightOffsetStart() const;
    float LightOffsetFadeDist() const;
    ::NRadEngine::C2Vector ShadowAngularFade() const;
    float DefaultAttenuationDist() const;
    unsigned int TransparentLight() const;
    unsigned int OpaqueLight() const;
    unsigned int ParticleLight() const;
    unsigned int ParticleOnly() const;
    unsigned int PrimaryDirLight() const;
    ::NRadEngine::CSymbol64 Name() const;
    unsigned int QualityLevel() const;
    unsigned int ShadowQualityLevel() const;
};
}
static_assert(sizeof(::NRadEngine::CGLight) == 360, "sizeof NRadEngine::CGLight");
static_assert(offsetof(::NRadEngine::CGLight, params) == 0, "offsetof NRadEngine::CGLight::params");
static_assert(offsetof(::NRadEngine::CGLight, lshaftinitialized) == 352, "offsetof NRadEngine::CGLight::lshaftinitialized");
static_assert(offsetof(::NRadEngine::CGLight, lightshaftrefs) == 356, "offsetof NRadEngine::CGLight::lightshaftrefs");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
inline float CGLight::OuterPenumbra() const { return params.penumbra.y; }
inline const SGLightParams::SFadeParams &CGLight::FadeParams() const { return params.fadeparams; }
}
namespace NRadEngine {
inline void CGLight::SetPrimaryColor(const C3Vector &color) { params.primarycolor = color; }
}

namespace NRadEngine {
inline void CGLight::SetEnabled(unsigned int enable) {
    params.options.SetTo(0x100, enable);
}
}
namespace NRadEngine {
inline unsigned int CGLight::Enabled() const {
    return params.options.True(0x100);
}
}

namespace NRadEngine {
inline void CGLight::EnableLightShaft(unsigned int enable) {
    RAD_ASSERT(enable || lightshaftrefs > 0);
    enable ? ++lightshaftrefs : --lightshaftrefs;
    params.options.SetTo(0x200, lightshaftrefs > 0);
}
}
namespace NRadEngine {
inline unsigned int CGLight::LightShaftInitialized() const {
    return lshaftinitialized;
}
}

namespace NRadEngine {
inline ELightType CGLight::Type() const { return (ELightType)params.lighttype; }
inline unsigned int CGLight::TransparentLight() const { return params.options.True(0x20); }
inline unsigned int CGLight::OpaqueLight() const { return params.options.True(0x40); }
inline unsigned int CGLight::ParticleLight() const { return params.options.True(0x80); }
inline unsigned int CGLight::ParticleOnly() const { return params.options.True(0x80) && params.options.False(0x40) && params.options.False(0x20); }
}

namespace NRadEngine {
inline SGLightParams &CGLight::LightParams() { return params; }
inline const SGLightParams &CGLight::LightParams() const { return params; }
inline unsigned int CGLight::UseLightShaft() const { return params.options.True(0x200); }
inline void CGLight::SetLightParams(const SGLightParams &lparams) { params = lparams; lightshaftrefs = UseLightShaft() ? 1 : 0; }
}

inline ::NRadEngine::C3Vector NRadEngine::CGLight::Direction() const { return params.direction; }

inline float NRadEngine::CGLight::ShadowFilterSize() const { return params.filtersize; }

inline ::NRadEngine::C3Vector NRadEngine::CGLight::PrimaryColor() const { return params.primarycolor; }

inline unsigned int NRadEngine::CGLight::CastAllLevelShadows() const { return params.options.True(0x1000000); }

inline unsigned int NRadEngine::CGLight::ShadowDrawMask() const {
    unsigned int mask = 0;
    mask |= params.options.True(0x8000) ? 1 : 0;
    mask |= params.options.True(0x10000) ? 2 : 0;
    mask |= params.options.True(0x20000) ? 4 : 0;
    return mask;
}

namespace NRadEngine {
inline float CGLight::NearPlane() const { return params.nearp; }
inline float CGLight::LightOffsetStart() const { return params.lightoffsetstart; }
inline float CGLight::ShadowNearClip() const { return NearPlane() + LightOffsetStart(); }
}

inline unsigned int NRadEngine::CGLight::CastLevelShadows() const { return params.options.True(8); }
inline unsigned int NRadEngine::CGLight::CastActorShadows() const { return params.options.True(16); }

inline NRadEngine::CSymbol64 NRadEngine::CGLight::Name() const { return params.name; }

inline unsigned int NRadEngine::CGLight::PrimaryDirLight() const { return params.options.True(0x100000); }

inline float NRadEngine::CGLight::FarPlane() const { return params.farp; }

#include "gs/lighttypes.h"
namespace NRadEngine {
inline unsigned int CGLight::DiffuseEnabled() const { return params.options.True(1); }
inline unsigned int CGLight::SpecularEnabled() const { return params.options.True(2); }
inline C3Vector CGLight::Position() const { return params.pos; }
inline float CGLight::OuterRadius() const { return params.attenuation.z; }
inline const C4Vector &CGLight::Attenuation() const { return params.attenuation; }
inline unsigned int CGLight::ShadowCaster() const { return params.options.True(4); }
inline unsigned int CGLight::BakedShadows() const { return params.options.True(0x400000); }
inline unsigned int CGLight::UseLightShaftShadows() const { return params.options.True(0x400); }
inline unsigned int CGLight::UseFog() const { return params.options.True(0x800); }
inline unsigned int CGLight::UseNonUniformFog() const { return params.options.True(0x4000); }
inline CQuaternion CGLight::Orientation() const { return params.orientation; }
inline float CGLight::FoVY() const { return params.fovy; }
inline float CGLight::ShadowFadeStart() const { return params.shadowfadestart; }
inline float CGLight::ShadowFadeEnd() const { return params.shadowfadeend; }
inline float CGLight::ShadowThrottleDistance() const { return params.shadowthrottledist; }
inline float CGLight::ShadowResolution() const { return params.shadowresolution; }
inline unsigned int CGLight::ShadowQualityLevel() const { return params.shadowqualitylevel; }
inline void CGLight::SetLightShaftInitialized(unsigned int initialized) { lshaftinitialized = initialized; }
inline float CGLight::InnerPenumbra() const { return params.penumbra.x; }
inline float CGLight::Falloff() const { return params.falloff; }
inline float CGLight::LightOffsetFadeDist() const { return params.lightoffsetdist; }
inline ELightAttenuation CGLight::DetermineAttenuationMethod(float method) {
    if (method < 1.0f)
        return eNoLightAttenuation;
    else if (method < 2.0f)
        return eLinearLightAttenuation;
    else if (method < 3.0f)
        return eQuadraticLightAttenuation;
    else if (method < 4.0f)
        return eCubicLightAttenuation;
    return eNoLightAttenuation;
}
inline ELightAttenuation CGLight::AttenuationMethod() const { return DetermineAttenuationMethod(params.attenmethod); }
}

namespace NRadEngine { inline float CGLight::AirLightMinRadius() const { return params.airlightminradius; } }

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cquaternion.h"
namespace NRadEngine {
inline void CGLight::SetType(ELightType type) { params.lighttype = type; }
inline void CGLight::SetPosition(const C3Vector &pos) { params.pos = pos; }
inline void CGLight::SetSecondaryColor(const C3Vector &color) { params.secondarycolor = color; }
inline void CGLight::SetAttenuation(float inner, float center, float outer, float maxfade) { params.attenuation = C4Vector(inner, center, outer, maxfade); }
inline void CGLight::SetShadowFilterSize(float size) { params.filtersize = size; }
inline void CGLight::SetShadowCaster(unsigned int enable) { params.options.SetTo(4, enable); }
inline void CGLight::SetBias(float bias) { params.bias = bias; }
inline void CGLight::SetFalloff(float falloff) { params.falloff = CMath::Clamp(falloff, 0.0f, 255.0f); }
inline void CGLight::SetOrientation(const CQuaternion &q) { params.orientation = q; }
inline void CGLight::SetFoVY(float fovy) { params.fovy = fovy; }
inline void CGLight::SetNearPlane(float nearp) { params.nearp = nearp; }
inline void CGLight::SetFarPlane(float farp) { params.farp = farp; }
inline void CGLight::SetLightDirection(const C3Vector &dir) { params.direction = dir; }
inline void CGLight::SetLightPenumbra(float inner, float outer) { params.penumbra = C2Vector(inner, outer); }
inline void CGLight::EnableDiffuse(unsigned int enable) { params.options.SetTo(1, enable); }
inline void CGLight::EnableSpecular(unsigned int enable) { params.options.SetTo(2, enable); }
inline void CGLight::SetCastLevelShadows(unsigned int enable) { params.options.SetTo(8, enable); }
inline void CGLight::SetCastActorShadows(unsigned int enable) { params.options.SetTo(16, enable); }
inline void CGLight::SetLightMask(unsigned int mask) { params.lightmask = mask; }
inline void CGLight::SetAirLightMinRadius(float radius) { params.airlightminradius = radius; }
inline void CGLight::SetLightAttenuation(ELightAttenuation atten) {
    switch ((int)atten) {
        case 0: params.attenmethod = 0.0f; break;
        case 1: params.attenmethod = 1.0f; break;
        case 2: params.attenmethod = 2.0f; break;
        case 3: params.attenmethod = 3.0f; break;
    }
}
inline void CGLight::SetShadowFadeDistance(float start, float end) { RAD_ASSERT(end > start); params.shadowfadestart = start; params.shadowfadeend = end; }
inline void CGLight::SetShadowResolution(float res) { RAD_ASSERT(res >= 0.0f && res <= 1.0f); params.shadowresolution = res; }
inline void CGLight::SetShadowOffsetScale(float scale) { params.shadowoffsetscale = scale; }
inline void CGLight::SetLightOffsetStart(float start) { params.lightoffsetstart = start; }
inline void CGLight::SetLightOffsetFadeDist(float dist) { params.lightoffsetdist = dist; }
inline void CGLight::SetShadowAngularFade(float start, float end) { params.shadowangularfade.x = start; params.shadowangularfade.y = end; }
inline void CGLight::SetOpaqueLight(unsigned int enable) { params.options.SetTo(0x40, enable); }
inline void CGLight::SetTransparentLight(unsigned int enable) { params.options.SetTo(0x20, enable); }
inline void CGLight::SetQualityLevel(unsigned int level) { params.qualitylevel = level; }
inline void CGLight::SetShadowQualityLevel(unsigned int level) { params.shadowqualitylevel = level; }
}

namespace NRadEngine {
inline SGLightParams::SGLightParams()
    : pos(0.0f), primarycolor(0.0f), secondarycolor(0.0f), attenuation(0.0f), direction(0.0f), penumbra(0.0f), shadowangularfade(0.0f), padding(0)
{
    options = CFlagsT<unsigned int, 1>(0xfb);
    lighttype = 0;
    pos = C3Vector::zero;
    primarycolor = C3Vector::one;
    secondarycolor = C3Vector::one;
    attenuation = C4Vector::one;
    fovy = 1.57079637f;
    nearp = 1.0f;
    farp = 40.0f;
    filtersize = 7.0f;
    direction = C3Vector::unitz;
    penumbra = C2Vector(0.300000012f, 0.5f);
    falloff = 0.0f;
    attenmethod = 1.0f;
    bias = 0.00400000019f;
    shadowfadestart = 10000.0f;
    shadowfadeend = 10001.0f;
    shadowthrottledist = 5.0f;
    fadeparams.proximityend = 0.0f;
    fadeparams.proximitystart = 0.0f;
    fadeparams.proximityintensity = 0.0f;
    fadeparams.distantstart = 1000.0f;
    fadeparams.distantend = 1000.0f;
    fadeparams.distantintensity = 0.0f;
    fadeparams.fadetype = 0;
    fadeparams._pad = SPad<4>(0);
    shadowresolution = 0.5f;
    lightmask = 0xffff;
    shadowoffsetscale = 100.0f;
    visindex = 0xffffffff;
    lightoffsetstart = 0.0f;
    lightoffsetdist = 0.0f;
    shadowangularfade = C2Vector(1.0f, 1.0f);
    airlightminradius = 0.0f;
    cachedjointidx = 0xffffffff;
    jointoffsetidx = 0xffffffff;
    qualitylevel = 7;
    shadowqualitylevel = 7;
}
}

namespace NRadEngine {
inline CGLight::CGLight() : params(), lshaftinitialized(0), lightshaftrefs(0) { Reset(); }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGLightParams::SLightShaftProps::SLightShaftProps() : intensity(1.0f), startoffset(1.0f), fadeinlen(0.5f), offset(0.0f), slices(17), padding(0), goboassetid(::NRadEngine::CSymbol64((__int64)-1)) {}

#include "engine/libs/io/serialize.h"
namespace NRadEngine {
inline int SGLightParams::SFadeParams::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, proximityend, RAD_SYM("proximityend")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, proximitystart, RAD_SYM("proximitystart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, proximityintensity, RAD_SYM("proximityintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, distantend, RAD_SYM("distantend")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, distantstart, RAD_SYM("distantstart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, distantintensity, RAD_SYM("distantintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, fadetype, RAD_SYM("fadetype")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, _pad, "_pad", __FILE__, __LINE__));
    return 0;
}

inline int SGLightParams::SLightShaftProps::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, intensity, RAD_SYM("intensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, startoffset, RAD_SYM("startoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, fadeinlen, RAD_SYM("fadeinlen")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, offset, RAD_SYM("offset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, slices, RAD_SYM("slices")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, padding, "padding", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, goboassetid, RAD_SYM("goboassetid")));
    return 0;
}

inline int SGLightParams::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, options, RAD_SYM("options")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lighttype, RAD_SYM("lighttype")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, pos, RAD_SYM("pos")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, primarycolor, RAD_SYM("primarycolor")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, secondarycolor, RAD_SYM("secondarycolor")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, attenuation, RAD_SYM("attenuation")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, orientation, RAD_SYM("orientation")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, fovy, RAD_SYM("fovy")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, nearp, RAD_SYM("nearp")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, farp, RAD_SYM("farp")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, filtersize, RAD_SYM("filtersize")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, direction, RAD_SYM("direction")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, penumbra, RAD_SYM("penumbra")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, falloff, RAD_SYM("falloff")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, attenmethod, RAD_SYM("attenmethod")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bias, RAD_SYM("bias")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowfadestart, RAD_SYM("shadowfadestart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowfadeend, RAD_SYM("shadowfadeend")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowthrottledist, RAD_SYM("shadowthrottledist")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, fadeparams, RAD_SYM("fadeparams")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowresolution, RAD_SYM("shadowresolution")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowoffsetscale, RAD_SYM("shadowoffsetscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightoffsetstart, RAD_SYM("lightoffsetstart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightoffsetdist, RAD_SYM("lightoffsetdist")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightshaft, RAD_SYM("lightshaft")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, airlightminradius, RAD_SYM("airlightminradius")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, lightmask, RAD_SYM("lightmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, visindex, RAD_SYM("visindex")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, qualitylevel, RAD_SYM("qualitylevel")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, quantizer, RAD_SYM("quantizer")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, s, RAD_SYM("s")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowangularfade, RAD_SYM("shadowangularfade")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, scenemask, RAD_SYM("scenemask")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, cachedjointidx, RAD_SYM("cachedjointidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, jointoffsetidx, RAD_SYM("jointoffsetidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, shadowqualitylevel, RAD_SYM("shadowqualitylevel")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, padding, "padding", __FILE__, __LINE__));
    return 0;
}
}
