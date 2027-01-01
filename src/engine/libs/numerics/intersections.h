#pragma once
#include "numerics/cbox.h"
#include "numerics/cray.h"
#include "numerics/csphere.h"
#include "numerics/cobb.h"
#include "numerics/cplane.h"

namespace NRadEngine {

unsigned int IntersectsSweptPointBox(const CRay &, const CBox &, float &, float &);
inline unsigned int IntersectsOBBPoint(const COBB &obb, const C3Vector &pt) {
    C3Vector p = pt;
    p = p - obb.center;
    p = p * obb.ori.Inverse();
    CBox aabb(-obb.halfdims, obb.halfdims);
    return p.x < aabb.t.x && p.y < aabb.t.y && p.z < aabb.t.z &&
           p.x > aabb.b.x && p.y > aabb.b.y && p.z > aabb.b.z;
}
unsigned int IntersectsOBBOBB(const COBB &, const COBB &);
unsigned int IntersectsOBBBox(const COBB &, const CBox &);
unsigned int IntersectsOBBSphere(const COBB &, const CSphere &);
unsigned int IntersectsOBBRay(const COBB &, const CRay &);
inline unsigned int IntersectsBoxRay(const CBox &b, const CRay &ray, float &tNear, C3Vector &nearcollisionorm) {
    tNear = -HUGE_VALF;
    float tFar = HUGE_VALF;
    if (CMath::FuzzyCmpEQ(ray.dir.x, 0.0f, 4.76837158e-07f)) {
        if (ray.origin.x < b.b.x || ray.origin.x > b.t.x)
            return 0;
    } else {
        float t0 = (b.b.x - ray.origin.x) / ray.dir.x;
        float t1 = (b.t.x - ray.origin.x) / ray.dir.x;
        if (t0 > t1) {
            float t = t0; t0 = t1; t1 = t;
        }
        if (t0 > tNear) {
            tNear = t0;
            nearcollisionorm = C3Vector::zero;
            nearcollisionorm.x = ray.dir.x > 0.0f ? -1.0f : 1.0f;
        }
        if (t1 < tFar)
            tFar = t1;
        if (tFar < 0.0f || tFar < tNear)
            return 0;
    }
    if (CMath::FuzzyCmpEQ(ray.dir.y, 0.0f, 4.76837158e-07f)) {
        if (ray.origin.y < b.b.y || ray.origin.y > b.t.y)
            return 0;
    } else {
        float t0 = (b.b.y - ray.origin.y) / ray.dir.y;
        float t1 = (b.t.y - ray.origin.y) / ray.dir.y;
        if (t0 > t1) {
            float t = t0; t0 = t1; t1 = t;
        }
        if (t0 > tNear) {
            tNear = t0;
            nearcollisionorm = C3Vector::zero;
            nearcollisionorm.y = ray.dir.y > 0.0f ? -1.0f : 1.0f;
        }
        if (t1 < tFar)
            tFar = t1;
        if (tFar < 0.0f || tFar < tNear)
            return 0;
    }
    if (CMath::FuzzyCmpEQ(ray.dir.z, 0.0f, 4.76837158e-07f)) {
        if (ray.origin.z < b.b.z || ray.origin.z > b.t.z)
            return 0;
    } else {
        float t0 = (b.b.z - ray.origin.z) / ray.dir.z;
        float t1 = (b.t.z - ray.origin.z) / ray.dir.z;
        if (t0 > t1) {
            float t = t0; t0 = t1; t1 = t;
        }
        if (t0 > tNear) {
            tNear = t0;
            nearcollisionorm = C3Vector::zero;
            nearcollisionorm.z = ray.dir.z > 0.0f ? -1.0f : 1.0f;
        }
        if (t1 < tFar)
            tFar = t1;
        if (tFar < 0.0f || tFar < tNear)
            return 0;
    }
    return 1;
}
inline unsigned int IntersectsBoxRay(const CBox &box, const CRay &ray) {
    float neart; C3Vector nearnorm(false);
    return IntersectsBoxRay(box, ray, neart, nearnorm);
}
inline unsigned int IntersectsSphereRay(const CSphere &s, const CRay &r, float &t, C3Vector &collnormal) {
    C3Vector dir = r.dir;
    const float dirlen = dir.Mag();
    dir /= dirlen;
    const C3Vector m = s.c - r.origin;
    const float projlength = m.Dot(dir);
    if (projlength < 0.0f && m.SquaredMag() > CMath::Square(s.r))
        return 0;
    const C3Vector perp = s.c - (r.origin + projlength * dir);
    const float distsq = perp.SquaredMag();
    const float radsq = CMath::Square(s.r);
    if (distsq < radsq) {
        const float backdist = CMath::Sqrt(radsq - distsq);
        collnormal = (s.c - perp - backdist * dir - s.c).Normalized();
        t = (projlength - backdist) / dirlen;
        return 1;
    }
    return 0;
}
inline unsigned int IntersectsSphereRay(const CSphere &s, const CRay &r) {
    float t; C3Vector normal(false);
    return IntersectsSphereRay(s, r, t, normal);
}
unsigned int IntersectsCapsuleSphere(const CSphere &, const C3Vector &, const CSphere &);
inline unsigned int IntersectsSphereCapsule(const CSphere &s, const CSphere &capsule, const C3Vector &axis) {
    return IntersectsCapsuleSphere(capsule, axis, s);
}
inline unsigned int IntersectsSphereSphere(const CSphere &a, const CSphere &b) {
    return a.SquaredD(b) < CMath::Square(a.r + b.r);
}
inline unsigned int IntersectsSphereVector(const CSphere &s, const C3Vector &p) {
    return s.SquaredD(p) < CMath::Square(s.r);
}
inline unsigned int IntersectsSphereOBB(const CSphere &s, const COBB &b) { return IntersectsOBBSphere(b, s); }
inline unsigned int IntersectsSphereBox(const CSphere &s, const CBox &b, float &d) {
    d = 0.0f;
    if (s.c.x < b.b.x) d += CMath::Square(s.c.x - b.b.x);
    else if (s.c.x > b.t.x) d += CMath::Square(s.c.x - b.t.x);
    if (s.c.y < b.b.y) d += CMath::Square(s.c.y - b.b.y);
    else if (s.c.y > b.t.y) d += CMath::Square(s.c.y - b.t.y);
    if (s.c.z < b.b.z) d += CMath::Square(s.c.z - b.b.z);
    else if (s.c.z > b.t.z) d += CMath::Square(s.c.z - b.t.z);
    return d < CMath::Square(s.r);
}
inline unsigned int IntersectsSphereBox(const CSphere &s, const CBox &b) { float d; return IntersectsSphereBox(s, b, d); }

unsigned int IntersectsCapsuleBox(const CSphere &, const C3Vector &, const CBox &);
unsigned int IntersectsSweptSphereBox(const CSphere &, const C3Vector &, const CBox &, float &);
inline unsigned int IntersectsBoxBox(const CBox &a, const CBox &b) {
    return a.b.x < b.t.x && b.b.x < a.t.x &&
           a.b.y < b.t.y && b.b.y < a.t.y &&
           a.b.z < b.t.z && b.b.z < a.t.z;
}
inline unsigned int IntersectsBoxSphere(const CBox &b, const CSphere &s) { return IntersectsSphereBox(s, b); }
inline unsigned int IntersectsBoxCapsule(const CBox &b, const CSphere &s, const C3Vector &axis) { return IntersectsCapsuleBox(s, axis, b); }
inline unsigned int IntersectsBoxSweptSphere(const CBox &b, const CSphere &s, const C3Vector &dir, float &t) {
    return IntersectsSweptSphereBox(s, dir, b, t);
}

inline void ClosestPointsLineSegments(const CRay &segment1, const CRay &segment2, C3Vector &outpt1, C3Vector &outpt2,
                                      float *s_, float *t_) {
    float s = 0.0f;
    float t = 0.0f;
    C3Vector r = segment1.origin - segment2.origin;
    float a = segment1.dir.Dot(segment1.dir);
    float e = segment2.dir.Dot(segment2.dir);
    float f = segment2.dir.Dot(r);
    float c = segment1.dir.Dot(r);
    float b = segment1.dir.Dot(segment2.dir);
    float denominator = a * e - b * b;
    if (!CMath::FuzzyCmpEQ(denominator, 0.0f, 4.76837158e-07f))
    {
        s = (b * f - c * e) / denominator;
        s = CMath::Clamp(s, 0.0f, 1.0f);
    }
    else
        s = 0.0f;
    float tnum = b * s + f;
    if (tnum < 0.0f) {
        t = 0.0f;
        s = -c / a;
        s = CMath::Clamp(s, 0.0f, 1.0f);
    } else if (tnum > e) {
        t = 1.0f;
        s = (b - c) / a;
        s = CMath::Clamp(s, 0.0f, 1.0f);
    } else {
        t = tnum / e;
    }
    outpt1 = segment1.origin + segment1.dir * s;
    outpt2 = segment2.origin + segment2.dir * t;
    if (s_)
        *s_ = s;
    if (t_)
        *t_ = t;
}

inline C3Vector ClosestPointLineSegmentToPoint(const CRay &segment, const C3Vector &point) {
    float projlength = (point - segment.origin).Dot(segment.dir);
    if (projlength < 0.0f)
        return segment.origin;
    float dirsquared = segment.dir.Dot(segment.dir);
    if (projlength >= dirsquared)
        return segment.origin + segment.dir;
    return segment.origin + (projlength / dirsquared) * segment.dir;
}

inline void ClosestPointsLineSegmentPlane(const CRay &segment, const CPlane &plane, C3Vector &outsegpt, C3Vector &outplanept) {
    float ndotv = plane.n.Dot(segment.dir);
    if (CMath::FuzzyCmpEQ(ndotv, 0.0f, 4.76837158e-07f)) {
        outsegpt = segment.origin;
        outplanept = segment.origin + -(plane.n.Dot(segment.origin - plane.n * plane.d) * plane.n);
        return;
    }
    float t = -(segment.origin.Dot(plane.n) + plane.d) / plane.n.Dot(segment.dir);
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    } else {
        outsegpt = segment.origin + t * segment.dir;
        outplanept = outsegpt;
        return;
    }
    outsegpt = segment.origin + t * segment.dir;
    outplanept = outsegpt + -(plane.n.Dot(outsegpt - plane.n * plane.d) * plane.n);
}

inline C3Vector ClosestPointInOBBToPoint(const COBB &b, const C3Vector &p) {
    const C3Vector d = p - b.Center();
    C3Vector q = b.Center();
    for (unsigned int i = 0; i < 3; ++i) {
        const C3Vector axis = b.Axis(i);
        float distalongaxis = C3Vector::Dot(d, axis);
        const float axismag = b.AxisMag(i);
        distalongaxis = CMath::Clamp<float>(distalongaxis, -axismag, axismag);
        q += distalongaxis * axis;
    }
    return q;
}

inline unsigned int IntersectsOBBRay(const COBB &obb, const CRay &ray, float &tNear, C3Vector &nearCollNorm) {
    C3Vector pointobbspace = ray.origin;
    pointobbspace = pointobbspace - obb.Center();
    pointobbspace = pointobbspace * obb.Orientation().Inverse();
    C3Vector dirobbspace = ray.dir * obb.Orientation().Inverse();
    C3Vector halfdims = obb.HalfDims();
    CBox box(C3Vector(-halfdims.x, -halfdims.y, -halfdims.z), C3Vector(halfdims.x, halfdims.y, halfdims.z));
    CRay rayobbspace(pointobbspace, dirobbspace);
    return IntersectsBoxRay(box, rayobbspace, tNear, nearCollNorm);
}

inline unsigned int IntersectsRaySphere(const CRay &r, const CSphere &s, float &t, C3Vector &intersectpt) {
    C3Vector diff = r.origin - s.c;
    float a = r.dir.SquaredMag();
    float b = 2.0f * C3Vector::Dot(r.dir, diff);
    float c = diff.SquaredMag() - s.r * s.r;
    float d = b * b - 4.0f * a * c;
    float t0, t1;
    if (d > 0.0f) {
        float a2i = 1.0f / (2.0f * a);
        t0 = (-b - CMath::Sqrt(d)) * a2i;
        t1 = (-b + CMath::Sqrt(d)) * a2i;
        if (t0 >= 0.0f || t1 >= 0.0f) {
            if (t0 >= 0.0f) {
                intersectpt = r.origin + r.dir * t0;
                t = t0;
            } else {
                intersectpt = r.origin + r.dir * t1;
                t = t1;
            }
            return 1;
        }
    }
    if (d == 0.0f) {
        t0 = -b / (2.0f * a);
        if (t0 >= 0.0f) {
            intersectpt = r.origin + r.dir * t0;
            t = t0;
            return 1;
        }
    }
    return 0;
}

inline unsigned int IntersectsSweptPointSphere(const CRay &sweptpoint, const CSphere &sphere, float &t, C3Vector &intersectpt) {
    C3Vector diff = sweptpoint.origin - sphere.c;
    if (diff.SquaredMag() < sphere.r * sphere.r) {
        t = 0.0f;
        return 1;
    }
    float a = sweptpoint.dir.SquaredMag();
    float b = 2.0f * C3Vector::Dot(sweptpoint.dir, diff);
    float c = diff.SquaredMag() - sphere.r * sphere.r;
    float d = b * b - 4.0f * a * c;
    float t0, t1;
    if (d > 0.0f) {
        float a2i = 1.0f / (2.0f * a);
        t0 = (-b - CMath::Sqrt(d)) * a2i;
        t1 = (-b + CMath::Sqrt(d)) * a2i;
        if ((t0 >= 0.0f && t0 <= 1.0f) || (t1 >= 0.0f && t1 <= 1.0f)) {
            if (t0 >= 0.0f) {
                intersectpt = sweptpoint.origin + sweptpoint.dir * t0;
                t = t0;
            } else {
                intersectpt = sweptpoint.origin + sweptpoint.dir * t1;
                t = t1;
            }
            return 1;
        }
    }
    if (d == 0.0f) {
        t0 = -b / (2.0f * a);
        if (t0 >= 0.0f && t0 <= 1.0f) {
            intersectpt = sweptpoint.origin + sweptpoint.dir * t0;
            t = t0;
            return 1;
        }
    }
    return 0;
}

inline unsigned int IntersectsSweptPointBox(const CRay &sweptpoint, const CBox &box, float &tmin, float &tmax) {
    for (unsigned __int64 i = 0; i < 3; ++i) {
        if (CMath::FuzzyCmpEQ((&sweptpoint.dir.x)[i], 0.0f, 4.76837158e-07f)) {
            if ((&sweptpoint.origin.x)[i] < (&box.b.x)[i] || (&sweptpoint.origin.x)[i] > (&box.t.x)[i])
                return 0;
        } else {
            float dirinv = 1.0f / (&sweptpoint.dir.x)[i];
            float t1 = ((&box.b.x)[i] - (&sweptpoint.origin.x)[i]) * dirinv;
            float t2 = ((&box.t.x)[i] - (&sweptpoint.origin.x)[i]) * dirinv;
            if (t1 > t2) {
                float t = t1; t1 = t2; t2 = t;
            }
            tmin = CMath::Max(tmin, t1);
            tmax = CMath::Min(tmax, t2);
            if (tmin > tmax)
                return 0;
        }
    }
    return 1;
}

inline unsigned int IntersectsSweptPointOBB(const CRay &sweptpoint, const COBB &obb, float &tmin, float &tmax) {
    C3Vector pointobbspace = sweptpoint.origin;
    pointobbspace = pointobbspace - obb.center;
    pointobbspace = pointobbspace * obb.ori.Inverse();
    C3Vector dirobbspace = sweptpoint.dir * obb.ori.Inverse();
    C3Vector halfdims = obb.halfdims;
    CBox box(C3Vector(-halfdims.x, -halfdims.y, -halfdims.z), C3Vector(halfdims.x, halfdims.y, halfdims.z));
    CRay segmentobbspace(pointobbspace, dirobbspace);
    return IntersectsSweptPointBox(segmentobbspace, box, tmin, tmax);
}

inline unsigned int IntersectsSweptPointCapsule(const CRay &sweptpoint, const CSphere &sweptsphere, const C3Vector &sweptaxis,
                                                float &t, C3Vector &intersectpt) {
    C3Vector axis = sweptaxis;
    C3Vector m = sweptpoint.origin - sweptsphere.c;
    C3Vector n = sweptpoint.dir;
    float mdotaxis = m.Dot(axis);
    float ndotaxis = n.Dot(axis);
    float axismagsq = axis.Dot(axis);
    if (mdotaxis < 0.0f && mdotaxis + ndotaxis < 0.0f)
        return IntersectsSweptPointSphere(sweptpoint, sweptsphere, t, intersectpt);
    if (mdotaxis > axismagsq && mdotaxis + ndotaxis > axismagsq) {
        CSphere topsphere(sweptsphere.c + axis, sweptsphere.r);
        return IntersectsSweptPointSphere(sweptpoint, topsphere, t, intersectpt);
    }
    float segmagsq = n.Dot(n);
    float mdotn = m.Dot(n);
    float a = axismagsq * segmagsq - CMath::Square(ndotaxis);
    float k = m.Dot(m) - CMath::Square(sweptsphere.r);
    float c = axismagsq * k - CMath::Square(mdotaxis);
    if (CMath::FuzzyCmpEQ(a, 0.0f, 4.76837158e-07f)) {
        if (c > 0.0f)
            return 0;
        if (mdotaxis < 0.0f)
            return IntersectsSweptPointSphere(sweptpoint, sweptsphere, t, intersectpt);
        if (mdotaxis > axismagsq) {
            CSphere topsphere(sweptsphere.c + axis, sweptsphere.r);
            return IntersectsSweptPointSphere(sweptpoint, topsphere, t, intersectpt);
        }
        intersectpt = sweptpoint.origin + sweptpoint.dir * 0.0f;
        return 1;
    }
    float b = axismagsq * mdotn - ndotaxis * mdotaxis;
    float discriminant = CMath::Square(b) - a * c;
    if (discriminant < 0.0f)
        return 0;
    float t0 = (-b - CMath::Sqrt(discriminant)) / a;
    float t1 = (-b + CMath::Sqrt(discriminant)) / a;
    float tcandidate = (t0 >= 0.0f && t0 <= 1.0f) ? t0 : t1;
    if (mdotaxis + tcandidate * ndotaxis < 0.0f)
        return IntersectsSweptPointSphere(sweptpoint, sweptsphere, t, intersectpt);
    if (mdotaxis + tcandidate * ndotaxis > axismagsq) {
        CSphere topsphere(sweptsphere.c + axis, sweptsphere.r);
        return IntersectsSweptPointSphere(sweptpoint, topsphere, t, intersectpt);
    }
    if ((t0 < 0.0f || t0 > 1.0f) && (t1 < 0.0f || t1 > 1.0f))
        return 0;
    t = tcandidate;
    intersectpt = sweptpoint.origin + sweptpoint.dir * tcandidate;
    return 1;
}

inline unsigned int IntersectsPointInCone(const C3Vector &conetippos, const C3Vector &conebasepos, float cosangle,
                                          const C3Vector &point) {
    C3Vector capdir = conebasepos - conetippos;
    C3Vector ptdir = point - conetippos;
    float ptlength = ptdir.Mag();
    float conelength = capdir.Mag();
    ptdir *= 1.0f / ptlength;
    capdir *= 1.0f / conelength;
    return C3Vector::Dot(ptdir, capdir) >= cosangle && ptlength <= conelength;
}

inline unsigned int IntersectsSphereCone(const C3Vector &conetippos, const C3Vector &conebasepos, float coshalfangle,
                                         float sinhalfangle, const CSphere &sphere) {
    C3Vector axis = conebasepos - conetippos;
    float axislen = axis.Mag();
    axis = axis * (1.0f / axislen);
    if (C3Vector::Dot(sphere.c - conetippos, axis) > sphere.r + axislen)
        return 0;
    float a = C3Vector::Dot(sphere.c - conetippos, axis);
    float d = CMath::Sqrt(C3Vector::Dot(sphere.c - conetippos, sphere.c - conetippos) - a * a) -
              a * sinhalfangle / coshalfangle;
    float e = d * coshalfangle;
    return e < sphere.r;
}

}
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cplane.h"
#include <stddef.h>
namespace NRadEngine {
enum EIntersectsResult : int { eIntersectsCross = 0, eIntersectsParallel = 1, eIntersectsLineATooSmall = 2, eIntersectsLineBTooSmall = 3, eIntersectsOutOfBounds = 4 };
}
namespace NRadEngine {
enum EIntersectsCircleCircleResult : int { kIntersectCircleCircleNone = 0, kIntersectCircleCircleContained = 1, kIntersectCircleCircleIntersects = 2 };
}
namespace NRadEngine {
struct SIntersectTangent {
public:
    ::NRadEngine::C2Vector pos0;
    ::NRadEngine::C2Vector pos1;
};
}
static_assert(sizeof(::NRadEngine::SIntersectTangent) == 16, "sizeof NRadEngine::SIntersectTangent");
static_assert(offsetof(::NRadEngine::SIntersectTangent, pos0) == 0, "offsetof NRadEngine::SIntersectTangent::pos0");
static_assert(offsetof(::NRadEngine::SIntersectTangent, pos1) == 8, "offsetof NRadEngine::SIntersectTangent::pos1");
namespace NRadEngine {
struct SLineSegment {
public:
    ::NRadEngine::C3Vector base;
    ::NRadEngine::C3Vector end;
};
}
static_assert(sizeof(::NRadEngine::SLineSegment) == 24, "sizeof NRadEngine::SLineSegment");
static_assert(offsetof(::NRadEngine::SLineSegment, base) == 0, "offsetof NRadEngine::SLineSegment::base");
static_assert(offsetof(::NRadEngine::SLineSegment, end) == 12, "offsetof NRadEngine::SLineSegment::end");
namespace NRadEngine {
struct SBoxFace {
public:
    ::NRadEngine::C3Vector min;
    ::NRadEngine::C3Vector max;
    ::NRadEngine::CPlane faceplane;
};
}
static_assert(sizeof(::NRadEngine::SBoxFace) == 40, "sizeof NRadEngine::SBoxFace");
static_assert(offsetof(::NRadEngine::SBoxFace, min) == 0, "offsetof NRadEngine::SBoxFace::min");
static_assert(offsetof(::NRadEngine::SBoxFace, max) == 12, "offsetof NRadEngine::SBoxFace::max");
static_assert(offsetof(::NRadEngine::SBoxFace, faceplane) == 24, "offsetof NRadEngine::SBoxFace::faceplane");

namespace NRadEngine {
inline unsigned int IntersectsSweptPointSphere(const CRay &sweptpoint, const CSphere &sphere, C3Vector &intersectpt) {
    float t = 0.0f;
    return IntersectsSweptPointSphere(sweptpoint, sphere, t, intersectpt);
}
inline unsigned int IntersectsSweptPointOBB(const CRay &sweptpoint, const COBB &obb, float &t, C3Vector &intersectpt) {
    float tmin = 0.0f;
    float tmax = 1.0f;
    if (!IntersectsSweptPointOBB(sweptpoint, obb, tmin, tmax))
        return 0;
    t = tmin;
    intersectpt = sweptpoint.origin + sweptpoint.dir * tmin;
    return 1;
}
}

namespace NRadEngine {
inline unsigned int IntersectsSphereSphere(const CSphere &a, const CSphere &b, float &d) {
    const float sqd = a.SquaredD(b);
    d = sqd - CMath::Square(a.r + b.r);
    const unsigned int intersects = 0.0f > d;
    d = CMath::Max(d, 0.0f);
    return intersects;
}
}
