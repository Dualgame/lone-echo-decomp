#pragma once
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "numerics/c33matrix.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class C44Matrix;
class CQuaternion : public C4Vector {
public:
    CQuaternion(bool) : C4Vector(0.0f) {}
    CQuaternion() : C4Vector(0.0f, 0.0f, 0.0f, 1.0f) {}
    CQuaternion(const C4Vector &v) : C4Vector(v) {}
    CQuaternion(float aw, float ax, float ay, float az) : C4Vector(ax, ay, az, aw) {}
    CQuaternion(float s, const C3Vector &v) : C4Vector(v.x, v.y, v.z, s) {}
    CQuaternion(const C3Vector &v0, const C3Vector &v1);
    static CQuaternion QFromAngleAxis(float angle, const C3Vector &axis) { CQuaternion q(false); q.FromAngleAxis(angle, axis); return q; }
    static CQuaternion QFromAngleAxis(const C3Vector &omega) { CQuaternion q(false); q.FromAngleAxis(omega); return q; }
    static CQuaternion QFromRotationMatrix(const C33Matrix &m) { CQuaternion q(false); q.FromRotationMatrix(m); return q; }
    C3Vector VectorPart() const { return C3Vector(x, y, z); }
    void SetVectorPart(const C3Vector &v) { x = v.x; y = v.y; z = v.z; }
    void SetRealPart(float s) { w = s; }
    void Set(float s, const C3Vector &v) { SetRealPart(s); SetVectorPart(v); }
    void Identity() { x = y = z = 0.0f; w = 1.0f; }
    operator C33Matrix() const;
    CQuaternion & operator*=(const CQuaternion &q);
    C3Vector operator*(const C3Vector &v) const { return static_cast<C33Matrix>(*this) * v; }
    CQuaternion operator*(float s) const { return CQuaternion(w * s, x * s, y * s, z * s); }
    C3Vector TimesUnitX() const {
        float ty = 2.0f * y, tz = 2.0f * z;
        float twy = ty * w, twz = tz * w;
        float txy = ty * x, txz = tz * x;
        float tyy = ty * y, tzz = tz * z;
        return C3Vector(1.0f - (tyy + tzz), txy - twz, txz + twy);
    }
    C3Vector TimesUnitY() const {
        float tx = 2.0f * x, tz = 2.0f * z;
        float twx = tx * w, twz = tz * w;
        float txx = tx * x, txy = tx * y;
        float tyz = tz * y, tzz = tz * z;
        return C3Vector(txy + twz, 1.0f - (txx + tzz), tyz - twx);
    }
    C3Vector TimesUnitZ() const {
        float tx = 2.0f * x, ty = 2.0f * y;
        float twx = tx * w, twy = ty * w;
        float txx = tx * x, txz = tx * z;
        float tyy = ty * y, tyz = ty * z;
        return C3Vector(txz - twy, tyz + twx, 1.0f - (txx + tyy));
    }
    C3Vector LeftMultUnitX() const {
        float ty = 2.0f * y, tz = 2.0f * z;
        float twy = ty * w, twz = tz * w;
        float txy = ty * x, txz = tz * x;
        float tyy = ty * y, tzz = tz * z;
        return C3Vector(1.0f - (tyy + tzz), txy + twz, txz - twy);
    }
    C3Vector LeftMultUnitY() const {
        float tx = 2.0f * x, tz = 2.0f * z;
        float twx = tx * w, twz = tz * w;
        float txx = tx * x, tyx = tx * y;
        float tyz = tz * y, tzz = tz * z;
        return C3Vector(tyx - twz, 1.0f - (tzz + txx), tyz + twx);
    }
    C3Vector LeftMultUnitZ() const {
        float tx = 2.0f * x, ty = 2.0f * y;
        float twx = tx * w, twy = ty * w;
        float txx = tx * x, tyy = ty * y;
        float tzx = tx * z, tzy = ty * z;
        return C3Vector(tzx + twy, tzy - twx, 1.0f - (txx + tyy));
    }
    float Norm() const { return SquaredMag(); }
    void FromRotationMatrix(const C33Matrix &);
    void FromRotationMatrixInv(const C33Matrix &);
    void ToRotationMatrix(C33Matrix &m) const;
    void ToRotationMatrix(C44Matrix &m) const;
    void FromAngleAxis(const float angle, const C3Vector &axis);
    void FromAngleAxis(const C3Vector &omega);
    void ToAngleAxis(float &angle, C3Vector &axis) const;
    void ToAngleAxis(C3Vector &omega) const;
    void FromEulerAngles(float yaw, float pitch, float roll);
    void ToEulerAngles(float &yaw, float &pitch, float &roll) const;
    CQuaternion Conjugate() const { return CQuaternion(w, -x, -y, -z); }
    CQuaternion Normalized() const { return CQuaternion(C4Vector::Normalized()); }
    CQuaternion Inverse() const;
    CQuaternion UnitInverse() const { RAD_ASSERT(IsUnit()); return Conjugate(); }
    CQuaternion Exp() const;
    CQuaternion Log() const;
    CQuaternion Pow(float t) const;
    CQuaternion FastPow(float t) const { return CQuaternion(C4Vector::Lerp(w < 0.0f ? -t : t, CQuaternion(), *this)); }
    CQuaternion Twist(const C3Vector &twistaxis);
    void SmoothCD(const CQuaternion &to, CQuaternion &vel, float smoothtime, float deltatime);
    void FastSmoothCD(const CQuaternion &to, CQuaternion &vel, float smoothtime, float deltatime);
    static CQuaternion Slerp(float t, const CQuaternion &p, const CQuaternion &q);
    static void SquadInterm(const CQuaternion &q0, const CQuaternion &q1, const CQuaternion &q2, CQuaternion &a);
    static CQuaternion Squad(float t, const CQuaternion &p, const CQuaternion &a, const CQuaternion &b, const CQuaternion &q);
    static CQuaternion ABpowC(const CQuaternion &a, const CQuaternion &b, float c);
    static C3Vector Transform(const C3Vector &v, const CQuaternion &q) {
        C3Vector xyz(q.x, q.y, q.z);
        C3Vector t = 2.0f * C3Vector::Cross(xyz, v);
        return v + q.w * t + C3Vector::Cross(xyz, t);
    }
    static const CQuaternion identity;
#if RAD_QUATERNION_ORIENTATION
    static CQuaternion Orientation(const C3Vector *, const C3Vector *, unsigned __int64);
    static CQuaternion Orientation(const C3Vector *, const C3Vector *, unsigned __int64, C3Vector, C3Vector);
    static CQuaternion Orientation(const C3Vector *, const C3Vector *, unsigned __int64, C3Vector, C3Vector, CQuaternion);
    static CQuaternion Orientation(C33Matrix);
    static CQuaternion Orientation(C33Matrix, CQuaternion);
    CQuaternion &UpdateOrientation(const C3Vector *, const C3Vector *, unsigned __int64, C3Vector, C3Vector);
    CQuaternion &UpdateOrientation(C33Matrix m);
#endif
    template <class I> int Inspect(I &);
};

inline CQuaternion operator*(const CQuaternion &a, const CQuaternion &b) {
    return CQuaternion(a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
                       a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
                       a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z,
                       a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x);
}
inline CQuaternion operator*(const float &l, const CQuaternion &r) { return CQuaternion(r.w * l, r.x * l, r.y * l, r.z * l); }
inline C3Vector operator*(const C3Vector &v, const CQuaternion &r) { return CQuaternion::Transform(v, r); }

template <class T> void ToRotation_(const CQuaternion &q, T &m) {
    const float x2 = 2.0f * q.x;
    const float y2 = 2.0f * q.y;
    const float z2 = 2.0f * q.z;
    const float wx = x2 * q.w;
    const float wy = y2 * q.w;
    const float wz = z2 * q.w;
    const float xx = x2 * q.x;
    const float xy = y2 * q.x;
    const float xz = z2 * q.x;
    const float yy = y2 * q.y;
    const float yz = z2 * q.y;
    const float zz = z2 * q.z;
    m.a0 = 1.0f - (yy + zz);
    m.a1 = xy + wz;
    m.a2 = xz - wy;
    m.b0 = xy - wz;
    m.b1 = 1.0f - (xx + zz);
    m.b2 = yz + wx;
    m.c0 = xz + wy;
    m.c1 = yz - wx;
    m.c2 = 1.0f - (xx + yy);
}
inline void CQuaternion::ToRotationMatrix(C33Matrix &m) const { ToRotation_(*this, m); }
template <class T> void ToRotationInv_(const CQuaternion &q, T &m) {
    const float x2 = 2.0f * q.x;
    const float y2 = 2.0f * q.y;
    const float z2 = 2.0f * q.z;
    const float wx = x2 * q.w;
    const float wy = y2 * q.w;
    const float wz = z2 * q.w;
    const float xx = x2 * q.x;
    const float xy = y2 * q.x;
    const float xz = z2 * q.x;
    const float yy = y2 * q.y;
    const float yz = z2 * q.y;
    const float zz = z2 * q.z;
    m.a0 = 1.0f - (yy + zz);
    m.b0 = xy + wz;
    m.c0 = xz - wy;
    m.a1 = xy - wz;
    m.b1 = 1.0f - (xx + zz);
    m.c1 = yz + wx;
    m.a2 = xz + wy;
    m.b2 = yz - wx;
    m.c2 = 1.0f - (xx + yy);
}
inline CQuaternion::operator C33Matrix() const {
    const float tx = 2.0f * x;
    const float ty = 2.0f * y;
    const float tz = 2.0f * z;
    const float twx = tx * w;
    const float twy = ty * w;
    const float twz = tz * w;
    const float txx = tx * x;
    const float txy = ty * x;
    const float txz = tz * x;
    const float tyy = ty * y;
    const float tyz = tz * y;
    const float tzz = tz * z;
    return C33Matrix(1.0f - (tyy + tzz), txy + twz, txz - twy, txy - twz, 1.0f - (txx + tzz), tyz + twx, txz + twy, tyz - twx, 1.0f - (txx + tyy));
}
inline CQuaternion & CQuaternion::operator*=(const CQuaternion &q) { *this = *this * q; return *this; }

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CQuaternion::Inspect(I &inspector) {
    RAD_INSPECT(x);
    RAD_INSPECT(y);
    RAD_INSPECT(z);
    RAD_INSPECT(w);
    return 0;
}
}

namespace NRadEngine { inline C3Vector &operator*=(C3Vector &v, const CQuaternion &q) { return v *= (C33Matrix)q; } }
