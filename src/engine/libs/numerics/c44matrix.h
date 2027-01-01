#pragma once
#include "numerics/ctransf.h"
#include "numerics/c4vector.h"
#include "numerics/c33matrix.h"
#include "numerics/c34matrix.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class CReal4x4;
class C44Matrix;
C44Matrix operator*(const C44Matrix &, const C44Matrix &);
C3Vector operator*(const C3Vector &, const C44Matrix &);
C4Vector operator*(const C4Vector &, const C44Matrix &);

class C44Matrix {
public:
    struct SEigenSolution {
        C4Vector e0, e1, e2, e3;
        float v0, v1, v2, v3;
    };
protected:
    static float Det(float a1, float a2, float a3, float b1, float b2, float b3, float c1, float c2, float c3) {
        return a1 * b2 * c3 + a2 * b3 * c1 + a3 * b1 * c2 - a3 * b2 * c1 - a2 * b1 * c3 - a1 * b3 * c2;
    }
public:
    float a0, a1, a2, a3;
    float b0, b1, b2, b3;
    float c0, c1, c2, c3;
    float d0, d1, d2, d3;
    C44Matrix(bool) {}
    C44Matrix()
        : a0(1.0f), a1(0.0f), a2(0.0f), a3(0.0f), b0(0.0f), b1(1.0f), b2(0.0f), b3(0.0f),
          c0(0.0f), c1(0.0f), c2(1.0f), c3(0.0f), d0(0.0f), d1(0.0f), d2(0.0f), d3(1.0f) {}
    C44Matrix(float x0, float x1, float x2, float x3, float y0, float y1, float y2, float y3,
              float z0, float z1, float z2, float z3, float w0, float w1, float w2, float w3)
        : a0(x0), a1(x1), a2(x2), a3(x3), b0(y0), b1(y1), b2(y2), b3(y3),
          c0(z0), c1(z1), c2(z2), c3(z3), d0(w0), d1(w1), d2(w2), d3(w3) {}
    C44Matrix(const C33Matrix &m)
        : a0(m.a0), a1(m.a1), a2(m.a2), a3(0.0f), b0(m.b0), b1(m.b1), b2(m.b2), b3(0.0f),
          c0(m.c0), c1(m.c1), c2(m.c2), c3(0.0f), d0(0.0f), d1(0.0f), d2(0.0f), d3(1.0f) {}
    C44Matrix(const C34Matrix &m)
        : a0(m.a0), a1(m.a1), a2(m.a2), a3(0.0f), b0(m.b0), b1(m.b1), b2(m.b2), b3(0.0f),
          c0(m.c0), c1(m.c1), c2(m.c2), c3(0.0f), d0(m.d0), d1(m.d1), d2(m.d2), d3(1.0f) {}
    C44Matrix(const C3Vector &x, const C3Vector &y, const C3Vector &z)
        : a0(x.x), a1(x.y), a2(x.z), a3(0.0f), b0(y.x), b1(y.y), b2(y.z), b3(0.0f),
          c0(z.x), c1(z.y), c2(z.z), c3(0.0f), d0(0.0f), d1(0.0f), d2(0.0f), d3(1.0f) {}
    C44Matrix(const CTransfQS &);
    C44Matrix(const CTransfQ &);
    C44Matrix(const C44Matrix &m)
        : a0(m.a0), a1(m.a1), a2(m.a2), a3(m.a3), b0(m.b0), b1(m.b1), b2(m.b2), b3(m.b3),
          c0(m.c0), c1(m.c1), c2(m.c2), c3(m.c3), d0(m.d0), d1(m.d1), d2(m.d2), d3(m.d3) {}
    C44Matrix &operator=(const C44Matrix &m) {
        a0 = m.a0; a1 = m.a1; a2 = m.a2; a3 = m.a3;
        b0 = m.b0; b1 = m.b1; b2 = m.b2; b3 = m.b3;
        c0 = m.c0; c1 = m.c1; c2 = m.c2; c3 = m.c3;
        d0 = m.d0; d1 = m.d1; d2 = m.d2; d3 = m.d3;
        return *this;
    }
    const float * Access() const { return &a0; }
    float * Access() { return &a0; }
    C3Vector & Row0AsVec3() { return *reinterpret_cast<C3Vector *>(&a0); }
    const C3Vector & Row0AsVec3() const { return *reinterpret_cast<const C3Vector *>(&a0); }

    const C3Vector & Row1AsVec3() const { return *reinterpret_cast<const C3Vector *>(&b0); }
    C3Vector & Row1AsVec3() { return *reinterpret_cast<C3Vector *>(&b0); }
    const C3Vector & Row2AsVec3() const { return *reinterpret_cast<const C3Vector *>(&c0); }
    C3Vector & Row3AsVec3() { return *reinterpret_cast<C3Vector *>(&d0); }
    const C3Vector & Row3AsVec3() const { return *reinterpret_cast<const C3Vector *>(&d0); }
    C4Vector & Row0() { return *reinterpret_cast<C4Vector *>(&a0); }
    const C4Vector & Row0() const { return *reinterpret_cast<const C4Vector *>(&a0); }
    const C4Vector & Row1() const { return *reinterpret_cast<const C4Vector *>(&b0); }
    C4Vector & Row2() { return *reinterpret_cast<C4Vector *>(&c0); }
    const C4Vector & Row3() const { return *reinterpret_cast<const C4Vector *>(&d0); }
    operator C33Matrix() const { return C33Matrix(a0, a1, a2, b0, b1, b2, c0, c1, c2); }
    CReal4x4 ToSimd() const;
    C44Matrix &operator*=(const C44Matrix &m) { return *this = *this * m; }
    void Identity() {
        a0 = b1 = c2 = d3 = 1.0f;
        a1 = a2 = a3 = b0 = b2 = b3 = c0 = c1 = c3 = d0 = d1 = d2 = 0.0f;
    }
    C44Matrix Transpose() const;
    float Determinant() const;
    C44Matrix Adjoint() const;
    C44Matrix Inverse(float) const;
    C44Matrix Inverse() const;
    void Translate(float, float, float);
    void Translate(const C3Vector &v) { Translate(v.x, v.y, v.z); }
    void Scale(float, float, float);
    void Scale(const C3Vector &v) { Scale(v.x, v.y, v.z); }
    void Scale(float s) { Scale(s, s, s); }
    static C3Vector mul3v33m_(const C3Vector &v, const C44Matrix &m) {
        return C3Vector(v.x * m.a0 + v.y * m.b0 + v.z * m.c0, v.x * m.a1 + v.y * m.b1 + v.z * m.c1, v.x * m.a2 + v.y * m.b2 + v.z * m.c2);
    }
    void ConvertTo33_(C33Matrix &m) const {
        m.a0 = a0; m.a1 = a1; m.a2 = a2;
        m.b0 = b0; m.b1 = b1; m.b2 = b2;
        m.c0 = c0; m.c1 = c1; m.c2 = c2;
    }
    void Ortho(float, float, float, float, float, float);
    void Ortho2D(float, float, float, float);
    void Perspective(float, float, float, float, float, float);
    void Perspective(float, float, float, float);
    static C44Matrix InverseRotationTranslation(const C33Matrix &, const C3Vector &);
    static C44Matrix InverseScaleTranslation(const C44Matrix &);
    static SEigenSolution EigenSolve(float, float, float, float, float, float, float, float, float, float);
};

unsigned int operator!=(const C44Matrix &, const C44Matrix &);
inline C3Vector &operator*=(C3Vector &v, const C44Matrix &m) { return v = v * m; }
inline C44Matrix operator*(const C44Matrix &l, float r) {
    C44Matrix m(false);
    for (unsigned __int64 i = 0; i < 16; ++i)
        m.Access()[i] = l.Access()[i] * r;
    return m;
}

}

namespace NRadEngine {
inline void CTransfQ::ToMatrix(C44Matrix &mat) const {
    mat.c3 = 0.0f; mat.b3 = 0.0f; mat.a3 = 0.0f; mat.d3 = 1.0f;
    ToRotation_(r, mat);
    mat.Row3AsVec3() = t;
    mat.Scale(s);
}
}

namespace NRadEngine {
inline C4Vector &operator*=(C4Vector &v, const C44Matrix &m) { return v = v * m; }
}

inline void NRadEngine::CQuaternion::ToRotationMatrix(C44Matrix &m) const { ToRotation_(*this, m); }

namespace NRadEngine {
inline void CTransfQ::ToMatrixInverse(C44Matrix &mat) const {
    RAD_ASSERT(s != 0.0f);
    mat.c3 = 0.0f; mat.b3 = 0.0f; mat.a3 = 0.0f; mat.d3 = 1.0f;
    mat.d2 = 0.0f; mat.d1 = 0.0f; mat.d0 = 0.0f;
    ToRotationInv_(r, mat);
    mat.Scale(1.0f / s, 1.0f / s, 1.0f / s);
    mat.Row3AsVec3() = -t * mat;
}
}
#include "numerics/c34matrix.h"
namespace NRadEngine {
inline void CTransfQ::From(const C44Matrix &mat) {
    C33Matrix rot = mat;
    s = rot.Row0().Mag();
    rot.Row0().Normalize();
    rot.Row1().Normalize();
    rot.Row2().Normalize();
    r.FromRotationMatrix(rot);
    r.Normalize();
    t = mat.Row3().To3D();
}
inline void CTransfQS::From(const C44Matrix &mat) {
    C33Matrix rot = mat;
    s = C3Vector(rot.Row0().Mag(), rot.Row1().Mag(), rot.Row2().Mag());
    rot.Row0() /= s.x;
    rot.Row1() /= s.y;
    rot.Row2() /= s.z;
    r.FromRotationMatrix(rot);
    r.Normalize();
    t = mat.Row3().To3D();
}
inline void CTransfQ::Apply(C44Matrix &mat) const {
    C34Matrix rot;
    mat.Translate(t);
    ToRotation_(r, rot);
    mat = C44Matrix(rot) * mat;
    mat.Scale(s);
}
}
