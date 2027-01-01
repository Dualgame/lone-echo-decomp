#pragma once

#include "engine/libs/simd/creal4x4.h"
#include "engine/libs/simd/creal4impl.h"
#include "engine/libs/simd/constants.h"
#include "engine/libs/numerics/c44matrix.h"
namespace NRadEngine {
__forceinline CReal4x4::CReal4x4() : row0(1.0f, 0.0f, 0.0f, 0.0f), row1(0.0f, 1.0f, 0.0f, 0.0f), row2(0.0f, 0.0f, 1.0f, 0.0f), row3(0.0f, 0.0f, 0.0f, 1.0f) {}
__forceinline CReal4x4::CReal4x4(ENoInit) : row0(eNoInit), row1(eNoInit), row2(eNoInit), row3(eNoInit) {}
__forceinline CReal4x4::CReal4x4(const CReal4 &r0, const CReal4 &r1, const CReal4 &r2, const CReal4 &r3) : row0(r0), row1(r1), row2(r2), row3(r3) {}

__forceinline CReal4 Transform(const CReal4 &v, const CReal4x4 &m)
{
    using namespace NRadSimd;
    return MulAdd(v.Swz10<eLX, eLX, eLX, eLX>(), m.row0,
                  MulAdd(v.Swz10<eLY, eLY, eLY, eLY>(), m.row1,
                         MulAdd(v.Swz10<eLZ, eLZ, eLZ, eLZ>(), m.row2, Mul(v.Swz10<eLW, eLW, eLW, eLW>(), m.row3))));
}

__forceinline CReal4x4 Transpose(const CReal4x4 &m)
{
    using namespace NRadSimd;
    CReal4x4 ret;
    const CReal4 x = (m.row0, m.row2).Swz20<eLX, eRX, eLY, eRY>();
    const CReal4 y = (m.row1, m.row3).Swz20<eLX, eRX, eLY, eRY>();
    const CReal4 z = (m.row0, m.row2).Swz20<eLZ, eRZ, eLW, eRW>();
    const CReal4 w = (m.row1, m.row3).Swz20<eLZ, eRZ, eLW, eRW>();
    ret.row0 = (x, y).Swz20<eLX, eRX, eLY, eRY>();
    ret.row1 = (x, y).Swz20<eLZ, eRZ, eLW, eRW>();
    ret.row2 = (z, w).Swz20<eLX, eRX, eLY, eRY>();
    ret.row3 = (z, w).Swz20<eLZ, eRZ, eLW, eRW>();
    return ret;
}

namespace NImpl {
__forceinline void InvDetCommon(const CReal4x4 &m, CReal4x4 &ret, CReal4 &det)
{
    using namespace NRadSimd;
    const CReal4x4 left(m.row0.Swz10<eLY, eLZ, eLW, eLX>(), m.row1.Swz10<eLY, eLZ, eLW, eLX>(), m.row2.Swz10<eLY, eLZ, eLW, eLX>(), m.row3.Swz10<eLY, eLZ, eLW, eLX>());
    const CReal4x4 half(m.row0.Swz10<eLZ, eLW, eLX, eLY>(), m.row1.Swz10<eLZ, eLW, eLX, eLY>(), m.row2.Swz10<eLZ, eLW, eLX, eLY>(), m.row3.Swz10<eLZ, eLW, eLX, eLY>());
    const CReal4x4 rite(m.row0.Swz10<eLW, eLX, eLY, eLZ>(), m.row1.Swz10<eLW, eLX, eLY, eLZ>(), m.row2.Swz10<eLW, eLX, eLY, eLZ>(), m.row3.Swz10<eLW, eLX, eLY, eLZ>());
    ret.row0 = MulAdd(left.row1 * half.row2, rite.row3,
                      MulAdd(half.row1 * rite.row2, left.row3,
                             MulSub(rite.row1 * left.row2, half.row3,
                                    MulAdd(rite.row1 * half.row2, left.row3,
                                           MulAdd(half.row1 * left.row2, rite.row3, Mul(left.row1 * rite.row2, half.row3))))))
                   .Negate<0u, 0xffffffffu, 0u, 0xffffffffu>();
    ret.row1 = MulAdd(left.row2 * half.row3, rite.row0,
                      MulAdd(half.row2 * rite.row3, left.row0,
                             MulSub(rite.row2 * left.row3, half.row0,
                                    MulAdd(rite.row2 * half.row3, left.row0,
                                           MulAdd(half.row2 * left.row3, rite.row0, Mul(left.row2 * rite.row3, half.row0))))))
                   .Negate<0xffffffffu, 0u, 0xffffffffu, 0u>();
    ret.row2 = MulAdd(left.row3 * half.row0, rite.row1,
                      MulAdd(half.row3 * rite.row0, left.row1,
                             MulSub(rite.row3 * left.row0, half.row1,
                                    MulAdd(rite.row3 * half.row0, left.row1,
                                           MulAdd(half.row3 * left.row0, rite.row1, Mul(left.row3 * rite.row0, half.row1))))))
                   .Negate<0u, 0xffffffffu, 0u, 0xffffffffu>();
    ret.row3 = MulAdd(left.row0 * half.row1, rite.row2,
                      MulAdd(half.row0 * rite.row1, left.row2,
                             MulSub(rite.row0 * left.row1, half.row2,
                                    MulAdd(rite.row0 * half.row1, left.row2,
                                           MulAdd(half.row0 * left.row1, rite.row2, Mul(left.row0 * rite.row1, half.row2))))))
                   .Negate<0xffffffffu, 0u, 0xffffffffu, 0u>();
    det = MulAdd(m.row0, ret.row0, MulAdd(m.row1, ret.row1, MulAdd(m.row2, ret.row2, Mul(m.row3, ret.row3))));
}
}

__forceinline CReal4x4 InvTransAcr(const CReal4x4 &m)
{
    CReal4x4 ret(eNoInit);
    CReal4 det;
    NImpl::InvDetCommon(m, ret, det);
    RAD_ASSERT(All(Abs(det) >= (float(1.192092896e-07F * 4.0f))));
    const CReal4 invdet = InvAcr(det);
    ret.row0 *= invdet;
    ret.row1 *= invdet;
    ret.row2 *= invdet;
    ret.row3 *= invdet;
    return ret;
}
__forceinline CReal4x4 InvAcr(const CReal4x4 &m) { return InvTransAcr(Transpose(m)); }
}

namespace NRadEngine {
__forceinline CReal4x4 C44Matrix::ToSimd() const
{
    const float *p = Access();
    CReal4x4 ret;
    ret.row0 = CReal4(NRadSimd::o32_loadpu(p));
    ret.row1 = CReal4(NRadSimd::o32_loadpu(p + 4));
    ret.row2 = CReal4(NRadSimd::o32_loadpu(p + 8));
    ret.row3 = CReal4(NRadSimd::o32_loadpu(p + 12));
    return ret;
}
}
