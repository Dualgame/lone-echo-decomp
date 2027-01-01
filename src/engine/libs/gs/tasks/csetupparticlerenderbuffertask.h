#pragma once

#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SPosNormTex0Tex1ColorTangent; }
namespace NRadEngine { class CParticleSystemData; }
namespace NRadEngine { struct SInterpolatedState; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSetupParticleRenderBufferTask; }
namespace NRadEngine {
class CSetupParticleRenderBufferTask {
public:
    ::NRadEngine::C34Matrix viewmatrix;
    ::NRadEngine::C34Matrix transform;
    ::NRadEngine::C3Vector eyepos;
    unsigned int edgesverts;
    ::NRadEngine::SPosNormTex0Tex1ColorTangent * vertices;
    unsigned int partcount;
    unsigned int _pad;
    const ::NRadEngine::CParticleSystemData & psysdata;
    const ::NRadEngine::SInterpolatedState * particles;
protected:
    static void SetQuadUVs(::NRadEngine::SPosNormTex0Tex1ColorTangent *, const ::NRadEngine::SInterpolatedState &);
public:
    CSetupParticleRenderBufferTask(const ::NRadEngine::C34Matrix &, const ::NRadEngine::C34Matrix &, const ::NRadEngine::C3Vector &, ::NRadEngine::SPosNormTex0Tex1ColorTangent *, unsigned int, unsigned int, const ::NRadEngine::CParticleSystemData &, const ::NRadEngine::SInterpolatedState *);
    static void Execute(::NRadEngine::CSetupParticleRenderBufferTask &);
};
}
static_assert(sizeof(::NRadEngine::CSetupParticleRenderBufferTask) == 144, "sizeof NRadEngine::CSetupParticleRenderBufferTask");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, viewmatrix) == 0, "offsetof NRadEngine::CSetupParticleRenderBufferTask::viewmatrix");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, transform) == 48, "offsetof NRadEngine::CSetupParticleRenderBufferTask::transform");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, eyepos) == 96, "offsetof NRadEngine::CSetupParticleRenderBufferTask::eyepos");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, edgesverts) == 108, "offsetof NRadEngine::CSetupParticleRenderBufferTask::edgesverts");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, vertices) == 112, "offsetof NRadEngine::CSetupParticleRenderBufferTask::vertices");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, partcount) == 120, "offsetof NRadEngine::CSetupParticleRenderBufferTask::partcount");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, _pad) == 124, "offsetof NRadEngine::CSetupParticleRenderBufferTask::_pad");
static_assert(offsetof(::NRadEngine::CSetupParticleRenderBufferTask, particles) == 136, "offsetof NRadEngine::CSetupParticleRenderBufferTask::particles");

#include "engine/libs/gs/svertextypes.h"
#include "engine/libs/gs/tasks/cinterpolateparticlestatestask.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
static void CalculateQuadUVs(const SInterpolatedState &pstate, C2Vector &t01, C2Vector &t00, C2Vector &t11, C2Vector &t10)
{
    const C2Vector uvmin = pstate.uvmin;
    const C2Vector uvmax = pstate.uvmax;
    const float uvscale = pstate.uvscale;
    const float uvangle = pstate.uvangle;
    const C2Vector center = (uvmax + uvmin) * 0.5f;
    const C2Vector extents = (uvmax - uvmin) * 0.5f * uvscale;
    C2Vector uv01 = center + C2Vector(-extents.x, -extents.y);
    C2Vector uv11 = center + C2Vector(extents.x, -extents.y);
    C2Vector uv00 = center + C2Vector(-extents.x, extents.y);
    C2Vector uv10 = center + C2Vector(extents.x, extents.y);
    if (uvangle != 0.0f) {
        float s;
        float c;
        CMath::SinCos(-uvangle, s, c);
        uv01 -= center;
        uv11 -= center;
        uv00 -= center;
        uv10 -= center;
        const C2Vector invsize = C2Vector(1.0f) / (uvmax - uvmin);
        const C2Vector size = uvmax - uvmin;
        uv01 *= invsize;
        uv11 *= invsize;
        uv00 *= invsize;
        uv10 *= invsize;
        t01.x = uv01.x * c - uv01.y * s;
        t01.y = uv01.x * s + uv01.y * c;
        t01 *= size;
        t01 += center;
        t11.x = uv11.x * c - uv11.y * s;
        t11.y = uv11.x * s + uv11.y * c;
        t11 *= size;
        t11 += center;
        t10.x = uv10.x * c - uv10.y * s;
        t10.y = uv10.x * s + uv10.y * c;
        t10 *= size;
        t10 += center;
        t00.x = uv00.x * c - uv00.y * s;
        t00.y = uv00.x * s + uv00.y * c;
        t00 *= size;
        t00 += center;
    } else {
        t01 = uv01;
        t11 = uv11;
        t10 = uv10;
        t00 = uv00;
    }
}
}
