#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { class CReal4; }
namespace NRadEngine {
class CReal4Pair {
public:
    ::__m128 lhs;
    ::__m128 rhs;
    CReal4Pair(const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &);
    template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> CReal4 Swz20() const;
};
}
static_assert(sizeof(::NRadEngine::CReal4Pair) == 32, "sizeof NRadEngine::CReal4Pair");
static_assert(offsetof(::NRadEngine::CReal4Pair, lhs) == 0, "offsetof NRadEngine::CReal4Pair::lhs");
static_assert(offsetof(::NRadEngine::CReal4Pair, rhs) == 16, "offsetof NRadEngine::CReal4Pair::rhs");

#include "engine/libs/simd/creal4.h"
#include "engine/libs/simd/cuint4.h"
#include "engine/libs/simd/cuint4impl.h"
#include "engine/libs/simd/intrin_x86.h"
namespace NRadEngine {
__forceinline CReal4::CReal4(float x, float y, float z, float w) : bits(NRadSimd::o32_load4(x, y, z, w)) {}
__forceinline __m128 Bits(const CReal4 &v) { return v.bits; }

__forceinline CReal4 Select(const CReal4 &a, const CReal4 &b, const CUInt4 &mask) { return CReal4(NRadSimd::o32_select(Bits(a), Bits(b), Bits(mask))); }

__forceinline CUInt4 CmpLT(const CReal4 &a, const CReal4 &b) { return CUInt4(NRadSimd::r32_cmplt(Bits(a), Bits(b))); }
__forceinline CUInt4 CmpLE(const CReal4 &a, const CReal4 &b) { return CUInt4(NRadSimd::r32_cmple(Bits(a), Bits(b))); }
__forceinline CUInt4 CmpGT(const CReal4 &a, const CReal4 &b) { return CUInt4(NRadSimd::r32_cmpgt(Bits(a), Bits(b))); }
__forceinline CUInt4 CmpGE(const CReal4 &a, const CReal4 &b) { return CUInt4(NRadSimd::r32_cmpge(Bits(a), Bits(b))); }

__forceinline CReal4 Add(const CReal4 &a, const CReal4 &b) { return CReal4(NRadSimd::r32_add(Bits(a), Bits(b))); }
__forceinline CReal4 Sub(const CReal4 &a, const CReal4 &b) { return CReal4(NRadSimd::r32_sub(Bits(a), Bits(b))); }
__forceinline CReal4 Mul(const CReal4 &a, const CReal4 &b) { return CReal4(NRadSimd::r32_mul(Bits(a), Bits(b))); }
__forceinline CReal4 Div(const CReal4 &a, const CReal4 &b) { return CReal4(NRadSimd::r32_div(Bits(a), Bits(b))); }
__forceinline CReal4 Neg(const CReal4 &a) { return CReal4(NRadSimd::r32_neg(Bits(a))); }
__forceinline CReal4 MulAdd(const CReal4 &a, const CReal4 &b, const CReal4 &c) { return CReal4(NRadSimd::r32_muladd(Bits(a), Bits(b), Bits(c))); }
__forceinline CReal4 MulSub(const CReal4 &a, const CReal4 &b, const CReal4 &c) { return CReal4(NRadSimd::r32_mulsub(Bits(a), Bits(b), Bits(c))); }

__forceinline CReal4 operator+(const CReal4 &a, const CReal4 &b) { return Add(a, b); }
__forceinline CReal4 operator-(const CReal4 &a, const CReal4 &b) { return Sub(a, b); }
__forceinline CReal4 operator*(const CReal4 &a, const CReal4 &b) { return Mul(a, b); }
__forceinline CReal4 operator/(const CReal4 &a, const CReal4 &b) { return Div(a, b); }
__forceinline CReal4 operator-(const CReal4 &a) { return Neg(a); }
__forceinline CReal4 &operator-=(CReal4 &a, const CReal4 &b) { return a = a - b; }
__forceinline CReal4 &operator*=(CReal4 &a, const CReal4 &b) { return a = a * b; }
__forceinline CUInt4 operator<(const CReal4 &a, const CReal4 &b) { return CmpLT(a, b); }
__forceinline CUInt4 operator<=(const CReal4 &a, const CReal4 &b) { return CmpLE(a, b); }
__forceinline CUInt4 operator>(const CReal4 &a, const CReal4 &b) { return CmpGT(a, b); }
__forceinline CUInt4 operator>=(const CReal4 &a, const CReal4 &b) { return CmpGE(a, b); }

__forceinline CReal4Pair::CReal4Pair(const CReal4 &a, const CReal4 &b) : lhs(a.bits), rhs(b.bits) {}
__forceinline CReal4Pair operator,(const CReal4 &a, const CReal4 &b) { return CReal4Pair(a, b); }
template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> __forceinline CReal4 CReal4::Swz10() const
{
    return CReal4(NRadSimd::o32_swizzle<X, Y, Z, W>(bits));
}
template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> __forceinline CReal4 CReal4::Negate() const
{
    return CReal4(NRadSimd::o32_select(bits, Neg(*this).bits, NRadSimd::o32_load4(X, Y, Z, W)));
}
template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> __forceinline CReal4 CReal4Pair::Swz20() const
{
    return CReal4(NRadSimd::o32_swizzle<X, Y, Z, W>(lhs, rhs));
}

__forceinline CReal4 Abs(const CReal4 &a) { return CReal4(NRadSimd::r32_abs(Bits(a))); }

__forceinline CReal4 Dot(const CReal4 &a, const CReal4 &b)
{
    __m128 c = NRadSimd::r32_mul(Bits(a), Bits(b));
    c = NRadSimd::r32_hadd(c, c);
    c = NRadSimd::r32_hadd(c, c);
    return CReal4(c);
}
__forceinline CReal4 TwoWayDot(const CReal4 &a0, const CReal4 &b0, const CReal4 &a1, const CReal4 &b1)
{
    const __m128 c0 = NRadSimd::r32_mul(Bits(a0), Bits(b0));
    const __m128 c1 = NRadSimd::r32_mul(Bits(a1), Bits(b1));
    __m128 c0c1 = NRadSimd::r32_hadd(c0, c1);
    c0c1 = NRadSimd::r32_hadd(c0c1, c0c1);
    return CReal4(c0c1);
}
__forceinline CReal4 FourWayDot(const CReal4 &a0, const CReal4 &b0, const CReal4 &a1, const CReal4 &b1, const CReal4 &a2, const CReal4 &b2, const CReal4 &a3, const CReal4 &b3)
{
    const __m128 c0 = NRadSimd::r32_mul(Bits(a0), Bits(b0));
    const __m128 c1 = NRadSimd::r32_mul(Bits(a1), Bits(b1));
    const __m128 c2 = NRadSimd::r32_mul(Bits(a2), Bits(b2));
    const __m128 c3 = NRadSimd::r32_mul(Bits(a3), Bits(b3));
    const __m128 c0c1 = NRadSimd::r32_hadd(c0, c1);
    const __m128 c2c3 = NRadSimd::r32_hadd(c2, c3);
    const __m128 c0c1c2c3 = NRadSimd::r32_hadd(c0c1, c2c3);
    return CReal4(c0c1c2c3);
}
__forceinline CReal4 Cross(const CReal4 &a, const CReal4 &b)
{
    using namespace NRadSimd;
    return MulSub(a.Swz10<eLY, eLZ, eLX, eLW>(), b.Swz10<eLZ, eLX, eLY, eLW>(), a.Swz10<eLZ, eLX, eLY, eLW>() * b.Swz10<eLY, eLZ, eLX, eLW>());
}

__forceinline CReal4 InvAcr(const CReal4 &a) { return CReal4(NRadSimd::Real4Inv(Bits(a))); }
__forceinline CReal4 InvSqrtRef(const CReal4 &a) { return CReal4(NRadSimd::Real4InvSqrtRef(Bits(a))); }
__forceinline CReal4 LenSq(const CReal4 &a) { return Dot(a, a); }
__forceinline CReal4 LenInvRef(const CReal4 &a) { return InvSqrtRef(LenSq(a)); }
__forceinline CReal4 LenInv(const CReal4 &a) { return LenInvRef(a); }
__forceinline CReal4 NormalizeRef(const CReal4 &a) { return a * InvSqrtRef(LenSq(a)); }
__forceinline CReal4 Normalize(const CReal4 &a) { return NormalizeRef(a); }
}
namespace NRadEngine {
__forceinline CReal4 Sqrt(const CReal4 &a) { return CReal4(NRadSimd::Real4SqrtRef(Bits(a))); }
__forceinline CReal4 Saturate(const CReal4 &a) { return CReal4(NRadSimd::r32_saturate(Bits(a))); }
}
