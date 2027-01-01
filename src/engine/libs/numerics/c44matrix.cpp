#include "numerics/c44matrix.h"
#include "numerics/intersections.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "numerics/cmath.h"
#include "numerics/ctransf.h"

namespace NRadEngine {
C44Matrix::C44Matrix(const CTransfQS &a0) { a0.ToMatrix(*this); }
}
namespace NRadEngine {

C44Matrix::C44Matrix(const CTransfQ &transf) { transf.ToMatrix(*this); }
}
namespace NRadEngine {

unsigned int operator!=(const C44Matrix &l, const C44Matrix &r) {
    if (l.a0 != r.a0 || l.a1 != r.a1 || l.a2 != r.a2 || l.a3 != r.a3 ||
        l.b0 != r.b0 || l.b1 != r.b1 || l.b2 != r.b2 || l.b3 != r.b3 ||
        l.c0 != r.c0 || l.c1 != r.c1 || l.c2 != r.c2 || l.c3 != r.c3 ||
        l.d0 != r.d0 || l.d1 != r.d1 || l.d2 != r.d2 || l.d3 != r.d3)
        return 1;
    return 0;
}
}
namespace NRadEngine {

C3Vector operator*(const C3Vector &v, const C44Matrix &r) {
    return C3Vector(v.x * r.a0 + v.y * r.b0 + v.z * r.c0 + r.d0,
                    v.x * r.a1 + v.y * r.b1 + v.z * r.c1 + r.d1,
                    v.x * r.a2 + v.y * r.b2 + v.z * r.c2 + r.d2);
}
}
namespace NRadEngine {

C4Vector operator*(const C4Vector &v, const C44Matrix &r) {
    return C4Vector(v.x * r.a0 + v.y * r.b0 + v.z * r.c0 + v.w * r.d0,
                    v.x * r.a1 + v.y * r.b1 + v.z * r.c1 + v.w * r.d1,
                    v.x * r.a2 + v.y * r.b2 + v.z * r.c2 + v.w * r.d2,
                    v.x * r.a3 + v.y * r.b3 + v.z * r.c3 + v.w * r.d3);
}
}

namespace NRadEngine {
C44Matrix C44Matrix::Transpose() const {
    return C44Matrix(a0, b0, c0, d0, a1, b1, c1, d1, a2, b2, c2, d2, a3, b3, c3, d3);
}
}

namespace NRadEngine {
float C44Matrix::Determinant() const {
    return a0 * Det(b1, b2, b3, c1, c2, c3, d1, d2, d3) - a1 * Det(b0, b2, b3, c0, c2, c3, d0, d2, d3)
         + a2 * Det(b0, b1, b3, c0, c1, c3, d0, d1, d3) - a3 * Det(b0, b1, b2, c0, c1, c2, d0, d1, d2);
}
}

namespace NRadEngine {
C44Matrix C44Matrix::Adjoint() const {
    return C44Matrix( Det(b1, b2, b3, c1, c2, c3, d1, d2, d3), -Det(a1, a2, a3, c1, c2, c3, d1, d2, d3),
                      Det(a1, a2, a3, b1, b2, b3, d1, d2, d3), -Det(a1, a2, a3, b1, b2, b3, c1, c2, c3),
                     -Det(b0, b2, b3, c0, c2, c3, d0, d2, d3),  Det(a0, a2, a3, c0, c2, c3, d0, d2, d3),
                     -Det(a0, a2, a3, b0, b2, b3, d0, d2, d3),  Det(a0, a2, a3, b0, b2, b3, c0, c2, c3),
                      Det(b0, b1, b3, c0, c1, c3, d0, d1, d3), -Det(a0, a1, a3, c0, c1, c3, d0, d1, d3),
                      Det(a0, a1, a3, b0, b1, b3, d0, d1, d3), -Det(a0, a1, a3, b0, b1, b3, c0, c1, c3),
                     -Det(b0, b1, b2, c0, c1, c2, d0, d1, d2),  Det(a0, a1, a2, c0, c1, c2, d0, d1, d2),
                     -Det(a0, a1, a2, b0, b1, b2, d0, d1, d2),  Det(a0, a1, a2, b0, b1, b2, c0, c1, c2));
}
}
namespace NRadEngine {

C44Matrix C44Matrix::Inverse(float det) const {
    const float invdet = 1.0f / det;
    return Adjoint() * invdet;
}
}
namespace NRadEngine {

C44Matrix C44Matrix::Inverse() const { return Inverse(Determinant()); }
}

namespace NRadEngine {
void C44Matrix::Translate(float x, float y, float z) {
    d0 += x * a0 + y * b0 + z * c0;
    d1 += x * a1 + y * b1 + z * c1;
    d2 += x * a2 + y * b2 + z * c2;
}
}

namespace NRadEngine {
void C44Matrix::Scale(float x, float y, float z) {
    a0 *= x; a1 *= x; a2 *= x;
    b0 *= y; b1 *= y; b2 *= y;
    c0 *= z; c1 *= z; c2 *= z;
}
}

namespace NRadEngine {
void C44Matrix::Ortho(float left, float right, float bottom, float top, float n, float f) {
    const float width_rcp = 1.0f / (left - right);
    const float height_rcp = 1.0f / (top - bottom);
    const float depth_rcp = 1.0f / (f - n);
    a0 = 2.0f * width_rcp; b0 = 0.0f; c0 = 0.0f; d0 = -(left + right) * width_rcp;
    a1 = 0.0f; b1 = 2.0f * height_rcp; c1 = 0.0f; d1 = -(top + bottom) * height_rcp;
    a2 = 0.0f; b2 = 0.0f; c2 = depth_rcp; d2 = -n * depth_rcp;
    a3 = 0.0f; b3 = 0.0f; c3 = 0.0f; d3 = 1.0f;
}
}

namespace NRadEngine {
void C44Matrix::Ortho2D(float width, float height, float n, float f) {
    const float width_rcp = 1.0f / width;
    const float height_rcp = 1.0f / height;
    const float depth_rcp = 1.0f / (f - n);
    a0 = 2.0f * width_rcp; b0 = 0.0f; c0 = 0.0f; d0 = -1.0f;
    a1 = 0.0f; b1 = 2.0f * height_rcp; c1 = 0.0f; d1 = -1.0f;
    a2 = 0.0f; b2 = 0.0f; c2 = -2.0f * depth_rcp; d2 = -(f + n) * depth_rcp;
    a3 = 0.0f; b3 = 0.0f; c3 = 0.0f; d3 = 1.0f;
}
}
namespace NRadEngine {

void C44Matrix::Perspective(float left, float right, float bottom, float top, float n, float f) {
    const float width_rcp = 1.0f / (left - right);
    const float height_rcp = 1.0f / (top - bottom);
    const float depth_rcp = 1.0f / (f - n);
    a0 = 2.0f * n * width_rcp; b0 = 0.0f; c0 = (left + right) * width_rcp; d0 = 0.0f;
    a1 = 0.0f; b1 = 2.0f * n * height_rcp; c1 = (top + bottom) * height_rcp; d1 = 0.0f;
    a2 = 0.0f; b2 = 0.0f; c2 = f * depth_rcp; d2 = -(n * f * depth_rcp);
    a3 = 0.0f; b3 = 0.0f; c3 = 1.0f; d3 = 0.0f;
}
}
namespace NRadEngine {

void C44Matrix::Perspective(float fovy, float aspect, float near, float farvar) {
    const float tanfov = CMath::Tan(fovy * 0.5f) * near;
    const float right = tanfov * aspect;
    Perspective(-right, right, -tanfov, tanfov, near, farvar);
}
}

namespace NRadEngine {
C44Matrix C44Matrix::InverseRotationTranslation(const C33Matrix &r, const C3Vector &t) {
    C44Matrix m(r.Transpose());
    m.d0 = -C3Vector::Dot(r.Row0(), t);
    m.d1 = -C3Vector::Dot(r.Row1(), t);
    m.d2 = -C3Vector::Dot(r.Row2(), t);
    return m;
}
}

namespace NRadEngine {
C44Matrix C44Matrix::InverseScaleTranslation(const C44Matrix &m) {
    C44Matrix res;
    res.a0 = 1.0f / m.a0;
    res.b1 = 1.0f / m.b1;
    res.c2 = 1.0f / m.c2;
    res.d0 = -(res.a0 * m.d0);
    res.d1 = -(res.b1 * m.d1);
    res.d2 = -(res.c2 * m.d2);
    return res;
}
}

namespace NRadEngine {

#define ROWCOL_(R, C, RA, CA) \
    static float Row##R##Col##C##_(const C44Matrix &l, const C44Matrix &r) { \
        return l.RA##0 * r.a##CA + l.RA##1 * r.b##CA + l.RA##2 * r.c##CA + l.RA##3 * r.d##CA; }
ROWCOL_(0, 0, a, 0) ROWCOL_(0, 1, a, 1) ROWCOL_(0, 2, a, 2) ROWCOL_(0, 3, a, 3)
ROWCOL_(1, 0, b, 0) ROWCOL_(1, 1, b, 1) ROWCOL_(1, 2, b, 2) ROWCOL_(1, 3, b, 3)
ROWCOL_(2, 0, c, 0) ROWCOL_(2, 1, c, 1) ROWCOL_(2, 2, c, 2) ROWCOL_(2, 3, c, 3)
ROWCOL_(3, 0, d, 0) ROWCOL_(3, 1, d, 1) ROWCOL_(3, 2, d, 2) ROWCOL_(3, 3, d, 3)

C44Matrix operator*(const C44Matrix &l, const C44Matrix &r) {
    return C44Matrix(Row0Col0_(l, r), Row0Col1_(l, r), Row0Col2_(l, r), Row0Col3_(l, r),
                     Row1Col0_(l, r), Row1Col1_(l, r), Row1Col2_(l, r), Row1Col3_(l, r),
                     Row2Col0_(l, r), Row2Col1_(l, r), Row2Col2_(l, r), Row2Col3_(l, r),
                     Row3Col0_(l, r), Row3Col1_(l, r), Row3Col2_(l, r), Row3Col3_(l, r));
}

#if RAD_QUATERNION_ORIENTATION
static float EigenPythag_(float a, float b) {
    const float absa = CMath::Abs(a), absb = CMath::Abs(b);
    const float mn = CMath::Min(absa, absb), mx = CMath::Max(absa, absb);
    const float t = mn / mx;
    return mx == 0.0f ? 0.0f : mx * CMath::Sqrt(1.0f + t * t);
}

C44Matrix::SEigenSolution C44Matrix::EigenSolve(float m00, float m01, float m11, float m02, float m12, float m22, float m03, float m13,
                                                float m23, float m33) {
    float a11 = m00, a12 = m01, a13 = m02, a14 = m03;
    float a21 = m01, a22 = m11, a23 = m12, a24 = m13;
    float a31 = m02, a32 = m12, a33 = m22, a34 = m23;
    float a41 = m03, a42 = m13, a43 = m23, a44 = m33;
    float d1, d2, d3, d4, e1, e2, e3, e4;
    float f, g, h, hh, scale, r, s, c, p, b;
    scale = CMath::Abs(a41) + CMath::Abs(a42) + CMath::Abs(a43);
    if (scale == 0.0f) {
        e4 = a43;
        d4 = 0.0f;
    } else {
        h = 0.0f;
        a41 /= scale;
        h += a41 * a41;
        a42 /= scale;
        h += a42 * a42;
        a43 /= scale;
        h += a43 * a43;
        f = a43;
        g = f >= 0.0f ? -CMath::Sqrt(h) : CMath::Sqrt(h);
        e4 = scale * g;
        h -= f * g;
        a43 = f - g;
        f = 0.0f;
        a14 = a41 / h;
        g = a11 * a41 + a21 * a42 + a31 * a43;
        e1 = g / h;
        f += e1 * a41;
        a24 = a42 / h;
        g = a21 * a41 + a22 * a42 + a32 * a43;
        e2 = g / h;
        f += e2 * a42;
        a34 = a43 / h;
        g = a31 * a41 + a32 * a42 + a33 * a43;
        e3 = g / h;
        f += e3 * a43;
        hh = f / (h + h);
        f = a41;
        e1 = g = e1 - hh * f;
        a11 -= f * e1 + g * a41;
        f = a42;
        e2 = g = e2 - hh * f;
        a21 -= f * e1 + g * a41;
        a22 -= f * e2 + g * a42;
        f = a43;
        e3 = g = e3 - hh * f;
        a31 -= f * e1 + g * a41;
        a32 -= f * e2 + g * a42;
        a33 -= f * e3 + g * a43;
        d4 = h;
    }
    scale = CMath::Abs(a31) + CMath::Abs(a32);
    if (scale == 0.0f) {
        e3 = a32;
        d3 = 0.0f;
    } else {
        h = 0.0f;
        a31 /= scale;
        h += a31 * a31;
        a32 /= scale;
        h += a32 * a32;
        f = a32;
        g = f >= 0.0f ? -CMath::Sqrt(h) : CMath::Sqrt(h);
        e3 = scale * g;
        h -= f * g;
        a32 = f - g;
        f = 0.0f;
        a13 = a31 / h;
        g = a11 * a31 + a21 * a32;
        e1 = g / h;
        f += e1 * a31;
        a23 = a32 / h;
        g = a21 * a31 + a22 * a32;
        e2 = g / h;
        f += e2 * a32;
        hh = f / (h + h);
        f = a31;
        e1 = g = e1 - hh * f;
        a11 -= f * e1 + g * a31;
        f = a32;
        e2 = g = e2 - hh * f;
        a21 -= f * e1 + g * a31;
        a22 -= f * e2 + g * a32;
        d3 = h;
    }
    e2 = a21;
    d2 = 0.0f;
    d1 = 0.0f;
    e1 = 0.0f;
    d1 = a11;
    a11 = 1.0f;
    if (d2 != 0.0f) {
        g = a21 * a11;
        a11 -= g * a12;
    }
    d2 = a22;
    a22 = 1.0f;
    a12 = a21 = 0.0f;
    if (d3 != 0.0f) {
        g = a31 * a11 + a32 * a21;
        a11 -= g * a13;
        a21 -= g * a23;
        g = a31 * a12 + a32 * a22;
        a12 -= g * a13;
        a22 -= g * a23;
    }
    d3 = a33;
    a33 = 1.0f;
    a13 = a31 = 0.0f;
    a23 = a32 = 0.0f;
    if (d4 != 0.0f) {
        g = a41 * a11 + a42 * a21 + a43 * a31;
        a11 -= g * a14;
        a21 -= g * a24;
        a31 -= g * a34;
        g = a41 * a12 + a42 * a22 + a43 * a32;
        a12 -= g * a14;
        a22 -= g * a24;
        a32 -= g * a34;
        g = a41 * a13 + a42 * a23 + a43 * a33;
        a13 -= g * a14;
        a23 -= g * a24;
        a33 -= g * a34;
    }
    d4 = a44;
    a44 = 1.0f;
    a14 = a41 = 0.0f;
    a24 = a42 = 0.0f;
    a34 = a43 = 0.0f;
    e1 = e2;
    e2 = e3;
    e3 = e4;
    e4 = 0.0f;
    for (unsigned __int64 iter = 0; iter <= 30; ++iter) {
        unsigned __int64 m = 4;
        if (CMath::Abs(e1) + (CMath::Abs(d1) + CMath::Abs(d2)) == CMath::Abs(d1) + CMath::Abs(d2)) m = 1;
        else if (CMath::Abs(e2) + (CMath::Abs(d2) + CMath::Abs(d3)) == CMath::Abs(d2) + CMath::Abs(d3)) m = 2;
        else if (CMath::Abs(e3) + (CMath::Abs(d3) + CMath::Abs(d4)) == CMath::Abs(d3) + CMath::Abs(d4)) m = 3;
        if (m == 1) break;
        float *const em = m == 2 ? &e2 : m == 3 ? &e3 : &e4;
        g = (d2 - d1) / (2.0f * e1);
        r = EigenPythag_(g, 1.0f);
        g = (m == 2 ? d2 : m == 3 ? d3 : d4) - d1 + e1 / (g * r >= 0.0f ? g + r : g - r);
        s = c = 1.0f;
        p = 0.0f;
        if (m > 3) {
            f = s * e3;
            b = c * e3;
            e4 = r = EigenPythag_(f, g);
            if (r == 0.0f) {
                d4 -= p;
                goto underflow1;
            }
            s = f / r;
            c = g / r;
            g = d4 - p;
            r = (d3 - g) * s + 2.0f * c * b;
            d4 = g + (p = s * r);
            g = c * r - b;
            f = a14;
            a14 = s * a13 + c * f;
            a13 = c * a13 - s * f;
            f = a24;
            a24 = s * a23 + c * f;
            a23 = c * a23 - s * f;
            f = a34;
            a34 = s * a33 + c * f;
            a33 = c * a33 - s * f;
            f = a44;
            a44 = s * a43 + c * f;
            a43 = c * a43 - s * f;
        }
        if (m > 2) {
            f = s * e2;
            b = c * e2;
            e3 = r = EigenPythag_(f, g);
            if (r == 0.0f) {
                d3 -= p;
                goto underflow1;
            }
            s = f / r;
            c = g / r;
            g = d3 - p;
            r = (d2 - g) * s + 2.0f * c * b;
            d3 = g + (p = s * r);
            g = c * r - b;
            f = a13;
            a13 = s * a12 + c * f;
            a12 = c * a12 - s * f;
            f = a23;
            a23 = s * a22 + c * f;
            a22 = c * a22 - s * f;
            f = a33;
            a33 = s * a32 + c * f;
            a32 = c * a32 - s * f;
            f = a43;
            a43 = s * a42 + c * f;
            a42 = c * a42 - s * f;
        }
        f = s * e1;
        b = c * e1;
        e2 = r = EigenPythag_(f, g);
        if (r == 0.0f) {
            d2 -= p;
            goto underflow1;
        }
        s = f / r;
        c = g / r;
        g = d2 - p;
        r = (d1 - g) * s + 2.0f * c * b;
        d2 = g + (p = s * r);
        g = c * r - b;
        f = a12;
        a12 = s * a11 + c * f;
        a11 = c * a11 - s * f;
        f = a22;
        a22 = s * a21 + c * f;
        a21 = c * a21 - s * f;
        f = a32;
        a32 = s * a31 + c * f;
        a31 = c * a31 - s * f;
        f = a42;
        a42 = s * a41 + c * f;
        a41 = c * a41 - s * f;
        d1 -= p;
        e1 = g;
    underflow1:
        *em = 0.0f;
    }
    for (unsigned __int64 iter = 0; iter <= 30; ++iter) {
        unsigned __int64 m = 4;
        if (CMath::Abs(e2) + (CMath::Abs(d2) + CMath::Abs(d3)) == CMath::Abs(d2) + CMath::Abs(d3)) m = 2;
        else if (CMath::Abs(e3) + (CMath::Abs(d3) + CMath::Abs(d4)) == CMath::Abs(d3) + CMath::Abs(d4)) m = 3;
        if (m == 2) break;
        float *const em = m == 3 ? &e3 : &e4;
        g = (d3 - d2) / (2.0f * e2);
        r = EigenPythag_(g, 1.0f);
        g = (m == 3 ? d3 : d4) - d2 + e2 / (g * r >= 0.0f ? g + r : g - r);
        s = c = 1.0f;
        p = 0.0f;
        if (m > 3) {
            f = s * e3;
            b = c * e3;
            e4 = r = EigenPythag_(f, g);
            if (r == 0.0f) {
                d4 -= p;
                goto underflow2;
            }
            s = f / r;
            c = g / r;
            g = d4 - p;
            r = (d3 - g) * s + 2.0f * c * b;
            d4 = g + (p = s * r);
            g = c * r - b;
            f = a14;
            a14 = s * a13 + c * f;
            a13 = c * a13 - s * f;
            f = a24;
            a24 = s * a23 + c * f;
            a23 = c * a23 - s * f;
            f = a34;
            a34 = s * a33 + c * f;
            a33 = c * a33 - s * f;
            f = a44;
            a44 = s * a43 + c * f;
            a43 = c * a43 - s * f;
        }
        f = s * e2;
        b = c * e2;
        e3 = r = EigenPythag_(f, g);
        if (r == 0.0f) {
            d3 -= p;
            goto underflow2;
        }
        s = f / r;
        c = g / r;
        g = d3 - p;
        r = (d2 - g) * s + 2.0f * c * b;
        d3 = g + (p = s * r);
        g = c * r - b;
        f = a13;
        a13 = s * a12 + c * f;
        a12 = c * a12 - s * f;
        f = a23;
        a23 = s * a22 + c * f;
        a22 = c * a22 - s * f;
        f = a33;
        a33 = s * a32 + c * f;
        a32 = c * a32 - s * f;
        f = a43;
        a43 = s * a42 + c * f;
        a42 = c * a42 - s * f;
        d2 -= p;
        e2 = g;
    underflow2:
        *em = 0.0f;
    }
    for (unsigned __int64 iter = 0; iter <= 30; ++iter) {
        unsigned __int64 m = 4;
        if (CMath::Abs(e3) + (CMath::Abs(d3) + CMath::Abs(d4)) == CMath::Abs(d3) + CMath::Abs(d4)) m = 3;
        if (m == 3) break;
        float *const em = &e4;
        g = (d4 - d3) / (2.0f * e3);
        r = EigenPythag_(g, 1.0f);
        g = (d4) - d3 + e3 / (g * r >= 0.0f ? g + r : g - r);
        s = c = 1.0f;
        p = 0.0f;
        f = s * e3;
        b = c * e3;
        e4 = r = EigenPythag_(f, g);
        if (r == 0.0f) {
            d4 -= p;
            goto underflow3;
        }
        s = f / r;
        c = g / r;
        g = d4 - p;
        r = (d3 - g) * s + 2.0f * c * b;
        d4 = g + (p = s * r);
        g = c * r - b;
        f = a14;
        a14 = s * a13 + c * f;
        a13 = c * a13 - s * f;
        f = a24;
        a24 = s * a23 + c * f;
        a23 = c * a23 - s * f;
        f = a34;
        a34 = s * a33 + c * f;
        a33 = c * a33 - s * f;
        f = a44;
        a44 = s * a43 + c * f;
        a43 = c * a43 - s * f;
        d3 -= p;
        e3 = g;
    underflow3:
        *em = 0.0f;
    }
    const SEigenSolution sol = {C4Vector(a11, a21, a31, a41), C4Vector(a12, a22, a32, a42),
                                C4Vector(a13, a23, a33, a43), C4Vector(a14, a24, a34, a44),
                                d1, d2, d3, d4};
    return sol;
}
#endif

}
