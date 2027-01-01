#pragma once
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"

namespace NRadEngine {

class CPlane {
public:
    C3Vector n;
    float d;
    CPlane(const C3Vector &an, const C3Vector &p) : n(an), d(C3Vector::Dot(an, p)) {}
    CPlane(const C3Vector &an = C3Vector(0.0f, 0.0f, 1.0f), float ad = 0.0f) : n(an), d(ad) {}
    CPlane(const C3Vector &a, const C3Vector &b, const C3Vector &c) { From3Pos(a, b, c); }
    explicit CPlane(bool) {}
    operator C4Vector() const { return C4Vector(n.x, n.y, n.z, d); }
    float DistSigned(const C3Vector &x) const { return C3Vector::Dot(n, x) - d; }
    float Dist(const C3Vector &x) const { return CMath::Abs(DistSigned(x)); }
    C3Vector Projection(const C3Vector &x) const { return x - n * DistSigned(x); }
    unsigned int Intersection(const C3Vector &p0, const C3Vector &p1, C3Vector &q, float &t) const {
        C3Vector dir = p1 - p0;
        t = (d - C3Vector::Dot(n, p0)) / C3Vector::Dot(n, dir);
        q = p0 + t * dir;
        return t >= 0.0f && t < 1.0f;
    }

protected:
    void From3Pos(const C3Vector &a, const C3Vector &b, const C3Vector &c) {
        n = C3Vector::Cross(b - a, c - a).Normalized();
        d = C3Vector::Dot(n, a);
    }
};

}
