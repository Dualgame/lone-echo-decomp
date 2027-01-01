#pragma once
#include "numerics/cmath.h"

namespace NRadEngine {

class C2Vector;
class C3Vector;
class C4iVector;
class C4Vector {
public:
    float x;
    float y;
    float z;
    float w;
    C4Vector(bool) {}
    C4Vector(float v = 0.0f) : x(v), y(v), z(v), w(v) {}
    C4Vector(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    explicit C4Vector(const C3Vector &v);
    C4Vector(const C3Vector &v, float aw);
    explicit C4Vector(const C4iVector &v);
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    C2Vector To2D() const;
    C3Vector To3D() const;
    float &operator[](unsigned __int64 i) { return (&x)[i]; }
    const float &operator[](unsigned __int64 i) const { return (&x)[i]; }
    __int64 Compare(const C4Vector &v) const {
        return x < v.x ? -1 : x > v.x ? 1 : y < v.y ? -1 : y > v.y ? 1 : z < v.z ? -1 : z > v.z ? 1 : w < v.w ? -1 : w > v.w ? 1 : 0;
    }
    C4Vector &operator+=(const C4Vector &v) { x += v.x; y += v.y; z += v.z; w += v.w; return *this; }
    C4Vector &operator*=(const C4Vector &v) { x *= v.x; y *= v.y; z *= v.z; w *= v.w; return *this; }
    C4Vector &operator*=(float r) { x *= r; y *= r; z *= r; w *= r; return *this; }
    C4Vector &operator/=(float r) { x /= r; y /= r; z /= r; w /= r; return *this; }
    C4Vector operator-() const { return C4Vector(-x, -y, -z, -w); }
    float SquaredMag() const { return x * x + y * y + z * z + w * w; }
    float Mag() const { return CMath::Sqrt(SquaredMag()); }
    void Normalize() {
        float l = CMath::InvSqrt(x * x + y * y + z * z + w * w);
        x *= l;
        y *= l;
        z *= l;
        w *= l;
    }
    C4Vector Normalized() const {
        C4Vector v = *this;
        v.Normalize();
        return v;
    }
    float Dot(const C4Vector &b) const { return x * b.x + y * b.y + z * b.z + w * b.w; }
    static float Dot(const C4Vector &a, const C4Vector &b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }
    static C4Vector Max(const C4Vector &a, const C4Vector &b) {
        return C4Vector(CMath::Max(a.x, b.x), CMath::Max(a.y, b.y), CMath::Max(a.z, b.z), CMath::Max(a.w, b.w));
    }
    static C4Vector Lerp(float t, const C4Vector &a, const C4Vector &b) {
        return C4Vector(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
    }
    static const C4Vector unitx, unity, unitz, unitw;
    static const C4Vector zero;
    static const C4Vector one;
    template <class I> int Inspect(I &);
};
inline C4Vector operator+(const C4Vector &a, const C4Vector &b) { return C4Vector(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); }
inline C4Vector operator*(const C4Vector &a, const C4Vector &b) { return C4Vector(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w); }
inline C4Vector operator*(const C4Vector &v, float f) { return C4Vector(v.x * f, v.y * f, v.z * f, v.w * f); }
inline C4Vector operator/(const C4Vector &v, float s) { return C4Vector(v.x / s, v.y / s, v.z / s, v.w / s); }

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> inline int C4Vector::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_REPORT(x);
    RAD_INSPECT_REPORT(y);
    RAD_INSPECT_REPORT(z);
    RAD_INSPECT_REPORT(w);
    return 0;
}
}

namespace NRadEngine {
inline unsigned int operator==(const C4Vector &a, const C4Vector &b) { return a.Compare(b) == 0; }
}

#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
inline C4Vector::C4Vector(const C3Vector &v) : x(v.x), y(v.y), z(v.z), w(1.0f) {}
inline C4Vector::C4Vector(const C3Vector &v, float aw) : x(v.x), y(v.y), z(v.z), w(aw) {}
inline C3Vector C4Vector::To3D() const { return C3Vector(x, y, z); }
inline C4Vector operator-(const C4Vector &l, const C4Vector &r) { return C4Vector(l.x - r.x, l.y - r.y, l.z - r.z, l.w - r.w); }
}
