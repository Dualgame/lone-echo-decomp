#pragma once
#include <float.h>
#include "numerics/cmath.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class C2Vector;

class C3Vector {
public:
    float x;
    float y;
    float z;
    C3Vector(bool) {}
    C3Vector(float v = 0.0f) : x(v), y(v), z(v) {}
    C3Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    C3Vector(const C2Vector &v);
    void Get(float &ax, float &ay, float &az) const { ax = x; ay = y; az = z; }
    void Set(float tx, float ty, float tz) { x = tx; y = ty; z = tz; }
    operator C2Vector() const;
    const float &operator[](unsigned __int64 i) const { RAD_ASSERT(i < 3); return ((const float *)this)[i]; }
    float &operator[](unsigned __int64 i) { RAD_ASSERT(i < 3); return (&x)[i]; }
    __int64 Compare(const C3Vector &v) const {
        return x < v.x ? -1 : x > v.x ? 1 : y < v.y ? -1 : y > v.y ? 1 : z < v.z ? -1 : z > v.z ? 1 : 0;
    }
    C3Vector & operator+=(const C3Vector &v) { x += v.x; y += v.y; z += v.z; return *this; }
    C3Vector & operator-=(const C3Vector &v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    C3Vector & operator*=(const C3Vector &v) { x *= v.x; y *= v.y; z *= v.z; return *this; }
    C3Vector & operator*=(float a) { x *= a; y *= a; z *= a; return *this; }
    C3Vector & operator/=(float a) { return *this *= 1.0f / a; }
    C3Vector operator-() const { return C3Vector(-x, -y, -z); }
    float SquaredMag() const { return x * x + y * y + z * z; }
    float Mag() const { return CMath::Sqrt(SquaredMag()); }
    unsigned int IsEqualZ(const C3Vector &v, float tolerance) const {
        return CMath::FuzzyCmpEQ(x, v.x, tolerance) && CMath::FuzzyCmpEQ(y, v.y, tolerance) && CMath::FuzzyCmpEQ(z, v.z, tolerance);
    }
    void Normalize() { float l = CMath::InvSqrt(x * x + y * y + z * z); x *= l; y *= l; z *= l; }
    static C3Vector Normalize(const C3Vector &v) { return v.Normalized(); }
    unsigned int NormalizeOrZero(float *mag = 0) {
        float m = Mag();
        *this *= m > FLT_EPSILON ? 1.0f / m : (m = 0.0f);
        if (mag)
            *mag = m;
        return m != 0.0f;
    }
    C3Vector Normalized() const { C3Vector v = *this; v.Normalize(); return v; }
    C3Vector NormalizedOrZero(float *magnitude = 0) const {
        C3Vector v = *this;
        v.NormalizeOrZero(magnitude);
        return v;
    }
    void SetMag(const float m) { NormalizeOrZero(); *this *= m; }
    void Abs();
    static C3Vector Abs(const C3Vector &v) { return C3Vector(CMath::Abs(v.x), CMath::Abs(v.y), CMath::Abs(v.z)); }
    float Dot(const C3Vector &b) const { return x * b.x + y * b.y + z * b.z; }
    static float Dot(const C3Vector &a, const C3Vector &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    C3Vector Cross(const C3Vector &b) const { return C3Vector(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x); }
    static C3Vector Cross(const C3Vector &a, const C3Vector &b) {
        return C3Vector(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    }
    static C3Vector Cross(const C3Vector &a, const C3Vector &b, const C3Vector &c);
    C3Vector ProjectXZ() const { return C3Vector(x, 0.0f, z); }
    static C3Vector Min(const C3Vector &a, const C3Vector &b) {
        return C3Vector(CMath::Min(a.x, b.x), CMath::Min(a.y, b.y), CMath::Min(a.z, b.z));
    }
    static C3Vector Max(const C3Vector &a, const C3Vector &b) {
        return C3Vector(CMath::Max(a.x, b.x), CMath::Max(a.y, b.y), CMath::Max(a.z, b.z));
    }
    static C3Vector Clamp(const C3Vector &v, const C3Vector &vmin, const C3Vector &vmax) {
        return C3Vector(CMath::Clamp(v.x, vmin.x, vmax.x), CMath::Clamp(v.y, vmin.y, vmax.y), CMath::Clamp(v.z, vmin.z, vmax.z));
    }
    void Minimize(const C3Vector &v) { *this = Min(*this, v); }
    void Maximize(const C3Vector &v) { *this = Max(*this, v); }
    static C3Vector Lerp(float t, const C3Vector &a, const C3Vector &b) {
        return C3Vector(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t);
    }
    static C3Vector Lerp(const C3Vector &t, const C3Vector &a, const C3Vector &b);
    static float Triple(const C3Vector &a, const C3Vector &b, const C3Vector &c) { return Dot(a, Cross(b, c)); }
    static inline float Triple(const C3Vector &a, const C3Vector &b, const C3Vector &c, const C3Vector &d);
    static C3Vector ProjectionOnVector(const C3Vector &v, const C3Vector &onto);
    static C3Vector ProjectionOnPlane(const C3Vector &v, const C3Vector &normal);
    static C3Vector Reflect(const C3Vector &v, const C3Vector &normal);
    static float AngleBetween(const C3Vector &a, const C3Vector &b);
    static float AngleBetweenUnit(const C3Vector &a, const C3Vector &b) { return CMath::ArcCos(CMath::Clamp<float>(a.Dot(b), -1.0f, 1.0f)); }
    static const C3Vector zero;
    static const C3Vector unitx, unity, unitz;
    static const C3Vector one;
    static const C3Vector realmax;
    C3Vector Perp() const;
    template <class I> int Inspect(I &);
};

inline unsigned int operator==(const C3Vector &a, const C3Vector &b) { return a.Compare(b) == 0; }
inline unsigned int operator!=(const C3Vector &a, const C3Vector &b) { return a.Compare(b) != 0; }
inline C3Vector operator+(const C3Vector &a, const C3Vector &b) { return C3Vector(a.x + b.x, a.y + b.y, a.z + b.z); }
inline C3Vector operator-(const C3Vector &a, const C3Vector &b) { return C3Vector(a.x - b.x, a.y - b.y, a.z - b.z); }
inline C3Vector operator+(const C3Vector &v, float s) { return C3Vector(v.x + s, v.y + s, v.z + s); }
inline C3Vector operator-(const C3Vector &v, float s) { return C3Vector(v.x - s, v.y - s, v.z - s); }
inline C3Vector operator*(const C3Vector &a, const C3Vector &b) { return C3Vector(a.x * b.x, a.y * b.y, a.z * b.z); }
inline C3Vector operator*(const C3Vector &v, float r) { return C3Vector(v.x * r, v.y * r, v.z * r); }
inline C3Vector operator*(float l, const C3Vector &v) { return C3Vector(l * v.x, l * v.y, l * v.z); }
inline C3Vector operator/(const C3Vector &a, const C3Vector &b) { return C3Vector(a.x / b.x, a.y / b.y, a.z / b.z); }
inline C3Vector operator/(const C3Vector &v, float s) { return C3Vector(v.x / s, v.y / s, v.z / s); }
inline C3Vector C3Vector::Lerp(const C3Vector &t, const C3Vector &a, const C3Vector &b) { return a + (b - a) * t; }
inline float C3Vector::AngleBetween(const C3Vector &a, const C3Vector &b) {
    float amag = a.Mag();
    float bmag = b.Mag();
    if (amag == 0.0f || bmag == 0.0f)
        return 0.0f;
    return AngleBetweenUnit(a / amag, b / bmag);
}

inline C3Vector C3Vector::Cross(const C3Vector &a, const C3Vector &b, const C3Vector &c) { return Cross(b - a, c - a); }
inline float C3Vector::Triple(const C3Vector &a, const C3Vector &b, const C3Vector &c, const C3Vector &d) { return Triple(b - a, c - a, d - a); }

inline C3Vector C3Vector::ProjectionOnPlane(const C3Vector &v, const C3Vector &normal) { return v - Dot(v, normal) * normal; }
inline C3Vector C3Vector::Reflect(const C3Vector &v, const C3Vector &normal) { return normal * (2.0f * Dot(v, normal)) - v; }

inline C3Vector C3Vector::ProjectionOnVector(const C3Vector &v, const C3Vector &onto) {
    float div = Dot(onto, onto);
    if (div < 1.1920929e-07f)
        return C3Vector(0.0f);
    return onto * (Dot(v, onto) / div);
}

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> inline int C3Vector::Inspect(I &inspector) {
    RAD_INSPECT_REPORT(x);
    RAD_INSPECT_REPORT(y);
    RAD_INSPECT_REPORT(z);
    return 0;
}
}

namespace NRadEngine { inline void C3Vector::Abs() { x = CMath::Abs(x); y = CMath::Abs(y); z = CMath::Abs(z); } }

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline C3Vector C3Vector::Perp() const {
    float ax = CMath::Abs(x);
    float ay = CMath::Abs(y);
    float az = CMath::Abs(z);
    return (ax <= ay && ax <= az) ? C3Vector(0.0f, -z, y) : (ay <= ax && ay <= az) ? C3Vector(-z, 0.0f, x) : C3Vector(-y, x, 0.0f);
}
}
