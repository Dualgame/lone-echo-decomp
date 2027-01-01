#include "engine/libs/gs/cgvolumetriclight.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrendercollector.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgrenderpool.h"
#include "numerics/c44matrix.h"
#include "numerics/cplane.h"
#include <float.h>

namespace NRadEngine {
const EUpdateFrequency SGLightShaftUniforms::frequency;

int CGVolumeHexahedronLight::Initialize(const SGVolumetricLightParams &lt)
{
    params = lt;
    const CGlobal<CGEngineResources> engineresources(nullptr);
    const CGVertexBuffer &vbuffer = engineresources->GetLightVertexBuffer(3);
    const CGIndexBuffer &ibuffer = engineresources->GetLightIndexBuffer(3);
    SGDrawDataInit init;
    init.ib = ibuffer;
    init.vb = vbuffer;
    init.material = &engineresources->GetVolumeLightMaterial();
    init.primtype = eTriangles;
    init.permutation = 8;
    init.renderstate = CGRenderer::RenderPoolState(CGRenderPool::eLightShaftFrontFace);
    if (CGRenderConfig::VREnabled()) {
        init.permutation |= 0x100000;
        init.stereoinstancing = 1;
    }
    init.shaderset = init.material->GetShaderSet(init.permutation);
    if (!init.shaderset)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgvolumetriclight.cpp", 48, RAD_SYM("RAD:CODE ERROR"), "Light shaft material doesn't have permutation %08X", init.permutation);
    RAD_CHECK_RETURN(pdraw.Initialize(init));

    init.renderstate = CGRenderer::RenderPoolState(CGRenderPool::eLightShaftBackFace);
    init.AddPermutation(0x10);
    init.shaderset = init.material->GetShaderSet(init.permutation);
    if (!init.shaderset)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgvolumetriclight.cpp", 59, RAD_SYM("RAD:CODE ERROR"), "Light shaft material doesn't have permutation %08X", init.permutation);
    RAD_CHECK_RETURN(pdrawbackface.Initialize(init));

    init.renderstate = CGRenderer::RenderPoolState(CGRenderPool::eLightShaftBackFace);
    init.RemovePermutation(0x10);
    init.AddPermutation(0x20);
    init.shaderset = init.material->GetShaderSet(init.permutation);
    if (!init.shaderset)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgvolumetriclight.cpp", 70, RAD_SYM("RAD:CODE ERROR"), "Light shaft material doesn't have permutation %08X", init.permutation);
    RAD_CHECK_RETURN(pdrawpartial.Initialize(init));

    pdraw.AddConstantBuffer<SGLightShaftUniforms>(CMemoryContext::Gpu(), 1, nullptr, 0x11);
    pdrawbackface.AddConstantBuffer<SGLightShaftUniforms>(CMemoryContext::Gpu(), 1, nullptr, 0x11);
    pdrawpartial.AddConstantBuffer<SGLightShaftUniforms>(CMemoryContext::Gpu(), 1, nullptr, 0x11);
    return 0;
}
}

namespace NRadEngine {
void CGVolumeHexahedronLight::Update(const C44Matrix &scenetranf)
{
    forwarddir = C4Vector(C44Matrix::mul3v33m_(params.forwarddir.To3D(), scenetranf), params.forwarddir.w);
    leftdir = C4Vector(C44Matrix::mul3v33m_(params.leftdir.To3D(), scenetranf), params.leftdir.w);
    rightdir = C4Vector(C44Matrix::mul3v33m_(params.rightdir.To3D(), scenetranf), params.rightdir.w);
    position.x = params.position.x;
    position.y = params.position.y;
    position.z = params.position.z;
    position.w = 1.0f;
    position *= scenetranf;
    position.w = params.position.w;
    for (unsigned __int64 i = 0; i < 8; i++)
        verts[i] = params.verts[i] * scenetranf;
}
}

namespace NRadEngine {
static void GeneratePlaneData(const C3Vector *verts, unsigned __int64 numverts, const CSimpleTable<unsigned short> &indices, CFixedTable<CPlane, 6> &planes)
{
    for (unsigned __int64 i = 0; i < indices.Used(); i += 6) {
        const C3Vector a = verts[indices[i]];
        const C3Vector b = verts[indices[i + 1]];
        const C3Vector c = verts[indices[i + 2]];
        planes.Grow(CPlane(a, b, c));
    }
}
}

namespace NRadEngine {
float CameraIntersectsLight(const C44Matrix &invproj, const C3Vector &campos, const CFixedTable<CPlane, 6> &planes)
{
    const C4Vector corner = invproj.Row0() + invproj.Row1() + invproj.Row3();
    const C3Vector nearpos = corner.To3D() / corner.w;
    float maxdist = -FLT_MAX;
    for (const CPlane &plane : planes)
        maxdist = CMath::Max(maxdist, plane.DistSigned(campos));
    const float invrad = CMath::InvSqrtApprox(C3Vector::Dot(nearpos, nearpos));
    return maxdist * invrad;
}
}

namespace NRadEngine {
CBox CGVolumeHexahedronLight::BoundingBox() const { return CBox::Bounding(verts, 8); }
}

namespace NRadEngine {
void CGVolumeHexahedronLight::Render(CGRenderer &renderer, CGRenderCollector &rendercollector, unsigned int vpmask, unsigned int &camfademask)
{
    SGLightShaftUniforms ub;
    if (params.forwarddir.w < params.position.w)
        params.forwarddir.w = params.position.w;
    ub.k_light_pos = position;
    ub.k_light_dir = forwarddir;
    ub.k_left_dir = leftdir;
    ub.k_right_dir = rightdir;
    ub.k_intensity = params.primarycolor;
    ub.k_ls_num_slices = params.slices;
    ub.k_ls_atten_mode = params.attenfactor;
    ub.k_ls_offset_start = params.offsetstart;

    CGlobal<CGEngineResources> engineresources(nullptr);
    const CSimpleTable<unsigned short> &indices = engineresources->GetQuadIndices();
    CFixedTable<CPlane, 6> quadplanes;
    ub.k_v0 = C4Vector(verts[0]);
    ub.k_v1 = C4Vector(verts[1]);
    ub.k_v2 = C4Vector(verts[2]);
    ub.k_v3 = C4Vector(verts[3]);
    ub.k_v4 = C4Vector(verts[4]);
    ub.k_v5 = C4Vector(verts[5]);
    ub.k_v6 = C4Vector(verts[6]);
    ub.k_v7 = C4Vector(verts[7]);
    GeneratePlaneData(verts, 8, indices, quadplanes);
    ub.k_p0 = quadplanes[0];
    ub.k_p1 = quadplanes[1];
    ub.k_p2 = quadplanes[2];
    ub.k_p3 = quadplanes[3];
    ub.k_p4 = quadplanes[4];
    ub.k_p5 = quadplanes[5];

    const SGLightParams::SFadeParams &fadeparams = params.fadeparams;
    const float nearslope = CMath::FuzzyCmpEQ(fadeparams.proximitystart, fadeparams.proximityend, 4.76837158e-07f) ? 100000.0f : 1.0f / (fadeparams.proximitystart - fadeparams.proximityend);
    const float farslope = CMath::FuzzyCmpEQ(fadeparams.distantstart, fadeparams.distantend, 4.76837158e-07f) ? -100000.0f : 1.0f / (fadeparams.distantstart - fadeparams.distantend);
    const C3Vector camfadeposa = position.To3D();
    C3Vector camfadeposb(0.0f);
    if (fadeparams.fadetype == 1)
        camfadeposb = camfadeposa + C3Vector(0.0f, 0.0001f, 0.0f);
    else
        camfadeposb = camfadeposa + params.forwarddir.To3D() * 0.5f;
    ub.k_light_camfade_pos_a = camfadeposa;
    ub.k_light_camfade_pos_b = camfadeposb;
    ub.k_light_nearfade_slope = nearslope;
    ub.k_light_nearfade_offset = -fadeparams.proximityend * nearslope;
    ub.k_light_nearfade_amt = fadeparams.proximityintensity;
    ub.k_light_farfade_slope = farslope;
    ub.k_light_farfade_offset = -fadeparams.distantend * farslope;
    ub.k_light_farfade_amt = fadeparams.distantintensity;

    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    unsigned short backfacevpmask = 0;
    unsigned short partialvpmask = 0;
    unsigned short frontfacevpmask = 0;
    camfademask = 0;
    for (unsigned __int64 i = 0; i < numviewports; i++) {
        const unsigned int mask = 1 << i;
        if (!(vpmask & mask))
            continue;
        const C3Vector &campos = renderer.GetViewInv(i, eRenderViewMono).Row3AsVec3();
        if (ComputeCameraDistanceFade(campos, camfadeposa, camfadeposb, fadeparams) == 0.0f)
            continue;
        camfademask |= mask;
        const C44Matrix &projinv = renderer.GetProjInv(i, eRenderViewMono);
        const float result = CameraIntersectsLight(projinv, campos, quadplanes);
        if (result < 0.0f)
            backfacevpmask |= mask;
        else if (result < 1.0f)
            partialvpmask |= mask;
        else
            frontfacevpmask |= mask;
    }
    if (backfacevpmask) {
        pdrawbackface.SetConstants(ub, 0);
        rendercollector.AddDrawData(CGRenderPool::eLightShaftBackFace, &pdrawbackface, backfacevpmask, 0, 0xffffffff);
    }
    if (partialvpmask) {
        pdrawpartial.SetConstants(ub, 0);
        rendercollector.AddDrawData(CGRenderPool::eLightShaftBackFace, &pdrawpartial, partialvpmask, 0, 0xffffffff);
    }
    if (frontfacevpmask) {
        pdraw.SetConstants(ub, 0);
        rendercollector.AddDrawData(CGRenderPool::eLightShaftFrontFace, &pdraw, frontfacevpmask, 0, 0xffffffff);
    }
}
}

namespace NRadEngine {
int CGVolumeHexahedronLight::Shutdown() {
    CAllocator &gpuallocator = CMemoryContext::Gpu();
    RAD_RETURN_ON_ERROR(pdraw.Shutdown(gpuallocator));
    RAD_RETURN_ON_ERROR(pdrawbackface.Shutdown(gpuallocator));
    RAD_RETURN_ON_ERROR(pdrawpartial.Shutdown(gpuallocator));
    return 0;
}
}
