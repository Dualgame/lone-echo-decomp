#pragma once
#include "numerics/cbox.h"
#include "numerics/cray.h"

namespace NRadEngine {

class COBB;
class CTransfQ;

class CSphere {
public:
    C3Vector c;
    float r;
    CSphere(unsigned int) : c(false) {}
    CSphere(const C3Vector &center = C3Vector::zero, float radius = 0.0f) : c(center), r(radius) {}
    void Set(const C3Vector &center, float radius) { c = center; r = radius; }
    float SquaredD(const C3Vector &p) const { return (p - c).SquaredMag(); }
    float SquaredD(const CSphere &s) const { return (s.c - c).SquaredMag(); }
    unsigned int NotEmpty() const;
    unsigned int Intersects(const C3Vector &) const;
    unsigned int Intersects(const CSphere &) const;
    unsigned int Intersects(const CBox &) const;
    unsigned int Intersects(const CBox &, float &) const;
    unsigned int Intersects(const COBB &) const;
    unsigned int Intersects(const CSphere &, const C3Vector &) const;
    unsigned int IntersectsRay(const CRay &) const;
    unsigned int Encloses(const C3Vector &p) const { return SquaredD(p) <= CMath::Square(r); }
    unsigned int Encloses(const CSphere &s) const {
        float d = r - s.r;
        if (d < 0.0f)
            return 0;
        return SquaredD(s) <= CMath::Square(d);
    }
    unsigned int Contains(const C3Vector &p) const { return SquaredD(p) < CMath::Square(r); }
    unsigned int Contains(const CSphere &s) const {
        float d = r - s.r;
        return d > 0.0f ? CMath::Square(d) > SquaredD(s) : 0;
    }
    float Diameter() const { return r + r; }
    float Volume() const { return 4.1887903f * CMath::Cube(r); }
    C3Vector Minimum() const { return C3Vector(c.x - r, c.y - r, c.z - r); }
    C3Vector Maximum() const { return C3Vector(c.x + r, c.y + r, c.z + r); }
    static CSphere Bounding(const CBox &box) { return CSphere(box.Center(), box.Diagonal().Mag() * 0.5f); }
    static CSphere Bounding(const COBB &);
    static CSphere Bounding(const CSphere &, const CSphere &);
    static CSphere Bounding(const CSphere *, unsigned __int64);
    static CBox FindExtrema(const CSphere *, unsigned __int64);
    CSphere Transform(const CTransfQ &) const;
    template <class I> int Inspect(I &);
};

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSphere::Inspect(I &inspector) {
    RAD_INSPECT_AS(c, "Position");
    RAD_INSPECT_AS(r, "Radius");
    return 0;
}
}

inline unsigned int NRadEngine::CSphere::NotEmpty() const { return !(r <= 0.0f); }
