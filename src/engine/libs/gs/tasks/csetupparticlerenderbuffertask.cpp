#include "gs/tasks/csetupparticlerenderbuffertask.h"
#include "gs/svertextypes.h"
#include "gs/tasks/cinterpolateparticlestatestask.h"
#include "numerics/c2vector.h"
#include "numerics/c33matrix.h"
#include "numerics/c34matrix.h"
#include "numerics/c4vector.h"
#include "numerics/cimvector.h"
#include "numerics/cmath.h"
#include "numerics/cquaternion.h"
#include "simulation/particles/cparticlesystemdata.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
CSetupParticleRenderBufferTask::CSetupParticleRenderBufferTask(const C34Matrix &view_, const C34Matrix &transform_, const C3Vector &eyeposition, SPosNormTex0Tex1ColorTangent *vertices_,
    unsigned int pcount, unsigned int edgevcount, const CParticleSystemData &data, const SInterpolatedState *p_)
    : viewmatrix(view_), transform(transform_), eyepos(eyeposition), edgesverts(edgevcount), vertices(vertices_), partcount(pcount), _pad(0), psysdata(data), particles(p_) {}
}

namespace NRadEngine {
void CSetupParticleRenderBufferTask::Execute(CSetupParticleRenderBufferTask &data)
{
    C3Vector framex = C3Vector::unitx;
    C3Vector framey = C3Vector::unity;
    C3Vector framez = C3Vector::unitz;
    const C3Vector viewz = data.viewmatrix.Col2().To3D();
    const unsigned int rotatebillboards = data.psysdata.RotateBillboards() && data.psysdata.BillboardMode() != CParticleSystemData::eBillboardNone &&
                                          data.psysdata.BillboardMode() != CParticleSystemData::eBillboardAlignVelocity;
    float lerp = 1.0f;
    unsigned int sharednormals = 0;
    switch (data.psysdata.NormalMode()) {
    case CParticleSystemData::eRounded100:
        lerp = 0.05f;
        break;
    case CParticleSystemData::eRounded75:
        lerp = 0.25f;
        break;
    case CParticleSystemData::eRounded50:
        lerp = 0.5f;
    case CParticleSystemData::eRounded25:
        lerp = 0.75f;
        break;
    default:
        sharednormals = 1;
        break;
    }

    C33Matrix rotationmatrix;
    for (unsigned __int64 i = 0; i < data.partcount; ++i) {
        const SInterpolatedState &pstate = data.particles[i];
        float z = 0.0f;
        pstate.ori.ToRotationMatrix(rotationmatrix);
        if (rotatebillboards) {
            float temp = 0.0f;
            pstate.ori.ToEulerAngles(temp, temp, z);
        }
        switch (data.psysdata.BillboardMode()) {
        case CParticleSystemData::eBillboardAlignVelocity: {
            framey = pstate.ori.VectorPart();
            const float mag = framey.Mag();
            if (mag != 0.0f) {
                const float invmag = 1.0f / mag;
                const float combinedstretch = invmag + data.psysdata.VelStretch();
                framey *= combinedstretch;
            } else {
                framey = C3Vector::unity * 0.001f;
            }
            framez = data.psysdata.BBLocalViewer() ? pstate.pos - data.eyepos : -viewz;
            framex = framey.Cross(framez).Normalized();
            break;
        }
        case CParticleSystemData::eBillboardAlignLocalY:
            framey = data.transform.Row1();
            framez = data.psysdata.BBLocalViewer() ? pstate.pos - data.eyepos : -viewz;
            framex = framey.Cross(framez).Normalized();
            break;
        case CParticleSystemData::eBillboardNone:
            framex = rotationmatrix.Row0();
            framey = rotationmatrix.Row1();
            break;
        case CParticleSystemData::eBillboardCameraFacing:
            framex = -data.viewmatrix.Col0().To3D();
            framey = data.viewmatrix.Col1().To3D();
            break;
        case CParticleSystemData::eBillboardLocalXZ:
            framex = data.transform.Row0();
            framey = -data.transform.Row2();
            break;
        case CParticleSystemData::eBillboardLocalXY:
            framex = data.transform.Row0();
            framey = data.transform.Row1();
            break;
        }
        framez = C3Vector::Cross(framex, framey);
        if (rotatebillboards) {
            CQuaternion newori;
            newori.FromAngleAxis(z, framez);
            newori.ToRotationMatrix(rotationmatrix);
            framex = rotationmatrix * framex;
            framey = rotationmatrix * framey;
        }

        const float scale = pstate.scale;
        const float scalex = scale * data.psysdata.ScaleX();
        const float scaley = scale * data.psysdata.ScaleY();
        framex *= scalex;
        framey *= scaley;
        const C3Vector v11 = framex + framey;
        const C3Vector v10 = framex - framey;
        const C3Vector v00 = -v11;
        const C3Vector v01 = -v10;
        const CImVector color(pstate.color);

        framex.Normalize();
        framey.Normalize();
        framez.Normalize();
        C3Vector normalbase = framex + framey;
        normalbase.Normalize();
        C3Vector v11normal = C3Vector::Lerp(lerp, normalbase, framez);
        v11normal.Normalize();
        C3Vector v10normal = v11normal;
        if (!sharednormals) {
            v10normal -= C3Vector::Dot(framey, v11normal) * framey * 2.0f;
            v10normal.Normalize();
        }
        C3Vector v01normal = v11normal;
        if (!sharednormals) {
            v01normal -= C3Vector::Dot(framex, v11normal) * framex * 2.0f;
            v01normal.Normalize();
        }
        C3Vector v00normal = v01normal;
        if (!sharednormals) {
            v00normal -= C3Vector::Dot(framey, v01normal) * framey * 2.0f;
            v00normal.Normalize();
        }

        C2Vector t01(0.0f);
        C2Vector t00(0.0f);
        C2Vector t11(0.0f);
        C2Vector t10(0.0f);
        CalculateQuadUVs(pstate, t01, t00, t11, t10);

        const unsigned __int64 verticesperedge = data.edgesverts;
        const float delta = 1.0f / ((float)verticesperedge - 1.0f);
        unsigned __int64 vertidx = 0;
        const float age = pstate.age;
        for (unsigned __int64 scany = 0; scany < verticesperedge; ++scany) {
            const float dy = (float)scany * delta;
            for (unsigned __int64 scanx = 0; scanx < verticesperedge; ++scanx) {
                const float dx = (float)scanx * delta;
                const C3Vector p0 = CMath::Lerp(dx, v00, v10);
                const C3Vector p1 = CMath::Lerp(dx, v01, v11);
                if (!sharednormals) {
                    const C3Vector n0 = CMath::Lerp(dx, v00normal, v10normal);
                    const C3Vector n1 = CMath::Lerp(dx, v01normal, v11normal);
                    data.vertices[vertidx].norm = CMath::Lerp(dy, n0, n1);
                } else {
                    data.vertices[vertidx].norm = v00normal;
                }
                const C2Vector uv1 = CMath::Lerp(dx, t01, t11);
                const C2Vector uv0 = CMath::Lerp(dx, t00, t10);
                data.vertices[vertidx].pos = pstate.pos + CMath::Lerp(dy, p0, p1);
                data.vertices[vertidx].color = color;
                data.vertices[vertidx].texcoord = CMath::Lerp(dy, uv0, uv1);
                const float flipbookdelta = CMath::Abs(t01.x - t11.x);
                const float blend = CMath::Frac(age / flipbookdelta);
                data.vertices[vertidx].flipbookinfo.Set(flipbookdelta, blend);
                data.vertices[vertidx].tangent.Set(0.0f, 0.0f, 0.0f, 0.0f);
                ++vertidx;
            }
        }
        data.vertices += verticesperedge * verticesperedge;
    }
}
}
