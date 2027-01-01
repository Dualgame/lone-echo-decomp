#include "numerics/c44matrix.h"
#include "numerics/intersections.h"
#include "os/thread/csysthread.h"
#include "numerics/crandom.h"
#include "threading/cthreaddata.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "numerics/cmath.h"
#include "numerics/cobb.h"
#include "numerics/cplane.h"
#include "numerics/cray.h"
#include "numerics/csphere.h"

namespace NRadEngine {

float CBox::_rnd(float rn) { return CThreadData<CRandom, 0>::Instance()->real_() * rn; }

CBox CBox::Bounding(const C3Vector *vectors, unsigned __int64 count) {
    if (count == 0)
        return CBox();
    C3Vector vmin = vectors[0];
    C3Vector vmax = vmin;
    for (unsigned __int64 i = 1; i < count; ++i) {
        if (vmin.x > vectors[i].x)
            vmin.x = vectors[i].x;
        else if (vmax.x < vectors[i].x)
            vmax.x = vectors[i].x;

        if (vmin.y > vectors[i].y)
            vmin.y = vectors[i].y;
        else if (vmax.y < vectors[i].y)
            vmax.y = vectors[i].y;

        if (vmin.z > vectors[i].z)
            vmin.z = vectors[i].z;
        else if (vmax.z < vectors[i].z)
            vmax.z = vectors[i].z;
    }
    return CBox(vmin, vmax);
}

CBox CBox::Bounding(const CBox &aabb, const C44Matrix &transform) {
    C33Matrix mtxabs(false);
    transform.ConvertTo33_(mtxabs);
    mtxabs.Row0() = C3Vector::Abs(mtxabs.Row0());
    mtxabs.Row1() = C3Vector::Abs(mtxabs.Row1());
    mtxabs.Row2() = C3Vector::Abs(mtxabs.Row2());

    C3Vector ctr = aabb.Center();
    const C3Vector ext = (aabb.t - ctr) * mtxabs;
    ctr += transform.Row3AsVec3();
    return CBox(ctr - ext, ctr + ext);
}

unsigned int CBox::Intersects(const CSphere &s) const { return IntersectsBoxSphere(*this, s); }

unsigned int CBox::Intersects(const CBox &box) const { return IntersectsBoxBox(*this, box); }

unsigned int CBox::Intersects(const CSphere &sweptsphere, const C3Vector &sweptaxis) const {
    return IntersectsBoxCapsule(*this, sweptsphere, sweptaxis);
}

unsigned int CBox::IntersectsSweptSphere(const CSphere &sweptsphere, const C3Vector &sweptdir, float &time) const {
    return IntersectsBoxSweptSphere(*this, sweptsphere, sweptdir, time);
}

inline unsigned int IntersectsSweptPointBox(const CRay &sweptpoint, const CBox &box, float &t, C3Vector &intersectpt) {
    float tmin = 0.0f;
    float tmax = 1.0f;
    if (!IntersectsSweptPointBox(sweptpoint, box, tmin, tmax))
        return 0;
    t = tmin;
    intersectpt = sweptpoint.origin + sweptpoint.dir * tmin;
    return 1;
}

inline unsigned int IntersectsSweptPointCapsule(const CRay &sweptpoint, const CSphere &sweptsphere, const C3Vector &sweptaxis,
                                                float &t) {
    C3Vector intersectpt(false);
    return IntersectsSweptPointCapsule(sweptpoint, sweptsphere, sweptaxis, t, intersectpt);
}

inline C3Vector GetBoxCorner(CBox box, unsigned __int64 n) {
    C3Vector corner(false);
    corner.x = (n & 1) ? box.t.x : box.b.x;
    corner.y = (n & 2) ? box.t.y : box.b.y;
    corner.z = (n & 4) ? box.t.z : box.b.z;
    return corner;
}

unsigned int IntersectsSweptSphereBox(const CSphere &sweptsphere, const C3Vector &sweptaxis, const CBox &box, float &t) {
    C3Vector expandedmin = box.b;
    C3Vector expandedmax = box.t;
    expandedmin.x -= sweptsphere.r;
    expandedmin.y -= sweptsphere.r;
    expandedmin.z -= sweptsphere.r;
    expandedmax.x += sweptsphere.r;
    expandedmax.y += sweptsphere.r;
    expandedmax.z += sweptsphere.r;
    CBox expandedbox(expandedmin, expandedmax);
    CRay sweptpt(sweptsphere.c, sweptaxis);
    C3Vector intersectpt(false);
    if (!IntersectsSweptPointBox(sweptpt, expandedbox, t, intersectpt))
        return 0;
    unsigned __int64 u = 0;
    unsigned __int64 v = 0;
    if (intersectpt.x < box.b.x) u |= 1;
    if (intersectpt.x > box.t.x) v |= 1;
    if (intersectpt.y < box.b.y) u |= 2;
    if (intersectpt.y > box.t.y) v |= 2;
    if (intersectpt.z < box.b.z) u |= 4;
    if (intersectpt.z > box.t.z) v |= 4;
    unsigned __int64 mask = u + v;
    if (mask == 7) {
        float tmin = 3.402823466e+38f;
        CSphere capsulecorner(GetBoxCorner(box, v), sweptsphere.r);
        C3Vector axis1 = GetBoxCorner(box, v ^ 1) - capsulecorner.c;
        C3Vector axis2 = GetBoxCorner(box, v ^ 2) - capsulecorner.c;
        C3Vector axis3 = GetBoxCorner(box, v ^ 4) - capsulecorner.c;
        if (IntersectsSweptPointCapsule(sweptpt, capsulecorner, axis1, t))
            tmin = CMath::Min(t, tmin);
        if (IntersectsSweptPointCapsule(sweptpt, capsulecorner, axis2, t))
            tmin = CMath::Min(t, tmin);
        if (IntersectsSweptPointCapsule(sweptpt, capsulecorner, axis3, t))
            tmin = CMath::Min(t, tmin);
        if (CMath::FuzzyCmpEQ(3.402823466e+38f, tmin, 4.76837158e-07f))
            return 0;
        t = tmin;
        return 1;
    }
    if ((mask & (mask - 1)) == 0)
        return 1;
    CSphere capsulesphere(GetBoxCorner(box, v), sweptsphere.r);
    C3Vector axis = GetBoxCorner(box, u ^ 7) - capsulesphere.c;
    return IntersectsSweptPointCapsule(sweptpt, capsulesphere, axis, t);
}

inline unsigned int BoxContains(const CBox &box, const C3Vector &p) {
    return p.x > box.b.x && p.y > box.b.y && p.z > box.b.z && p.x < box.t.x && p.y < box.t.y && p.z < box.t.z;
}

unsigned int IntersectsCapsuleBox(const CSphere &s, const C3Vector &dir, const CBox &b) {
    SBoxFace faces[6];
    if (BoxContains(b, s.c) || BoxContains(b, s.c + dir))
        return 1;
    faces[0].faceplane = CPlane(C3Vector(0.0f, 0.0f, -1.0f), C3Vector(b.b.x, b.b.y, b.b.z));
    faces[0].min = C3Vector(b.b.x, b.b.y, b.b.z);
    faces[0].max = C3Vector(b.t.x, b.t.y, b.b.z);
    faces[1].faceplane = CPlane(C3Vector(0.0f, 0.0f, 1.0f), C3Vector(b.t.x, b.t.y, b.t.z));
    faces[1].min = C3Vector(b.b.x, b.b.y, b.t.z);
    faces[1].max = C3Vector(b.t.x, b.t.y, b.t.z);
    faces[2].faceplane = CPlane(C3Vector(-1.0f, 0.0f, 0.0f), C3Vector(b.b.x, b.b.y, b.b.z));
    faces[2].min = C3Vector(b.b.x, b.b.y, b.b.z);
    faces[2].max = C3Vector(b.b.x, b.t.y, b.t.z);
    faces[3].faceplane = CPlane(C3Vector(1.0f, 0.0f, 0.0f), C3Vector(b.t.x, b.t.y, b.t.z));
    faces[3].min = C3Vector(b.t.x, b.b.y, b.b.z);
    faces[3].max = C3Vector(b.t.x, b.t.y, b.t.z);
    faces[4].faceplane = CPlane(C3Vector(0.0f, -1.0f, 0.0f), C3Vector(b.b.x, b.b.y, b.b.z));
    faces[4].min = C3Vector(b.b.x, b.b.y, b.b.z);
    faces[4].max = C3Vector(b.t.x, b.b.y, b.t.z);
    faces[5].faceplane = CPlane(C3Vector(0.0f, 1.0f, 0.0f), C3Vector(b.t.x, b.t.y, b.t.z));
    faces[5].min = C3Vector(b.b.x, b.t.y, b.b.z);
    faces[5].max = C3Vector(b.t.x, b.t.y, b.t.z);
    SLineSegment edges[12];
    edges[0].base = b.b;
    edges[0].end = C3Vector(b.t.x, b.b.y, b.b.z);
    edges[1].base = b.b;
    edges[1].end = C3Vector(b.b.x, b.t.y, b.b.z);
    edges[2].base = b.b;
    edges[2].end = C3Vector(b.b.x, b.b.y, b.t.z);
    edges[3].base = C3Vector(b.b.x, b.t.y, b.t.z);
    edges[3].end = b.t;
    edges[4].base = edges[3].base;
    edges[4].end = C3Vector(b.b.x, b.t.y, b.b.z);
    edges[5].base = edges[3].base;
    edges[5].end = C3Vector(b.b.x, b.b.y, b.t.z);
    edges[6].base = C3Vector(b.t.x, b.b.y, b.t.z);
    edges[6].end = C3Vector(b.b.x, b.b.y, b.t.z);
    edges[7].base = edges[6].base;
    edges[7].end = b.t;
    edges[8].base = edges[6].base;
    edges[8].end = C3Vector(b.t.x, b.b.y, b.b.z);
    edges[9].base = C3Vector(b.t.x, b.t.y, b.b.z);
    edges[9].end = C3Vector(b.b.x, b.t.y, b.b.z);
    edges[10].base = edges[9].base;
    edges[10].end = b.t;
    edges[11].base = edges[9].base;
    edges[11].end = C3Vector(b.t.x, b.b.y, b.b.z);
    for (unsigned __int64 i = 0; i < 12; ++i) {
        C3Vector closestptedge;
        C3Vector closestptsweptaxis;
        ClosestPointsLineSegments(CRay(edges[i].base, edges[i].end - edges[i].base), CRay(s.c, dir), closestptedge,
                                  closestptsweptaxis, NULL, NULL);
        if ((closestptedge - closestptsweptaxis).SquaredMag() < CMath::Square(s.r))
            return 1;
    }
    for (unsigned __int64 i = 0; i < 6; ++i) {
        C3Vector closestptaxis;
        C3Vector closestptplane;
        ClosestPointsLineSegmentPlane(CRay(s.c, dir), faces[i].faceplane, closestptaxis, closestptplane);
        if (!CMath::FuzzyCmpEQ(faces[i].min.y, faces[i].max.z, 4.76837158e-07f) &&
            (closestptplane.y < faces[i].min.y || closestptplane.y > faces[i].max.y))
            continue;
        if (!CMath::FuzzyCmpEQ(faces[i].min.x, faces[i].max.x, 4.76837158e-07f) &&
            (closestptplane.x < faces[i].min.x || closestptplane.x > faces[i].max.x))
            continue;
        if (!CMath::FuzzyCmpEQ(faces[i].min.z, faces[i].max.z, 4.76837158e-07f) &&
            (closestptplane.z < faces[i].min.z || closestptplane.z > faces[i].max.z))
            continue;
        if ((closestptplane - closestptaxis).SquaredMag() < CMath::Square(s.r))
            return 1;
    }
    return 0;
}

inline void OBBProject(const C3Vector *pts, const C3Vector &axis, float &min, float &max) {
    min = HUGE_VALF;
    max = -HUGE_VALF;
    for (unsigned int i = 0; i != 8; ++i) {
        float d = C3Vector::Dot(pts[i], axis);
        min = CMath::Min(min, d);
        max = CMath::Max(max, d);
    }
}

unsigned int IntersectsOBBOBB(const COBB &b1, const COBB &b2) {
    C3Vector lhs[8];
    C3Vector rhs[8];
    b1.ComputePoints(lhs);
    b2.ComputePoints(rhs);
    C33Matrix thisbasis = b1.Orientation();
    C3Vector axes[3];
    axes[0] = thisbasis.Row0(); axes[1] = thisbasis.Row1(); axes[2] = thisbasis.Row2();
    C33Matrix otherbasis = b2.Orientation();
    C3Vector otheraxes[3];
    otheraxes[0] = otherbasis.Row0(); otheraxes[1] = otherbasis.Row1(); otheraxes[2] = otherbasis.Row2();
    for (unsigned int r = 0; r != 3; ++r) {
        float min0, max0, min1, max1;
        OBBProject(lhs, axes[r], min0, max0);
        OBBProject(rhs, axes[r], min1, max1);
        if (min0 > max1 || max0 < min1)
            return 0;
    }
    for (unsigned int r = 0; r != 3; ++r) {
        float min0, max0, min1, max1;
        OBBProject(lhs, otheraxes[r], min0, max0);
        OBBProject(rhs, otheraxes[r], min1, max1);
        if (min0 > max1 || max0 < min1)
            return 0;
    }
    for (unsigned int r = 0; r != 3; ++r) {
        for (unsigned int s = 0; s != 3; ++s) {
            const C3Vector axis = C3Vector::Cross(axes[r], otheraxes[r]);
            float min0, max0, min1, max1;
            OBBProject(lhs, axis, min0, max0);
            OBBProject(rhs, axis, min1, max1);
            if (min0 > max1 || max0 < min1)
                return 0;
        }
    }
    return 1;
}

}
