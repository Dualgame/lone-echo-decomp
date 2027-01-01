#pragma once
#include "engine/libs/numerics/ctransf.h"

namespace NRadEngine {
inline void BlendTransformsLerpTMag(CTransfQ &, const CTransfQ &, float, float, float, float);

inline void BlendTransformsLerpTMag(CTransfQ & lhs, const CTransfQ & rhs, float blend) {
    BlendTransformsLerpTMag(lhs, rhs, blend, 1.0f, 1.0f, 1.0f);
}
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
void BlendTransforms(const CTransfQ &, CTransfQ &, const CTransfQ &, const CTransfQ &, float, unsigned int, unsigned int, unsigned int);
void BlendTransforms(const CTransfQS &, CTransfQS &, const CTransfQS &, const CTransfQS &, float);
}

namespace NRadEngine {
inline void BlendTransforms(CTransfQ &lhs, const CTransfQ &rhs, float blend, unsigned int t, unsigned int r, unsigned int s) {
    if (t)
        lhs.T() = C3Vector::Lerp(blend, lhs.T(), rhs.T());
    if (r)
        lhs.R() = CQuaternion::Slerp(blend, lhs.R(), rhs.R());
    if (s)
        lhs.S() = CMath::Lerp(blend, lhs.S(), rhs.S());
}
}

namespace NRadEngine {
inline void BlendTransforms(CTransfQ *__restrict lhs, const CTransfQ *__restrict rhs, float blend, unsigned int t, unsigned int r, unsigned int s) {
    RAD_ASSERT(lhs != rhs);
    if (t)
        lhs->T() = C3Vector::Lerp(blend, lhs->T(), rhs->T());
    if (r)
        lhs->R() = CQuaternion::Slerp(blend, lhs->R(), rhs->R());
    if (s)
        lhs->S() = CMath::Lerp(blend, lhs->S(), rhs->S());
}
}

namespace NRadEngine {
inline void BlendTransforms(CTransfQS *__restrict lhs, const CTransfQS *__restrict rhs, float blend) {
    RAD_ASSERT(lhs != rhs);
    lhs->T() = C3Vector::Lerp(blend, lhs->T(), rhs->T());
    lhs->R() = CQuaternion::Slerp(blend, lhs->R(), rhs->R());
    lhs->S() = CMath::Lerp(blend, lhs->S(), rhs->S());
}
}

namespace NRadEngine {
inline void BlendTransforms(CTransfQ &lhs, const CTransfQ &rhs, float blend, float t, float r, float s) {
    lhs.T() = C3Vector::Lerp(blend * t, lhs.T(), rhs.T());
    lhs.R() = CQuaternion::Slerp(blend * r, lhs.R(), rhs.R());
    lhs.S() = CMath::Lerp(blend * s, lhs.S(), rhs.S());
}
}

namespace NRadEngine {
inline void BlendTransforms(CTransfQ &lhs, const CTransfQ &rhs, float blend) { BlendTransforms(lhs, rhs, blend, 1.0f, 1.0f, 1.0f); }
}

namespace NRadEngine {
inline void AddTransforms(CTransfQ &lhs, const CTransfQ &rhs, float blend, unsigned int t, unsigned int r, unsigned int s) {
    CTransfQ addition(C3Vector(0.0f), CQuaternion(), 1.0f);
    BlendTransforms(addition, rhs, blend, t, r, s);
    lhs.Prepend(addition);
}
}

namespace NRadEngine {
inline void AddTransforms(CTransfQ &lhs, const CTransfQ &rhs, float blend, float t, float r, float s) {
    CTransfQ addition(C3Vector(0.0f), CQuaternion(), 1.0f);
    BlendTransforms(addition, rhs, blend, t, r, s);
    lhs.Prepend(addition);
}
inline void AddTransforms(CTransfQ &lhs, const CTransfQ &rhs, float blend) { AddTransforms(lhs, rhs, blend, 1.0f, 1.0f, 1.0f); }
}

namespace NRadEngine {
inline void BlendTransformsLerpTMag(CTransfQ &lhs, const CTransfQ &rhs, float blend, float t, float r, float s) {
    const float mag = CMath::Lerp(blend, lhs.T().Mag(), rhs.T().Mag());
    BlendTransforms(lhs, rhs, blend, t, r, s);
    if (mag > 1.1920929e-07f)
        lhs.T().SetMag(mag);
}
}
