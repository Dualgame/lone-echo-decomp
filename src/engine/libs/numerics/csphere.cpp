#include "numerics/c44matrix.h"
#include "numerics/intersections.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "numerics/cmath.h"
#include "numerics/cobb.h"
#include "numerics/cray.h"
#include "numerics/csphere.h"
#include "numerics/ctransf.h"

namespace NRadEngine {

CBox CSphere::FindExtrema(const CSphere *spheres, unsigned __int64 count) {
    if (count == 0)
        return CBox();
    C3Vector vmin = spheres[0].Minimum();
    C3Vector vmax = spheres[0].Maximum();
    for (unsigned __int64 i = 1; i < count; ++i) {
        C3Vector mn = spheres[i].Minimum();
        C3Vector mx = spheres[i].Maximum();
        if (vmin.x > mn.x) vmin.x = mn.x;
        if (vmax.x < mx.x) vmax.x = mx.x;
        if (vmin.y > mn.y) vmin.y = mn.y;
        if (vmax.y < mx.y) vmax.y = mx.y;
        if (vmax.z < mx.z) vmax.z = mx.z;
        if (vmin.z > mn.z) vmin.z = mn.z;
    }
    return CBox(vmin, vmax);
}

unsigned int CSphere::Intersects(const C3Vector &p) const { return IntersectsSphereVector(*this, p); }

unsigned int CSphere::Intersects(const CSphere &s) const { return IntersectsSphereSphere(*this, s); }

unsigned int CSphere::Intersects(const CBox &b, float &d) const { return IntersectsSphereBox(*this, b, d); }

unsigned int CSphere::Intersects(const CBox &b) const {
    float d;
    return Intersects(b, d);
}

unsigned int CSphere::Intersects(const CSphere &sweptsphere, const C3Vector &sweptaxis) const {
    return IntersectsSphereCapsule(*this, sweptsphere, sweptaxis);
}
unsigned int CSphere::IntersectsRay(const CRay &ray) const { return IntersectsSphereRay(*this, ray); }

CSphere CSphere::Bounding(const COBB &obb) { return CSphere(obb.center, obb.halfdims.Mag()); }

CSphere CSphere::Bounding(const CSphere &a, const CSphere &b) {
    CSphere sphere(0u);
    if (a.Contains(b))
        return a;
    if (b.Contains(a))
        return b;
    C3Vector centers = b.c - a.c;
    float distance = centers.Mag();
    if (CMath::FuzzyCmpGT(distance, 0.0f, 4.76837158203125e-07f))
        centers /= distance;
    sphere.r = (a.r + distance + b.r) * 0.5f;
    sphere.c = centers * sphere.r + (a.c - centers * a.r);
    return sphere;
}

CSphere CSphere::Bounding(const CSphere *spheres, unsigned __int64 count) {
    if (count > 2) {
        CSphere sphere(0u);
        sphere.c = FindExtrema(spheres, count).Center();
        sphere.r = (sphere.c - spheres[0].c).Mag() + spheres[0].r;
        for (unsigned __int64 i = 1; i < count; ++i) {
            float dist = (sphere.c - spheres[i].c).Mag() + spheres[i].r;
            if (dist > sphere.r)
                sphere.r = dist;
        }
        return sphere;
    }
    if (count == 2)
        return Bounding(spheres[0], spheres[1]);
    if (count == 1)
        return spheres[0];
    return CSphere(C3Vector::zero, 0.0f);
}

unsigned int CSphere::Intersects(const COBB &b) const { return IntersectsSphereOBB(*this, b); }

unsigned int IntersectsCapsuleSphere(const CSphere &capsulesphere, const C3Vector &dir, const CSphere &staticsphere) {
    C3Vector closestpt(0.0f);
    float proj = dir.Dot(staticsphere.c - capsulesphere.c);
    if (proj < 0.0f) {
        closestpt = capsulesphere.c;
    } else {
        float dirsquared = dir.Dot(dir);
        if (proj > dirsquared)
            closestpt = capsulesphere.c + dir;
        else
            closestpt = capsulesphere.c + (proj / dirsquared) * dir;
    }
    float distsq = (closestpt - staticsphere.c).SquaredMag();
    if (distsq < CMath::Square(capsulesphere.r + staticsphere.r))
        return 1;
    return 0;
}

unsigned int IntersectsOBBSphere(const COBB &obb, const CSphere &sphere) {
    C3Vector pointobbspace = sphere.c;
    pointobbspace = pointobbspace - obb.center;
    pointobbspace = pointobbspace * obb.ori.Conjugate();
    C3Vector halfdims = obb.halfdims;
    CBox box(C3Vector(-halfdims.x, -halfdims.y, -halfdims.z), C3Vector(halfdims.x, halfdims.y, halfdims.z));
    CSphere sphereobbspace(pointobbspace, sphere.r);
    return IntersectsSphereBox(sphereobbspace, box);
}

}

namespace NRadEngine {
CSphere CSphere::Transform(const CTransfQ &xform) const {
    CSphere s(c * xform, 0.0f);
    s.r = xform.s * r;
    return s;
}
}
