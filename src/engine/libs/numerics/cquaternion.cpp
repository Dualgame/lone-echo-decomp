#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "numerics/c44matrix.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "numerics/cmath.h"
#include "numerics/cquaternion.h"

namespace NRadEngine {
CQuaternion::CQuaternion(const C3Vector &v0, const C3Vector &v1) : C4Vector(0.0f) {
    RAD_ASSERT(v0.IsUnit(4.7683716e-07f));
    RAD_ASSERT(v1.IsUnit(4.7683716e-07f));
    const float vd = CMath::Clamp(C3Vector::Dot(v0, v1), -0.99999237f, 1.0f);
    const C3Vector c = C3Vector::Cross(v0, v1);
    const float vs = CMath::Sqrt((1.0f + vd) * 2.0f);
    const float vsi = 1.0f / vs;
    x = c.x * vsi;
    y = c.y * vsi;
    z = c.z * vsi;
    w = vs * 0.5f;
    Normalize();
}
}

namespace NRadEngine {
void CQuaternion::FromRotationMatrix(const C33Matrix &r) { FromRotationMatrixInv(r.Transpose()); }
}

namespace NRadEngine {

static const float kEpsilon = 4.76837158203125e-07f;
static const float kFloatEpsilon = 1.1920929e-07f;

static const unsigned int next[3] = {1, 2, 0};

void CQuaternion::FromRotationMatrixInv(const C33Matrix &r) {
    float trace = r.Trace();
    if (trace > 0.0f) {
        float root = CMath::Sqrt(trace + 1.0f);
        w = root * 0.5f;
        root = 0.5f / root;
        x = (r.c1 - r.b2) * root;
        y = (r.a2 - r.c0) * root;
        z = (r.b0 - r.a1) * root;
    } else {
        unsigned int i = 0;
        if (r.b1 > r.a0)
            i = 1;
        if (r.c2 > r(i, i))
            i = 2;
        const __int64 j = (int)next[i];
        const __int64 k = (int)next[j];
        float root = CMath::Sqrt(r(i, i) - r(j, j) - r(k, k) + 1.0f);
        float *q_[3] = {&x, &y, &z};
        *q_[i] = root * 0.5f;
        root = 0.5f / root;
        w = (r(k, j) - r(j, k)) * root;
        *q_[j] = (r(i, j) + r(j, i)) * root;
        *q_[k] = (r(i, k) + r(k, i)) * root;
    }
}

void CQuaternion::FromAngleAxis(const float angle, const C3Vector &axis) {
    float hangle = angle * 0.5f;
    float s = CMath::Sin(hangle);
    float c = CMath::Cos(hangle);
    x = s * axis.x;
    y = s * axis.y;
    z = s * axis.z;
    w = c;
}

void CQuaternion::ToAngleAxis(float &angle, C3Vector &axis) const {
    float len2 = x * x + y * y + z * z;
    if (len2 > kFloatEpsilon) {
        angle = CMath::ArcCos(CMath::Clamp(w, -1.0f, 1.0f)) * 2.0f;
        float len_ = CMath::InvSqrt(len2);
        axis.x = x * len_;
        axis.y = y * len_;
        axis.z = z * len_;
    } else {
        axis.x = 1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        angle = 0.0f;
    }
}

void CQuaternion::FromAngleAxis(const C3Vector &omega) {
    double angle = omega.Mag();
    double hangle = angle * 0.5;
    double s = CMath::Sin(hangle);
    double c = CMath::Cos(hangle);
    if (CMath::Abs(angle) > 1e-20)
        s /= angle;
    else {
        s = 0.5;
        c = 1.0;
    }
    x = (float)(omega.x * s);
    y = (float)(omega.y * s);
    z = (float)(omega.z * s);
    w = (float)c;
    Normalize();
}

void CQuaternion::ToAngleAxis(C3Vector &omega) const {
    double lx = x;
    double ly = y;
    double lz = z;
    double lw = w;
    double len_ = CMath::Sqrt(lx * lx + ly * ly + lz * lz);
    if (len_ > 1e-20) {
        lw = CMath::ArcCos(CMath::Clamp(lw, -1.0, 1.0)) * (2.0 / len_);
        omega.x = (float)(x * lw);
        omega.y = (float)(y * lw);
        omega.z = (float)(z * lw);
    } else {
        omega.x = x * 2.0f;
        omega.y = y * 2.0f;
        omega.z = z * 2.0f;
    }
}
void CQuaternion::FromEulerAngles(float yaw, float pitch, float roll) {
    FromAngleAxis(roll, C3Vector::unitz);
    CQuaternion quat;
    quat.FromAngleAxis(pitch, C3Vector::unitx);
    *this = quat * *this;
    quat.FromAngleAxis(yaw, C3Vector::unity);
    *this = quat * *this;
}

void CQuaternion::ToEulerAngles(float &yaw, float &pitch, float &roll) const {
    CQuaternion quat = Normalized();
    C33Matrix mat = quat;
    float maxy = CMath::Clamp(mat.c1, -1.0f, 1.0f);
    if (CMath::Sqrt(1.0f - maxy * maxy) < kFloatEpsilon) {
        yaw = CMath::ArcTan2(-mat.a2, mat.a0);
        roll = 0.0f;
    } else {
        yaw = CMath::ArcTan2(mat.c0, mat.c2);
        roll = CMath::ArcSin(CMath::Clamp(mat.a1 / CMath::Sqrt(1.0f - maxy * maxy), -1.0f, 1.0f));
        if (mat.b1 < 0.0f)
            roll = 3.14159274f - roll;
    }
    pitch = -CMath::ArcSin(maxy);
}

CQuaternion CQuaternion::Inverse() const {
    float norm = Norm();
    if (!CMath::FuzzyCmpEQ(norm, 0.0f, kEpsilon)) {
        norm = 1.0f / norm;
        return CQuaternion(w * norm, -x * norm, -y * norm, -z * norm);
    }
    return CQuaternion();
}

CQuaternion CQuaternion::Exp() const {
    float angle = CMath::Sqrt(x * x + y * y + z * z);
    float s = CMath::Sin(angle);
    float c = CMath::Cos(angle);
    if (CMath::Abs(s) >= kEpsilon) {
        float coeff = s / angle;
        return CQuaternion(c, x * coeff, y * coeff, z * coeff);
    }
    return CQuaternion(c, x, y, z);
}

CQuaternion CQuaternion::Log() const {
    if (CMath::Abs(w) < 1.0f) {
        float angle = CMath::ArcCos(w);
        float s = CMath::Sin(angle);
        if (CMath::Abs(s) >= kEpsilon) {
            float coeff = angle / s;
            return CQuaternion(0.0f, x * coeff, y * coeff, z * coeff);
        }
    }
    return CQuaternion(0.0f, x, y, z);
}
CQuaternion CQuaternion::Pow(float t) const { return (Log() * t).Exp(); }

CQuaternion CQuaternion::Twist(const C3Vector &twistaxis) {
    C3Vector proj = C3Vector::ProjectionOnVector(*reinterpret_cast<const C3Vector *>(&x), twistaxis);
    CQuaternion twist(w, proj);
    if (twist.SquaredMag() > kFloatEpsilon)
        twist.Normalize();
    return twist;
}
#pragma warning(push)
#pragma warning(disable : 4458)
void CQuaternion::SmoothCD(const CQuaternion &to, CQuaternion &vel, float smoothtime, float deltatime) {
    if (smoothtime == 0.0f) {
        *this = to;
        vel.Identity();
        return;
    }
    const float omega = 2.0f / smoothtime;
    const float x = omega * deltatime;
    const float exp = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
    const float dot = C4Vector::Dot(*this, to);
    CQuaternion delta = dot > 0.0f ? to.Conjugate() * *this : (to.Conjugate() * *this) * -1.0f;
    CQuaternion temp = vel * delta.Pow(omega);
    *this = to * (delta * temp.Pow(deltatime)).Pow(exp);
    vel = (temp.Pow(omega * deltatime).Conjugate() * vel).Pow(exp);
}

void CQuaternion::FastSmoothCD(const CQuaternion &to, CQuaternion &vel, float smoothtime, float deltatime) {
    if (smoothtime == 0.0f) {
        *this = to;
        vel.Identity();
        return;
    }
    const float dot = C4Vector::Dot(*this, to);
    if (dot < 0.3f && dot > -0.3f) {
        SmoothCD(to, vel, smoothtime, deltatime);
        return;
    }
    const float omega = 2.0f / smoothtime;
    const float x = omega * deltatime;
    const float exp = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
    CQuaternion delta = dot > 0.0f ? to.Conjugate() * *this : to.Conjugate() * (*this * -1.0f);
    CQuaternion temp = ABpowC(vel, delta, omega);
    CQuaternion temp2 = ABpowC(delta, temp, deltatime);
    *this = ABpowC(to, temp2, exp);
    vel = (temp.FastPow(-1.0f * omega * deltatime) * vel).FastPow(exp);
}
#pragma warning(pop)

CQuaternion CQuaternion::Slerp(float t, const CQuaternion &p, const CQuaternion &q) {
    float c = C4Vector::Dot(p, q);
    float sign = 1.0f;
    if (c < 0.0f) {
        sign = -1.0f;
        c = -c;
    }
    float s = CMath::Sqrt(CMath::Abs(1.0f - c * c));
    if (CMath::Abs(s) < kEpsilon)
        return p;
    float angle = CMath::ArcTan2(s, c);
    float s_ = 1.0f / s;
    float coef0 = CMath::Sin((1.0f - t) * angle) * s_;
    float coef1 = CMath::Sin(t * angle) * s_ * sign;
    return CQuaternion(p * coef0 + q * coef1);
}

#if RAD_QUATERNION_ORIENTATION
namespace {
struct SCentroids {
    C3Vector a;
    C3Vector b;
    SCentroids(const C3Vector *pa, const C3Vector *pb, unsigned __int64 n) {
        for (int i = 0; (unsigned __int64)i < n; ++i) {
            a += pa[i];
            b += pb[i];
        }
        const float s = 1.0f / n;
        a *= s;
        b *= s;
    }
};
}

static inline C33Matrix Outer(const C3Vector &u, const C3Vector &v) {
    return C33Matrix(u.x * v.x, u.x * v.y, u.x * v.z, u.y * v.x, u.y * v.y, u.y * v.z, u.z * v.x, u.z * v.y, u.z * v.z);
}
static inline C33Matrix operator+(const C33Matrix &l, const C33Matrix &r) {
    return C33Matrix(l.a0 + r.a0, l.a1 + r.a1, l.a2 + r.a2, l.b0 + r.b0, l.b1 + r.b1, l.b2 + r.b2, l.c0 + r.c0, l.c1 + r.c1, l.c2 + r.c2);
}

CQuaternion CQuaternion::Orientation(const C3Vector *a, const C3Vector *b, unsigned __int64 n) {
    const SCentroids c(a, b, n);
    return Orientation(a, b, n, c.a, c.b);
}

CQuaternion CQuaternion::Orientation(const C3Vector *a, const C3Vector *b, unsigned __int64 n, C3Vector ca, C3Vector cb) {
    C33Matrix m(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; (unsigned __int64)i < n; ++i) {
        const C3Vector pa = a[i] - ca;
        const C3Vector pb = b[i] - cb;
        m = m + Outer(pb, pa);
    }
    return Orientation(m);
}

CQuaternion CQuaternion::Orientation(const C3Vector *a, const C3Vector *b, unsigned __int64 n, C3Vector ca, C3Vector cb, CQuaternion hint) {
    C33Matrix m(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; (unsigned __int64)i < n; ++i) {
        const C3Vector pa = a[i] - ca;
        const C3Vector pb = b[i] - cb;
        m = m + Outer(pb, pa);
    }
    return Orientation(m, hint);
}

CQuaternion CQuaternion::Orientation(C33Matrix m) {
    const C44Matrix::SEigenSolution s = C44Matrix::EigenSolve(m.a0 - m.b1 - m.c2, m.a1 + m.b0, m.b1 - m.c2 - m.a0,
                                                              m.a2 + m.c0, m.b2 + m.c1, m.c2 - m.a0 - m.b1,
                                                              m.b2 - m.c1, m.c0 - m.a2, m.a1 - m.b0, m.a0 + m.b1 + m.c2);
    const C4Vector *e;
    if (s.v0 > s.v1 && s.v0 > s.v2 && s.v0 > s.v3)
        e = &s.e0;
    else if (s.v1 > s.v2 && s.v1 > s.v3)
        e = &s.e1;
    else if (s.v2 > s.v3)
        e = &s.e2;
    else
        e = &s.e3;
    return CQuaternion(*e).Normalized();
}

CQuaternion CQuaternion::Orientation(C33Matrix m, CQuaternion hint) {
    hint.Normalize();
    return hint * Orientation(m * ((C33Matrix)hint).Transpose());
}

CQuaternion &CQuaternion::UpdateOrientation(const C3Vector *a, const C3Vector *b, unsigned __int64 n, C3Vector ca, C3Vector cb) {
    *this = Orientation(a, b, n, ca, cb, *this);
    return *this;
}

CQuaternion &CQuaternion::UpdateOrientation(C33Matrix m) {
    *this = Orientation(m, *this);
    return *this;
}
#endif

}

namespace NRadEngine {
void CQuaternion::SquadInterm(const CQuaternion &q0, const CQuaternion &q1, const CQuaternion &q2, CQuaternion &a) {
    CQuaternion q1i = q1.Conjugate();
    CQuaternion p0 = q1i * q0;
    CQuaternion p1 = q1i * q2;
    a = q1 * (CQuaternion(p0.Log() + p1.Log()) * -0.25f).Exp();
}
}

namespace NRadEngine {
CQuaternion CQuaternion::Squad(float t, const CQuaternion &p, const CQuaternion &a, const CQuaternion &b, const CQuaternion &q) {
    return Slerp(2.0f * t * (1.0f - t), Slerp(t, p, q), Slerp(t, a, b));
}
}

namespace NRadEngine {
CQuaternion CQuaternion::ABpowC(const CQuaternion &a, const CQuaternion &b, float c) {
    const CQuaternion ab = a * b;
    CQuaternion dest(C4Vector::Lerp(c, a, ab));
    dest.Normalize();
    return dest;
}
}

namespace NRadEngine {
const CQuaternion CQuaternion::identity(1.0f, 0.0f, 0.0f, 0.0f);
}
