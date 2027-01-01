#include "engine/libs/gs/cglightshaft.h"
#include "gs/cglightshaft.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/cglobal.h"
#include "essentials/csymbol64.h"
#include "gs/cgengineresources.h"
#include "gs/cgengineuniforms.h"
#include "gs/cglight.h"
#include "gs/cgmaterial.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgrenderer.h"
#include "gs/cgrendercollector.h"
#include "gs/cgrenderpool.h"
#include "gs/lighttypes.h"
#include "numerics/c44matrix.h"
#include "numerics/cmath.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"

namespace NRadEngine {
inline void CGLightShaft::AddDrawData(CGRenderCollector &rendercollector, unsigned int drawidx, unsigned int backface, const SGLightShaftUniforms &ub, unsigned int vpmask)
{
    if (!vpmask)
        return;
    CGDrawData &draw = draws[drawidx];
    draw.SetConstants(ub, 0);
    if (gobo.Initialized())
        draw.OverrideTexture(gobo.Texture(), goboslots[drawidx], (EShaderType)4);
    rendercollector.AddDrawData(backface ? CGRenderPool::eLightShaftBackFace : CGRenderPool::eLightShaftFrontFace, &draw, (unsigned short)vpmask, 0, 0xffffffff);
}
}

namespace NRadEngine {
CGLightShaft::CGLightShaft() : meshscale(1.0f) {
    for (unsigned __int64 i = 0; i < 4; i++)
        goboslots[i] = (unsigned __int64)-1;
}
}

namespace NRadEngine {
CGLightShaft::~CGLightShaft()
{
}
}

namespace NRadEngine {
int CGLightShaft::Initialize(CGLight &lt)
{
    sptlight = &lt;
    RAD_ASSERT(sptlight->Type() == eSpotLight);

    const CGlobal<CGEngineResources> resources(nullptr);
    const CGVertexBuffer &vbuffer = resources->GetLightVertexBuffer(1);
    const CGIndexBuffer &ibuffer = resources->GetLightIndexBuffer(1);
    meshscale = resources->GetLightMeshScale(1);

    SGDrawDataInit init;
    init.ib = ibuffer;
    init.vb = vbuffer;
    init.material = &resources->GetLightShaftMaterial();
    init.primtype = (EPrimType)4;
    init.permutation = 8;
    const ELightAttenuation method = lt.AttenuationMethod();
    if (method == eLinearLightAttenuation)
        init.permutation |= 0x1000;
    else if (method == eQuadraticLightAttenuation)
        init.permutation |= 0x2000;
    else if (method == eCubicLightAttenuation)
        init.permutation |= 0x8000;

    CSymbol64 goboid = lt.LightParams().lightshaft.goboassetid;
    unsigned int enablegobo = (__int64)goboid != (__int64)kEmptySymbol ? 1 : 0;
    if (enablegobo) {
        RAD_RETURN_ON_ERROR(gobo.LoadAndInit(goboid, 1));
        init.permutation |= 0x20;
    }
    if (CGRenderConfig::VREnabled()) {
        init.permutation |= 0x100000;
        init.stereoinstancing = 1;
    }

    const unsigned int permutations[4] = { 0, 0, 0x10, 0x10 };
    const CGRenderPool::ERenderPool pools[4] = { CGRenderPool::eLightShaftFrontFace, CGRenderPool::eLightShaftBackFace,
                                                 CGRenderPool::eLightShaftFrontFace, CGRenderPool::eLightShaftBackFace };
    const unsigned int basepermutation = init.permutation;
    for (unsigned __int64 i = 0; i < 4; ++i) {
        init.permutation = basepermutation | permutations[i];
        init.shaderset = init.material->GetShaderSet(init.permutation);
        if (!init.shaderset)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cglightshaft.cpp", 151, RAD_SYM("RAD:CODE ERROR"),
                                              "Light shaft material doesn't have permutation %08X", init.permutation);
        init.renderstate = CGRenderer::RenderPoolState(pools[i]);
        RAD_RETURN_ON_ERROR(draws[i].Initialize(init));
        draws[i].AddConstantBuffer<SGLightShaftUniforms>(CMemoryContext::Gpu(), 1, nullptr, 17);
        if (enablegobo)
            goboslots[i] = draws[i].FindOverrideSlot(RAD_SYM("k_gobo_texture"), (EShaderType)4);
    }
    return 0;
}
}

void NRadEngine::CGLightShaft::Update(float) {}

namespace NRadEngine {

void CGLightShaft::Render(CGRenderer &renderer, CGRenderCollector &rendercollector, const C3Vector &camfadeposa, const C3Vector &camfadeposb, float shadowstrength,
                          unsigned int smapidx, const C44Matrix &lvproj, float shadowscale, const C44Matrix &lightworldtransf, unsigned int vpmask)
{
    if (!sptlight->UseLightShaft())
        return;

    SGLightShaftUniforms ub;
    ub.k_light_transform = lightworldtransf;
    const float z = sptlight->Attenuation().z;
    const float tantheta = CMath::Tan(CMath::ArcCos(sptlight->OuterPenumbra()));
    ub.k_max_moveback_dist = CMath::Sqrt(z * z + z * z * tantheta * tantheta);
    C3Vector lp = sptlight->LightParams().pos;
    C3Vector ld = sptlight->LightParams().direction;
    ub.k_light_pos = C4Vector(lp.x, lp.y, lp.z, 1.0f);
    ub.k_light_dir = C4Vector(ld.x, ld.y, ld.z, 0.0f);
    ub.k_light_maxdist_maxdot = C4Vector(sptlight->FarPlane(), sptlight->OuterPenumbra(), 0.0f, 0.0f);
    ub.k_lsproj = lvproj;
    ub.k_ls_shadowscale = shadowscale;

    const SGLightParams::SLightShaftProps &props = sptlight->LightParams().lightshaft;
    ub.k_start_offset = props.startoffset;
    ub.k_fadein_len = props.fadeinlen;
    ub.k_intensity = C4Vector(sptlight->PrimaryColor().x * props.intensity, sptlight->PrimaryColor().y * props.intensity,
                              sptlight->PrimaryColor().z * props.intensity, 1.0f);

    float roundup = 0.0f;
    float mod4 = CMath::Mod((float)props.slices, 4.0f);
    if (!CMath::FuzzyCmpEQ(mod4, 0.0f, 4.76837158e-07f))
        roundup = 4.0f - mod4;
    float numslices = (float)props.slices + roundup;
    ub.k_ls_one_over_num_slices = 1.0f / numslices;
    ub.k_ls_num_slices = numslices;

    ub.k_ls_inner = sptlight->InnerPenumbra();
    ub.k_ls_outer = sptlight->OuterPenumbra();
    ub.k_ls_falloff = sptlight->Falloff();
    ub.k_ls_atten_mode = sptlight->LightParams().attenmethod;
    ub.k_ls_max_fade_range = sptlight->LightParams().attenuation.w;
    if (ub.k_ls_atten_mode != 0.0f)
        ub.k_ls_max_fade_range = 1.0f / CMath::Pow(ub.k_ls_max_fade_range, ub.k_ls_atten_mode);
    ub.k_ls_nearp = sptlight->ShadowNearClip();
    ub.k_ls_offset_start = sptlight->LightOffsetStart();
    ub.k_ls_offset_dist = sptlight->LightOffsetFadeDist();
    ub.k_ls_smapidx = (float)smapidx;

    const SGLightParams::SFadeParams &fadeparams = sptlight->FadeParams();
    float nearslope;
    if (CMath::FuzzyCmpEQ(fadeparams.proximitystart, fadeparams.proximityend, 4.76837158e-07f))
        nearslope = 100000.0f;
    else
        nearslope = 1.0f / (fadeparams.proximitystart - fadeparams.proximityend);
    float farslope;
    if (CMath::FuzzyCmpEQ(fadeparams.distantstart, fadeparams.distantend, 4.76837158e-07f))
        farslope = -100000.0f;
    else
        farslope = 1.0f / (fadeparams.distantstart - fadeparams.distantend);
    ub.k_light_camfade_pos_a = camfadeposa;
    ub.k_light_camfade_pos_b = camfadeposb;
    ub.k_light_nearfade_slope = nearslope;
    ub.k_light_nearfade_offset = -fadeparams.proximityend * nearslope;
    ub.k_light_nearfade_amt = fadeparams.proximityintensity;
    ub.k_light_farfade_slope = farslope;
    ub.k_light_farfade_offset = -fadeparams.distantend * farslope;
    ub.k_light_farfade_amt = fadeparams.distantintensity;

    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    unsigned int frontfacevpmask = 0;
    unsigned int backfacevpmask = 0;
    for (unsigned __int64 i = 0; i < numviewports; ++i) {
        const unsigned int vpflag = 1 << i;
        if (!(vpmask & vpflag))
            continue;
        const C3Vector &campos = renderer.GetViewInv(i, eRenderViewMono).Row3AsVec3();
        const C44Matrix &projinv = renderer.GetProjInv(i, eRenderViewMono);
        if (sptlight->CameraIntersectsLight(projinv, campos, meshscale))
            backfacevpmask |= vpflag;
        else
            frontfacevpmask |= vpflag;
    }

    const unsigned int usesshadows = sptlight->ShadowCaster() && sptlight->UseLightShaftShadows() && shadowstrength > 0.0f && smapidx != 0xffffffff;
    const unsigned int frontfaceidx = usesshadows ? 2 : 0;
    const unsigned int backfaceidx = frontfaceidx + 1;
    AddDrawData(rendercollector, frontfaceidx, 0, ub, frontfacevpmask);
    AddDrawData(rendercollector, backfaceidx, 1, ub, backfacevpmask);
}
}

namespace NRadEngine {

int CGLightShaft::Shutdown() {
    CAllocator &allocator = CMemoryContext::Gpu();
    for (unsigned __int64 i = 0; i < 4; ++i) {
        RAD_RETURN_ON_ERROR(draws[i].Shutdown(allocator));
    }
    return gobo.UnloadAndShutdown();
}

}
