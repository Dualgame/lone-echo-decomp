#pragma once
#include "numerics/ctransf.h"
#include "numerics/c33matrix.h"
#include "numerics/c4vector.h"

namespace NRadEngine {

class C44Matrix;
class C34Matrix {
protected:
    static float Det(float a1, float a2, float a3, float b1, float b2, float b3, float c1, float c2, float c3) {
        return a1 * b2 * c3 + a2 * b3 * c1 + a3 * b1 * c2 - a3 * b2 * c1 - a2 * b1 * c3 - a1 * b3 * c2;
    }
public:
    float a0, a1, a2;
    float b0, b1, b2;
    float c0, c1, c2;
    float d0, d1, d2;
    C34Matrix(bool) {}
    C34Matrix() : a0(1.0f), a1(0.0f), a2(0.0f), b0(0.0f), b1(1.0f), b2(0.0f), c0(0.0f), c1(0.0f), c2(1.0f), d0(0.0f), d1(0.0f), d2(0.0f) {}
    C34Matrix(float v) : a0(v), a1(0.0f), a2(0.0f), b0(0.0f), b1(v), b2(0.0f), c0(0.0f), c1(0.0f), c2(v), d0(0.0f), d1(0.0f), d2(0.0f) {}
    C34Matrix(float x0, float x1, float x2, float y0, float y1, float y2, float z0, float z1, float z2,
              float w0, float w1, float w2)
        : a0(x0), a1(x1), a2(x2), b0(y0), b1(y1), b2(y2), c0(z0), c1(z1), c2(z2), d0(w0), d1(w1), d2(w2) {}
    C34Matrix(const C33Matrix &m) {
        a0 = m.a0; a1 = m.a1; a2 = m.a2;
        b0 = m.b0; b1 = m.b1; b2 = m.b2;
        c0 = m.c0; c1 = m.c1; c2 = m.c2;
        d0 = 0.0f; d1 = 0.0f; d2 = 0.0f;
    }
    C34Matrix(const C3Vector &r0, const C3Vector &r1, const C3Vector &r2)
        : a0(r0.x), a1(r0.y), a2(r0.z), b0(r1.x), b1(r1.y), b2(r1.z), c0(r2.x), c1(r2.y), c2(r2.z), d0(0.0f), d1(0.0f), d2(0.0f) {}
    C34Matrix(const C3Vector &r0, const C3Vector &r1, const C3Vector &r2, const C3Vector &r3)
        : a0(r0.x), a1(r0.y), a2(r0.z), b0(r1.x), b1(r1.y), b2(r1.z), c0(r2.x), c1(r2.y), c2(r2.z), d0(r3.x), d1(r3.y), d2(r3.z) {}
    C34Matrix(const C4Vector &r0, const C4Vector &r1, const C4Vector &r2, const C4Vector &r3)
        : a0(r0.x), a1(r0.y), a2(r0.z), b0(r1.x), b1(r1.y), b2(r1.z), c0(r2.x), c1(r2.y), c2(r2.z), d0(r3.x), d1(r3.y), d2(r3.z) {}
    C34Matrix(const CTransfQS &);
    C34Matrix(const CTransfQ &);
    float * Access() { return &a0; }
    const float * Access() const { return &a0; }
    C33Matrix & As33Matrix_() { return *reinterpret_cast<C33Matrix *>(this); }
    const C33Matrix & As33Matrix() const { return *reinterpret_cast<const C33Matrix *>(this); }
    C3Vector & Row0() { return *reinterpret_cast<C3Vector *>(&a0); }
    C3Vector & Row1() { return *reinterpret_cast<C3Vector *>(&b0); }
    C3Vector & Row2() { return *reinterpret_cast<C3Vector *>(&c0); }
    C3Vector & Row3() { return *reinterpret_cast<C3Vector *>(&d0); }
    const C3Vector & Row3() const { return *reinterpret_cast<const C3Vector *>(&d0); }
    C4Vector Col0() const { return C4Vector(a0, b0, c0, d0); }
    C4Vector Col1() const { return C4Vector(a1, b1, c1, d1); }
    C4Vector Col2() const { return C4Vector(a2, b2, c2, d2); }
    operator C33Matrix() const { return C33Matrix(a0, a1, a2, b0, b1, b2, c0, c1, c2); }
    void From(const C44Matrix &);
    C34Matrix &operator+=(const C34Matrix &m);
    inline C34Matrix &operator*=(const C34Matrix &m);
    void Identity() {
        a0 = b1 = c2 = 1.0f;
        a1 = a2 = b0 = b2 = c0 = c1 = d0 = d1 = d2 = 0.0f;
    }
    void Translate(float x, float y, float z) {
        d0 += x * a0 + y * b0 + z * c0;
        d1 += x * a1 + y * b1 + z * c1;
        d2 += x * a2 + y * b2 + z * c2;
    }
    void Translate(const C3Vector &v) { Translate(v.x, v.y, v.z); }
    void Scale(float x, float y, float z) {
        a0 *= x; a1 *= x; a2 *= x;
        b0 *= y; b1 *= y; b2 *= y;
        c0 *= z; c1 *= z; c2 *= z;
    }
    void Scale(const C3Vector &v) { Scale(v.x, v.y, v.z); }
    void Scale(float s) { Scale(s, s, s); }
    void Rotate(const CQuaternion &rotation);
    C34Matrix Transpose() const { return C34Matrix(a0, b0, c0, a1, b1, c1, a2, b2, c2, 0.0f, 0.0f, 0.0f); }
    float Determinant() const;
    C34Matrix Adjoint() const;
    C34Matrix Inverse(float det) const;
    C34Matrix Inverse() const;
    static C3Vector mul3v33m_(const C3Vector &v, const C34Matrix &m) {
        return C3Vector(v.x * m.a0 + v.y * m.b0 + v.z * m.c0, v.x * m.a1 + v.y * m.b1 + v.z * m.c1, v.x * m.a2 + v.y * m.b2 + v.z * m.c2);
    }
};

unsigned int operator==(const C34Matrix &, const C34Matrix &);
C34Matrix operator*(const C34Matrix &, const C34Matrix &);
inline C34Matrix &C34Matrix::operator*=(const C34Matrix &m) { return *this = *this * m; }
C3Vector & operator*=(C3Vector &, const C34Matrix &);
inline C34Matrix operator*(const C34Matrix &l, float r) {
    return C34Matrix(l.a0 * r, l.a1 * r, l.a2 * r, l.b0 * r, l.b1 * r, l.b2 * r, l.c0 * r, l.c1 * r, l.c2 * r, l.d0 * r, l.d1 * r, l.d2 * r);
}

inline C3Vector operator*(const C3Vector &v, const C34Matrix &m) {
    return C3Vector(v.x * m.a0 + v.y * m.b0 + v.z * m.c0 + m.d0, v.x * m.a1 + v.y * m.b1 + v.z * m.c1 + m.d1,
                    v.x * m.a2 + v.y * m.b2 + v.z * m.c2 + m.d2);
}

inline void CTransfQ::ToMatrix(C34Matrix &mat) const {
    ToRotation_(r, mat.As33Matrix_());
    mat.Row3() = t;
    mat.Scale(s);
}

}

namespace NRadEngine {
inline C34Matrix operator*(float l, const C34Matrix &r) {
    return C34Matrix(r.a0 * l, r.a1 * l, r.a2 * l, r.b0 * l, r.b1 * l, r.b2 * l, r.c0 * l, r.c1 * l, r.c2 * l, r.d0 * l, r.d1 * l, r.d2 * l);
}
inline C34Matrix operator-(const C34Matrix &a, const C34Matrix &b) {
    return C34Matrix(a.a0 - b.a0, a.a1 - b.a1, a.a2 - b.a2, a.b0 - b.b0, a.b1 - b.b1, a.b2 - b.b2, a.c0 - b.c0, a.c1 - b.c1, a.c2 - b.c2,
                     a.d0 - b.d0, a.d1 - b.d1, a.d2 - b.d2);
}
inline C34Matrix operator+(const C34Matrix &a, const C34Matrix &b) {
    return C34Matrix(a.a0 + b.a0, a.a1 + b.a1, a.a2 + b.a2, a.b0 + b.b0, a.b1 + b.b1, a.b2 + b.b2, a.c0 + b.c0, a.c1 + b.c1, a.c2 + b.c2,
                     a.d0 + b.d0, a.d1 + b.d1, a.d2 + b.d2);
}
}

namespace NRadEngine {
inline C34Matrix &C34Matrix::operator+=(const C34Matrix &m) { return *this = *this + m; }
}
namespace NRadEngine {
inline void CTransfQ::ToMatrixInverse(C33Matrix &m) const {
    RAD_ASSERT(s != 0.0f);
    ToRotationInv_(r, m);
    m.Scale(C3Vector(1.0f / s));
}
}
#include "numerics/c4vector.h"
namespace NRadEngine {
inline C4Vector operator*(const C4Vector &v, const C34Matrix &m) {
    return C4Vector(v.x * m.a0 + v.y * m.b0 + v.z * m.c0 + v.w * m.d0, v.x * m.a1 + v.y * m.b1 + v.z * m.c1 + v.w * m.d1,
                    v.x * m.a2 + v.y * m.b2 + v.z * m.c2 + v.w * m.d2, v.w);
}
}
namespace NRadEngine {
inline void CTransfQ::ToMatrixInverse(C34Matrix &mat) const {
    RAD_ASSERT(s != 0.0f);
    mat.d2 = 0.0f; mat.d1 = 0.0f; mat.d0 = 0.0f;
    ToRotationInv_(r, mat);
    mat.Scale(1.0f / s);
    mat.Row3() = -t * mat;
}
inline void CTransfQ::From(const C34Matrix &mat) {
    C33Matrix rot = mat;
    s = rot.Row0().Mag();
    rot.Row0().Normalize();
    rot.Row1().Normalize();
    rot.Row2().Normalize();
    r.FromRotationMatrix(rot);
    r.Normalize();
    t = mat.Row3();
}
inline void CTransfQS::From(const C34Matrix &mat) {
    C33Matrix rot = mat;
    s = C3Vector(rot.Row0().Mag(), rot.Row1().Mag(), rot.Row2().Mag());
    rot.Row0() /= s.x;
    rot.Row1() /= s.y;
    rot.Row2() /= s.z;
    r.FromRotationMatrix(rot);
    r.Normalize();
    t = mat.Row3();
}
}
