#pragma once
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/gs/cgbuffer.h"
namespace NRadEngine {
class CAllocator; struct SGThreadContext; class CGSComputeContext; enum EBufferLifetime : int;
template <class T0> class CGEngineUniforms {
public:
    T0 uniforms;
    CGBuffer buffer;
    void Initialize(CAllocator &, EBufferLifetime);
    void Shutdown();
    void Bind(SGThreadContext &, unsigned int) const;
    void Bind(CGSComputeContext &) const;
    void SetData();
    T0 &Uniforms();
    const T0 &Uniforms() const;
    CGBuffer &ConstantBuffer();
    const CGBuffer &ConstantBuffer() const;
};
}

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/halfvectors.h"
#include <stddef.h>
namespace NRadEngine { class C33Matrix; }
namespace NRadEngine { struct S33MatrixUniform; }
namespace NRadEngine { struct SGLightParams; }
namespace NRadEngine { class CGLight; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { enum EUpdateFrequency : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { struct SGTransfUniforms; }
namespace NRadEngine { struct SGReflectionProbeUniforms; }
namespace NRadEngine { struct SGIrradianceQuery; }
namespace NRadEngine { class CGAreaLightInstance; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine {
struct S33MatrixUniform {
public:
    ::NRadEngine::C3Vector r0;
    ::NRadEngine::SPad<4> _pad0;
    ::NRadEngine::C3Vector r1;
    ::NRadEngine::SPad<4> _pad1;
    ::NRadEngine::C3Vector r2;
    ::NRadEngine::SPad<4> _pad2;
    S33MatrixUniform(::NRadEngine::C33Matrix);
    unsigned int operator==(const ::NRadEngine::S33MatrixUniform &);
};
}
static_assert(sizeof(::NRadEngine::S33MatrixUniform) == 48, "sizeof NRadEngine::S33MatrixUniform");
static_assert(offsetof(::NRadEngine::S33MatrixUniform, r0) == 0, "offsetof NRadEngine::S33MatrixUniform::r0");
static_assert(offsetof(::NRadEngine::S33MatrixUniform, _pad0) == 12, "offsetof NRadEngine::S33MatrixUniform::_pad0");
static_assert(offsetof(::NRadEngine::S33MatrixUniform, r1) == 16, "offsetof NRadEngine::S33MatrixUniform::r1");
static_assert(offsetof(::NRadEngine::S33MatrixUniform, _pad1) == 28, "offsetof NRadEngine::S33MatrixUniform::_pad1");
static_assert(offsetof(::NRadEngine::S33MatrixUniform, r2) == 32, "offsetof NRadEngine::S33MatrixUniform::r2");
static_assert(offsetof(::NRadEngine::S33MatrixUniform, _pad2) == 44, "offsetof NRadEngine::S33MatrixUniform::_pad2");
namespace NRadEngine {
struct SGForwardLight {
public:
    ::NRadEngine::C3Vector pos;
    unsigned int flags_lightmask = 0;
    ::NRadEngine::C4HVector color_attenmethod;
    ::NRadEngine::C2HVector offsetstart_offsetdist;
    ::NRadEngine::C2HVector maxrange_faderangeoffset;
    ::NRadEngine::C4HVector direction_shadowstrength;
    unsigned int falloff_shadowmapindex;
    ::NRadEngine::C2HVector penumbra;
    void Reset();
    void SetFromLightParams(const ::NRadEngine::SGLightParams &, float, float, unsigned int);
    void SetFromLight(const ::NRadEngine::CGLight &, float, float, unsigned int);
    void SetFromLight(const ::NRadEngine::CGLightInstance *, float);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGForwardLight) == 48, "sizeof NRadEngine::SGForwardLight");
static_assert(offsetof(::NRadEngine::SGForwardLight, pos) == 0, "offsetof NRadEngine::SGForwardLight::pos");
static_assert(offsetof(::NRadEngine::SGForwardLight, flags_lightmask) == 12, "offsetof NRadEngine::SGForwardLight::flags_lightmask");
static_assert(offsetof(::NRadEngine::SGForwardLight, color_attenmethod) == 16, "offsetof NRadEngine::SGForwardLight::color_attenmethod");
static_assert(offsetof(::NRadEngine::SGForwardLight, offsetstart_offsetdist) == 24, "offsetof NRadEngine::SGForwardLight::offsetstart_offsetdist");
static_assert(offsetof(::NRadEngine::SGForwardLight, maxrange_faderangeoffset) == 28, "offsetof NRadEngine::SGForwardLight::maxrange_faderangeoffset");
static_assert(offsetof(::NRadEngine::SGForwardLight, direction_shadowstrength) == 32, "offsetof NRadEngine::SGForwardLight::direction_shadowstrength");
static_assert(offsetof(::NRadEngine::SGForwardLight, falloff_shadowmapindex) == 40, "offsetof NRadEngine::SGForwardLight::falloff_shadowmapindex");
static_assert(offsetof(::NRadEngine::SGForwardLight, penumbra) == 44, "offsetof NRadEngine::SGForwardLight::penumbra");
namespace NRadEngine {
struct SGPerFrameUniforms {
public:
    float k_time0_1;
    float k_time0_X;
    float k_zero;
    unsigned int k_enable_prepass;
    unsigned int k_neo_mode;
    ::NRadEngine::C3Vector k_world_ambient;
    ::NRadEngine::C3Vector k_world_ambient_spec;
    unsigned int k_lowres_depth_idx;
    ::NRadEngine::C3Vector k_world_ambient_irradiance;
    float k_blur_amount;
    float k_near_depth;
    float k_focus_near_depth;
    float k_focus_far_depth;
    float k_far_depth;
    ::NRadEngine::C3Vector k_chromatic_rgb_shift;
    float k_chromatic_strength_offset;
    float k_chromatic_radius_scale;
    float k_chromatic_dof_scale;
    float k_hable_denominator;
    float k_aces_scale;
    float k_shoulder_strength;
    float k_linear_strength;
    float k_linear_angle;
    float k_toe_strength;
    float k_white_point;
    float k_exposure;
    float k_enable_auto_exposure;
    float k_auto_exposure_key_value;
    float k_auto_exposure_min;
    float k_auto_exposure_max;
    float k_exposure_offset;
    float k_bloom_magnitude;
    float k_prev_time0_x;
    float k_bloom_exposure;
    float k_bloom_spread;
    float k_fog_density;
    ::NRadEngine::C4Vector k_fog_color;
    ::NRadEngine::C4Vector k_fog_depth;
    ::NRadEngine::C4Vector k_fog_low_color;
    ::NRadEngine::C4Vector k_fog_hi_color;
    ::NRadEngine::C3Vector k_screen_tint;
    float k_saturation;
    ::NRadEngine::C3Vector k_saturation_levels;
    float k_color_inversion;
    float k_tess_smooth_alpha;
    float k_displace_max_distance;
    float k_pixels_per_triangle;
    float k_tess_start_fade_dist;
    float k_tess_end_fade_dist;
    float k_lens_flare_threshold;
    float k_lens_flare_magnitude;
    float k_lens_dirt_magnitude;
    float k_lens_dirt_level;
    float k_vignette_curve;
    float k_vignette_exposure_offset;
    float k_distortion_amount;
    float k_fog_blur_amount;
    float k_alt_blur_amount;
    float k_alt_near_depth;
    float k_alt_focus_near_depth;
    float k_alt_focus_far_depth;
    float k_alt_far_depth;
    float k_film_grain_color_min;
    float k_film_grain_alpha;
    float k_film_grain_size;
    ::NRadEngine::C3Vector k_motion_blur_amount;
    ::NRadEngine::C4Vector k_rand;
    float k_alt_bloom_magnitude;
    float k_alt_bloom_exposure;
    float k_alt_lens_flare_threshold;
    float k_alt_lens_flare_magnitude;
    float k_alt_lens_dirt_magnitude;
    float k_alt_lens_dirt_level;
    unsigned int k_enable_vr;
    unsigned int k_num_area_lights;
    ::NRadEngine::C4Vector k_alt_fog_color;
    ::NRadEngine::C4Vector k_alt_fog_depth;
    ::NRadEngine::C4Vector k_alt_fog_low_color;
    ::NRadEngine::C4Vector k_alt_fog_hi_color;
    float k_alt_fog_height_power;
    float k_alt_fog_blur_amount;
    float k_alt_distortion_amount;
    float k_alt_exposure_offset;
    ::NRadEngine::C3Vector k_alt_screen_tint;
    float k_alt_saturation;
    ::NRadEngine::C3Vector k_alt_saturation_levels;
    float k_alt_color_inversion;
    float k_alt_film_grain_color_min;
    float k_alt_film_grain_alpha;
    float k_alt_film_grain_size;
    float k_foliage_animation_intensity;
    ::NRadEngine::C3Vector k_color_offset_low;
    float k_color_offset_center;
    ::NRadEngine::C3Vector k_color_offset_mid;
    unsigned int k_dbg_color_grading;
    ::NRadEngine::C3Vector k_color_offset_high;
    unsigned int k_color_preserve_luminance;
    unsigned int k_dbg_visualize_cascades;
    unsigned int k_dbg_vis_mode;
    unsigned int k_enable_alt_fx;
    unsigned int k_enable_material_switch;
    float k_display_gamma;
    ::NRadEngine::C2Vector k_display_size;
    unsigned int k_dbg_flags;
    float k_alt_vignette_curve;
    float k_alt_vignette_exposure_offset;
    float k_chromatic_strength_curve;
    float k_dbg_distance_metric;
    ::NRadEngine::C3Vector k_alt_chromatic_rgb_shift;
    float k_alt_chromatic_strength_offset;
    float k_alt_chromatic_strength_curve;
    float k_alt_chromatic_radius_scale;
    float k_alt_chromatic_dof_scale;
    unsigned int k_num_x_clusters;
    unsigned int k_num_xy_clusters;
    float k_cascade_fade_dist;
    float k_cascade_fade_dist_start;
    unsigned int k_cascade_blend_edges;
    ::NRadEngine::C4Vector k_dbg_reals;
    ::NRadEngine::C4Vector k_sgopts;
    float k_ggx_irradiance_intensity;
    float k_cloth_irradiance_intensity;
    float k_skin_irradiance_intensity;
    float k_hair_irradiance_intensity;
    ::NRadEngine::SGForwardLight k_primary_dir_light;
    ::NRadEngine::SGForwardLight k_irradiance_dir_lights[32];
    ::NRadEngine::C4Vector k_sg_lobedirs[9];
    float k_outline_intensity;
    float k_outline_shadow_intensity;
    ::NRadEngine::C2Vector k_outline_shadow_offset;
    ::NRadEngine::C4Vector k_outline_channel0;
    ::NRadEngine::C4Vector k_outline_channel1;
    ::NRadEngine::C4Vector k_outline_channel2;
    ::NRadEngine::C4Vector k_outline_channel3;
    ::NRadEngine::C4Vector k_outline_inv_fade_dist;
    ::NRadEngine::C4Vector k_outline_fade_ends;
    unsigned int k_irrvol_dlshadow_bake_flags;
    static const ::NRadEngine::EUpdateFrequency frequency;
    static ::NRadEngine::CSymbol64 ID();
    SGPerFrameUniforms();
    void SetDefaults();
    void SetFromFSEffectSettings(const ::NRadEngine::CGFullScreenEffectSettings &);
};
}
static_assert(sizeof(::NRadEngine::SGPerFrameUniforms) == 2580, "sizeof NRadEngine::SGPerFrameUniforms");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_time0_1) == 0, "offsetof NRadEngine::SGPerFrameUniforms::k_time0_1");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_time0_X) == 4, "offsetof NRadEngine::SGPerFrameUniforms::k_time0_X");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_zero) == 8, "offsetof NRadEngine::SGPerFrameUniforms::k_zero");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_enable_prepass) == 12, "offsetof NRadEngine::SGPerFrameUniforms::k_enable_prepass");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_neo_mode) == 16, "offsetof NRadEngine::SGPerFrameUniforms::k_neo_mode");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_world_ambient) == 20, "offsetof NRadEngine::SGPerFrameUniforms::k_world_ambient");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_world_ambient_spec) == 32, "offsetof NRadEngine::SGPerFrameUniforms::k_world_ambient_spec");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_lowres_depth_idx) == 44, "offsetof NRadEngine::SGPerFrameUniforms::k_lowres_depth_idx");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_world_ambient_irradiance) == 48, "offsetof NRadEngine::SGPerFrameUniforms::k_world_ambient_irradiance");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_blur_amount) == 60, "offsetof NRadEngine::SGPerFrameUniforms::k_blur_amount");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_near_depth) == 64, "offsetof NRadEngine::SGPerFrameUniforms::k_near_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_focus_near_depth) == 68, "offsetof NRadEngine::SGPerFrameUniforms::k_focus_near_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_focus_far_depth) == 72, "offsetof NRadEngine::SGPerFrameUniforms::k_focus_far_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_far_depth) == 76, "offsetof NRadEngine::SGPerFrameUniforms::k_far_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_chromatic_rgb_shift) == 80, "offsetof NRadEngine::SGPerFrameUniforms::k_chromatic_rgb_shift");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_chromatic_strength_offset) == 92, "offsetof NRadEngine::SGPerFrameUniforms::k_chromatic_strength_offset");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_chromatic_radius_scale) == 96, "offsetof NRadEngine::SGPerFrameUniforms::k_chromatic_radius_scale");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_chromatic_dof_scale) == 100, "offsetof NRadEngine::SGPerFrameUniforms::k_chromatic_dof_scale");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_hable_denominator) == 104, "offsetof NRadEngine::SGPerFrameUniforms::k_hable_denominator");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_aces_scale) == 108, "offsetof NRadEngine::SGPerFrameUniforms::k_aces_scale");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_shoulder_strength) == 112, "offsetof NRadEngine::SGPerFrameUniforms::k_shoulder_strength");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_linear_strength) == 116, "offsetof NRadEngine::SGPerFrameUniforms::k_linear_strength");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_linear_angle) == 120, "offsetof NRadEngine::SGPerFrameUniforms::k_linear_angle");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_toe_strength) == 124, "offsetof NRadEngine::SGPerFrameUniforms::k_toe_strength");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_white_point) == 128, "offsetof NRadEngine::SGPerFrameUniforms::k_white_point");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_exposure) == 132, "offsetof NRadEngine::SGPerFrameUniforms::k_exposure");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_enable_auto_exposure) == 136, "offsetof NRadEngine::SGPerFrameUniforms::k_enable_auto_exposure");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_auto_exposure_key_value) == 140, "offsetof NRadEngine::SGPerFrameUniforms::k_auto_exposure_key_value");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_auto_exposure_min) == 144, "offsetof NRadEngine::SGPerFrameUniforms::k_auto_exposure_min");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_auto_exposure_max) == 148, "offsetof NRadEngine::SGPerFrameUniforms::k_auto_exposure_max");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_exposure_offset) == 152, "offsetof NRadEngine::SGPerFrameUniforms::k_exposure_offset");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_bloom_magnitude) == 156, "offsetof NRadEngine::SGPerFrameUniforms::k_bloom_magnitude");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_prev_time0_x) == 160, "offsetof NRadEngine::SGPerFrameUniforms::k_prev_time0_x");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_bloom_exposure) == 164, "offsetof NRadEngine::SGPerFrameUniforms::k_bloom_exposure");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_bloom_spread) == 168, "offsetof NRadEngine::SGPerFrameUniforms::k_bloom_spread");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_fog_density) == 172, "offsetof NRadEngine::SGPerFrameUniforms::k_fog_density");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_fog_color) == 176, "offsetof NRadEngine::SGPerFrameUniforms::k_fog_color");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_fog_depth) == 192, "offsetof NRadEngine::SGPerFrameUniforms::k_fog_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_fog_low_color) == 208, "offsetof NRadEngine::SGPerFrameUniforms::k_fog_low_color");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_fog_hi_color) == 224, "offsetof NRadEngine::SGPerFrameUniforms::k_fog_hi_color");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_screen_tint) == 240, "offsetof NRadEngine::SGPerFrameUniforms::k_screen_tint");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_saturation) == 252, "offsetof NRadEngine::SGPerFrameUniforms::k_saturation");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_saturation_levels) == 256, "offsetof NRadEngine::SGPerFrameUniforms::k_saturation_levels");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_color_inversion) == 268, "offsetof NRadEngine::SGPerFrameUniforms::k_color_inversion");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_tess_smooth_alpha) == 272, "offsetof NRadEngine::SGPerFrameUniforms::k_tess_smooth_alpha");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_displace_max_distance) == 276, "offsetof NRadEngine::SGPerFrameUniforms::k_displace_max_distance");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_pixels_per_triangle) == 280, "offsetof NRadEngine::SGPerFrameUniforms::k_pixels_per_triangle");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_tess_start_fade_dist) == 284, "offsetof NRadEngine::SGPerFrameUniforms::k_tess_start_fade_dist");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_tess_end_fade_dist) == 288, "offsetof NRadEngine::SGPerFrameUniforms::k_tess_end_fade_dist");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_lens_flare_threshold) == 292, "offsetof NRadEngine::SGPerFrameUniforms::k_lens_flare_threshold");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_lens_flare_magnitude) == 296, "offsetof NRadEngine::SGPerFrameUniforms::k_lens_flare_magnitude");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_lens_dirt_magnitude) == 300, "offsetof NRadEngine::SGPerFrameUniforms::k_lens_dirt_magnitude");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_lens_dirt_level) == 304, "offsetof NRadEngine::SGPerFrameUniforms::k_lens_dirt_level");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_vignette_curve) == 308, "offsetof NRadEngine::SGPerFrameUniforms::k_vignette_curve");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_vignette_exposure_offset) == 312, "offsetof NRadEngine::SGPerFrameUniforms::k_vignette_exposure_offset");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_distortion_amount) == 316, "offsetof NRadEngine::SGPerFrameUniforms::k_distortion_amount");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_fog_blur_amount) == 320, "offsetof NRadEngine::SGPerFrameUniforms::k_fog_blur_amount");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_blur_amount) == 324, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_blur_amount");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_near_depth) == 328, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_near_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_focus_near_depth) == 332, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_focus_near_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_focus_far_depth) == 336, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_focus_far_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_far_depth) == 340, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_far_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_film_grain_color_min) == 344, "offsetof NRadEngine::SGPerFrameUniforms::k_film_grain_color_min");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_film_grain_alpha) == 348, "offsetof NRadEngine::SGPerFrameUniforms::k_film_grain_alpha");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_film_grain_size) == 352, "offsetof NRadEngine::SGPerFrameUniforms::k_film_grain_size");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_motion_blur_amount) == 356, "offsetof NRadEngine::SGPerFrameUniforms::k_motion_blur_amount");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_rand) == 368, "offsetof NRadEngine::SGPerFrameUniforms::k_rand");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_bloom_magnitude) == 384, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_bloom_magnitude");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_bloom_exposure) == 388, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_bloom_exposure");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_lens_flare_threshold) == 392, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_lens_flare_threshold");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_lens_flare_magnitude) == 396, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_lens_flare_magnitude");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_lens_dirt_magnitude) == 400, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_lens_dirt_magnitude");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_lens_dirt_level) == 404, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_lens_dirt_level");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_enable_vr) == 408, "offsetof NRadEngine::SGPerFrameUniforms::k_enable_vr");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_num_area_lights) == 412, "offsetof NRadEngine::SGPerFrameUniforms::k_num_area_lights");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_fog_color) == 416, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_fog_color");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_fog_depth) == 432, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_fog_depth");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_fog_low_color) == 448, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_fog_low_color");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_fog_hi_color) == 464, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_fog_hi_color");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_fog_height_power) == 480, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_fog_height_power");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_fog_blur_amount) == 484, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_fog_blur_amount");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_distortion_amount) == 488, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_distortion_amount");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_exposure_offset) == 492, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_exposure_offset");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_screen_tint) == 496, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_screen_tint");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_saturation) == 508, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_saturation");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_saturation_levels) == 512, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_saturation_levels");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_color_inversion) == 524, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_color_inversion");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_film_grain_color_min) == 528, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_film_grain_color_min");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_film_grain_alpha) == 532, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_film_grain_alpha");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_film_grain_size) == 536, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_film_grain_size");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_foliage_animation_intensity) == 540, "offsetof NRadEngine::SGPerFrameUniforms::k_foliage_animation_intensity");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_color_offset_low) == 544, "offsetof NRadEngine::SGPerFrameUniforms::k_color_offset_low");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_color_offset_center) == 556, "offsetof NRadEngine::SGPerFrameUniforms::k_color_offset_center");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_color_offset_mid) == 560, "offsetof NRadEngine::SGPerFrameUniforms::k_color_offset_mid");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_dbg_color_grading) == 572, "offsetof NRadEngine::SGPerFrameUniforms::k_dbg_color_grading");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_color_offset_high) == 576, "offsetof NRadEngine::SGPerFrameUniforms::k_color_offset_high");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_color_preserve_luminance) == 588, "offsetof NRadEngine::SGPerFrameUniforms::k_color_preserve_luminance");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_dbg_visualize_cascades) == 592, "offsetof NRadEngine::SGPerFrameUniforms::k_dbg_visualize_cascades");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_dbg_vis_mode) == 596, "offsetof NRadEngine::SGPerFrameUniforms::k_dbg_vis_mode");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_enable_alt_fx) == 600, "offsetof NRadEngine::SGPerFrameUniforms::k_enable_alt_fx");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_enable_material_switch) == 604, "offsetof NRadEngine::SGPerFrameUniforms::k_enable_material_switch");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_display_gamma) == 608, "offsetof NRadEngine::SGPerFrameUniforms::k_display_gamma");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_display_size) == 612, "offsetof NRadEngine::SGPerFrameUniforms::k_display_size");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_dbg_flags) == 620, "offsetof NRadEngine::SGPerFrameUniforms::k_dbg_flags");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_vignette_curve) == 624, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_vignette_curve");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_vignette_exposure_offset) == 628, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_vignette_exposure_offset");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_chromatic_strength_curve) == 632, "offsetof NRadEngine::SGPerFrameUniforms::k_chromatic_strength_curve");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_dbg_distance_metric) == 636, "offsetof NRadEngine::SGPerFrameUniforms::k_dbg_distance_metric");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_chromatic_rgb_shift) == 640, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_chromatic_rgb_shift");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_chromatic_strength_offset) == 652, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_chromatic_strength_offset");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_chromatic_strength_curve) == 656, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_chromatic_strength_curve");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_chromatic_radius_scale) == 660, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_chromatic_radius_scale");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_alt_chromatic_dof_scale) == 664, "offsetof NRadEngine::SGPerFrameUniforms::k_alt_chromatic_dof_scale");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_num_x_clusters) == 668, "offsetof NRadEngine::SGPerFrameUniforms::k_num_x_clusters");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_num_xy_clusters) == 672, "offsetof NRadEngine::SGPerFrameUniforms::k_num_xy_clusters");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_cascade_fade_dist) == 676, "offsetof NRadEngine::SGPerFrameUniforms::k_cascade_fade_dist");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_cascade_fade_dist_start) == 680, "offsetof NRadEngine::SGPerFrameUniforms::k_cascade_fade_dist_start");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_cascade_blend_edges) == 684, "offsetof NRadEngine::SGPerFrameUniforms::k_cascade_blend_edges");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_dbg_reals) == 688, "offsetof NRadEngine::SGPerFrameUniforms::k_dbg_reals");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_sgopts) == 704, "offsetof NRadEngine::SGPerFrameUniforms::k_sgopts");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_ggx_irradiance_intensity) == 720, "offsetof NRadEngine::SGPerFrameUniforms::k_ggx_irradiance_intensity");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_cloth_irradiance_intensity) == 724, "offsetof NRadEngine::SGPerFrameUniforms::k_cloth_irradiance_intensity");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_skin_irradiance_intensity) == 728, "offsetof NRadEngine::SGPerFrameUniforms::k_skin_irradiance_intensity");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_hair_irradiance_intensity) == 732, "offsetof NRadEngine::SGPerFrameUniforms::k_hair_irradiance_intensity");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_primary_dir_light) == 736, "offsetof NRadEngine::SGPerFrameUniforms::k_primary_dir_light");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_irradiance_dir_lights) == 784, "offsetof NRadEngine::SGPerFrameUniforms::k_irradiance_dir_lights");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_sg_lobedirs) == 2320, "offsetof NRadEngine::SGPerFrameUniforms::k_sg_lobedirs");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_intensity) == 2464, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_intensity");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_shadow_intensity) == 2468, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_shadow_intensity");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_shadow_offset) == 2472, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_shadow_offset");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_channel0) == 2480, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_channel0");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_channel1) == 2496, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_channel1");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_channel2) == 2512, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_channel2");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_channel3) == 2528, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_channel3");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_inv_fade_dist) == 2544, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_inv_fade_dist");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_outline_fade_ends) == 2560, "offsetof NRadEngine::SGPerFrameUniforms::k_outline_fade_ends");
static_assert(offsetof(::NRadEngine::SGPerFrameUniforms, k_irrvol_dlshadow_bake_flags) == 2576, "offsetof NRadEngine::SGPerFrameUniforms::k_irrvol_dlshadow_bake_flags");
namespace NRadEngine {
struct SGPerViewUniforms {
public:
    ::NRadEngine::C4Vector k_eye_position[2];
    ::NRadEngine::C3Vector k_eye_xaxis;
    ::NRadEngine::SPad<4> _pad1;
    ::NRadEngine::C3Vector k_eye_yaxis;
    ::NRadEngine::SPad<4> _pad2;
    ::NRadEngine::C3Vector k_eye_zaxis;
    unsigned int k_viewport_idx;
    ::NRadEngine::C44Matrix k_proj[2];
    ::NRadEngine::C44Matrix k_proj_inverse[2];
    ::NRadEngine::C44Matrix k_view[2];
    ::NRadEngine::C44Matrix k_view_inverse[2];
    ::NRadEngine::C44Matrix k_view_proj[2];
    ::NRadEngine::C44Matrix k_view_proj_inverse[2];
    ::NRadEngine::C44Matrix k_prev_proj[2];
    ::NRadEngine::C44Matrix k_prev_proj_inverse[2];
    ::NRadEngine::C44Matrix k_prev_view[2];
    ::NRadEngine::C44Matrix k_prev_view_proj[2];
    ::NRadEngine::C44Matrix k_prev_view_proj_inverse[2];
    float k_near_clip_plane;
    float k_far_clip_plane;
    float k_projection_a;
    float k_projection_b;
    ::NRadEngine::C2Vector k_vp_target_size;
    ::NRadEngine::C2Vector k_inv_vp_target_size;
    ::NRadEngine::C2Vector k_vp_size;
    ::NRadEngine::C2Vector k_inv_vp_size;
    ::NRadEngine::C2Vector k_vp_fraction;
    unsigned int k_is_vp_fractional;
    static const ::NRadEngine::EUpdateFrequency frequency;
    static ::NRadEngine::CSymbol64 ID();
    SGPerViewUniforms();
    void SetDefaults();
    void UpdateProjectionConstants();
};
}
static_assert(sizeof(::NRadEngine::SGPerViewUniforms) == 1548, "sizeof NRadEngine::SGPerViewUniforms");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_eye_position) == 0, "offsetof NRadEngine::SGPerViewUniforms::k_eye_position");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_eye_xaxis) == 32, "offsetof NRadEngine::SGPerViewUniforms::k_eye_xaxis");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, _pad1) == 44, "offsetof NRadEngine::SGPerViewUniforms::_pad1");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_eye_yaxis) == 48, "offsetof NRadEngine::SGPerViewUniforms::k_eye_yaxis");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, _pad2) == 60, "offsetof NRadEngine::SGPerViewUniforms::_pad2");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_eye_zaxis) == 64, "offsetof NRadEngine::SGPerViewUniforms::k_eye_zaxis");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_viewport_idx) == 76, "offsetof NRadEngine::SGPerViewUniforms::k_viewport_idx");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_proj) == 80, "offsetof NRadEngine::SGPerViewUniforms::k_proj");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_proj_inverse) == 208, "offsetof NRadEngine::SGPerViewUniforms::k_proj_inverse");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_view) == 336, "offsetof NRadEngine::SGPerViewUniforms::k_view");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_view_inverse) == 464, "offsetof NRadEngine::SGPerViewUniforms::k_view_inverse");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_view_proj) == 592, "offsetof NRadEngine::SGPerViewUniforms::k_view_proj");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_view_proj_inverse) == 720, "offsetof NRadEngine::SGPerViewUniforms::k_view_proj_inverse");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_prev_proj) == 848, "offsetof NRadEngine::SGPerViewUniforms::k_prev_proj");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_prev_proj_inverse) == 976, "offsetof NRadEngine::SGPerViewUniforms::k_prev_proj_inverse");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_prev_view) == 1104, "offsetof NRadEngine::SGPerViewUniforms::k_prev_view");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_prev_view_proj) == 1232, "offsetof NRadEngine::SGPerViewUniforms::k_prev_view_proj");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_prev_view_proj_inverse) == 1360, "offsetof NRadEngine::SGPerViewUniforms::k_prev_view_proj_inverse");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_near_clip_plane) == 1488, "offsetof NRadEngine::SGPerViewUniforms::k_near_clip_plane");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_far_clip_plane) == 1492, "offsetof NRadEngine::SGPerViewUniforms::k_far_clip_plane");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_projection_a) == 1496, "offsetof NRadEngine::SGPerViewUniforms::k_projection_a");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_projection_b) == 1500, "offsetof NRadEngine::SGPerViewUniforms::k_projection_b");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_vp_target_size) == 1504, "offsetof NRadEngine::SGPerViewUniforms::k_vp_target_size");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_inv_vp_target_size) == 1512, "offsetof NRadEngine::SGPerViewUniforms::k_inv_vp_target_size");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_vp_size) == 1520, "offsetof NRadEngine::SGPerViewUniforms::k_vp_size");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_inv_vp_size) == 1528, "offsetof NRadEngine::SGPerViewUniforms::k_inv_vp_size");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_vp_fraction) == 1536, "offsetof NRadEngine::SGPerViewUniforms::k_vp_fraction");
static_assert(offsetof(::NRadEngine::SGPerViewUniforms, k_is_vp_fractional) == 1544, "offsetof NRadEngine::SGPerViewUniforms::k_is_vp_fractional");
namespace NRadEngine {
struct SGPerPassUniforms {
public:
    ::NRadEngine::C2Vector k_rt_size;
    ::NRadEngine::C2Vector k_inverse_rt_size;
    unsigned int k_instance_vis_idx;
    unsigned int k_shadow_map_rendering;
    unsigned __int64 k_per_pass_padding;
    ::NRadEngine::C4Vector k_clear_color;
    unsigned int k_rt_num_samples;
    unsigned int k_rt_num_fragments;
    ::NRadEngine::C2Vector k_pass_vp_size;
    ::NRadEngine::C44Matrix k_pass_view_proj[2];
    static const ::NRadEngine::EUpdateFrequency frequency;
    static ::NRadEngine::CSymbol64 ID();
    SGPerPassUniforms();
    void SetDefaults();
};
}
static_assert(sizeof(::NRadEngine::SGPerPassUniforms) == 192, "sizeof NRadEngine::SGPerPassUniforms");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_rt_size) == 0, "offsetof NRadEngine::SGPerPassUniforms::k_rt_size");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_inverse_rt_size) == 8, "offsetof NRadEngine::SGPerPassUniforms::k_inverse_rt_size");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_instance_vis_idx) == 16, "offsetof NRadEngine::SGPerPassUniforms::k_instance_vis_idx");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_shadow_map_rendering) == 20, "offsetof NRadEngine::SGPerPassUniforms::k_shadow_map_rendering");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_per_pass_padding) == 24, "offsetof NRadEngine::SGPerPassUniforms::k_per_pass_padding");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_clear_color) == 32, "offsetof NRadEngine::SGPerPassUniforms::k_clear_color");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_rt_num_samples) == 48, "offsetof NRadEngine::SGPerPassUniforms::k_rt_num_samples");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_rt_num_fragments) == 52, "offsetof NRadEngine::SGPerPassUniforms::k_rt_num_fragments");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_pass_vp_size) == 56, "offsetof NRadEngine::SGPerPassUniforms::k_pass_vp_size");
static_assert(offsetof(::NRadEngine::SGPerPassUniforms, k_pass_view_proj) == 64, "offsetof NRadEngine::SGPerPassUniforms::k_pass_view_proj");
namespace NRadEngine {
struct SGTransfUniforms {
public:
    ::NRadEngine::C44Matrix k_transform;
    ::NRadEngine::C44Matrix k_prev_transform;
    unsigned int k_primary_dir_light_idx;
    ::NRadEngine::SPad<4> _pad0;
    static const ::NRadEngine::EUpdateFrequency frequency = (::NRadEngine::EUpdateFrequency)3;
    static ::NRadEngine::CSymbol64 ID();
    SGTransfUniforms();
    void SetDefaults();
    unsigned int operator==(const ::NRadEngine::SGTransfUniforms &);
};
}
static_assert(sizeof(::NRadEngine::SGTransfUniforms) == 136, "sizeof NRadEngine::SGTransfUniforms");
static_assert(offsetof(::NRadEngine::SGTransfUniforms, k_transform) == 0, "offsetof NRadEngine::SGTransfUniforms::k_transform");
static_assert(offsetof(::NRadEngine::SGTransfUniforms, k_prev_transform) == 64, "offsetof NRadEngine::SGTransfUniforms::k_prev_transform");
static_assert(offsetof(::NRadEngine::SGTransfUniforms, k_primary_dir_light_idx) == 128, "offsetof NRadEngine::SGTransfUniforms::k_primary_dir_light_idx");
static_assert(offsetof(::NRadEngine::SGTransfUniforms, _pad0) == 132, "offsetof NRadEngine::SGTransfUniforms::_pad0");
namespace NRadEngine {
struct SGShadowUniforms {
public:
    ::NRadEngine::C44Matrix k_cascade_mats[2];
    ::NRadEngine::C44Matrix k_shadow_mats[16];
    float k_cascade_splits[4];
    ::NRadEngine::C4Vector k_cascade_offsets[8];
    ::NRadEngine::C4Vector k_cascade_scales[8];
    ::NRadEngine::C4Vector k_shadow_near_clip[16];
    unsigned int k_cascade_staggered;
    unsigned int k_cascade_num_cascades;
    static const ::NRadEngine::EUpdateFrequency frequency;
    static ::NRadEngine::CSymbol64 ID();
    SGShadowUniforms();
    void SetDefaults();
};
}
static_assert(sizeof(::NRadEngine::SGShadowUniforms) == 1688, "sizeof NRadEngine::SGShadowUniforms");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_cascade_mats) == 0, "offsetof NRadEngine::SGShadowUniforms::k_cascade_mats");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_shadow_mats) == 128, "offsetof NRadEngine::SGShadowUniforms::k_shadow_mats");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_cascade_splits) == 1152, "offsetof NRadEngine::SGShadowUniforms::k_cascade_splits");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_cascade_offsets) == 1168, "offsetof NRadEngine::SGShadowUniforms::k_cascade_offsets");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_cascade_scales) == 1296, "offsetof NRadEngine::SGShadowUniforms::k_cascade_scales");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_shadow_near_clip) == 1424, "offsetof NRadEngine::SGShadowUniforms::k_shadow_near_clip");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_cascade_staggered) == 1680, "offsetof NRadEngine::SGShadowUniforms::k_cascade_staggered");
static_assert(offsetof(::NRadEngine::SGShadowUniforms, k_cascade_num_cascades) == 1684, "offsetof NRadEngine::SGShadowUniforms::k_cascade_num_cascades");
namespace NRadEngine {
struct SGReflectionProbeUniforms {
public:
    unsigned int k_probe_index;
    unsigned int k_light_mask;
    unsigned int k_lightmap_index;
    unsigned int k_dirlight_mask;
    static const ::NRadEngine::EUpdateFrequency frequency = (::NRadEngine::EUpdateFrequency)6;
    static ::NRadEngine::CSymbol64 ID();
    SGReflectionProbeUniforms();
    void SetDefaults();
    unsigned int operator==(const ::NRadEngine::SGReflectionProbeUniforms &);
};
}
static_assert(sizeof(::NRadEngine::SGReflectionProbeUniforms) == 16, "sizeof NRadEngine::SGReflectionProbeUniforms");
static_assert(offsetof(::NRadEngine::SGReflectionProbeUniforms, k_probe_index) == 0, "offsetof NRadEngine::SGReflectionProbeUniforms::k_probe_index");
static_assert(offsetof(::NRadEngine::SGReflectionProbeUniforms, k_light_mask) == 4, "offsetof NRadEngine::SGReflectionProbeUniforms::k_light_mask");
static_assert(offsetof(::NRadEngine::SGReflectionProbeUniforms, k_lightmap_index) == 8, "offsetof NRadEngine::SGReflectionProbeUniforms::k_lightmap_index");
static_assert(offsetof(::NRadEngine::SGReflectionProbeUniforms, k_dirlight_mask) == 12, "offsetof NRadEngine::SGReflectionProbeUniforms::k_dirlight_mask");
namespace NRadEngine {
struct SGLightShaftUniforms {
public:
    ::NRadEngine::C44Matrix k_light_transform;
    float k_max_moveback_dist;
    float k_ls_shadowscale;
    float k_start_offset;
    float k_fadein_len;
    ::NRadEngine::C44Matrix k_lsproj;
    ::NRadEngine::C4Vector k_light_pos;
    ::NRadEngine::C4Vector k_light_dir;
    ::NRadEngine::C4Vector k_light_maxdist_maxdot;
    ::NRadEngine::C4Vector k_left_dir;
    ::NRadEngine::C4Vector k_right_dir;
    float k_ls_one_over_num_slices;
    float k_ls_num_slices;
    float k_ls_nearp;
    float k_ls_inner;
    float k_ls_outer;
    float k_ls_falloff;
    float k_ls_atten_mode;
    float k_ls_max_fade_range;
    float k_ls_start_atten;
    float k_ls_offset_start;
    float k_ls_offset_dist;
    float k_light_nearfade_amt;
    ::NRadEngine::C3Vector k_light_camfade_pos_a;
    float k_light_farfade_amt;
    ::NRadEngine::C3Vector k_light_camfade_pos_b;
    float k_light_nearfade_slope;
    float k_light_nearfade_offset;
    float k_light_farfade_slope;
    float k_light_farfade_offset;
    ::NRadEngine::SPad<4> _lshaft_pad0;
    ::NRadEngine::C4Vector k_p0;
    ::NRadEngine::C4Vector k_p1;
    ::NRadEngine::C4Vector k_p2;
    ::NRadEngine::C4Vector k_p3;
    ::NRadEngine::C4Vector k_p4;
    ::NRadEngine::C4Vector k_p5;
    ::NRadEngine::C4Vector k_v0;
    ::NRadEngine::C4Vector k_v1;
    ::NRadEngine::C4Vector k_v2;
    ::NRadEngine::C4Vector k_v3;
    ::NRadEngine::C4Vector k_v4;
    ::NRadEngine::C4Vector k_v5;
    ::NRadEngine::C4Vector k_v6;
    ::NRadEngine::C4Vector k_v7;
    ::NRadEngine::C4Vector k_intensity;
    float k_ls_smapidx;
    static const ::NRadEngine::EUpdateFrequency frequency = (::NRadEngine::EUpdateFrequency)3;
    static ::NRadEngine::CSymbol64 ID();
    SGLightShaftUniforms();
    void SetDefaults();
};
}
static_assert(sizeof(::NRadEngine::SGLightShaftUniforms) == 564, "sizeof NRadEngine::SGLightShaftUniforms");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_transform) == 0, "offsetof NRadEngine::SGLightShaftUniforms::k_light_transform");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_max_moveback_dist) == 64, "offsetof NRadEngine::SGLightShaftUniforms::k_max_moveback_dist");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_shadowscale) == 68, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_shadowscale");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_start_offset) == 72, "offsetof NRadEngine::SGLightShaftUniforms::k_start_offset");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_fadein_len) == 76, "offsetof NRadEngine::SGLightShaftUniforms::k_fadein_len");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_lsproj) == 80, "offsetof NRadEngine::SGLightShaftUniforms::k_lsproj");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_pos) == 144, "offsetof NRadEngine::SGLightShaftUniforms::k_light_pos");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_dir) == 160, "offsetof NRadEngine::SGLightShaftUniforms::k_light_dir");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_maxdist_maxdot) == 176, "offsetof NRadEngine::SGLightShaftUniforms::k_light_maxdist_maxdot");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_left_dir) == 192, "offsetof NRadEngine::SGLightShaftUniforms::k_left_dir");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_right_dir) == 208, "offsetof NRadEngine::SGLightShaftUniforms::k_right_dir");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_one_over_num_slices) == 224, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_one_over_num_slices");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_num_slices) == 228, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_num_slices");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_nearp) == 232, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_nearp");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_inner) == 236, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_inner");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_outer) == 240, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_outer");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_falloff) == 244, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_falloff");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_atten_mode) == 248, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_atten_mode");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_max_fade_range) == 252, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_max_fade_range");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_start_atten) == 256, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_start_atten");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_offset_start) == 260, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_offset_start");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_offset_dist) == 264, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_offset_dist");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_nearfade_amt) == 268, "offsetof NRadEngine::SGLightShaftUniforms::k_light_nearfade_amt");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_camfade_pos_a) == 272, "offsetof NRadEngine::SGLightShaftUniforms::k_light_camfade_pos_a");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_farfade_amt) == 284, "offsetof NRadEngine::SGLightShaftUniforms::k_light_farfade_amt");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_camfade_pos_b) == 288, "offsetof NRadEngine::SGLightShaftUniforms::k_light_camfade_pos_b");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_nearfade_slope) == 300, "offsetof NRadEngine::SGLightShaftUniforms::k_light_nearfade_slope");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_nearfade_offset) == 304, "offsetof NRadEngine::SGLightShaftUniforms::k_light_nearfade_offset");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_farfade_slope) == 308, "offsetof NRadEngine::SGLightShaftUniforms::k_light_farfade_slope");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_light_farfade_offset) == 312, "offsetof NRadEngine::SGLightShaftUniforms::k_light_farfade_offset");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, _lshaft_pad0) == 316, "offsetof NRadEngine::SGLightShaftUniforms::_lshaft_pad0");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_p0) == 320, "offsetof NRadEngine::SGLightShaftUniforms::k_p0");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_p1) == 336, "offsetof NRadEngine::SGLightShaftUniforms::k_p1");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_p2) == 352, "offsetof NRadEngine::SGLightShaftUniforms::k_p2");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_p3) == 368, "offsetof NRadEngine::SGLightShaftUniforms::k_p3");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_p4) == 384, "offsetof NRadEngine::SGLightShaftUniforms::k_p4");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_p5) == 400, "offsetof NRadEngine::SGLightShaftUniforms::k_p5");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v0) == 416, "offsetof NRadEngine::SGLightShaftUniforms::k_v0");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v1) == 432, "offsetof NRadEngine::SGLightShaftUniforms::k_v1");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v2) == 448, "offsetof NRadEngine::SGLightShaftUniforms::k_v2");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v3) == 464, "offsetof NRadEngine::SGLightShaftUniforms::k_v3");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v4) == 480, "offsetof NRadEngine::SGLightShaftUniforms::k_v4");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v5) == 496, "offsetof NRadEngine::SGLightShaftUniforms::k_v5");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v6) == 512, "offsetof NRadEngine::SGLightShaftUniforms::k_v6");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_v7) == 528, "offsetof NRadEngine::SGLightShaftUniforms::k_v7");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_intensity) == 544, "offsetof NRadEngine::SGLightShaftUniforms::k_intensity");
static_assert(offsetof(::NRadEngine::SGLightShaftUniforms, k_ls_smapidx) == 560, "offsetof NRadEngine::SGLightShaftUniforms::k_ls_smapidx");
namespace NRadEngine {
struct SGAirLightUniforms {
public:
    ::NRadEngine::C44Matrix k_light_transform;
    ::NRadEngine::C3Vector k_light_pos;
    float k_air_light_min_radius;
    ::NRadEngine::C3Vector k_light_dir;
    float k_light_nearfade_amt;
    ::NRadEngine::C3Vector k_light_color;
    float k_light_farfade_amt;
    float k_light_nearfade_slope;
    float k_light_nearfade_offset;
    float k_light_farfade_slope;
    float k_light_farfade_offset;
    static const ::NRadEngine::EUpdateFrequency frequency = (::NRadEngine::EUpdateFrequency)3;
    static ::NRadEngine::CSymbol64 ID();
    SGAirLightUniforms();
    void SetDefaults();
};
}
static_assert(sizeof(::NRadEngine::SGAirLightUniforms) == 128, "sizeof NRadEngine::SGAirLightUniforms");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_transform) == 0, "offsetof NRadEngine::SGAirLightUniforms::k_light_transform");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_pos) == 64, "offsetof NRadEngine::SGAirLightUniforms::k_light_pos");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_air_light_min_radius) == 76, "offsetof NRadEngine::SGAirLightUniforms::k_air_light_min_radius");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_dir) == 80, "offsetof NRadEngine::SGAirLightUniforms::k_light_dir");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_nearfade_amt) == 92, "offsetof NRadEngine::SGAirLightUniforms::k_light_nearfade_amt");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_color) == 96, "offsetof NRadEngine::SGAirLightUniforms::k_light_color");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_farfade_amt) == 108, "offsetof NRadEngine::SGAirLightUniforms::k_light_farfade_amt");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_nearfade_slope) == 112, "offsetof NRadEngine::SGAirLightUniforms::k_light_nearfade_slope");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_nearfade_offset) == 116, "offsetof NRadEngine::SGAirLightUniforms::k_light_nearfade_offset");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_farfade_slope) == 120, "offsetof NRadEngine::SGAirLightUniforms::k_light_farfade_slope");
static_assert(offsetof(::NRadEngine::SGAirLightUniforms, k_light_farfade_offset) == 124, "offsetof NRadEngine::SGAirLightUniforms::k_light_farfade_offset");
namespace NRadEngine {
struct SGIrradianceUniforms {
public:
    ::NRadEngine::C44Matrix k_irradiance_transform;
    unsigned int k_irradiance_dirlight_influence;
    unsigned int k_irradiance_dirlight_idx;
    unsigned int k_irradiance_volume_idx;
    unsigned __int64 k_irradiance_padding;
    static const ::NRadEngine::EUpdateFrequency frequency = (::NRadEngine::EUpdateFrequency)4;
    static ::NRadEngine::CSymbol64 ID();
    SGIrradianceUniforms();
    void SetDefaults();
    void Set(const ::NRadEngine::SGIrradianceQuery &);
};
}
static_assert(sizeof(::NRadEngine::SGIrradianceUniforms) == 88, "sizeof NRadEngine::SGIrradianceUniforms");
static_assert(offsetof(::NRadEngine::SGIrradianceUniforms, k_irradiance_transform) == 0, "offsetof NRadEngine::SGIrradianceUniforms::k_irradiance_transform");
static_assert(offsetof(::NRadEngine::SGIrradianceUniforms, k_irradiance_dirlight_influence) == 64, "offsetof NRadEngine::SGIrradianceUniforms::k_irradiance_dirlight_influence");
static_assert(offsetof(::NRadEngine::SGIrradianceUniforms, k_irradiance_dirlight_idx) == 68, "offsetof NRadEngine::SGIrradianceUniforms::k_irradiance_dirlight_idx");
static_assert(offsetof(::NRadEngine::SGIrradianceUniforms, k_irradiance_volume_idx) == 72, "offsetof NRadEngine::SGIrradianceUniforms::k_irradiance_volume_idx");
static_assert(offsetof(::NRadEngine::SGIrradianceUniforms, k_irradiance_padding) == 80, "offsetof NRadEngine::SGIrradianceUniforms::k_irradiance_padding");
namespace NRadEngine {
struct SGKernelPrepUniforms {
public:
    ::NRadEngine::C2Vector k_kernel_prep_scale;
    float k_kernel_prep_intensity;
    static const ::NRadEngine::EUpdateFrequency frequency;
    static ::NRadEngine::CSymbol64 ID();
    SGKernelPrepUniforms();
    void SetDefaults();
};
}
static_assert(sizeof(::NRadEngine::SGKernelPrepUniforms) == 12, "sizeof NRadEngine::SGKernelPrepUniforms");
static_assert(offsetof(::NRadEngine::SGKernelPrepUniforms, k_kernel_prep_scale) == 0, "offsetof NRadEngine::SGKernelPrepUniforms::k_kernel_prep_scale");
static_assert(offsetof(::NRadEngine::SGKernelPrepUniforms, k_kernel_prep_intensity) == 8, "offsetof NRadEngine::SGKernelPrepUniforms::k_kernel_prep_intensity");
namespace NRadEngine {
struct SGDecalData {
public:
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::C44Matrix viewproj;
    unsigned int textureidx;
    float focus;
    float intensity;
    unsigned int padding;
};
}
static_assert(sizeof(::NRadEngine::SGDecalData) == 144, "sizeof NRadEngine::SGDecalData");
static_assert(offsetof(::NRadEngine::SGDecalData, transform) == 0, "offsetof NRadEngine::SGDecalData::transform");
static_assert(offsetof(::NRadEngine::SGDecalData, viewproj) == 64, "offsetof NRadEngine::SGDecalData::viewproj");
static_assert(offsetof(::NRadEngine::SGDecalData, textureidx) == 128, "offsetof NRadEngine::SGDecalData::textureidx");
static_assert(offsetof(::NRadEngine::SGDecalData, focus) == 132, "offsetof NRadEngine::SGDecalData::focus");
static_assert(offsetof(::NRadEngine::SGDecalData, intensity) == 136, "offsetof NRadEngine::SGDecalData::intensity");
static_assert(offsetof(::NRadEngine::SGDecalData, padding) == 140, "offsetof NRadEngine::SGDecalData::padding");
namespace NRadEngine {
struct SGMultiResMaskConstants {
public:
    float hirescutoff = 1.0f;
    float medrescutoff = 1.0f;
    unsigned int framenum = 0;
};
}
static_assert(sizeof(::NRadEngine::SGMultiResMaskConstants) == 12, "sizeof NRadEngine::SGMultiResMaskConstants");
static_assert(offsetof(::NRadEngine::SGMultiResMaskConstants, hirescutoff) == 0, "offsetof NRadEngine::SGMultiResMaskConstants::hirescutoff");
static_assert(offsetof(::NRadEngine::SGMultiResMaskConstants, medrescutoff) == 4, "offsetof NRadEngine::SGMultiResMaskConstants::medrescutoff");
static_assert(offsetof(::NRadEngine::SGMultiResMaskConstants, framenum) == 8, "offsetof NRadEngine::SGMultiResMaskConstants::framenum");
namespace NRadEngine {
struct SGAreaLight {
public:
    ::NRadEngine::C3Vector position;
    unsigned int type;
    ::NRadEngine::C3HVector primarycolor;
    ::NRadEngine::C3HVector secondarycolor;
    ::NRadEngine::C4HVector customa;
    ::NRadEngine::C4HVector customb;
    ::NRadEngine::C3Vector forwarddir;
    ::NRadEngine::C3Vector rightdir;
    ::NRadEngine::C3Vector updir;
    void Reset();
    void SetFromLight(const ::NRadEngine::CGAreaLightInstance *);
};
}
static_assert(sizeof(::NRadEngine::SGAreaLight) == 80, "sizeof NRadEngine::SGAreaLight");
static_assert(offsetof(::NRadEngine::SGAreaLight, position) == 0, "offsetof NRadEngine::SGAreaLight::position");
static_assert(offsetof(::NRadEngine::SGAreaLight, type) == 12, "offsetof NRadEngine::SGAreaLight::type");
static_assert(offsetof(::NRadEngine::SGAreaLight, primarycolor) == 16, "offsetof NRadEngine::SGAreaLight::primarycolor");
static_assert(offsetof(::NRadEngine::SGAreaLight, secondarycolor) == 22, "offsetof NRadEngine::SGAreaLight::secondarycolor");
static_assert(offsetof(::NRadEngine::SGAreaLight, customa) == 28, "offsetof NRadEngine::SGAreaLight::customa");
static_assert(offsetof(::NRadEngine::SGAreaLight, customb) == 36, "offsetof NRadEngine::SGAreaLight::customb");
static_assert(offsetof(::NRadEngine::SGAreaLight, forwarddir) == 44, "offsetof NRadEngine::SGAreaLight::forwarddir");
static_assert(offsetof(::NRadEngine::SGAreaLight, rightdir) == 56, "offsetof NRadEngine::SGAreaLight::rightdir");
static_assert(offsetof(::NRadEngine::SGAreaLight, updir) == 68, "offsetof NRadEngine::SGAreaLight::updir");
namespace NRadEngine {
struct SGVolumetricLight {
public:
    ::NRadEngine::C3Vector pos;
    unsigned int type;
    ::NRadEngine::C3Vector color;
    float maxrange;
    float maxfaderange;
    float attenmethod;
    float shadowmapindex;
    float falloff;
    ::NRadEngine::C2Vector penumbra;
    ::NRadEngine::C2Vector offset;
    ::NRadEngine::C3Vector direction;
    unsigned int unused;
    void SetFromLight(const ::NRadEngine::CGLightInstance *, const ::NRadEngine::C44Matrix &);
};
}
static_assert(sizeof(::NRadEngine::SGVolumetricLight) == 80, "sizeof NRadEngine::SGVolumetricLight");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, pos) == 0, "offsetof NRadEngine::SGVolumetricLight::pos");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, type) == 12, "offsetof NRadEngine::SGVolumetricLight::type");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, color) == 16, "offsetof NRadEngine::SGVolumetricLight::color");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, maxrange) == 28, "offsetof NRadEngine::SGVolumetricLight::maxrange");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, maxfaderange) == 32, "offsetof NRadEngine::SGVolumetricLight::maxfaderange");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, attenmethod) == 36, "offsetof NRadEngine::SGVolumetricLight::attenmethod");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, shadowmapindex) == 40, "offsetof NRadEngine::SGVolumetricLight::shadowmapindex");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, falloff) == 44, "offsetof NRadEngine::SGVolumetricLight::falloff");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, penumbra) == 48, "offsetof NRadEngine::SGVolumetricLight::penumbra");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, offset) == 56, "offsetof NRadEngine::SGVolumetricLight::offset");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, direction) == 64, "offsetof NRadEngine::SGVolumetricLight::direction");
static_assert(offsetof(::NRadEngine::SGVolumetricLight, unused) == 76, "offsetof NRadEngine::SGVolumetricLight::unused");
namespace NRadEngine {
struct SGAOVolume {
public:
    ::NRadEngine::C3Vector position;
    unsigned short radius;
    unsigned short falloff;
    ::NRadEngine::C3HVector direction;
    unsigned short mask;
    float diffuseocclusion;
    float specocclusion;
};
}
static_assert(sizeof(::NRadEngine::SGAOVolume) == 32, "sizeof NRadEngine::SGAOVolume");
static_assert(offsetof(::NRadEngine::SGAOVolume, position) == 0, "offsetof NRadEngine::SGAOVolume::position");
static_assert(offsetof(::NRadEngine::SGAOVolume, radius) == 12, "offsetof NRadEngine::SGAOVolume::radius");
static_assert(offsetof(::NRadEngine::SGAOVolume, falloff) == 14, "offsetof NRadEngine::SGAOVolume::falloff");
static_assert(offsetof(::NRadEngine::SGAOVolume, direction) == 16, "offsetof NRadEngine::SGAOVolume::direction");
static_assert(offsetof(::NRadEngine::SGAOVolume, mask) == 22, "offsetof NRadEngine::SGAOVolume::mask");
static_assert(offsetof(::NRadEngine::SGAOVolume, diffuseocclusion) == 24, "offsetof NRadEngine::SGAOVolume::diffuseocclusion");
static_assert(offsetof(::NRadEngine::SGAOVolume, specocclusion) == 28, "offsetof NRadEngine::SGAOVolume::specocclusion");
namespace NRadEngine {
struct SGLightMapTextures {
public:
    ::NRadEngine::SGTexture btextures;
    ::NRadEngine::SGTexture ao0;
    ::NRadEngine::SGTexture ao1;
    ::NRadEngine::SGTexture dirlightocclusion;
    ::NRadEngine::SGTexture punctualocclusion;
    SGLightMapTextures();
};
}
static_assert(sizeof(::NRadEngine::SGLightMapTextures) == 40, "sizeof NRadEngine::SGLightMapTextures");
static_assert(offsetof(::NRadEngine::SGLightMapTextures, btextures) == 0, "offsetof NRadEngine::SGLightMapTextures::btextures");
static_assert(offsetof(::NRadEngine::SGLightMapTextures, ao0) == 8, "offsetof NRadEngine::SGLightMapTextures::ao0");
static_assert(offsetof(::NRadEngine::SGLightMapTextures, ao1) == 16, "offsetof NRadEngine::SGLightMapTextures::ao1");
static_assert(offsetof(::NRadEngine::SGLightMapTextures, dirlightocclusion) == 24, "offsetof NRadEngine::SGLightMapTextures::dirlightocclusion");
static_assert(offsetof(::NRadEngine::SGLightMapTextures, punctualocclusion) == 32, "offsetof NRadEngine::SGLightMapTextures::punctualocclusion");
namespace NRadEngine {
struct SGReflectionProbeBox {
public:
    ::NRadEngine::C4VectorS16N rotation;
    ::NRadEngine::C3Vector probepos;
    ::NRadEngine::C4HVector minxyz_maxx;
    ::NRadEngine::C2HVector maxyz;
};
}
static_assert(sizeof(::NRadEngine::SGReflectionProbeBox) == 32, "sizeof NRadEngine::SGReflectionProbeBox");
static_assert(offsetof(::NRadEngine::SGReflectionProbeBox, rotation) == 0, "offsetof NRadEngine::SGReflectionProbeBox::rotation");
static_assert(offsetof(::NRadEngine::SGReflectionProbeBox, probepos) == 8, "offsetof NRadEngine::SGReflectionProbeBox::probepos");
static_assert(offsetof(::NRadEngine::SGReflectionProbeBox, minxyz_maxx) == 20, "offsetof NRadEngine::SGReflectionProbeBox::minxyz_maxx");
static_assert(offsetof(::NRadEngine::SGReflectionProbeBox, maxyz) == 28, "offsetof NRadEngine::SGReflectionProbeBox::maxyz");

namespace NRadEngine {
template <class T0> inline const CGBuffer &CGEngineUniforms<T0>::ConstantBuffer() const { return buffer; }
template <class T0> inline CGBuffer &CGEngineUniforms<T0>::ConstantBuffer() { return buffer; }
}

namespace NRadEngine {
template <> inline void CGEngineUniforms<SGPerPassUniforms>::Initialize(CAllocator &allocator, EBufferLifetime lifetime)
{
    SGConstantBufferInit init;
    init.size = sizeof(SGPerPassUniforms);
    init.dynamic = 1;
    init.lifetime = lifetime;
    init.slot = eUpdatePerPass;
    init.data = &uniforms;
    buffer.Initialize(init, allocator);
}
}

namespace NRadEngine {
template <class T0> inline T0 &CGEngineUniforms<T0>::Uniforms() { return uniforms; }
template <class T0> inline const T0 &CGEngineUniforms<T0>::Uniforms() const { return uniforms; }
}

namespace NRadEngine {
template <class T0> inline void CGEngineUniforms<T0>::Initialize(CAllocator &allocator, EBufferLifetime lifetime) {
    SGConstantBufferInit init;
    init.size = sizeof(T0);
    init.dynamic = 1;
    init.lifetime = lifetime;
    init.slot = T0::frequency;
    init.data = &uniforms;
    buffer.Initialize(init, allocator);
}
template <class T0> inline void CGEngineUniforms<T0>::Shutdown() { buffer.Shutdown(); }
template <class T0> inline void CGEngineUniforms<T0>::Bind(CGSComputeContext &context) const { buffer.ConstantBufferBind(context); }
template <class T0> inline void CGEngineUniforms<T0>::Bind(SGThreadContext &context, unsigned int stages) const { buffer.ConstantBufferBind(context, stages); }
template <class T0> inline void CGEngineUniforms<T0>::SetData() { buffer.MapAndSetData(uniforms); }
}

namespace NRadEngine {
template <> inline void CGEngineUniforms<SGShadowUniforms>::Initialize(CAllocator &allocator, EBufferLifetime lifetime)
{
    SGConstantBufferInit init;
    init.size = sizeof(SGShadowUniforms);
    init.dynamic = 1;
    init.lifetime = lifetime;
    init.slot = eUpdateShadows;
    init.data = &uniforms;
    buffer.Initialize(init, allocator);
}
}

namespace NRadEngine {
template <> inline void CGEngineUniforms<SGPerViewUniforms>::Initialize(CAllocator &allocator, EBufferLifetime lifetime)
{
    SGConstantBufferInit init;
    init.size = sizeof(SGPerViewUniforms);
    init.dynamic = 1;
    init.lifetime = lifetime;
    init.slot = eUpdatePerView;
    init.data = &uniforms;
    buffer.Initialize(init, allocator);
}
}

namespace NRadEngine {
template <> inline void CGEngineUniforms<SGPerFrameUniforms>::Initialize(CAllocator &allocator, EBufferLifetime lifetime)
{
    SGConstantBufferInit init;
    init.size = sizeof(SGPerFrameUniforms);
    init.dynamic = 1;
    init.lifetime = lifetime;
    init.slot = eUpdatePerFrame;
    init.data = &uniforms;
    buffer.Initialize(init, allocator);
}
}

namespace NRadEngine {
inline unsigned int SGReflectionProbeUniforms::operator==(const SGReflectionProbeUniforms &other) {
    return k_probe_index == other.k_probe_index && k_light_mask == other.k_light_mask && k_lightmap_index == other.k_lightmap_index && k_dirlight_mask == other.k_dirlight_mask;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGLightMapTextures::SGLightMapTextures() {}
