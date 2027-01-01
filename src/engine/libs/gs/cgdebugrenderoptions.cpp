#include "gs/cgdebugrenderoptions.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "numerics/ccolor3f.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
CSymbol64 kDebugTextureModeAssets[kNumDebugTextureModes] = {
    RAD_SYM("texel_debug_1024x1024_clr"),       RAD_SYM("texel_debug_1024x1024_clr"),      RAD_SYM("lighting_debug_intensity100_clr"),
    RAD_SYM("lighting_debug_intensity75_clr"), RAD_SYM("lighting_debug_intensity50_clr"), RAD_SYM("lighting_debug_intensity25_clr"),
};
}

namespace NRadEngine {
NRadEngine::CGDebugRenderOptions::CGDebugRenderOptions()
    : options(0)
    , options2(0)
    , options3(0)
    , options4(0)
    , options5(0)
    , perftypes(0)
    , modeldisablemask(0)
    , backgroundclr(0.0f)
    , gridclr(0.0f)
    , shaderdbgflags(0)
    , lightgroups(0)
    , shaderdbgreals(0.0f)
    , distancemetric(0.0f)
{
    options.Set(0x100, 0);
    options.Set(0x2000, 0);
    options2.Set(0x40000000, 0);
    options2.Set(0x800, 0);
    debugvismode = 0;
    debugresourcetrackmode = 0;
    debugtexturemode = 0;
    backgroundclr = CColor3f(0.0f);
    gridclr = CColor3f(0.651049972f);
    for (float & exposure : currexposure)
        exposure = 0.0f;
    shaderdbgflags = CFlagsT<unsigned int, 1>(0);
    modeldisablemask = CFlagsT<unsigned int, 1>(0);
    modeldisablemode = 0;
    ptlmotionscale = 10.0f;
    lightgroups.Set(0xffffffff, 0);
    options3.Set(0x80, 0);
    options2.Set(0x400, 0);
    dbgptlusagemode = 0;
}
}

#include "engine/libs/gs/cgrenderconfig.h"
namespace NRadEngine {
CGDebugRenderOptions::~CGDebugRenderOptions() {}
void CGDebugRenderOptions::Initialize() {
    if (CGRenderConfig::VREnabled()) {
        options3.Set(0x2c0000);
        if (CGRenderConfig::VREnabled())
            options3.Clear(0x40000);
    }
    perftypes.Set(0x83c1);
}
}

namespace NRadEngine {
const char *kDebugVisModeNames[43] = {"None", "Ambient Diffuse Only", "Lightmap UVs", "Area Light Previs", "Diffuse Only", "Diffuse + Spec + NormalMaps", "Ambient Spec Only",
    "Force Cubemap Spec", "Visualize Peaks", "Dynamic Lighting Only", "Albedo Only", "Albedo Texture LOD", "Normals", "AO Buffer", "Reflection AO", "DirLight Baked Shadows",
    "PunLight Baked Shadows", "Vertex AO", "AO Maps", "Velocity", "Velocity Tiles", "Light Overdraw", "Light Shaft Overdraw", "Alternate FX Mask", "Damage", "Depth", "HTile",
    "Specular Albedo", "Layer Count", "Exposure Spheres", "World Positions", "AO Volumes", "AO Volume Spec Occlusion", "AO Volume Overdraw", "Vertex Normals", "Vertex Tangents",
    "Quad Overshading", "Overdraw", "Flow Maps", "Emissive Only", "Distance Metrics", "Depth of Field", "LOD Drop Off"};
const char *kDebugTextureModeNames[6] = {"Off", "Texel Debug 1024x1024", "Lighting Debug Intensity 100", "Lighting Debug Intensity 75", "Lighting Debug Intensity 50",
    "Lighting Debug Intensity 25"};
const char *kModelDisableModes[2] = {"Any", "All"};
const char *kDbgParticleUsageModes[4] = {"All", "Scenes Only", "Nodes Only", "None"};
}
