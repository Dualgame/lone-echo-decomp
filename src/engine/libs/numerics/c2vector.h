#pragma once

namespace NRadEngine {

class C2iVector;

class C2Vector {
public:
    float x;
    float y;
    C2Vector(float v = 0.0f) : x(v), y(v) {}
    C2Vector(float ax, float ay) : x(ax), y(ay) {}
    C2Vector(const C2iVector &v);
    void Set(float ax, float ay) { x = ax; y = ay; }
    __int64 Compare(const C2Vector &v) const { return x < v.x ? -1 : x > v.x ? 1 : y < v.y ? -1 : y > v.y ? 1 : 0; }
    static __int64 Compare(const C2Vector &a, const C2Vector &b) { return a.Compare(b); }
    C2Vector &operator+=(const C2Vector &v) { x += v.x; y += v.y; return *this; }
    C2Vector &operator-=(const C2Vector &v) { x -= v.x; y -= v.y; return *this; }
    C2Vector &operator*=(const C2Vector &v) { x *= v.x; y *= v.y; return *this; }
    C2Vector &operator*=(float r) { x *= r; y *= r; return *this; }
    float SquaredMag() const { return x * x + y * y; }
    float Mag() const;
    C2Vector operator-() const { return C2Vector(-x, -y); }
    static float Dot(const C2Vector &a, const C2Vector &b) { return a.x * b.x + a.y * b.y; }
    void Normalize();
    C2Vector Normalized() const;
    static C2Vector Min(const C2Vector &a, const C2Vector &b);
    static C2Vector Max(const C2Vector &a, const C2Vector &b);
    static const C2Vector unitx, unity, one, realmax;
    static const C2Vector zero;
    template <class I> int Inspect(I &);
};
inline C2Vector operator-(const C2Vector &a, const C2Vector &b) { return C2Vector(a.x - b.x, a.y - b.y); }
inline C2Vector operator+(const C2Vector &a, const C2Vector &b) { return C2Vector(a.x + b.x, a.y + b.y); }
inline C2Vector operator*(const C2Vector &v, float s) { return C2Vector(v.x * s, v.y * s); }
inline C2Vector operator*(float s, const C2Vector &v) { return C2Vector(s * v.x, s * v.y); }
inline C2Vector operator*(const C2Vector &a, const C2Vector &b) { return C2Vector(a.x * b.x, a.y * b.y); }

}

#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
namespace NRadEngine {
inline C3Vector::C3Vector(const C2Vector &v) : x(v.x), y(v.y), z(0.0f) {}
inline C3Vector::operator C2Vector() const { return C2Vector(x, y); }
inline C2Vector C4Vector::To2D() const { return C2Vector(x, y); }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> inline int C2Vector::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_REPORT(x);
    RAD_INSPECT_REPORT(y);
    return 0;
}
inline C2Vector operator/(const C2Vector &l, const C2Vector &r) { return C2Vector(l.x / r.x, l.y / r.y); }
inline C2Vector operator-(const C2Vector &v, float s) { return C2Vector(v.x - s, v.y - s); }

inline C2Vector operator/(const C2Vector &v, float s) { return C2Vector(v.x / s, v.y / s); }
inline float C2Vector::Mag() const { return CMath::Sqrt(SquaredMag()); }
inline void C2Vector::Normalize() { const float l = CMath::InvSqrt(x * x + y * y); x *= l; y *= l; }
inline C2Vector C2Vector::Normalized() const { C2Vector v(*this); v.Normalize(); return v; }
inline C2Vector C2Vector::Max(const C2Vector &a, const C2Vector &b) { return C2Vector(CMath::Max(a.x, b.x), CMath::Max(a.y, b.y)); }
inline C2Vector C2Vector::Min(const C2Vector &a, const C2Vector &b) { return C2Vector(CMath::Min(a.x, b.x), CMath::Min(a.y, b.y)); }
inline unsigned int operator==(const C2Vector &a, const C2Vector &b) { return a.Compare(b) == 0; }
}
