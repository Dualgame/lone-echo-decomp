#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "numerics/c3vector.h"

namespace NRadEngine {

class CSphere;
class C44Matrix;

class CBox {
protected:
    static float _rnd(float rn);
public:
    C3Vector b;
    C3Vector t;
    CBox(bool) : b(0.0f), t(0.0f) {}
    CBox() : b(HUGE_VALF), t(-HUGE_VALF) {}
    CBox(const C3Vector &mn, const C3Vector &mx) : b(mn), t(mx) {}
    C3Vector GetMin() const { return b; }
    C3Vector GetMax() const { return t; }
    void SetMin(const C3Vector &mn) { b = mn; }
    void SetMax(const C3Vector &mx) { t = mx; }
    void Set(const C3Vector &mn, const C3Vector &mx) { b = mn; t = mx; }
    unsigned int NotEmpty() const { return b.x < t.x && b.y < t.y && b.z < t.z; }
    unsigned int Invalid() const { return b.x > t.x || b.y > t.y || b.z > t.z; }
    unsigned int NotInvalid() const { return !Invalid(); }
    unsigned int Encloses(const C3Vector &at) const {
        return at.x >= b.x && at.y >= b.y && at.z >= b.z && at.x <= t.x && at.y <= t.y && at.z <= t.z;
    }
    unsigned int Encloses(const CBox &a) const { return Encloses(a.b) && Encloses(a.t); }
    unsigned int InOpenR(const C3Vector &at) const
    {
        return b.x <= at.x && b.y <= at.y && b.z <= at.z && t.x > at.x && t.y > at.y && t.z > at.z;
    }
    float Width() const { return t.x - b.x; }
    float Height() const { return t.y - b.y; }
    float Depth() const { return t.z - b.z; }
    float SurfaceArea() const {
        const float width = Width();
        const float height = Height();
        const float depth = Depth();
        return 2.0f * (width * height + width * depth + height * depth);
    }
    float Volume() const { return (t.x - b.x) * (t.y - b.y) * (t.z - b.z); }
    C3Vector Diagonal() const { return C3Vector(Width(), Height(), Depth()); }
    float DiagonalMag() const { return Diagonal().Mag(); }
    C3Vector Center() const { return (b + t) * C3Vector(0.5f); }
    void Add(const C3Vector &v) { b.Minimize(v); t.Maximize(v); }
    void Add(const CBox &a) { RAD_ASSERT(a.NotInvalid()); Add(a.b); Add(a.t); }
    void Stretch(const C3Vector &v) {
        b -= v;
        t += v;
    }
    C3Vector Value() const;
    CBox &Unite(const C3Vector &v) { b = C3Vector::Min(b, v); t = C3Vector::Max(t, v); return *this; }
    CBox &Unite(const CBox &a) { *this = Union(*this, a); return *this; }
    static CBox Union(const CBox &a, const CBox &c) { return CBox(C3Vector::Min(a.b, c.b), C3Vector::Max(a.t, c.t)); }
    static CBox Intersection(const CBox &a, const CBox &c) {
        return CBox(C3Vector::Max(a.b, c.b), C3Vector::Min(a.t, c.t));
    }
    unsigned int Intersects(const CSphere &s) const;
    unsigned int Intersects(const CBox &b) const;
    unsigned int Intersects(const CSphere &sweptsphere, const C3Vector &sweptaxis) const;
    unsigned int IntersectsSweptSphere(const CSphere &sweptsphere, const C3Vector &sweptdir, float &t) const;
    static CBox Bounding(const C3Vector *vectors, unsigned __int64 count);
    static CBox Bounding(const CBox &aabb, const C44Matrix &transform);
    template <class T0> int Inspect(T0 &);
};

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CBox::Inspect(I &inspector) {
    RAD_INSPECT(b);
    RAD_INSPECT(t);
    return 0;
}
}

namespace NRadEngine {
inline C3Vector CBox::Value() const {
    C3Vector v(0.0f);
    v.x = b.x + _rnd(t.x - b.x);
    v.y = b.y + _rnd(t.y - b.y);
    v.z = b.z + _rnd(t.z - b.z);
    return v;
}
}
