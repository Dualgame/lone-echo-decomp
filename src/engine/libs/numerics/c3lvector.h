#pragma once
#include "numerics/c3vector.h"

namespace NRadEngine {

class C3lVector {
public:
    double x;
    double y;
    double z;
    explicit C3lVector(double a) : x(a), y(a), z(a) {}
    C3lVector(double ax, double ay, double az) : x(ax), y(ay), z(az) {}
    explicit C3lVector(const C3Vector &v) : x(v.x), y(v.y), z(v.z) {}
    C3Vector To3Vector() const { return C3Vector((float)x, (float)y, (float)z); }
    C3lVector &operator*=(double a) {
        x *= a;
        y *= a;
        z *= a;
        return *this;
    }
    double SquaredMag() const { return x * x + y * y + z * z; }
    double Mag() const { return CMath::Sqrt(SquaredMag()); }
    static double Dot(const C3lVector &a, const C3lVector &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
    static C3lVector Cross(const C3lVector &a, const C3lVector &b) {
        return C3lVector(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    }
    static const C3lVector unitx, unity, unitz, zero, one;
};

inline C3lVector operator-(const C3lVector &a, const C3lVector &b) { return C3lVector(a.x - b.x, a.y - b.y, a.z - b.z); }
inline C3lVector operator+(const C3lVector &a, const C3lVector &b) { return C3lVector(a.x + b.x, a.y + b.y, a.z + b.z); }
inline C3lVector operator*(const C3lVector &v, double s) { return C3lVector(v.x * s, v.y * s, v.z * s); }

}
