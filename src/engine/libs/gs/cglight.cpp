#include "gs/cglight.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "numerics/csphere.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/intersections.h"
#include "engine/libs/gs/lighttypes.h"

namespace NRadEngine {
void CGLight::Reset()
{
    params.options = CFlagsT<unsigned int, 1>(0);
    SetType((ELightType)0);
    SetPosition(C3Vector(0.0f, 0.0f, 0.0f));
    SetPrimaryColor(C3Vector(1.0f, 1.0f, 1.0f));
    SetSecondaryColor(C3Vector(0.5f, 0.5f, 0.5f));
    SetAttenuation(1.0f, 5.0f, 20.0f, 20.0f);
    SetShadowFilterSize(7.0f);
    SetShadowCaster(0);
    SetBias(0.004f);
    SetFalloff(0.0f);
    SetEnabled(1);
    CQuaternion q;
    q.FromAngleAxis(0.0f, -C3Vector::unitz);
    SetOrientation(q);
    SetFoVY(1.57079637f);
    SetNearPlane(1.0f);
    SetFarPlane(21.0f);
    SetLightDirection(C3Vector::unitz);
    SetLightPenumbra(0.0f, -1.0f);
    EnableDiffuse(1);
    EnableSpecular(1);
    SetShadowCaster(0);
    SetCastLevelShadows(1);
    SetCastActorShadows(1);
    SetLightMask(0xffff);
    SetAirLightMinRadius(0.0f);
    SetLightAttenuation((ELightAttenuation)1);
    SetShadowFadeDistance(10000.0f, 10001.0f);
    SetShadowResolution(0.5f);
    SetShadowOffsetScale(100.0f);
    SetLightOffsetStart(0.0f);
    SetLightOffsetFadeDist(0.0f);
    SetShadowAngularFade(1.0f, 1.0f);
    SetOpaqueLight(1);
    SetTransparentLight(0);
    SetQualityLevel(7);
    SetShadowQualityLevel(7);
}
}

namespace NRadEngine {
void CGLight::SetupPointLight(const C3Vector &color, float intensity, ELightAttenuation atten) {
    SetType((ELightType)0);
    RAD_ASSERT(0.0f <= color.x && color.x <= 1.0f);
    RAD_ASSERT(0.0f <= color.y && color.z <= 1.0f);
    RAD_ASSERT(0.0f <= color.z && color.z <= 1.0f);
    params.primarycolor = color * intensity;
    intensity = CMath::Min(params.primarycolor.Mag(), 1.0f);
    switch ((int)atten) {
    case 0:
        params.attenmethod = 0.0f;
        params.attenuation.z = 150.0f;
        params.attenuation.w = 150.0f;
        break;
    case 1:
        params.attenmethod = 1.0f;
        params.attenuation.z = 100.0f * intensity;
        params.attenuation.w = 100.0f * intensity;
        break;
    case 2:
        params.attenmethod = 2.0f;
        params.attenuation.z = 10.0f * intensity;
        params.attenuation.w = 10.0f * intensity;
        break;
    case 3:
        params.attenmethod = 3.0f;
        params.attenuation.z = 4.65f * intensity;
        params.attenuation.w = 4.65f * intensity;
        break;
    }
}

float CGLight::DefaultAttenuationDist() const { return params.attenuation.z; }
}

namespace NRadEngine {
unsigned int CGLight::CameraIntersectsLight(const C44Matrix &invproj, const C3Vector &campos, float scale) const {
    ELightType type = Type();
    C4Vector clip(1.0f, -1.0f, 0.0f, 1.0f);
    C4Vector p = clip * invproj;
    C4Vector corner = p / p.w;
    corner.w = 0.0f;
    CSphere camsphere(C3Vector::zero, 0.0f);
    camsphere.c = campos;
    camsphere.r = corner.To3D().Mag();
    if (type == eSpotLight) {
        float sinhalfangle = CMath::Sin(CMath::ArcCos(OuterPenumbra()));
        const C3Vector &pos = Position();
        return IntersectsSphereCone(pos, pos + Direction() * FarPlane() * scale, OuterPenumbra(), sinhalfangle, camsphere);
    } else if (type == ePointLight) {
        CSphere lightsphere = BoundingSphere();
        lightsphere.r *= scale;
        return IntersectsSphereSphere(camsphere, lightsphere);
    } else if (type == eDirectionalLight) {
        return 1;
    } else {
        do { } while (0);
    }
    return 0;
}
}

namespace NRadEngine {
NRadEngine::CSphere NRadEngine::CGLight::BoundingSphere() const
{
    if (params.lighttype == 2)
        return NRadEngine::CSphere(params.pos, 3.402823466e+38f);

    if (params.lighttype == 1) {
        NRadEngine::C3Vector p = params.pos;
        NRadEngine::C3Vector d = params.direction;
        float sradius = params.attenuation.z * 0.5f;
        NRadEngine::CSphere boundingsphere;
        boundingsphere.c = p + d * sradius;
        float penumbra = params.penumbra.y;
        float coneradius = NRadEngine::CMath::Tan(NRadEngine::CMath::ArcCos(penumbra)) * params.attenuation.z;
        boundingsphere.r = NRadEngine::CMath::Sqrt(sradius * sradius + coneradius * coneradius);
        return boundingsphere;
    }

    return NRadEngine::CSphere(params.pos, params.attenuation.z);
}
}

namespace NRadEngine {
static float ComputeDistanceFade(float dist, float proximityend, float proximitystart, float proximityintensity, float distantstart, float distantend, float distantintensity)
{
    float proxscale = CMath::FuzzyCmpEQ(proximitystart, proximityend, 4.76837158e-07f) ? 100000.0f : 1.0f / (proximitystart - proximityend);
    float distscale = CMath::FuzzyCmpEQ(distantstart, distantend, 4.76837158e-07f) ? -100000.0f : 1.0f / (distantstart - distantend);
    float proxoffset = -proximityend * proxscale;
    float distoffset = -distantend * distscale;
    float proxfade = CMath::Saturate(dist * proxscale + proxoffset);
    float distfade = CMath::Saturate(dist * distscale + distoffset);
    proxfade = CMath::Lerp(proxfade, proximityintensity, 1.0f);
    distfade = CMath::Lerp(distfade, distantintensity, 1.0f);
    return CMath::Min(proxfade, distfade);
}
}

namespace NRadEngine {
float ComputeCameraDistanceFade(const C3Vector &campos, const C3Vector &lightposa, const C3Vector &lightposb, const SGLightParams::SFadeParams &fadeparams)
{
    C3Vector capsuledir = lightposb - lightposa;
    float capsulelen = capsuledir.Mag();
    capsuledir /= capsulelen;
    float t = CMath::Clamp((campos - lightposa).Dot(capsuledir), 0.0f, capsulelen);
    C3Vector closest = lightposa + capsuledir * t;
    float dist = (campos - closest).Mag();
    return ComputeDistanceFade(dist, fadeparams.proximityend, fadeparams.proximitystart, fadeparams.proximityintensity, fadeparams.distantstart, fadeparams.distantend, fadeparams.distantintensity);
}
}

namespace NRadEngine {
float ComputeCameraDistanceFade(const C3Vector &campos, const C3Vector &lightpos, const SGLightParams::SFadeParams &fadeparams)
{
    float dist = (lightpos - campos).Mag();
    return ComputeDistanceFade(dist, fadeparams.proximityend, fadeparams.proximitystart, fadeparams.proximityintensity, fadeparams.distantstart, fadeparams.distantend, fadeparams.distantintensity);
}
}
