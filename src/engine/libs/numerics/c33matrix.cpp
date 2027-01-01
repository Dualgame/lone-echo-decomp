#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"

namespace NRadEngine {

C33Matrix operator*(const C33Matrix &l, const C33Matrix &r) {
    return C33Matrix(l.a0 * r.a0 + l.a1 * r.b0 + l.a2 * r.c0,
                     l.a0 * r.a1 + l.a1 * r.b1 + l.a2 * r.c1,
                     l.a0 * r.a2 + l.a1 * r.b2 + l.a2 * r.c2,
                     l.b0 * r.a0 + l.b1 * r.b0 + l.b2 * r.c0,
                     l.b0 * r.a1 + l.b1 * r.b1 + l.b2 * r.c1,
                     l.b0 * r.a2 + l.b1 * r.b2 + l.b2 * r.c2,
                     l.c0 * r.a0 + l.c1 * r.b0 + l.c2 * r.c0,
                     l.c0 * r.a1 + l.c1 * r.b1 + l.c2 * r.c1,
                     l.c0 * r.a2 + l.c1 * r.b2 + l.c2 * r.c2);
}
float C33Matrix::Determinant() const {
    return a0 * b1 * c2 + a1 * b2 * c0 + a2 * b0 * c1 - a2 * b1 * c0 - a1 * b0 * c2 - a0 * b2 * c1;
}
C33Matrix C33Matrix::Adjoint() const {
    return C33Matrix( Det(b1, b2, c1, c2), -Det(a1, a2, c1, c2),  Det(a1, a2, b1, b2),
                     -Det(b0, b2, c0, c2),  Det(a0, a2, c0, c2), -Det(a0, a2, b0, b2),
                      Det(b0, b1, c0, c1), -Det(a0, a1, c0, c1),  Det(a0, a1, b0, b1));
}

C33Matrix C33Matrix::Inverse(float det) const {
    const float invdet = 1.0f / det;
    return Adjoint() * invdet;
}

C33Matrix C33Matrix::Inverse() const { return Inverse(Determinant()); }

C33lMatrix operator*(const C33lMatrix &l, const C33lMatrix &r) {
    return C33lMatrix(l.a0 * r.a0 + l.a1 * r.b0 + l.a2 * r.c0,
                      l.a0 * r.a1 + l.a1 * r.b1 + l.a2 * r.c1,
                      l.a0 * r.a2 + l.a1 * r.b2 + l.a2 * r.c2,
                      l.b0 * r.a0 + l.b1 * r.b0 + l.b2 * r.c0,
                      l.b0 * r.a1 + l.b1 * r.b1 + l.b2 * r.c1,
                      l.b0 * r.a2 + l.b1 * r.b2 + l.b2 * r.c2,
                      l.c0 * r.a0 + l.c1 * r.b0 + l.c2 * r.c0,
                      l.c0 * r.a1 + l.c1 * r.b1 + l.c2 * r.c1,
                      l.c0 * r.a2 + l.c1 * r.b2 + l.c2 * r.c2);
}

C3Vector & operator*=(C3Vector &v, const C33Matrix &r) {
    v.Set(v.x * r.a0 + v.y * r.b0 + v.z * r.c0,
          v.x * r.a1 + v.y * r.b1 + v.z * r.c1,
          v.x * r.a2 + v.y * r.b2 + v.z * r.c2);
    return v;
}

}

namespace NRadEngine {
double C33lMatrix::Determinant() const {
    return a0 * b1 * c2 + a1 * b2 * c0 + a2 * b0 * c1 - a2 * b1 * c0 - a1 * b0 * c2 - a0 * b2 * c1;
}
}

namespace NRadEngine {
C33lMatrix C33lMatrix::Adjoint() const {
    return C33lMatrix( Det(b1, b2, c1, c2), -Det(a1, a2, c1, c2),  Det(a1, a2, b1, b2),
                      -Det(b0, b2, c0, c2),  Det(a0, a2, c0, c2), -Det(a0, a2, b0, b2),
                       Det(b0, b1, c0, c1), -Det(a0, a1, c0, c1),  Det(a0, a1, b0, b1));
}
}

namespace NRadEngine {
C33lMatrix C33lMatrix::Inverse(double det) const {
    const double invdet = 1.0 / det;
    return Adjoint() * invdet;
}
}
