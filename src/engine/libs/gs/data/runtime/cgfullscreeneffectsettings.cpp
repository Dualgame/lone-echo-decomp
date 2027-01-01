#include "gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "numerics/cmath.h"
#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/numerics/ccolor4f.h"
#include "engine/libs/numerics/crange.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "error/errormacros.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"

namespace NRadEngine {
void CAmbientParams::Interpolate(float t, const CAmbientParams& a, const CAmbientParams& b)
{
    if (t <= 0.0f)
    {
        *this = a;
        return;
    }
    else if (t >= 1.0f)
    {
        *this = b;
        return;
    }

    tint = CMath::Lerp(t, a.tint, b.tint);
    intensity = CMath::Lerp(t, a.intensity, b.intensity);
    speculartint = CMath::Lerp(t, a.speculartint, b.speculartint);
    specularintensity = CMath::Lerp(t, a.specularintensity, b.specularintensity);
    irradiancetint = CMath::Lerp(t, a.irradiancetint, b.irradiancetint);
    irradianceintensity = CMath::Lerp(t, a.irradianceintensity, b.irradianceintensity);
    sgroughcutoff = CMath::Lerp(t, a.sgroughcutoff, b.sgroughcutoff);
    cubemapoffset = CMath::Lerp(t, a.cubemapoffset, b.cubemapoffset);
    sgsharpness = CMath::Lerp(t, a.sgsharpness, b.sgsharpness);
    sgambientspec = CMath::Lerp(t, a.sgambientspec, b.sgambientspec);
    ggxirradianceintensity = CMath::Lerp(t, a.ggxirradianceintensity, b.ggxirradianceintensity);
    clothirradianceintensity = CMath::Lerp(t, a.clothirradianceintensity, b.clothirradianceintensity);
    skinirradianceintensity = CMath::Lerp(t, a.skinirradianceintensity, b.skinirradianceintensity);
    hairirradianceintensity = CMath::Lerp(t, a.hairirradianceintensity, b.hairirradianceintensity);
    enableparticletint = t <= 0.5f ? a.enableparticletint : b.enableparticletint;
    particletint = CMath::Lerp(t, a.particletint, b.particletint);
    particleintensity = CMath::Lerp(t, a.particleintensity, b.particleintensity);
    foliageanimationintensity = CMath::Lerp(t, a.foliageanimationintensity, b.foliageanimationintensity);
}
}

namespace NRadEngine {
void CDOFParams::Interpolate(float t, const CDOFParams& a, const CDOFParams& b)
{
    if (t <= 0.0f) {
        *this = a;
        return;
    }
    if (t >= 1.0f) {
        *this = b;
        return;
    }
    const unsigned int aoff = a.bluramount < 1.1920929e-07f;
    const unsigned int boff = b.bluramount < 1.1920929e-07f;
    if (aoff && boff) {
        *this = b;
    } else if (aoff) {
        bluramount = b.bluramount * t;
        bluramountoffset = b.bluramountoffset * t;
        neardepth = b.neardepth;
        focusneardepth = b.focusneardepth;
        focusfardepth = b.focusfardepth;
        fardepth = b.fardepth;
        referencedepth = b.referencedepth;
        referencedepthoffset = b.referencedepthoffset;
    } else if (boff) {
        bluramount = a.bluramount * (1.0f - t);
        bluramountoffset = a.bluramountoffset * (1.0f - t);
        neardepth = a.neardepth;
        focusneardepth = a.focusneardepth;
        focusfardepth = a.focusfardepth;
        fardepth = a.fardepth;
        referencedepth = a.referencedepth;
        referencedepthoffset = a.referencedepthoffset;
    } else {
        bluramount = CMath::Lerp(t, a.bluramount, b.bluramount);
        bluramountoffset = CMath::Lerp(t, a.bluramountoffset, b.bluramountoffset);
        neardepth = CMath::Lerp(t, a.neardepth, b.neardepth);
        focusneardepth = CMath::Lerp(t, a.focusneardepth, b.focusneardepth);
        focusfardepth = CMath::Lerp(t, a.focusfardepth, b.focusfardepth);
        fardepth = CMath::Lerp(t, a.fardepth, b.fardepth);
        referencedepth = CMath::Lerp(t, a.referencedepth, b.referencedepth);
        referencedepthoffset = CMath::Lerp(t, a.referencedepthoffset, b.referencedepthoffset);
    }
}
}

namespace NRadEngine {
inline void CAltDOFParams::Interpolate(float t, const CAltDOFParams &a, const CAltDOFParams &b)
{
    if (t <= 0.0f) { *this = a; return; } else if (t >= 1.0f) { *this = b; return; } flags = t < 0.5f ? a.flags : b.flags;
    CDOFParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
void CDOFQualityParams::Interpolate(float t, const CDOFQualityParams &a, const CDOFQualityParams &b) {
    if (t <= 0.0f) *this = a;
    else if (t >= 1.0f) *this = b;
    else {
        bluriterations = CMath::RealToUInt32_Round(CMath::Lerp(t, float(a.bluriterations), float(b.bluriterations)));
        flags = (t < 0.5f ? a : b).flags;
    }
}
}

namespace NRadEngine {
void CBokehParams::Interpolate(float t, const CBokehParams& a, const CBokehParams& b) {
    if (t <= 0.0f)
    {
        *this = a;
        return;
    }
    if (t >= 1.0f)
    {
        *this = b;
        return;
    }
    flags = (t < 0.5f) ? a.flags : b.flags;
    brightnessthreshold = (1.0f - t) * a.brightnessthreshold + t * b.brightnessthreshold;
    blurthreshold = (1.0f - t) * a.blurthreshold + t * b.blurthreshold;
}
}

namespace NRadEngine {
void NRadEngine::CLensBokehParams::Interpolate(float t, const NRadEngine::CLensBokehParams &a, const NRadEngine::CLensBokehParams &b)
{
    if (t <= 0.0f) {
        *this = a;
        return;
    }

    if (t >= 1.0f) {
        *this = b;
        return;
    }

    type = (t < 0.5f) ? a.type : b.type;
    maxsize = (1.0f - t) * a.maxsize + t * b.maxsize;
    falloff = (1.0f - t) * a.falloff + t * b.falloff;
    depthcutoff = (1.0f - t) * a.depthcutoff + t * b.depthcutoff;
}
}

namespace NRadEngine {
void CToneMappingParams::Interpolate(float t, const CToneMappingParams &a, const CToneMappingParams &b) {
    if (t <= 0.0f) {
        *this = a;
    } else if (t >= 1.0f) {
        *this = b;
    } else {
        type = t < 0.5f ? a.type : b.type;
        shoulderstrength = CMath::Lerp(t, a.shoulderstrength, b.shoulderstrength);
        linearstrength = CMath::Lerp(t, a.linearstrength, b.linearstrength);
        linearangle = CMath::Lerp(t, a.linearangle, b.linearangle);
        toestrength = CMath::Lerp(t, a.toestrength, b.toestrength);
        whitepoint = CMath::Lerp(t, a.whitepoint, b.whitepoint);
    }
}
}
namespace NRadEngine {
float InterpolateMask(CFlagsT<unsigned int, 1> flags, int mask, float t, float a, float b)
{
    if (flags.False(mask))
        return a;
    return CMath::Lerp(t, a, b);
}
}
namespace NRadEngine {

static CColor4f LerpColor(float t, CColor4f a, CColor4f b)
{
    const C4Vector v = C4Vector(a.r, a.g, a.b, a.a) * (1.0f - t) + C4Vector(b.r, b.g, b.b, b.a) * t;
    return CColor4f(v.x, v.y, v.z, v.w);
}
}
namespace NRadEngine {
CColor4f InterpolateMask(CFlagsT<unsigned int, 1> flags, int mask, float t, CColor4f a, CColor4f b)
{
    if (flags.False(mask))
        return a;
    return LerpColor(t, a, b);
}
}
namespace NRadEngine {
static C3Vector InterpolateMask(CFlagsT<unsigned int, 1> flags, int mask, float t, C3Vector a, C3Vector b)
{
    if (flags.False(mask))
        return a;
    return CMath::Lerp(t, a, b);
}
}
namespace NRadEngine {
static unsigned int InterpolateMask(CFlagsT<unsigned int, 1> flags, int mask, float t, unsigned int a, unsigned int b)
{
    if (flags.False(mask))
        return a;
    return static_cast<unsigned int>(CMath::Lerp(t, float(a), float(b)));
}
}
namespace NRadEngine {
static C4Vector InterpolateMask(CFlagsT<unsigned int, 1> flags, int mask, float t, C4Vector a, C4Vector b)
{
    if (flags.False(mask))
        return a;
    return CMath::Lerp(t, a, b);
}
}

namespace NRadEngine {
void CExposureParams::Interpolate(float t, const CExposureParams& a, const CExposureParams& b)
{
    if (t <= 0.0f) {
        *this = a;
        return;
    }
    if (t >= 1.0f) {
        *this = b;
        return;
    }
    exposure = InterpolateMask(b.flags, 0x8, t, a.exposure, b.exposure);
    autoexposurekeyvalue = InterpolateMask(b.flags, 0x20, t, a.autoexposurekeyvalue, b.autoexposurekeyvalue);
    autoexposuremin = InterpolateMask(b.flags, 0x80, t, a.autoexposuremin, b.autoexposuremin);
    autoexposuremax = InterpolateMask(b.flags, 0x100, t, a.autoexposuremax, b.autoexposuremax);
    adaptationrate = InterpolateMask(b.flags, 0x400, t, a.adaptationrate, b.adaptationrate);
    exposuredelay = InterpolateMask(b.flags, 0x800, t, a.exposuredelay, b.exposuredelay);
    exposureoffset = InterpolateMask(b.flags, 0x1000, t, a.exposureoffset, b.exposureoffset);
    flags = (t < 0.5f ? a : b).flags;
}
}

namespace NRadEngine {
inline void CAltExposureParams::Interpolate(float t, const CAltExposureParams &a, const CAltExposureParams &b)
{
    if (t <= 0.0f) { *this = a; return; } else if (t >= 1.0f) { *this = b; return; } offset = CMath::Lerp(t, a.offset, b.offset);
}
}

namespace NRadEngine {
void CBloomParams::Interpolate(float t, const CBloomParams& a, const CBloomParams& b)
{
    if (t <= 0.0f) *this = a;
    else if (t >= 1.0f) *this = b;
    else {
        magnitude = CMath::Lerp(t, a.magnitude, b.magnitude);
        exposureoffset = CMath::Lerp(t, a.exposureoffset, b.exposureoffset);
        bluriterations = CMath::RealToUInt32_Round(CMath::Lerp(t, float(a.bluriterations), float(b.bluriterations)));
        flags = (t < 0.5f ? a : b).flags;
        hiqualityspread = CMath::Lerp(t, a.hiqualityspread, b.hiqualityspread);
    }
}
}

namespace NRadEngine {
inline void CAltBloomParams::Interpolate(float t, const CAltBloomParams &a, const CAltBloomParams &b)
{
    if (t <= 0.0f) { *this = a; return; } else if (t >= 1.0f) { *this = b; return; } magnitude = CMath::Lerp(t, a.magnitude, b.magnitude);
    exposureoffset = CMath::Lerp(t, a.exposureoffset, b.exposureoffset);
    flags = t < 0.5f ? a.flags : b.flags;
}
}

namespace NRadEngine {
void CMotionBlurParams::Interpolate(float t, const CMotionBlurParams& a, const CMotionBlurParams& b)
{
    if (t <= 0.0f) {
        *this = a;
        return;
    }
    if (t >= 1.0f) {
        *this = b;
        return;
    }
    amount = CMath::Lerp(t, a.amount, b.amount);
    maxvelocity = CMath::Lerp(t, a.maxvelocity, b.maxvelocity);
    geometrystretchamount = CMath::Lerp(t, a.geometrystretchamount, b.geometrystretchamount);
    flags = (t < 0.5f ? a : b).flags;
    velocitybluriterations = CMath::RealToUInt32_Round(CMath::Lerp(t, float(a.velocitybluriterations), float(b.velocitybluriterations)));
}
}

namespace NRadEngine {
void CSSAOParams::Interpolate(float t, const CSSAOParams& a, const CSSAOParams& b)
{
    if (t <= 0.0f) {
        *this = a;
        return;
    }
    if (t >= 1.0f) {
        *this = b;
        return;
    }
    radius = CMath::Lerp(t, a.radius, b.radius);
    rejectradius = CMath::Lerp(t, a.rejectradius, b.rejectradius);
    ambientscale = CMath::Lerp(t, a.ambientscale, b.ambientscale);
    diffusescale = CMath::Lerp(t, a.diffusescale, b.diffusescale);
    fadestart = CMath::Lerp(t, a.fadestart, b.fadestart);
    fadedistance = CMath::Lerp(t, a.fadedistance, b.fadedistance);
    bluriterations = CMath::RealToUInt32_Round(CMath::Lerp(t, float(a.bluriterations), float(b.bluriterations)));
    flags = (t < 0.5f ? a : b).flags;
}
}

namespace NRadEngine {

void CFogParams::Interpolate(float t, const CFogParams& a, const CFogParams& b)
{
    density = InterpolateMask(b.flags, 0x800, t, a.density, b.density);
    color = InterpolateMask(b.flags, 0x1, t, a.color, b.color);
    intensity = InterpolateMask(b.flags, 0x2, t, a.intensity, b.intensity);
    startdepth = InterpolateMask(b.flags, 0x4, t, a.startdepth, b.startdepth);
    enddepth = InterpolateMask(b.flags, 0x8, t, a.enddepth, b.enddepth);
    startheight = InterpolateMask(b.flags, 0x10, t, a.startheight, b.startheight);
    endheight = InterpolateMask(b.flags, 0x20, t, a.endheight, b.endheight);
    startcolor = InterpolateMask(b.flags, 0x40, t, a.startcolor, b.startcolor);
    startintensity = InterpolateMask(b.flags, 0x80, t, a.startintensity, b.startintensity);
    endcolor = InterpolateMask(b.flags, 0x100, t, a.endcolor, b.endcolor);
    endintensity = InterpolateMask(b.flags, 0x200, t, a.endintensity, b.endintensity);
    bluramount = InterpolateMask(b.flags, 0x400, t, a.bluramount, b.bluramount);
    rampassetid = CMath::Saturate(t) < 0.5f ? a.rampassetid : b.rampassetid;
    heightrampassetid = CMath::Saturate(t) < 0.5f ? a.heightrampassetid : b.heightrampassetid;
    archive = CMath::Saturate(t) < 0.5f ? a.archive : b.archive;
}
}

namespace NRadEngine {
inline void CAltFogParams::Interpolate(float t, const CAltFogParams &a, const CAltFogParams &b)
{
    flags = t < 0.5f ? a.flags : b.flags;
    CFogParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
void CScreenTintParams::Interpolate(float t, const CScreenTintParams &a, const CScreenTintParams &b)
{
    t = CMath::Saturate(t);
    tint = CMath::Lerp(t, a.tint, b.tint);
    tintscalar = CMath::Lerp(t, a.tintscalar, b.tintscalar);
    saturation = CMath::Lerp(t, a.saturation, b.saturation);
    saturationlevels = CMath::Lerp(t, a.saturationlevels, b.saturationlevels);
    colorinversion = CMath::Lerp(t, a.colorinversion, b.colorinversion);
    offsetlow = C3Vector::Lerp(t, a.offsetlow, b.offsetlow);
    offsetmid = C3Vector::Lerp(t, a.offsetmid, b.offsetmid);
    offsethigh = C3Vector::Lerp(t, a.offsethigh, b.offsethigh);
    offsetcenter = CMath::Lerp(t, a.offsetcenter, b.offsetcenter);
    flags = t < 0.5f ? a.flags : b.flags;
}
}

namespace NRadEngine {
inline void CAltScreenTintParams::Interpolate(float t, const CAltScreenTintParams &a, const CAltScreenTintParams &b)
{
    CScreenTintParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
void CShadowParams::Interpolate(float t, const CShadowParams& a, const CShadowParams& b)
{
    if (t <= 0.0f) {
        *this = a;
        return;
    }
    else if (t >= 1.0f) {
        *this = b;
        return;
    }
    cascadedistance = InterpolateMask(b.flags, 0x1, t, a.cascadedistance, b.cascadedistance);
    cascadebackupamt = InterpolateMask(b.flags, 0x2, t, a.cascadebackupamt, b.cascadebackupamt);
    cascadesplits = InterpolateMask(b.flags, 0x4, t, a.cascadesplits, b.cascadesplits);
    fadedistance = InterpolateMask(b.flags, 0x8, t, a.fadedistance, b.fadedistance);
    maxshadowcascades = InterpolateMask(b.flags, 0x10, t, a.maxshadowcascades, b.maxshadowcascades);
    maxaovolumes = InterpolateMask(b.flags, 0x20, t, a.maxaovolumes, b.maxaovolumes);
    flags = t < 0.5f ? a.flags : b.flags;
}
}

namespace NRadEngine {
void CFXAAParams::Interpolate(float t, const CFXAAParams& a, const CFXAAParams& b)
{
    if (t <= 0.0f) *this = a;
    else if (t >= 1.0f) *this = b;
    else {
        mode = CMath::RealToUInt32_Round(CMath::Lerp(t, float(a.mode), float(b.mode)));
    }
}
}

namespace NRadEngine {
void CTesselationParams::Interpolate(float t, const CTesselationParams& a, const CTesselationParams& b) {
    if (!(t > 0.0f))
    {
        *this = a;
        return;
    }
    if (t >= 1.0f)
    {
        *this = b;
        return;
    }
    smoothalpha = (1.0f - t) * a.smoothalpha + t * b.smoothalpha;
    displacemaxdistance = (1.0f - t) * a.displacemaxdistance + t * b.displacemaxdistance;
    pixelspertriangle = (1.0f - t) * a.pixelspertriangle + t * b.pixelspertriangle;
    startfadedist = (1.0f - t) * a.startfadedist + t * b.startfadedist;
    endfadedist = (1.0f - t) * a.endfadedist + t * b.endfadedist;
}
}

namespace NRadEngine {
inline void CLensFlareParams::Interpolate(float t, const CLensFlareParams &a, const CLensFlareParams &b)
{
    t = CMath::Saturate(t);
    threshold = CMath::Lerp(t, a.threshold, b.threshold);
    magnitude = CMath::Lerp(t, a.magnitude, b.magnitude);
}
}

namespace NRadEngine {
inline void CAltLensFlareParams::Interpolate(float t, const CAltLensFlareParams &a, const CAltLensFlareParams &b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
    threshold = CMath::Lerp(t, a.threshold, b.threshold);
    magnitude = CMath::Lerp(t, a.magnitude, b.magnitude);
}
}

namespace NRadEngine {
inline void CLensDirtParams::Interpolate(float t, const CLensDirtParams &a, const CLensDirtParams &b)
{
    t = CMath::Saturate(t);
    magnitude = CMath::Lerp(t, a.magnitude, b.magnitude);
    level = CMath::Lerp(t, a.level, b.level);
}
}

namespace NRadEngine {
inline void CAltLensDirtParams::Interpolate(float t, const CAltLensDirtParams &a, const CAltLensDirtParams &b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
    CLensDirtParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
inline void CVignetteParams::Interpolate(float t, const CVignetteParams &a, const CVignetteParams &b)
{
    t = CMath::Saturate(t);
    curve = CMath::Lerp(t, a.curve, b.curve);
    exposureoffset = CMath::Lerp(t, a.exposureoffset, b.exposureoffset);
}
}

namespace NRadEngine {
inline void CAltVignetteParams::Interpolate(float t, const CAltVignetteParams &a, const CAltVignetteParams &b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
    CVignetteParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
inline void CDistortionParams::Interpolate(float t, const CDistortionParams &a, const CDistortionParams &b)
{
    t = CMath::Saturate(t);
    amount = CMath::Lerp(t, a.amount, b.amount);
}
}

namespace NRadEngine {
inline void CAltDistortionParams::Interpolate(float t, const CAltDistortionParams &a, const CAltDistortionParams &b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
    CDistortionParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
inline void CFilmGrainParams::Interpolate(float t, const CFilmGrainParams &a, const CFilmGrainParams &b)
{
    t = CMath::Saturate(t);
    colormin = CMath::Lerp(t, a.colormin, b.colormin);
    alpha = CMath::Lerp(t, a.alpha, b.alpha);
    size = CMath::Lerp(t, a.size, b.size);
}
}

namespace NRadEngine {
inline void CAltFilmGrainParams::Interpolate(float t, const CAltFilmGrainParams &a, const CAltFilmGrainParams &b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
    CFilmGrainParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
inline void CAltFXParams::Interpolate(float t, const CAltFXParams &a, const CAltFXParams &b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
}
}

namespace NRadEngine {
void CChromAberParams::Interpolate(float t, const CChromAberParams &a, const CChromAberParams &b)
{
    if (t <= 0.0f) {
        *this = a;
        return;
    } else if (t >= 1.0f) {
        *this = b;
        return;
    }
    rgbshift = InterpolateMask(b.flags, 0x1, t, a.rgbshift, b.rgbshift);
    strengthoffset = InterpolateMask(b.flags, 0x2, t, a.strengthoffset, b.strengthoffset);
    strengthcurve = InterpolateMask(b.flags, 0x4, t, a.strengthcurve, b.strengthcurve);
    radiusscale = InterpolateMask(b.flags, 0x8, t, a.radiusscale, b.radiusscale);
    dofscale = InterpolateMask(b.flags, 0x10, t, a.dofscale, b.dofscale);
}
}

namespace NRadEngine {
inline void CAltChromAberParams::Interpolate(float t, const CAltChromAberParams &a, const CAltChromAberParams &b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
    CChromAberParams::Interpolate(t, a, b);
}
}

namespace NRadEngine {
void COutlineParams::Interpolate(float t, const COutlineParams& a, const COutlineParams& b)
{
    t = CMath::Saturate(t);
    flags = t < 0.5f ? a.flags : b.flags;
    intensity = CMath::Lerp(t, a.intensity, b.intensity);
    channel0 = CMath::Lerp(t, a.channel0, b.channel0);
    channel1 = CMath::Lerp(t, a.channel1, b.channel1);
    channel2 = CMath::Lerp(t, a.channel2, b.channel2);
    channel3 = CMath::Lerp(t, a.channel3, b.channel3);
    channel0fade = CMath::Lerp(t, a.channel0fade, b.channel0fade);
    channel1fade = CMath::Lerp(t, a.channel1fade, b.channel1fade);
    channel2fade = CMath::Lerp(t, a.channel2fade, b.channel2fade);
    channel3fade = CMath::Lerp(t, a.channel3fade, b.channel3fade);
    shadowintensity = CMath::Lerp(t, a.shadowintensity, b.shadowintensity);
    shadowangle = CMath::Lerp(t, a.shadowangle, b.shadowangle);
    shadowdistance = CMath::Lerp(t, a.shadowdistance, b.shadowdistance);
}
}

namespace NRadEngine {
CGFullScreenEffectSettings::CGFullScreenEffectSettings() : padding(0)
{
    SetDefaults();
}
}

namespace NRadEngine {
void CGFullScreenEffectSettings::SetDefaults()
{
    ambient.Initialize();
    dofquality.Initialize();
    bokeh.Initialize();
    tonemapping.Initialize();
    exposure.Initialize();
    bloom.Initialize();
    motionblur.Initialize();
    ssao.Initialize();
    fog.Initialize();
    screentint.Initialize();
    shadow.Initialize();
    fxaa.Initialize();
    tesselation.Initialize();
    lensflare.Initialize();
    lensdirt.Initialize();
    filmgrain.Initialize();
    outline.Initialize();
    altdof.Initialize();
    altexposure.Initialize();
    altbloom.Initialize();
    altfog.Initialize();
    altscreentint.Initialize();
    altdistortion.Initialize();
    altvignette.Initialize();
    altlensflare.Initialize();
    altlensdirt.Initialize();
    altfilmgrain.Initialize();
    altca.Initialize();
    altfx.Initialize();
    SetLensDefaults();
}
}

namespace NRadEngine {
void CGFullScreenEffectSettings::SetLensDefaults()
{
    dof.Initialize();
    ca.Initialize();
    lensbokeh.Initialize();
    lensflareasset.Initialize();
    distortion.Initialize();
    vignette.Initialize();
}
}

namespace NRadEngine {
extern const unsigned __int64 kOutputFSFXTintInterpolationToConsole;

void CGFullScreenEffectSettings::Interpolate(float t, const CGFullScreenEffectSettings &a, const CGFullScreenEffectSettings &b)
{
    if (kOutputFSFXTintInterpolationToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "FSFX Interpolate() of screentint: FROM: (%.2f, %.2f, %.2f) -> TO: (%.2f, %.2f, %.2f) | (t: %.2f) Current: (%.2f, %.2f, %.2f)",
                            a.screentint.tint.r, a.screentint.tint.b, a.screentint.tint.g,
                            b.screentint.tint.r, b.screentint.tint.b, b.screentint.tint.g, t,
                            screentint.tint.r, screentint.tint.b, screentint.tint.g); } while (0);
    ambient.Interpolate(t, a.ambient, b.ambient);
    dofquality.Interpolate(t, a.dofquality, b.dofquality);
    bokeh.Interpolate(t, a.bokeh, b.bokeh);
    tonemapping.Interpolate(t, a.tonemapping, b.tonemapping);
    exposure.Interpolate(t, a.exposure, b.exposure);
    bloom.Interpolate(t, a.bloom, b.bloom);
    fog.Interpolate(t, a.fog, b.fog);
    motionblur.Interpolate(t, a.motionblur, b.motionblur);
    ssao.Interpolate(t, a.ssao, b.ssao);
    screentint.Interpolate(t, a.screentint, b.screentint);
    shadow.Interpolate(t, a.shadow, b.shadow);
    fxaa.Interpolate(t, a.fxaa, b.fxaa);
    tesselation.Interpolate(t, a.tesselation, b.tesselation);
    lensflare.Interpolate(t, a.lensflare, b.lensflare);
    lensdirt.Interpolate(t, a.lensdirt, b.lensdirt);
    filmgrain.Interpolate(t, a.filmgrain, b.filmgrain);
    outline.Interpolate(t, a.outline, b.outline);
    altdof.Interpolate(t, a.altdof, b.altdof);
    altfog.Interpolate(t, a.altfog, b.altfog);
    altexposure.Interpolate(t, a.altexposure, b.altexposure);
    altbloom.Interpolate(t, a.altbloom, b.altbloom);
    altscreentint.Interpolate(t, a.altscreentint, b.altscreentint);
    altlensflare.Interpolate(t, a.altlensflare, b.altlensflare);
    altlensdirt.Interpolate(t, a.altlensdirt, b.altlensdirt);
    altdistortion.Interpolate(t, a.altdistortion, b.altdistortion);
    altvignette.Interpolate(t, a.altvignette, b.altvignette);
    altfilmgrain.Interpolate(t, a.altfilmgrain, b.altfilmgrain);
    altca.Interpolate(t, a.altca, b.altca);
    altfx.Interpolate(t, a.altfx, b.altfx);
    dof.Interpolate(t, a.dof, b.dof);
    ca.Interpolate(t, a.ca, b.ca);
    lensbokeh.Interpolate(t, a.lensbokeh, b.lensbokeh);
    distortion.Interpolate(t, a.distortion, b.distortion);
    vignette.Interpolate(t, a.vignette, b.vignette);
}
}

namespace NRadEngine {
CGFullScreenEffectSettings *gTargetFSSettings;
}
