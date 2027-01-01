#pragma once
#include "numerics/c3vector.h"

namespace NRadEngine {

class C33Matrix;
C33Matrix operator*(const C33Matrix &, const C33Matrix &);

class C33Matrix {
protected:
    static float Det(float a, float b, float c, float d) { return a * d - b * c; }
public:
    float a0, a1, a2;
    float b0, b1, b2;
    float c0, c1, c2;
    C33Matrix(bool) {}
    C33Matrix() : a0(1.0f), a1(0.0f), a2(0.0f), b0(0.0f), b1(1.0f), b2(0.0f), c0(0.0f), c1(0.0f), c2(1.0f) {}
    C33Matrix(float s) : a0(s), a1(0.0f), a2(0.0f), b0(0.0f), b1(s), b2(0.0f), c0(0.0f), c1(0.0f), c2(s) {}
    template <class I> int Inspect(I &);
    C33Matrix(float x0, float x1, float x2, float y0, float y1, float y2, float z0, float z1, float z2)
        : a0(x0), a1(x1), a2(x2), b0(y0), b1(y1), b2(y2), c0(z0), c1(z1), c2(z2) {}
    C33Matrix(const C3Vector &r0, const C3Vector &r1, const C3Vector &r2)
        : a0(r0.x), a1(r0.y), a2(r0.z), b0(r1.x), b1(r1.y), b2(r1.z), c0(r2.x), c1(r2.y), c2(r2.z) {}
    float *Access() { return &a0; }
    const C3Vector & Row0() const { return *reinterpret_cast<const C3Vector *>(&a0); }
    C3Vector & Row0() { return *reinterpret_cast<C3Vector *>(&a0); }
    const C3Vector & Row1() const { return *reinterpret_cast<const C3Vector *>(&b0); }
    C3Vector & Row1() { return *reinterpret_cast<C3Vector *>(&b0); }
    const C3Vector & Row2() const { return *reinterpret_cast<const C3Vector *>(&c0); }
    C3Vector & Row2() { return *reinterpret_cast<C3Vector *>(&c0); }
    C3Vector Col0() const { return C3Vector(a0, b0, c0); }
    C3Vector Col1() const { return C3Vector(a1, b1, c1); }
    C3Vector Col2() const { return C3Vector(a2, b2, c2); }
    inline C33Matrix &operator+=(const C33Matrix &m);
    inline C33Matrix &operator-=(const C33Matrix &m);
    C33Matrix &operator*=(const C33Matrix &m) { *this = *this * m; return *this; }
    inline C33Matrix &operator*=(float s);
    void Zero() { a0 = a1 = a2 = b0 = b1 = b2 = c0 = c1 = c2 = 0.0f; }
    float Trace() const { return a0 + b1 + c2; }
    float operator()(unsigned __int64 i, unsigned __int64 j) const { return (&a0)[i * 3 + j]; }
    void Scale(float x, float y, float z) { Row0() *= x; Row1() *= y; Row2() *= z; }
    void Scale(const C3Vector &v) { Scale(v.x, v.y, v.z); }
    C33Matrix Transpose() const { return C33Matrix(a0, b0, c0, a1, b1, c1, a2, b2, c2); }
    float Determinant() const;
    C33Matrix Adjoint() const;
    C33Matrix Inverse(float det) const;
    C33Matrix Inverse() const;
};

inline C3Vector operator*(const C3Vector &v, const C33Matrix &m) {
    return C3Vector(v.x * m.a0 + v.y * m.b0 + v.z * m.c0, v.x * m.a1 + v.y * m.b1 + v.z * m.c1, v.x * m.a2 + v.y * m.b2 + v.z * m.c2);
}

inline C3Vector operator*(const C33Matrix &m, const C3Vector &v) {
    return C3Vector(m.a0 * v.x + m.a1 * v.y + m.a2 * v.z, m.b0 * v.x + m.b1 * v.y + m.b2 * v.z, m.c0 * v.x + m.c1 * v.y + m.c2 * v.z);
}

inline C33Matrix operator+(const C33Matrix &l, const C33Matrix &r) {
    return C33Matrix(l.a0 + r.a0, l.a1 + r.a1, l.a2 + r.a2, l.b0 + r.b0, l.b1 + r.b1, l.b2 + r.b2, l.c0 + r.c0, l.c1 + r.c1, l.c2 + r.c2);
}
inline C33Matrix &C33Matrix::operator+=(const C33Matrix &m) { return *this = *this + m; }
inline C33Matrix operator-(const C33Matrix &l, const C33Matrix &r) {
    return C33Matrix(l.a0 - r.a0, l.a1 - r.a1, l.a2 - r.a2, l.b0 - r.b0, l.b1 - r.b1, l.b2 - r.b2, l.c0 - r.c0, l.c1 - r.c1, l.c2 - r.c2);
}
inline C33Matrix &C33Matrix::operator-=(const C33Matrix &m) { return *this = *this - m; }
inline C33Matrix operator*(const C33Matrix &l, float r) {
    return C33Matrix(l.a0 * r, l.a1 * r, l.a2 * r, l.b0 * r, l.b1 * r, l.b2 * r, l.c0 * r, l.c1 * r, l.c2 * r);
}
C3Vector & operator*=(C3Vector &, const C33Matrix &);

class C33lMatrix;
C33lMatrix operator*(const C33lMatrix &, const C33lMatrix &);

class C33lMatrix {
protected:
    static double Det(double a, double b, double c, double d) { return a * d - b * c; }
public:
    double a0, a1, a2;
    double b0, b1, b2;
    double c0, c1, c2;
    C33lMatrix(bool) {}
    C33lMatrix() : a0(1.0), a1(0.0), a2(0.0), b0(0.0), b1(1.0), b2(0.0), c0(0.0), c1(0.0), c2(1.0) {}
    C33lMatrix(const C33Matrix &m) : a0(m.a0), a1(m.a1), a2(m.a2), b0(m.b0), b1(m.b1), b2(m.b2), c0(m.c0), c1(m.c1), c2(m.c2) {}
    C33lMatrix(double s) : a0(s), a1(0.0), a2(0.0), b0(0.0), b1(s), b2(0.0), c0(0.0), c1(0.0), c2(s) {}
    C33lMatrix(double x0, double x1, double x2, double y0, double y1, double y2, double z0, double z1, double z2)
        : a0(x0), a1(x1), a2(x2), b0(y0), b1(y1), b2(y2), c0(z0), c1(z1), c2(z2) {}
    C33Matrix To33Matrix() const {
        return C33Matrix((float)a0, (float)a1, (float)a2, (float)b0, (float)b1, (float)b2, (float)c0, (float)c1, (float)c2);
    }
    inline C33lMatrix &operator+=(const C33lMatrix &m);
    inline C33lMatrix &operator-=(const C33lMatrix &m);
    void Zero() { a0 = a1 = a2 = b0 = b1 = b2 = c0 = c1 = c2 = 0.0; }
    C33lMatrix Transpose() const { return C33lMatrix(a0, b0, c0, a1, b1, c1, a2, b2, c2); }
    double Determinant() const;
    C33lMatrix Adjoint() const;
    C33lMatrix Inverse(double det) const;
};
inline C3Vector operator*(const C3Vector &v, const C33lMatrix &m) {
    return C3Vector((float)(v.x * m.a0 + v.y * m.b0 + v.z * m.c0), (float)(v.x * m.a1 + v.y * m.b1 + v.z * m.c1), (float)(v.x * m.a2 + v.y * m.b2 + v.z * m.c2));
}
inline C33lMatrix operator+(const C33lMatrix &l, const C33lMatrix &r) {
    return C33lMatrix(l.a0 + r.a0, l.a1 + r.a1, l.a2 + r.a2, l.b0 + r.b0, l.b1 + r.b1, l.b2 + r.b2, l.c0 + r.c0, l.c1 + r.c1, l.c2 + r.c2);
}
inline C33lMatrix &C33lMatrix::operator+=(const C33lMatrix &m) { return *this = *this + m; }
inline C33lMatrix operator-(const C33lMatrix &l, const C33lMatrix &r) {
    return C33lMatrix(l.a0 - r.a0, l.a1 - r.a1, l.a2 - r.a2, l.b0 - r.b0, l.b1 - r.b1, l.b2 - r.b2, l.c0 - r.c0, l.c1 - r.c1, l.c2 - r.c2);
}
inline C33lMatrix &C33lMatrix::operator-=(const C33lMatrix &m) { return *this = *this - m; }
inline C33lMatrix operator*(const C33lMatrix &l, double r) {
    return C33lMatrix(l.a0 * r, l.a1 * r, l.a2 * r, l.b0 * r, l.b1 * r, l.b2 * r, l.c0 * r, l.c1 * r, l.c2 * r);
}

}

namespace NRadEngine {
inline C33Matrix &C33Matrix::operator*=(float s) { return *this = *this * s; }
}

namespace NRadEngine { C3Vector operator*(const C3Vector &, const C33lMatrix &); }

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int C33Matrix::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(a0);
    RAD_INSPECT(a1);
    RAD_INSPECT(a2);
    RAD_INSPECT(b0);
    RAD_INSPECT(b1);
    RAD_INSPECT(b2);
    RAD_INSPECT(c0);
    RAD_INSPECT(c1);
    RAD_INSPECT(c2);
    return 0;
}
}
