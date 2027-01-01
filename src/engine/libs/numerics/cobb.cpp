#include "numerics/c44matrix.h"
#include "numerics/intersections.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "numerics/cobb.h"
#include "numerics/cquaternion.h"
#include "numerics/cray.h"
#include "numerics/csphere.h"
#include "numerics/ctransf.h"

namespace NRadEngine {
void COBB::Init(const CBox &box, CTransfQ xform) {
    C44Matrix matxform(xform);
    float scale = xform.s * 0.5f;
    ori = xform.r;
    center = box.Center() * matxform;
    halfdims = C3Vector(box.Width() * scale, box.Height() * scale, box.Depth() * scale);
}
}
namespace NRadEngine {

COBB::COBB(const CBox &box, const CTransfQ &xform) { Init(box, xform); }
}
namespace NRadEngine {

COBB::COBB(const C3Vector &left, const C3Vector &up, const C3Vector &forward, const C3Vector &ctr) {
    C33Matrix basis;
    basis.Row0() = left;
    basis.Row1() = up;
    basis.Row2() = forward;
    basis.Row0().Normalize();
    basis.Row1().Normalize();
    basis.Row2().Normalize();
    ori.FromRotationMatrix(basis);
    halfdims = C3Vector(left.Mag(), up.Mag(), forward.Mag());
    center = ctr;
}
}
namespace NRadEngine {

COBB::COBB(const C3Vector &ctr, const CQuaternion &orientation, const C3Vector &extent) {
    center = ctr;
    ori = orientation;
    halfdims = extent;
}
}
namespace NRadEngine {
void COBB::ComputePoints(C3Vector *const points) const {
    C33Matrix basis;
    basis = ori;
    C3Vector axes[3];
    axes[0] = basis.Row0() * halfdims.x;
    axes[1] = basis.Row1() * halfdims.y;
    axes[2] = basis.Row2() * halfdims.z;
    for (unsigned int u = 0; u != 8; ++u) {
        points[u] = center;
        points[u] += ((u & 1) ? -axes[0] : axes[0]) + ((u & 2) ? -axes[1] : axes[1]) + ((u & 4) ? -axes[2] : axes[2]);
    }
}
}

namespace NRadEngine {
void COBB::ComputeAABB(CBox *box) const {
    C3Vector points[8];
    ComputePoints(points);
    for (unsigned __int64 u = 0; u < 8; ++u)
        box->Add(points[u]);
}
}

namespace NRadEngine {

unsigned int COBB::Intersects(const C3Vector &point) const { return IntersectsOBBPoint(*this, point); }

unsigned int COBB::Intersects(const CSphere &sphere) const { return IntersectsOBBSphere(*this, sphere); }

unsigned int COBB::Intersects(const CBox &box) const { return IntersectsOBBBox(*this, box); }

unsigned int IntersectsOBBRay(const COBB &obb, const CRay &ray) {
    C3Vector pointobbspace = ray.origin;
    pointobbspace = pointobbspace - obb.Center();
    pointobbspace = pointobbspace * obb.Orientation().Inverse();
    C3Vector dirobbspace = ray.dir * obb.Orientation().Inverse();
    C3Vector halfdims = obb.HalfDims();
    CBox box(C3Vector(-halfdims.x, -halfdims.y, -halfdims.z), C3Vector(halfdims.x, halfdims.y, halfdims.z));
    CRay rayobbspace(pointobbspace, dirobbspace);
    return IntersectsBoxRay(box, rayobbspace);
}

unsigned int COBB::IntersectsRay(const CRay &ray) const { return IntersectsOBBRay(*this, ray); }

unsigned int COBB::Encloses(const C3Vector &p) const { return IntersectsOBBPoint(*this, p); }

unsigned int COBB::HasZeroVolume() const { return halfdims.x * halfdims.y * halfdims.z == 0.0f; }

unsigned int COBB::Encloses(const CSphere &sphere) const {
    C3Vector pointobbspace = sphere.c;
    pointobbspace = pointobbspace - center;
    pointobbspace = pointobbspace * ori.Conjugate();
    return -halfdims.x < pointobbspace.x - sphere.r && -halfdims.y < pointobbspace.y - sphere.r &&
           -halfdims.z < pointobbspace.z - sphere.r && halfdims.x > pointobbspace.x + sphere.r &&
           halfdims.y > pointobbspace.y + sphere.r && halfdims.z > pointobbspace.z + sphere.r;
}

unsigned int COBB::Intersects(const COBB &obb) const { return IntersectsOBBOBB(*this, obb); }

unsigned int IntersectsOBBBox(const COBB &obb, const CBox &box) {
    COBB obbforbox(box, CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f));
    return IntersectsOBBOBB(obb, obbforbox);
}

float COBB::Volume() const { return halfdims.x * halfdims.y * halfdims.z * 8.0f; }

}

namespace NRadEngine {
C3Vector COBB::PointClosestTo(const C3Vector &p) const {
    C3Vector d = p - center;
    C3Vector result = center;
    C33Matrix basis = ori;
    C3Vector axes[3];
    axes[0] = basis.Row0();
    axes[1] = basis.Row1();
    axes[2] = basis.Row2();
    const float extents[3] = { halfdims.x, halfdims.y, halfdims.z };
    for (unsigned __int64 i = 0; i < 3; ++i) {
        float dist = C3Vector::Dot(d, axes[i]);
        if (dist > extents[i])
            dist = extents[i];
        else if (dist < -extents[i])
            dist = -extents[i];
        result += dist * axes[i];
    }
    return result;
}
}

namespace NRadEngine {

C3Vector COBB::ClosestSurfacePointTo(const C3Vector &p) const {
    C3Vector d = p - center;
    C3Vector result = center;
    C33Matrix basis = ori;
    C3Vector axes[3];
    axes[0] = basis.Row0();
    axes[1] = basis.Row1();
    axes[2] = basis.Row2();
    float extents[3];
    for (unsigned __int64 i = 0; i < 3; ++i)
        extents[i] = halfdims[i];
    unsigned int outside = 0;
    unsigned int negative = 0;
    float shortestdist = 3.402823466e+38F;
    unsigned __int64 closestaxis = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < 3; ++i) {
        float diff = 3.402823466e+38F;
        unsigned int neg = 0;
        float dist = C3Vector::Dot(d, axes[i]);
        if (dist > extents[i]) {
            dist = extents[i];
            outside = 1;
        } else if (dist < -extents[i]) {
            dist = -extents[i];
            outside = 1;
        } else if (dist > 0.0f) {
            diff = extents[i] - dist;
            neg = 0;
        } else {
            diff = (-extents[i] - dist) * -1.0f;
            neg = 1;
        }
        result += dist * axes[i];
        if (diff < shortestdist) {
            shortestdist = diff;
            closestaxis = i;
            negative = neg;
        }
    }
    if (!outside)
        result += (shortestdist * axes[closestaxis]) * (negative ? -1.0f : 1.0f);
    return result;
}

}

namespace NRadEngine {
COBB COBB::Transform(const CTransfQ &xform) const {
    return COBB(center * xform, xform.r * ori, halfdims * xform.S());
}
}

namespace NRadEngine {
void COBB::Translate(const C3Vector &offset) { center += offset; }
}
