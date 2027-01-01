#include "numerics/c34matrix.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "numerics/c44matrix.h"
namespace NRadEngine {

C34Matrix::C34Matrix(const CTransfQS &transf) { transf.ToMatrix(*this); }
}
namespace NRadEngine {

C34Matrix::C34Matrix(const CTransfQ &transf) { transf.ToMatrix(*this); }
}

namespace NRadEngine {
void C34Matrix::From(const C44Matrix &m) {
    a0 = m.a0; a1 = m.a1; a2 = m.a2;
    b0 = m.b0; b1 = m.b1; b2 = m.b2;
    c0 = m.c0; c1 = m.c1; c2 = m.c2;
    d0 = m.d0; d1 = m.d1; d2 = m.d2;
}
}

namespace NRadEngine {
C3Vector & operator*=(C3Vector &v, const C34Matrix &r) {
    v.Set(v.x * r.a0 + v.y * r.b0 + v.z * r.c0 + r.d0,
          v.x * r.a1 + v.y * r.b1 + v.z * r.c1 + r.d1,
          v.x * r.a2 + v.y * r.b2 + v.z * r.c2 + r.d2);
    return v;
}
}

namespace NRadEngine {
float C34Matrix::Determinant() const { return Det(a0, a1, a2, b0, b1, b2, c0, c1, c2); }
}

namespace NRadEngine {
C34Matrix C34Matrix::Adjoint() const {
    return C34Matrix( Det(b1, b2, 0.0f, c1, c2, 0.0f, d1, d2, 1.0f), -Det(a1, a2, 0.0f, c1, c2, 0.0f, d1, d2, 1.0f),
                      Det(a1, a2, 0.0f, b1, b2, 0.0f, d1, d2, 1.0f),
                     -Det(b0, b2, 0.0f, c0, c2, 0.0f, d0, d2, 1.0f),  Det(a0, a2, 0.0f, c0, c2, 0.0f, d0, d2, 1.0f),
                     -Det(a0, a2, 0.0f, b0, b2, 0.0f, d0, d2, 1.0f),
                      Det(b0, b1, 0.0f, c0, c1, 0.0f, d0, d1, 1.0f), -Det(a0, a1, 0.0f, c0, c1, 0.0f, d0, d1, 1.0f),
                      Det(a0, a1, 0.0f, b0, b1, 0.0f, d0, d1, 1.0f),
                     -Det(b0, b1, b2, c0, c1, c2, d0, d1, d2),  Det(a0, a1, a2, c0, c1, c2, d0, d1, d2),
                     -Det(a0, a1, a2, b0, b1, b2, d0, d1, d2));
}
}

namespace NRadEngine {

unsigned int operator==(const C34Matrix &l, const C34Matrix &r) {
    if (l.a0 != r.a0 || l.a1 != r.a1 || l.a2 != r.a2 ||
        l.b0 != r.b0 || l.b1 != r.b1 || l.b2 != r.b2 ||
        l.c0 != r.c0 || l.c1 != r.c1 || l.c2 != r.c2 ||
        l.d0 != r.d0 || l.d1 != r.d1 || l.d2 != r.d2)
        return 0;
    return 1;
}

#define ROWCOL_(R, C, RA, CA) \
    static float Row##R##Col##C##_(const C34Matrix &l, const C34Matrix &r) { \
        return l.RA##0 * r.a##CA + l.RA##1 * r.b##CA + l.RA##2 * r.c##CA; }
#define ROW3COL_(C, CA) \
    static float Row3Col##C##_(const C34Matrix &l, const C34Matrix &r) { \
        return l.d0 * r.a##CA + l.d1 * r.b##CA + l.d2 * r.c##CA + r.d##CA; }
ROWCOL_(0, 0, a, 0) ROWCOL_(1, 0, b, 0) ROWCOL_(2, 0, c, 0) ROW3COL_(0, 0)
ROWCOL_(0, 1, a, 1) ROWCOL_(1, 1, b, 1) ROWCOL_(2, 1, c, 1) ROW3COL_(1, 1)
ROWCOL_(0, 2, a, 2) ROWCOL_(1, 2, b, 2) ROWCOL_(2, 2, c, 2) ROW3COL_(2, 2)

C34Matrix operator*(const C34Matrix &l, const C34Matrix &r) {
    return C34Matrix(Row0Col0_(l, r), Row0Col1_(l, r), Row0Col2_(l, r),
                     Row1Col0_(l, r), Row1Col1_(l, r), Row1Col2_(l, r),
                     Row2Col0_(l, r), Row2Col1_(l, r), Row2Col2_(l, r),
                     Row3Col0_(l, r), Row3Col1_(l, r), Row3Col2_(l, r));
}

C34Matrix C34Matrix::Inverse(float det) const {
    const float invdet = 1.0f / det;
    return Adjoint() * invdet;
}

C34Matrix C34Matrix::Inverse() const { return Inverse(Determinant()); }

}

namespace NRadEngine {
void C34Matrix::Rotate(const CQuaternion &rotation) {
    C33Matrix m = rotation;
    *this = C34Matrix(m) * *this;
}
}
