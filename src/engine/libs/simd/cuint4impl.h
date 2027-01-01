#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { class CUInt4; }
namespace NRadEngine {
class CUInt4Pair {
public:
    ::__m128 lhs;
    ::__m128 rhs;
    CUInt4Pair(const ::NRadEngine::CUInt4 &, const ::NRadEngine::CUInt4 &);
};
}
static_assert(sizeof(::NRadEngine::CUInt4Pair) == 32, "sizeof NRadEngine::CUInt4Pair");
static_assert(offsetof(::NRadEngine::CUInt4Pair, lhs) == 0, "offsetof NRadEngine::CUInt4Pair::lhs");
static_assert(offsetof(::NRadEngine::CUInt4Pair, rhs) == 16, "offsetof NRadEngine::CUInt4Pair::rhs");

#include "engine/libs/simd/cuint4.h"
#include "engine/libs/simd/intrin_x86.h"
namespace NRadEngine {
__forceinline CUInt4::CUInt4(const __m128 v) : bits(v) {}
__forceinline __m128 Bits(const CUInt4 &v) { return v.bits; }
__forceinline void Extract(const CUInt4 &v, unsigned int *p) { NRadSimd::u32_store(Bits(v), p); }

__forceinline CUInt4 BitAnd(const CUInt4 &a, const CUInt4 &b) { return CUInt4(NRadSimd::i32_and(Bits(a), Bits(b))); }
__forceinline CUInt4 BitOr(const CUInt4 &a, const CUInt4 &b) { return CUInt4(NRadSimd::i32_or(Bits(a), Bits(b))); }
__forceinline CUInt4 BitNot(const CUInt4 &a) { return CUInt4(NRadSimd::i32_not(Bits(a))); }
__forceinline CUInt4 operator&(const CUInt4 &a, const CUInt4 &b) { return BitAnd(a, b); }
__forceinline CUInt4 operator|(const CUInt4 &a, const CUInt4 &b) { return BitOr(a, b); }
__forceinline CUInt4 operator~(const CUInt4 &a) { return BitNot(a); }

__forceinline unsigned int All(const CUInt4 &v)
{
    __declspec(align(16)) unsigned int p[4];
    Extract(v, p);
    return p[0] && p[1] && p[2] && p[3];
}
__forceinline unsigned int Any(const CUInt4 &v)
{
    __declspec(align(16)) unsigned int p[4];
    Extract(v, p);
    return p[0] || p[1] || p[2] || p[3];
}
}
