#include "numerics/c44matrix.h"
#include "numerics/c34matrix.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"

namespace NRadEngine {

const CTransfQ CTransfQ::identity(C3Vector::zero, CQuaternion(1.0f, C3Vector::zero), 1.0f);

void CTransfQS::Prepend(const CTransfQS &lhs) {
    C3Vector dt = lhs.t;
    dt *= s;
    dt = dt * r;
    t += dt;
    r *= lhs.r;
    s *= lhs.s;
}

void CTransfQS::Append(const CTransfQS &rhs) {
    t = t * rhs.r * rhs.s + rhs.t;
    r = rhs.r * r;
    s *= rhs.s;
}

void CTransfQS::Append(const CTransfQ &rhs) {
    t = t * rhs.r * rhs.S() + rhs.t;
    r = rhs.r * r;
    s *= rhs.S();
}

}
namespace NRadEngine {
void CTransfQS::Invert() {
    s = C3Vector(1.0f) / s;
    r = r.Conjugate();
    t = -t;
    t = t * r;
    t *= s;
}
}
namespace NRadEngine {

CTransfQS CTransfQS::Inverse() const {
    CTransfQS inv(*this);
    inv.Invert();
    return inv;
}

void CTransfQS::ToMatrix(C34Matrix &mat) const {
    ToRotation_(r, mat.As33Matrix_());
    mat.Row3() = t;
    mat.Scale(s);
}

void CTransfQS::ToMatrixInverse(C34Matrix &mat) const {
    ToRotationInv_(r, mat.As33Matrix_());
    mat.Scale(C3Vector(1.0f) / s);
    mat.Row3() = -t * mat.As33Matrix();
}

void CTransfQS::ToMatrix(C44Matrix &mat) const {
    mat.d3 = 1.0f; mat.c3 = 0.0f; mat.b3 = 0.0f; mat.a3 = 0.0f;
    ToRotation_(r, mat);
    mat.Row3AsVec3() = t;
    mat.Scale(s);
}

const CTransfQS CTransfQS::identity(C3Vector::zero, CQuaternion(1.0f, C3Vector::zero), C3Vector::one);

}

#include "numerics/c33matrix.h"
#include "numerics/c44matrix.h"
namespace NRadEngine {
void CTransfQS::ToMatrixInverse(C44Matrix &mat) const {
    mat.c3 = 0.0f; mat.b3 = 0.0f; mat.a3 = 0.0f; mat.d3 = 1.0f;
    ToRotationInv_(r, mat);
    mat.Scale(C3Vector(1.0f) / s);
    mat.Row3AsVec3() = -t * (C33Matrix)mat;
}
}
namespace NRadEngine {

void CTransfQS::ToMatrixInverse(C33Matrix &mat) const {
    ToRotationInv_(r, mat);
    mat.Scale(C3Vector(1.0f) / s);
}
}
