#include "gs/cgairlight.h"
#include "essentials/cmemorycontext.h"
#include "gs/cglight.h"
#include "gs/lighttypes.h"
#include "error/errormacros.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrendercollector.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrenderpool.h"

namespace NRadEngine {
CGAirLight::CGAirLight() : light(nullptr), meshscale(1.0f), initialized(0) {}
}

namespace NRadEngine {
CGAirLight::~CGAirLight()
{
}
}

namespace NRadEngine {
int CGAirLight::Initialize(CGLight &light_)
{
    light = &light_;
    if (light->Type() != ePointLight && light->Type() != eDirectionalLight)
        return 0;

    CGlobal<CGEngineResources> resources(0);
    const CGVertexBuffer &vb = light->Type() == ePointLight ? resources->GetLightVertexBuffer(ePointLight) : resources->GetLightVertexBuffer(eDirectionalLight);
    const CGIndexBuffer &ib = light->Type() == ePointLight ? resources->GetLightIndexBuffer(ePointLight) : resources->GetLightIndexBuffer(eDirectionalLight);
    meshscale = light->Type() == ePointLight ? resources->GetLightMeshScale(ePointLight) : resources->GetLightMeshScale(eDirectionalLight);

    SGDrawDataInit init;
    init.ib = ib;
    init.vb = vb;
    init.material = &resources->GetAirLightMaterial();
    init.primtype = eTriangles;
    init.permutation = 0x8;
    if (light->Type() == ePointLight)
        init.permutation |= 0x10;
    else if (light->Type() == eDirectionalLight)
        init.permutation |= 0x20;
    if (CGRenderConfig::VREnabled()) {
        init.permutation |= 0x100000;
        init.stereoinstancing = 1;
    }
    init.shaderset = init.material->GetShaderSet(init.permutation);
    if (init.shaderset == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgairlight.cpp", 84, RAD_SYM("RAD:CODE ERROR"), "Air light material doesn't have permutation %08X", init.permutation);

    if (light->Type() == eDirectionalLight) {
        init.renderstate = CGRenderer::RenderPoolState(CGRenderPool::eDirAirLight);
        RAD_RETURN_ON_ERROR(draws[0].Initialize(init));
        draws[0].AddConstantBuffer<SGAirLightUniforms>(CMemoryContext::Gpu(), 1, 0, 0x11);
    } else {
        const CGRenderPool::ERenderPool pools[2] = {CGRenderPool::eAirlightFrontFace, CGRenderPool::eAirlightBackFace};
        for (unsigned __int64 i = 0; i < 2; ++i) {
            init.renderstate = CGRenderer::RenderPoolState(pools[i]);
            RAD_RETURN_ON_ERROR(draws[i].Initialize(init));
            draws[i].AddConstantBuffer<SGAirLightUniforms>(CMemoryContext::Gpu(), 1, 0, 0x11);
        }
    }
    initialized = 1;
    return 0;
}
}

namespace NRadEngine {
void CGAirLight::Render(CGRenderer &renderer, CGRenderCollector &rendercollector, const C44Matrix &lighttransform, unsigned int vpmask)
{
    if (!light->UseFog())
        return;

    SGAirLightUniforms ub;
    ub.k_light_transform = lighttransform;
    ub.k_air_light_min_radius = light->AirLightMinRadius();
    ub.k_light_pos = light->LightParams().pos;
    ub.k_light_dir = light->LightParams().direction;
    ub.k_light_color = light->PrimaryColor();

    const SGLightParams::SFadeParams &fadeparams = light->FadeParams();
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
    ub.k_light_nearfade_slope = nearslope;
    ub.k_light_nearfade_offset = -fadeparams.proximityend * nearslope;
    ub.k_light_nearfade_amt = fadeparams.proximityintensity;
    ub.k_light_farfade_slope = farslope;
    ub.k_light_farfade_offset = -fadeparams.distantend * farslope;
    ub.k_light_farfade_amt = fadeparams.distantintensity;

    if (light->Type() == ePointLight) {
        unsigned int frontfacevpmask = 0;
        unsigned int backfacevpmask = 0;
        const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
        for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx) {
            const unsigned int vpflag = 1 << vpidx;
            if (!(vpmask & vpflag))
                continue;
            const C3Vector &campos = renderer.GetViewInv(vpidx, eRenderViewMono).Row3AsVec3();
            const C44Matrix &projinv = renderer.GetProjInv(vpidx, eRenderViewMono);
            if (light->CameraIntersectsLight(projinv, campos, meshscale))
                backfacevpmask |= vpflag;
            else
                frontfacevpmask |= vpflag;
        }
        if (frontfacevpmask != 0) {
            draws[0].SetConstants(ub, 0);
            rendercollector.AddDrawData(CGRenderPool::eAirlightFrontFace, &draws[0], (unsigned short)frontfacevpmask, 0, 0xffffffff);
        }
        if (backfacevpmask != 0) {
            draws[1].SetConstants(ub, 0);
            rendercollector.AddDrawData(CGRenderPool::eAirlightBackFace, &draws[1], (unsigned short)backfacevpmask, 0, 0xffffffff);
        }
    } else {
        draws[0].SetConstants(ub, 0);
        rendercollector.AddDrawData(CGRenderPool::eDirAirLight, &draws[0], (unsigned short)vpmask, 0, 0xffffffff);
    }
}
}

namespace NRadEngine {
void CGAirLight::Shutdown()
{
    if (light == nullptr)
        return;
    if (light->params.lighttype != ePointLight && light->params.lighttype != eDirectionalLight)
        return;

    for (unsigned int i = 0; i < 2; ++i) {
        OutputError(draws[i].Shutdown(CMemoryContext::Gpu()), NWriteLog::eError);
    }

    initialized = 0;
}
}
