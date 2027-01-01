#include "numerics/ctransf.h"
#include "numerics/cmath.h"
namespace NRadEngine {
void BlendTransforms(const CTransfQ &q0, CTransfQ &q1, const CTransfQ &q2, const CTransfQ &q3, float blend, float tblend, float rblend, float sblend)
{
    q1.T() = C3Vector::Lerp(blend * tblend, q1.T(), q2.T());

    CQuaternion a, b;
    CQuaternion r0, r1, r2, r3;
    r0 = q0.R();
    r1 = q1.R();
    r2 = q2.R();
    r3 = q3.R();
    if (C4Vector::Dot(r0, r1) < 0.0f)
        r1 = CQuaternion(-r1);
    if (C4Vector::Dot(r1, r2) < 0.0f)
        r2 = CQuaternion(-r2);
    if (C4Vector::Dot(r2, r3) < 0.0f)
        r3 = CQuaternion(-r3);
    CQuaternion::SquadInterm(r0, r1, r2, a);
    CQuaternion::SquadInterm(r1, r2, r3, b);
    q1.R() = CQuaternion::Squad(blend * rblend, r1, a, b, r2);

    q1.S() = CMath::Lerp(blend * sblend, q1.S(), q2.S());
}
}

namespace NRadEngine {
void BlendTransforms(const CTransfQ &q0, CTransfQ &q1, const CTransfQ &q2, const CTransfQ &q3, float blend, unsigned int t, unsigned int r, unsigned int s)
{
    if (t)
        q1.T() = C3Vector::Lerp(blend, q1.T(), q2.T());

    if (r) {
        CQuaternion a(true), b(true);
        CQuaternion r0 = q0.R();
        CQuaternion r1 = q1.R();
        CQuaternion r2 = q2.R();
        CQuaternion r3 = q3.R();
        if (C4Vector::Dot(r0, r1) < 0.0f)
            r1 = CQuaternion(-r1);
        if (C4Vector::Dot(r1, r2) < 0.0f)
            r2 = CQuaternion(-r2);
        if (C4Vector::Dot(r2, r3) < 0.0f)
            r3 = CQuaternion(-r3);
        CQuaternion::SquadInterm(r0, r1, r2, a);
        CQuaternion::SquadInterm(r1, r2, r3, b);
        q1.R() = CQuaternion::Squad(blend, r1, a, b, r2);
    }

    if (s)
        q1.S() = CMath::Lerp(blend, q1.S(), q2.S());
}
}

namespace NRadEngine {
void BlendTransforms(const CTransfQS &q0, CTransfQS &q1, const CTransfQS &q2, const CTransfQS &q3, float blend)
{
    q1.T() = C3Vector::Lerp(blend, q1.T(), q2.T());

    CQuaternion a, b;
    CQuaternion r0, r1, r2, r3;
    r0 = q0.R();
    r1 = q1.R();
    r2 = q2.R();
    r3 = q3.R();
    if (C4Vector::Dot(r0, r1) < 0.0f)
        r1 = CQuaternion(-r1);
    if (C4Vector::Dot(r1, r2) < 0.0f)
        r2 = CQuaternion(-r2);
    if (C4Vector::Dot(r2, r3) < 0.0f)
        r3 = CQuaternion(-r3);
    CQuaternion::SquadInterm(r0, r1, r2, a);
    CQuaternion::SquadInterm(r1, r2, r3, b);
    q1.R() = CQuaternion::Squad(blend, r1, a, b, r2);

    q1.S() = CMath::Lerp(blend, q1.S(), q2.S());
}
}
