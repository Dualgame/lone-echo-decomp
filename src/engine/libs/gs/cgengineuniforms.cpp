#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "gs/cgengineuniforms.h"
#include "numerics/c2vector.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "gs/cgrenderconfig.h"
#include <float.h>
#include "numerics/halfvectors.h"
#include "numerics/cmath.h"
#include "gs/cglight.h"
#include "gs/lighttypes.h"
#include <string.h>
#include "gs/cgarealightinstance.h"
#include "gs/cgarealight.h"
#include <cstring>
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cgdebugrenderoptions.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/numerics/ccolor4f.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/numerics/crange.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/gs/cgvisibility.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cgirradiancevolumes.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"

namespace NRadEngine {
static float HableDenominator(float whitepoint, float shoulderstrength, float linearstrength, float linearangle, float toestrength)
{
    const float a = shoulderstrength;
    const float b = linearstrength;
    const float c = linearangle;
    const float d = toestrength;
    const float e = 0.01f;
    const float f = 0.3f;
    return (whitepoint * (a * whitepoint + c * b) + d * e) / (whitepoint * (a * whitepoint + b) + d * f) - e / f;
}
}

namespace NRadEngine {
SGPerFrameUniforms::SGPerFrameUniforms() : k_neo_mode(0), k_lowres_depth_idx(0xffffffff), k_prev_time0_x(0.0f), k_dbg_distance_metric(0.0f)
{
    SetDefaults();
}
}

namespace NRadEngine {
extern const C3Vector kLobeDirsSphereSG9[9];

void SGPerFrameUniforms::SetDefaults()
{
    k_time0_1 = 0.0f;
    k_time0_X = 0.0f;
    k_prev_time0_x = 0.0f;
    k_dbg_color_grading = 0;
    k_dbg_vis_mode = 0;
    k_dbg_visualize_cascades = 0;
    k_dbg_flags = 0;
    k_dbg_reals = C4Vector(0.0f);
    k_cascade_fade_dist = 10.0f;
    k_cascade_fade_dist_start = 100.0f;
    k_cascade_blend_edges = 0;
    k_zero = 0.0f;
    k_enable_prepass = CGRenderConfig::EnableAOVolumes();
    k_neo_mode = 0;
    k_ggx_irradiance_intensity = 1.0f;
    k_cloth_irradiance_intensity = 1.0f;
    k_skin_irradiance_intensity = 1.0f;
    k_hair_irradiance_intensity = 1.0f;
    k_foliage_animation_intensity = 1.0f;
    k_sgopts.x = 1.0f;
    k_sgopts.y = 0.0f;
    k_sgopts.z = 0.33f;
    k_sgopts.w = 1.0f;
    for (unsigned __int64 i = 0; i < 9; ++i)
    {
        k_sg_lobedirs[i].x = kLobeDirsSphereSG9[i].x;
        k_sg_lobedirs[i].y = kLobeDirsSphereSG9[i].y;
        k_sg_lobedirs[i].z = kLobeDirsSphereSG9[i].z;
    }
    k_hable_denominator = 1.0f;
    k_aces_scale = 1.0f;
    k_enable_vr = 0;
    k_num_area_lights = 0;
    k_num_x_clusters = 0;
    k_num_xy_clusters = 0;
    k_outline_intensity = 1.0f;
    k_outline_shadow_intensity = 0.5f;
    k_outline_shadow_offset = C2Vector(-1.5f);
    k_outline_channel0 = C4Vector(1.0f);
    k_outline_channel1 = C4Vector(1.0f);
    k_outline_channel2 = C4Vector(1.0f);
    k_outline_channel3 = C4Vector(1.0f);
    k_outline_inv_fade_dist = C4Vector(FLT_MAX);
    k_outline_fade_ends = C4Vector(FLT_MAX);
    k_irrvol_dlshadow_bake_flags = 0;
}
}

namespace NRadEngine {

void SGPerFrameUniforms::SetFromFSEffectSettings(const CGFullScreenEffectSettings &settings)
{
    k_world_ambient = settings.ambient.tint * settings.ambient.intensity;
    k_world_ambient_spec = settings.ambient.speculartint * settings.ambient.specularintensity;
    k_world_ambient_irradiance = settings.ambient.irradiancetint * settings.ambient.irradianceintensity;
    k_sgopts.x = settings.ambient.sgroughcutoff;
    k_sgopts.y = settings.ambient.cubemapoffset;
    k_sgopts.z = settings.ambient.sgsharpness;
    k_sgopts.w = settings.ambient.sgambientspec;
    k_ggx_irradiance_intensity = settings.ambient.ggxirradianceintensity;
    k_cloth_irradiance_intensity = settings.ambient.clothirradianceintensity;
    k_skin_irradiance_intensity = settings.ambient.skinirradianceintensity;
    k_hair_irradiance_intensity = settings.ambient.hairirradianceintensity;
    k_foliage_animation_intensity = settings.ambient.foliageanimationintensity;

    float resscale = CGRenderConfig::ManualResolutionScale();
    if (CGRenderConfig::EnableAutoResolution())
        resscale = CGRenderConfig::AutoResolutionScale();

    k_blur_amount = settings.dof.bluramount;
    k_blur_amount += settings.dof.bluramountoffset;
    k_blur_amount *= resscale;
    k_blur_amount = CMath::Min(k_blur_amount, CGRenderConfig::DOFMaxBlur());
    k_blur_amount = CMath::Saturate(k_blur_amount);
    float referencedepth = settings.dof.referencedepth;
    referencedepth += settings.dof.referencedepthoffset;
    k_near_depth = referencedepth + settings.dof.neardepth;
    k_focus_near_depth = referencedepth + settings.dof.focusneardepth;
    k_focus_far_depth = referencedepth + settings.dof.focusfardepth;
    k_far_depth = referencedepth + settings.dof.fardepth;
    if (settings.altdof.Enabled())
    {
        k_alt_blur_amount = settings.altdof.bluramount;
        k_alt_blur_amount *= resscale;
        k_alt_blur_amount = CMath::Min(k_alt_blur_amount, CGRenderConfig::DOFMaxBlur());
        const float altreferencedepth = settings.altdof.referencedepth;
        k_alt_near_depth = altreferencedepth + settings.altdof.neardepth;
        k_alt_focus_near_depth = altreferencedepth + settings.altdof.focusneardepth;
        k_alt_focus_far_depth = altreferencedepth + settings.altdof.focusfardepth;
        k_alt_far_depth = altreferencedepth + settings.altdof.fardepth;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_blur_amount = k_blur_amount;
        k_alt_near_depth = k_near_depth;
        k_alt_focus_near_depth = k_focus_near_depth;
        k_alt_focus_far_depth = k_focus_far_depth;
        k_alt_far_depth = k_far_depth;
    }

    k_chromatic_rgb_shift = settings.ca.rgbshift;
    k_chromatic_strength_offset = settings.ca.strengthoffset;
    k_chromatic_strength_curve = settings.ca.strengthcurve;
    k_chromatic_radius_scale = settings.ca.radiusscale;
    k_chromatic_dof_scale = settings.ca.dofscale;
    if (settings.altca.Enabled())
    {
        k_alt_chromatic_rgb_shift = settings.altca.rgbshift;
        k_alt_chromatic_strength_offset = settings.altca.strengthoffset;
        k_alt_chromatic_strength_curve = settings.altca.strengthcurve;
        k_alt_chromatic_radius_scale = settings.altca.radiusscale;
        k_alt_chromatic_dof_scale = settings.altca.dofscale;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_chromatic_rgb_shift = settings.ca.rgbshift;
        k_alt_chromatic_strength_offset = settings.ca.strengthoffset;
        k_alt_chromatic_strength_curve = settings.ca.strengthcurve;
        k_alt_chromatic_radius_scale = settings.ca.radiusscale;
        k_alt_chromatic_dof_scale = settings.ca.dofscale;
    }

    k_shoulder_strength = settings.tonemapping.shoulderstrength;
    k_linear_strength = settings.tonemapping.linearstrength;
    k_linear_angle = settings.tonemapping.linearangle;
    k_toe_strength = settings.tonemapping.toestrength;
    k_white_point = settings.tonemapping.whitepoint;
    k_hable_denominator = HableDenominator(k_white_point, k_shoulder_strength, k_linear_strength, k_linear_angle, k_toe_strength);
    k_aces_scale = settings.tonemapping.type == eTMACES_RRT_18 ? 1.46f : 1.0f;

    k_screen_tint = settings.screentint.tint * settings.screentint.tintscalar;
    k_saturation = settings.screentint.saturation;
    k_saturation_levels = settings.screentint.saturationlevels;
    k_color_inversion = settings.screentint.colorinversion;
    if (settings.altscreentint.Enabled())
    {
        k_alt_screen_tint = settings.altscreentint.tint;
        k_alt_saturation = settings.altscreentint.saturation;
        k_alt_saturation_levels = settings.altscreentint.saturationlevels;
        k_alt_color_inversion = settings.altscreentint.colorinversion;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_screen_tint = settings.screentint.tint;
        k_alt_saturation = settings.screentint.saturation;
        k_alt_saturation_levels = settings.screentint.saturationlevels;
        k_alt_color_inversion = settings.screentint.colorinversion;
    }
    k_color_offset_low = settings.screentint.offsetlow;
    k_color_offset_mid = settings.screentint.offsetmid;
    k_color_offset_high = settings.screentint.offsethigh;
    k_color_offset_center = settings.screentint.offsetcenter;
    k_color_preserve_luminance = settings.screentint.PreserveLuminance();

    k_exposure = settings.exposure.exposure;
    k_enable_auto_exposure = settings.exposure.EnableAutoExposure() ? 1.0f : 0.0f;
    k_auto_exposure_key_value = settings.exposure.autoexposurekeyvalue * 0.5f;
    k_auto_exposure_min = settings.exposure.autoexposuremin;
    k_auto_exposure_max = settings.exposure.autoexposuremax;
    k_exposure_offset = settings.exposure.exposureoffset;
    k_alt_exposure_offset = settings.altexposure.offset;
    if (k_alt_exposure_offset != 0.0f)
        k_enable_alt_fx = 1;

    k_bloom_magnitude = settings.bloom.magnitude;
    k_bloom_exposure = settings.bloom.exposureoffset;
    k_bloom_spread = settings.bloom.hiqualityspread;
    if (!CGRenderConfig::EnableBloom())
        k_bloom_magnitude = 0.0f;
    if (settings.altbloom.Enabled() && CGRenderConfig::EnableBloom())
    {
        k_alt_bloom_magnitude = settings.altbloom.magnitude;
        k_alt_bloom_exposure = settings.altbloom.exposureoffset;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_bloom_magnitude = k_bloom_magnitude;
        k_alt_bloom_exposure = k_bloom_exposure;
    }

    k_motion_blur_amount.x = settings.motionblur.amount;
    k_motion_blur_amount.y = settings.motionblur.maxvelocity;

    k_fog_density = settings.fog.density / 50.0f;
    k_fog_color = C4Vector(settings.fog.color.ToRGB() * settings.fog.intensity, settings.fog.color.a);
    k_fog_depth.x = settings.fog.startdepth;
    k_fog_depth.y = settings.fog.enddepth;
    k_fog_depth.z = settings.fog.startheight;
    k_fog_depth.w = settings.fog.endheight;
    k_fog_low_color = C4Vector(settings.fog.startcolor.ToRGB() * settings.fog.startintensity, settings.fog.startcolor.a);
    k_fog_hi_color = C4Vector(settings.fog.endcolor.ToRGB() * settings.fog.endintensity, settings.fog.endcolor.a);
    k_fog_blur_amount = settings.fog.bluramount;
    if (settings.altfog.Enabled())
    {
        k_alt_fog_color = settings.altfog.color;
        k_alt_fog_depth.x = settings.altfog.startdepth;
        k_alt_fog_depth.y = settings.altfog.enddepth;
        k_alt_fog_depth.z = settings.altfog.startheight;
        k_alt_fog_depth.w = settings.altfog.endheight;
        k_alt_fog_low_color = settings.altfog.startcolor;
        k_alt_fog_hi_color = settings.altfog.endcolor;
        k_alt_fog_blur_amount = settings.altfog.bluramount;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_fog_color = k_fog_color;
        k_alt_fog_depth = k_fog_depth;
        k_alt_fog_low_color = k_fog_low_color;
        k_alt_fog_hi_color = k_fog_hi_color;
        k_alt_fog_blur_amount = k_fog_blur_amount;
    }

    k_tess_smooth_alpha = settings.tesselation.smoothalpha;
    k_displace_max_distance = settings.tesselation.displacemaxdistance;
    k_pixels_per_triangle = settings.tesselation.pixelspertriangle;
    k_tess_start_fade_dist = settings.tesselation.startfadedist;
    k_tess_end_fade_dist = settings.tesselation.endfadedist;

    k_lens_flare_threshold = settings.lensflare.threshold;
    k_lens_flare_magnitude = CGRenderConfig::EnableLensFlares() ? settings.lensflare.magnitude : 0.0f;
    if (settings.altlensflare.Enabled() && CGRenderConfig::EnableLensFlares())
    {
        k_alt_lens_flare_threshold = settings.altlensflare.threshold;
        k_alt_lens_flare_magnitude = settings.altlensflare.magnitude;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_lens_flare_threshold = settings.lensflare.threshold;
        k_alt_lens_flare_magnitude = settings.lensflare.magnitude;
    }

    k_lens_dirt_magnitude = settings.lensdirt.magnitude;
    k_lens_dirt_level = settings.lensdirt.level;
    if (settings.lensflare.magnitude <= 0.0f)
        k_lens_dirt_magnitude = 0.0f;
    if (settings.altlensdirt.Enabled())
    {
        k_alt_lens_dirt_magnitude = settings.altlensdirt.magnitude;
        k_alt_lens_dirt_level = settings.altlensdirt.level;
        if (settings.altlensflare.magnitude <= 0.0f)
            k_alt_lens_dirt_magnitude = 0.0f;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_lens_dirt_magnitude = settings.lensdirt.magnitude;
        k_alt_lens_dirt_level = settings.lensdirt.level;
    }

    k_vignette_curve = settings.vignette.curve;
    k_vignette_exposure_offset = settings.vignette.exposureoffset;
    if (settings.altvignette.Enabled())
    {
        k_alt_vignette_curve = settings.altvignette.curve;
        k_alt_vignette_exposure_offset = settings.altvignette.exposureoffset;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_vignette_curve = settings.vignette.curve;
        k_alt_vignette_exposure_offset = settings.vignette.exposureoffset;
    }

    k_distortion_amount = CGlobal<CGDebugRenderOptions>(nullptr)->DisableLensDistortion() ? 0.0f : settings.distortion.amount;
    if (settings.altdistortion.Enabled())
    {
        k_alt_distortion_amount = settings.altdistortion.amount;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_distortion_amount = settings.distortion.amount;
    }

    k_film_grain_color_min = settings.filmgrain.colormin;
    k_film_grain_alpha = settings.filmgrain.alpha;
    k_film_grain_size = settings.filmgrain.size;
    if (settings.altfilmgrain.Enabled())
    {
        k_alt_film_grain_color_min = settings.altfilmgrain.colormin;
        k_alt_film_grain_alpha = settings.altfilmgrain.alpha;
        k_alt_film_grain_size = settings.altfilmgrain.size;
        k_enable_alt_fx = 1;
    }
    else
    {
        k_alt_film_grain_color_min = settings.filmgrain.colormin;
        k_alt_film_grain_alpha = settings.filmgrain.alpha;
        k_alt_film_grain_size = settings.filmgrain.size;
    }

    k_enable_alt_fx = k_enable_alt_fx && settings.altfx.EnableAltFX();
    k_enable_material_switch = k_enable_alt_fx && settings.altfx.EnableMaterialSwitch();

    k_display_gamma = CGRenderConfig::DisplayGamma() * -0.5f + 1.0f;

    float cascadedistance = settings.shadow.cascadedistance;
    cascadedistance *= CGRenderConfig::ShadowCascadeDistanceScale();
    k_cascade_fade_dist = settings.shadow.fadedistance;
    k_cascade_fade_dist_start = cascadedistance - k_cascade_fade_dist;

    unsigned int paused = 0;
    CGlobal<CEngine> engine(nullptr);
    if (CGlobal<CEngine>::Valid())
        paused = engine->IsPaused(CEngine::ePauseSimulation);
    if (!paused)
    {
        CRandom *random = CThreadData<CRandom, 0>::Instance();
        k_rand.x = random->reals_();
        k_rand.y = random->reals_();
        k_rand.z = random->reals_();
        k_rand.w = random->reals_();
    }

    k_zero = 0.0f;
    k_enable_prepass = CGRenderConfig::EnableFullPrepass();

    k_outline_inv_fade_dist = C4Vector(FLT_MAX);
    k_outline_fade_ends = C4Vector(FLT_MAX);
    if (CGRenderConfig::EnableOutlineRendering())
    {
        const COutlineParams &outline = settings.outline;
        k_outline_intensity = outline.intensity;
        k_outline_shadow_intensity = 1.0f - CMath::Saturate(outline.shadowintensity);
        const float shadowangle = -outline.shadowangle * 0.0174532924f + 1.57079637f;
        k_outline_shadow_offset = C2Vector(-CMath::Cos(shadowangle), -CMath::Sin(shadowangle)) * outline.shadowdistance;
        k_outline_channel0 = ConvertsRGBToLinear(outline.channel0);
        k_outline_channel1 = ConvertsRGBToLinear(outline.channel1);
        k_outline_channel2 = ConvertsRGBToLinear(outline.channel2);
        k_outline_channel3 = ConvertsRGBToLinear(outline.channel3);
        if (outline.EnableChannel0Fade())
        {
            if (outline.channel0fade.NotEmpty())
                k_outline_inv_fade_dist.x = 1.0f / outline.channel0fade.Magnitude();
            k_outline_fade_ends.x = outline.channel0fade.h;
        }
        if (outline.EnableChannel1Fade())
        {
            if (outline.channel1fade.NotEmpty())
                k_outline_inv_fade_dist.y = 1.0f / outline.channel1fade.Magnitude();
            k_outline_fade_ends.y = outline.channel1fade.h;
        }
        if (outline.EnableChannel2Fade())
        {
            if (outline.channel2fade.NotEmpty())
                k_outline_inv_fade_dist.z = 1.0f / outline.channel2fade.Magnitude();
            k_outline_fade_ends.z = outline.channel2fade.h;
        }
        if (outline.EnableChannel3Fade())
        {
            if (outline.channel3fade.NotEmpty())
                k_outline_inv_fade_dist.w = 1.0f / outline.channel3fade.Magnitude();
            k_outline_fade_ends.w = outline.channel3fade.h;
        }
    }
    else
    {
        k_outline_intensity = 0.0f;
    }
}
}

namespace NRadEngine {
SGPerViewUniforms::SGPerViewUniforms()
    : k_vp_target_size(0.0f), k_inv_vp_target_size(0.0f),
      k_vp_size(0.0f), k_inv_vp_size(0.0f), k_vp_fraction(0.0f)
{
    k_near_clip_plane = 0.1f;
    k_far_clip_plane = 350.0f;
    k_vp_target_size = C2Vector(0.0f);
    k_inv_vp_target_size = C2Vector(0.0f);
    k_vp_size = C2Vector(0.0f);
    k_inv_vp_size = C2Vector(0.0f);
    k_vp_fraction = C2Vector(0.0f);
    k_is_vp_fractional = 0;
    k_viewport_idx = 0;
}
}

namespace NRadEngine {
void SGPerViewUniforms::UpdateProjectionConstants()
{
    k_projection_a = k_far_clip_plane / (k_far_clip_plane - k_near_clip_plane);
    k_projection_b = -k_far_clip_plane * k_near_clip_plane / (k_far_clip_plane - k_near_clip_plane);
}
}

namespace NRadEngine {
SGPerPassUniforms::SGPerPassUniforms()
    : k_rt_size(0.0f), k_inverse_rt_size(0.0f), k_clear_color(0.0f), k_pass_vp_size(0.0f)
{
    SetDefaults();
}
}

namespace NRadEngine {
inline void SGPerPassUniforms::SetDefaults()
{
    k_rt_size = C2Vector(0.0f, 0.0f);
    k_inverse_rt_size = C2Vector(0.0f, 0.0f);
    k_shadow_map_rendering = 0;
    k_instance_vis_idx = GetInstanceVisIndexMain(0);
    k_rt_num_samples = 1;
    k_rt_num_fragments = 1;
    k_per_pass_padding = 0;
}
}

namespace NRadEngine {
SGTransfUniforms::SGTransfUniforms() : _pad0(0)
{
    SetDefaults();
}
}

namespace NRadEngine {
inline void SGTransfUniforms::SetDefaults()
{
    k_transform = C44Matrix();
    k_prev_transform = C44Matrix();
    k_primary_dir_light_idx = 0xffffffff;
}
}

namespace NRadEngine {
SGShadowUniforms::SGShadowUniforms()
{
    SetDefaults();
}
}

namespace NRadEngine {
inline void SGShadowUniforms::SetDefaults()
{
    k_cascade_staggered = 0;
    k_cascade_num_cascades = 4;
}
}

namespace NRadEngine {
SGReflectionProbeUniforms::SGReflectionProbeUniforms()
{
    SetDefaults();
}
}

namespace NRadEngine {
inline void SGReflectionProbeUniforms::SetDefaults()
{
    k_probe_index = 0;
    k_light_mask = 1;
    k_lightmap_index = 0;
    k_dirlight_mask = 0xffffffff;
}
}

namespace NRadEngine {
SGLightShaftUniforms::SGLightShaftUniforms()
    : k_light_pos(0.0f), k_light_dir(0.0f), k_light_maxdist_maxdot(0.0f), k_left_dir(0.0f), k_right_dir(0.0f)
    , k_light_camfade_pos_a(0.0f), k_light_camfade_pos_b(0.0f), _lshaft_pad0(0)
    , k_p0(0.0f), k_p1(0.0f), k_p2(0.0f), k_p3(0.0f), k_p4(0.0f), k_p5(0.0f)
    , k_v0(0.0f), k_v1(0.0f), k_v2(0.0f), k_v3(0.0f), k_v4(0.0f), k_v5(0.0f), k_v6(0.0f), k_v7(0.0f)
    , k_intensity(0.0f)
{
    SetDefaults();
}
}

namespace NRadEngine {
inline void SGLightShaftUniforms::SetDefaults()
{
    k_intensity = C4Vector::one;
    k_ls_smapidx = -1.0f;
    k_ls_shadowscale = 1.0f;
}
}

namespace NRadEngine {
SGAirLightUniforms::SGAirLightUniforms() : k_light_pos(0.0f), k_light_dir(0.0f), k_light_color(0.0f)
{
    SetDefaults();
}
}

namespace NRadEngine {
inline void SGAirLightUniforms::SetDefaults() { k_light_color = C3Vector::one; }
}

namespace NRadEngine {
SGIrradianceUniforms::SGIrradianceUniforms() : k_irradiance_padding(0)
{
    SetDefaults();
}
}

namespace NRadEngine {
void SGIrradianceUniforms::SetDefaults()
{
    k_irradiance_transform = C44Matrix(C33Matrix());
    k_irradiance_dirlight_influence = 0;
    k_irradiance_dirlight_idx = 0xffffffff;
    k_irradiance_volume_idx = 0xffffffff;
    k_irradiance_padding = 0;
}
}

namespace NRadEngine {
void SGIrradianceUniforms::Set(const SGIrradianceQuery &query)
{
    k_irradiance_transform = query.irradiancetransform;
    k_irradiance_dirlight_influence = query.dirlightinfluencetype;
    k_irradiance_dirlight_idx = query.dirlightidx;
    k_irradiance_volume_idx = query.volumeindex;
}
}

namespace NRadEngine {
void SGForwardLight::Reset()
{
    const C4HVector zero(C4Vector(0.0f));
    color_attenmethod = zero;
    flags_lightmask = 0;
}
}

namespace NRadEngine {
inline C2HVector::C2HVector(const C2Vector &vec) {
    r16_store(vec.x, &x);
    r16_store(vec.y, &y);
}
void SGForwardLight::SetFromLightParams(const SGLightParams &params, float camerafade, float shadowstrength, unsigned int shadowmapindex) {
    pos = params.pos;
    color_attenmethod = C4Vector(params.primarycolor * camerafade, params.attenmethod);
    offsetstart_offsetdist = C2Vector(params.lightoffsetstart, params.lightoffsetdist);
    float faderangeoffset = 1.0f / CMath::Pow(params.attenuation.w, params.attenmethod);
    if (params.attenmethod == 0.0f)
        faderangeoffset = params.attenuation.w;
    maxrange_faderangeoffset = C2Vector(params.attenuation.z, faderangeoffset);
    direction_shadowstrength = C4Vector(-params.direction, shadowstrength);
    unsigned short falloffh;
    r16_store(params.falloff, &falloffh);
    falloff_shadowmapindex = (shadowmapindex << 16) | falloffh;
    penumbra = params.penumbra;
    unsigned int flags_ = 0;
    if (params.options.True(eEnableDiffuse)) flags_ |= 1;
    if (params.options.True(eEnableSpecular)) flags_ |= 2;
    if (params.options.True(eUseFog)) flags_ |= 4;
    if (params.options.True(eLightOpaques)) flags_ |= 8;
    if (params.options.True(eLightTransparents)) flags_ |= 0x10;
    if (params.options.True(eLightParticles)) flags_ |= 0x20;
    if (params.options.True(eBakeShadow)) flags_ |= 0x40;
    if (params.options.True(eCastShadows)) flags_ |= 0x80;
    flags_ |= params.lightmask << 16;
    flags_lightmask = flags_;
}
}
namespace NRadEngine {
inline void SGForwardLight::SetFromLight(const CGLight &light, float camerafade, float shadowstrength, unsigned int shadowmapindex) {
    SetFromLightParams(light.LightParams(), camerafade, shadowstrength, shadowmapindex);
}
}

namespace NRadEngine {
void SGForwardLight::SetFromLight(const CGLightInstance *light, float camerafade) {
    const CGLight &lightdata = light->Light();
    float shadowstrength = light->ShadowStrength();
    if (!light->NeedsShadowDraw() || light->ShadowMapIndex() == 0xffffffff)
        shadowstrength = 0.0f;
    SetFromLight(lightdata, camerafade, shadowstrength, light->ShadowMapIndex());
    if (lightdata.Type() == 2) {
        const unsigned int dirlightindex = light->DirLightIndex();
        std::memcpy(&penumbra, &dirlightindex, sizeof(dirlightindex));
    }
}
}

namespace NRadEngine {
static unsigned short HalfBits(float val)
{
    unsigned int u;
    std::memcpy(&u, &val, sizeof(u));
    unsigned int signless = u & 0x7fffffffu;
    unsigned int gt = signless >= 0x47800000u ? 1u : 0u;
    unsigned int mask = gt - 1u;
    unsigned int res = ((signless * 8u + 0x40000000u) & mask) | (~mask & 0x7bff0000u) | (u & 0x80000000u);
    unsigned int ge = signless >= 0x38000000u ? 1u : 0u;
    res *= ge;
    return static_cast<unsigned short>(res >> 16);
}

void SGAreaLight::SetFromLight(const CGAreaLightInstance *light)
{
    const SGAreaLightParams &params = light->light;

    type = params.type;
    position = params.position;
    primarycolor = params.primarycolor;
    unsigned short h[3];
    h[0] = HalfBits(0.0f);
    h[1] = HalfBits(0.0f);
    h[2] = HalfBits(0.0f);
    std::memcpy(&secondarycolor, h, sizeof(h));
    customa = params.customa;
    customb = params.customb;
    forwarddir = params.forwarddir;
    rightdir = params.rightdir;
    updir = params.updir;
}
}

namespace NRadEngine {
int SGForwardLight::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, pos, RAD_SYM("pos")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags_lightmask, RAD_SYM("flags_lightmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, color_attenmethod, RAD_SYM("color_attenmethod")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsetstart_offsetdist, RAD_SYM("offsetstart_offsetdist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxrange_faderangeoffset, RAD_SYM("maxrange_faderangeoffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, direction_shadowstrength, RAD_SYM("direction_shadowstrength")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, falloff_shadowmapindex, RAD_SYM("falloff_shadowmapindex")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, penumbra, RAD_SYM("penumbra")));
    return 0;
}
}
