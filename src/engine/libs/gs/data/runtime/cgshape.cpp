#include "gs/data/cgshape.h"
#include "numerics/c3vector.h"

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cplane.h"
namespace NRadEngine {
C3Vector CGShape::MapPolarSphere(unsigned __int64 x, unsigned __int64 y, unsigned __int64 divs)
{
    RAD_ASSERT(divs < 0xffff);
    const unsigned short ydivs = (unsigned short)(divs >> 1);
    const float yscale = 3.14159274f / (float)(ydivs - 1);
    const float xscale = 6.28318548f / (float)divs;
    float ps = 0.0f, pc = 0.0f;
    CMath::SinCos((float)x * xscale, ps, pc);
    float rs = 0.0f, rc = 0.0f;
    CMath::SinCos((float)y * yscale, rs, rc);
    return C3Vector(pc * rs, rc, ps * rs);
}
}
namespace NRadEngine {
void CGShape::SetupIndexedSolidBox(unsigned short& vbidx, unsigned short& ibidx, C3Vector* vertices, unsigned short* indices) {
    unsigned short index = vbidx;
    unsigned short vertidx = ibidx;

    vertices[vertidx++] = C3Vector(0.0f, 1.0f, 0.0f);
    vertices[vertidx++] = C3Vector(0.0f, 1.0f, 1.0f);
    vertices[vertidx++] = C3Vector(1.0f, 1.0f, 1.0f);
    vertices[vertidx++] = C3Vector(1.0f, 1.0f, 0.0f);
    vertices[vertidx++] = C3Vector(0.0f, 0.0f, 0.0f);
    vertices[vertidx++] = C3Vector(0.0f, 0.0f, 1.0f);
    vertices[vertidx++] = C3Vector(1.0f, 0.0f, 1.0f);
    vertices[vertidx++] = C3Vector(1.0f, 0.0f, 0.0f);

    indices[index++] = vbidx + 0;
    indices[index++] = vbidx + 3;
    indices[index++] = vbidx + 7;
    indices[index++] = vbidx + 7;
    indices[index++] = vbidx + 4;
    indices[index++] = vbidx + 0;
    indices[index++] = vbidx + 2;
    indices[index++] = vbidx + 1;
    indices[index++] = vbidx + 5;
    indices[index++] = vbidx + 5;
    indices[index++] = vbidx + 6;
    indices[index++] = vbidx + 2;
    indices[index++] = vbidx + 3;
    indices[index++] = vbidx + 2;
    indices[index++] = vbidx + 6;
    indices[index++] = vbidx + 6;
    indices[index++] = vbidx + 7;
    indices[index++] = vbidx + 3;
    indices[index++] = vbidx + 1;
    indices[index++] = vbidx + 0;
    indices[index++] = vbidx + 4;
    indices[index++] = vbidx + 4;
    indices[index++] = vbidx + 5;
    indices[index++] = vbidx + 1;
    indices[index++] = vbidx + 1;
    indices[index++] = vbidx + 2;
    indices[index++] = vbidx + 3;
    indices[index++] = vbidx + 3;
    indices[index++] = vbidx + 0;
    indices[index++] = vbidx + 1;
    indices[index++] = vbidx + 4;
    indices[index++] = vbidx + 7;
    indices[index++] = vbidx + 6;
    indices[index++] = vbidx + 6;
    indices[index++] = vbidx + 5;
    indices[index++] = vbidx + 4;

    vbidx = vertidx;
    ibidx = index;
}
}

namespace NRadEngine {

void CGShape::SetupIndexedSolidSphere(unsigned short &vbidx, unsigned short &ibidx, C3Vector *verts, unsigned short *indices, float *pscale, unsigned __int64 numdivs)
{
    RAD_ASSERT(numdivs >= 6);
    const unsigned short divs = (unsigned short)numdivs;
    const unsigned short ydivs = divs >> 1;
    unsigned short v = vbidx;
    float mindist = 1.0f;
    for (unsigned short y = 0; y < ydivs; ++y) {
        const unsigned short xdivs = (y == 0 || y == ydivs - 1) ? 1 : divs;
        for (unsigned short x = 0; x < xdivs; ++x)
            verts[v++] = MapPolarSphere(x, y, divs);
    }

    for (unsigned short i = 0; i < divs; ++i) {
        const unsigned short b = i + 1;
        const unsigned short c = (i + 1) % divs + 1;
        indices[ibidx++] = 0;
        indices[ibidx++] = c;
        indices[ibidx++] = b;
        const CPlane plane(verts[0], verts[b], verts[c]);
        mindist = CMath::Min(CMath::Abs(plane.d), mindist);
    }

    for (unsigned short y = 1; y < ydivs - 2; ++y) {
        for (unsigned short x = 0; x < divs; ++x) {
            const unsigned short row = (y - 1) * divs + 1;
            const unsigned short a = row + x;
            const unsigned short b = row + (x + 1) % divs;
            const unsigned short c = a + divs;
            const unsigned short d = b + divs;
            indices[ibidx++] = d;
            indices[ibidx++] = c;
            indices[ibidx++] = a;
            CPlane plane(verts[d], verts[c], verts[a]);
            mindist = CMath::Min(CMath::Abs(plane.d), mindist);
            indices[ibidx++] = a;
            indices[ibidx++] = b;
            indices[ibidx++] = d;
            plane = CPlane(verts[a], verts[b], verts[d]);
            mindist = CMath::Min(CMath::Abs(plane.d), mindist);
        }
    }

    for (unsigned short i = 0; i < divs; ++i) {
        const unsigned short last = v - 1;
        const unsigned short row = last - divs;
        const unsigned short b = row + i;
        const unsigned short c = row + (i + 1) % divs;
        indices[ibidx++] = last;
        indices[ibidx++] = b;
        indices[ibidx++] = c;
        const CPlane plane(verts[last], verts[b], verts[c]);
        mindist = CMath::Min(CMath::Abs(plane.d), mindist);
    }

    const float scale = 1.0f / mindist;
    if (pscale)
        *pscale = scale;
    while (vbidx < v)
        verts[vbidx++] *= scale;
}
}

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
void CGShape::SetupIndexedSolidCone(unsigned short &vbidx, unsigned short &ibidx, C3Vector *verts, unsigned short *indices, float *pscale)
{
    static float step = 0.314159274f;
    verts[vbidx++] = C3Vector(0.0f);
    static float scale = 1.0f / CMath::Cos(step * 0.5f);
    if (pscale)
        *pscale = scale;
    float iter = 0.0f;
    while (iter <= 6.28318548f) {
        float rs, rc;
        CMath::SinCos(iter, rs, rc);
        iter += step;
        verts[vbidx++] = C3Vector(rs, rc, 1.0f) * scale;
    }
    for (unsigned short i = 0; i < 19; ++i) {
        indices[ibidx++] = 0;
        indices[ibidx++] = i + 1;
        indices[ibidx++] = i + 2;
    }
    indices[ibidx++] = 0;
    indices[ibidx++] = 20;
    indices[ibidx++] = 1;
    verts[vbidx++] = C3Vector(0.0f, 0.0f, 1.0f);
    for (unsigned short i = 0; i < 19; ++i) {
        indices[ibidx++] = i + 2;
        indices[ibidx++] = i + 1;
        indices[ibidx++] = 21;
    }
    indices[ibidx++] = 1;
    indices[ibidx++] = 20;
    indices[ibidx++] = 21;
}
}

namespace NRadEngine {
unsigned __int64 CGShape::NumIndicesForSolidSphere(unsigned __int64 numdivs)
{
    const unsigned short divs = (unsigned short)numdivs;
    const unsigned short stacks = divs >> 1;
    const unsigned short rows = stacks - 3;
    const unsigned short bodyindices = rows * divs * 3 * 2;
    const unsigned short capindices = divs * 3 * 2;
    return bodyindices + capindices;
}
unsigned __int64 CGShape::NumVerticesForSolidSphere(unsigned __int64 numdivs)
{
    const unsigned short divs = (unsigned short)numdivs;
    const unsigned short stacks = divs >> 1;
    const unsigned short rows = stacks - 2;
    const unsigned short bodyverts = rows * divs;
    return bodyverts + 2;
}
}

namespace NRadEngine {
void CGShape::SetupIndexedLineArrow(unsigned short &vbidx, unsigned short &ibidx, C3Vector *vertices, unsigned short *indices) {
    unsigned short vertidx = vbidx;
    unsigned short index = ibidx;
    C3Vector base(0.0f, 0.0f, 0.0f);
    C3Vector tip(0.0f, 1.0f, 0.0f);
    C3Vector neck = tip - C3Vector(0.0f, 0.1f, 0.0f);
    C3Vector a = neck + C3Vector(0.1f, 0.0f, 0.1f);
    C3Vector b = neck + C3Vector(0.1f, 0.0f, -0.1f);
    C3Vector c = neck + C3Vector(-0.1f, 0.0f, -0.1f);
    C3Vector d = neck + C3Vector(-0.1f, 0.0f, 0.1f);

    unsigned short baseidx = vertidx;
    vertices[vertidx++] = base;
    unsigned short tipidx = vertidx;
    vertices[vertidx++] = tip;
    unsigned short aidx = vertidx;
    vertices[vertidx++] = a;
    unsigned short bidx = vertidx;
    vertices[vertidx++] = b;
    unsigned short cidx = vertidx;
    vertices[vertidx++] = c;
    unsigned short didx = vertidx;
    vertices[vertidx++] = d;

    indices[index++] = baseidx;
    indices[index++] = tipidx;
    indices[index++] = tipidx;
    indices[index++] = aidx;
    indices[index++] = tipidx;
    indices[index++] = bidx;
    indices[index++] = tipidx;
    indices[index++] = cidx;
    indices[index++] = tipidx;
    indices[index++] = didx;
    indices[index++] = aidx;
    indices[index++] = bidx;
    indices[index++] = bidx;
    indices[index++] = cidx;
    indices[index++] = cidx;
    indices[index++] = didx;
    indices[index++] = didx;
    indices[index++] = aidx;
}

void CGShape::SetupIndexedSolidArrow(unsigned short &vbidx, unsigned short &ibidx, C3Vector *vertices, unsigned short *indices) {
    C3Vector base(0.0f, 0.0f, 0.0f);
    C3Vector neck(0.0f, 0.9f, 0.0f);
    C3Vector scale(0.03f, neck.y, 0.03f);
    C3Vector offset(0.5f, 0.0f, 0.5f);
    C3Vector a = neck + C3Vector(0.1f, 0.0f, 0.1f);
    C3Vector b = neck + C3Vector(0.1f, 0.0f, -0.1f);
    C3Vector c = neck + C3Vector(-0.1f, 0.0f, -0.1f);
    C3Vector d = neck + C3Vector(-0.1f, 0.0f, 0.1f);
    C3Vector tip(0.0f, 1.0f, 0.0f);

    unsigned short start = vbidx;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 1.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(1.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 1.0f) - offset) * scale;
    vertices[vbidx++] = (C3Vector(0.0f, 0.0f, 0.0f) - offset) * scale;
    vertices[vbidx++] = tip;
    vertices[vbidx++] = a;
    vertices[vbidx++] = b;
    vertices[vbidx++] = tip;
    vertices[vbidx++] = b;
    vertices[vbidx++] = c;
    vertices[vbidx++] = tip;
    vertices[vbidx++] = c;
    vertices[vbidx++] = d;
    vertices[vbidx++] = tip;
    vertices[vbidx++] = d;
    vertices[vbidx++] = a;
    vertices[vbidx++] = c;
    vertices[vbidx++] = b;
    vertices[vbidx++] = a;
    vertices[vbidx++] = a;
    vertices[vbidx++] = d;
    vertices[vbidx++] = c;

    for (unsigned int i = 0; i < 54; ++i)
        indices[ibidx++] = (unsigned short)(start + i);
    unsigned int idxcount = vbidx - start;
    RAD_ASSERT(idxcount == kNumSolidArrowVertices);
}
}
