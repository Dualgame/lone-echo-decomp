#pragma once

#include <xmmintrin.h>
#include "engine/libs/simd/constants.h"
namespace NRadEngine { namespace NRadSimd {
__forceinline __m128 o32_load(float x) { return _mm_load_ps1(&x); }
__forceinline __m128 r32_min(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
__forceinline __m128 r32_max(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
}}

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine { namespace NRadSimd {
__forceinline __m128 o32_select_impl(const __m128 a, const __m128 b, const __m128 mask) { return _mm_or_ps(_mm_andnot_ps(mask, a), _mm_and_ps(b, mask)); }
__forceinline __m128 o32_load4(float x, float y, float z, float w)
{
    __declspec(align(16)) float arr[4] = {x, y, z, w};
    return _mm_load_ps(arr);
}
__forceinline __m128 o32_load4(unsigned int x, unsigned int y, unsigned int z, unsigned int w)
{
    __declspec(align(16)) unsigned int arr[4] = {x, y, z, w};
    return _mm_load_ps(reinterpret_cast<const float *>(arr));
}
__forceinline __m128 o32_loadpu(const void *p) { return _mm_loadu_ps(static_cast<const float *>(p)); }
__forceinline __m128 o32_loadp(const void *p)
{
    RAD_ASSERT((reinterpret_cast<upint>(p) & 0xF) == 0);
    return _mm_load_ps(static_cast<const float *>(p));
}
__forceinline void u32_store(const __m128 v, unsigned int *p)
{
    RAD_ASSERT((reinterpret_cast<upint>(p) & 0xF) == 0);
    _mm_store_ps(reinterpret_cast<float *>(p), v);
}

__forceinline __m128 i32_and(const __m128 a, const __m128 b) { return _mm_and_ps(a, b); }
__forceinline __m128 i32_or(const __m128 a, const __m128 b) { return _mm_or_ps(a, b); }
__forceinline __m128 i32_not(const __m128 a) { return _mm_xor_ps(a, _mm_cmpeq_ps(_mm_setzero_ps(), _mm_setzero_ps())); }
__forceinline __m128 r32_cmpeq(const __m128 a, const __m128 b) { return _mm_cmpeq_ps(a, b); }
__forceinline __m128 r32_cmplt(const __m128 a, const __m128 b) { return _mm_cmplt_ps(a, b); }
__forceinline __m128 r32_cmple(const __m128 a, const __m128 b) { return _mm_cmple_ps(a, b); }
__forceinline __m128 r32_cmpgt(const __m128 a, const __m128 b) { return _mm_cmpgt_ps(a, b); }
__forceinline __m128 r32_cmpge(const __m128 a, const __m128 b) { return _mm_cmpge_ps(a, b); }

__forceinline __m128 r32_add(const __m128 a, const __m128 b) { return _mm_add_ps(a, b); }
__forceinline __m128 r32_sub(const __m128 a, const __m128 b) { return _mm_sub_ps(a, b); }
__forceinline __m128 r32_mul(const __m128 a, const __m128 b) { return _mm_mul_ps(a, b); }
__forceinline __m128 r32_div(const __m128 a, const __m128 b) { return _mm_div_ps(a, b); }
__forceinline __m128 r32_neg(const __m128 a) { return r32_sub(_mm_setzero_ps(), a); }
__forceinline __m128 r32_muladd(const __m128 a, const __m128 b, const __m128 c) { return _mm_add_ps(_mm_mul_ps(a, b), c); }
__forceinline __m128 r32_mulsub(const __m128 a, const __m128 b, const __m128 c) { return _mm_sub_ps(_mm_mul_ps(a, b), c); }
__forceinline __m128 r32_inv(const __m128 a) { return _mm_div_ps(_mm_set_ps(1.0f, 1.0f, 1.0f, 1.0f), a); }
__forceinline __m128 r32_abs(const __m128 a)
{
    __declspec(align(16)) static const unsigned int signmaskc_values_[4] = {0x7fffffffu, 0x7fffffffu, 0x7fffffffu, 0x7fffffffu};
    const __m128 signmaskc = o32_loadp(signmaskc_values_);
    return i32_and(a, signmaskc);
}
__forceinline __m128 o32_select(const __m128 a, const __m128 b, const __m128 mask) { return o32_select_impl(a, b, mask); }

namespace NImpl {
template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> __forceinline __m128 o32_swzu(const __m128 v)
{
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE((W & 0xf) >> 2, (Z & 0xf) >> 2, (Y & 0xf) >> 2, (X & 0xf) >> 2));
}
template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> __forceinline __m128 o32_swzm(const __m128 v)
{
    __declspec(align(16)) static const unsigned int mask_values_[4] = {
        X == e0 ? 0u : 0xffffffffu, Y == e0 ? 0u : 0xffffffffu, Z == e0 ? 0u : 0xffffffffu, W == e0 ? 0u : 0xffffffffu};
    const __m128 mask = o32_loadp(mask_values_);
    return _mm_and_ps(o32_swzu<X, Y, Z, W>(v), mask);
}
template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> struct SSwzSel {
    static __forceinline __m128 s(const __m128 v) { return o32_swzu<X, Y, Z, W>(v); }
};
template <unsigned int X, unsigned int Y, unsigned int Z> struct SSwzSel<X, Y, Z, e0> {
    static __forceinline __m128 s(const __m128 v) { return o32_swzm<X, Y, Z, e0>(v); }
};
}

template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> __forceinline __m128 o32_swizzle(const __m128 v) { return NImpl::SSwzSel<X, Y, Z, W>::s(v); }
template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> __forceinline __m128 o32_swizzle(const __m128 a, const __m128 b)
{
    __declspec(align(16)) static const unsigned int mask_values_[4] = {
        (X & 0x10) ? 0xffffffffu : 0u, (Y & 0x10) ? 0xffffffffu : 0u, (Z & 0x10) ? 0xffffffffu : 0u, (W & 0x10) ? 0xffffffffu : 0u};
    const __m128 mask = o32_loadp(mask_values_);
    const __m128 sa = o32_swizzle<X, Y, Z, W>(a);
    const __m128 sb = o32_swizzle<X, Y, Z, W>(b);
    return o32_select(sa, sb, mask);
}

__forceinline __m128 r32_hadd(const __m128 a, const __m128 b) { return r32_add(o32_swizzle<eLX, eLZ, eRX, eRZ>(a, b), o32_swizzle<eLY, eLW, eRY, eRW>(a, b)); }

__forceinline __m128 r32_invsqrt_est(const __m128 a) { return _mm_rsqrt_ps(a); }
__forceinline __m128 r32_invsqrt_ref(const __m128 a)
{
    __declspec(align(16)) static const float half_values_[4] = {0.5f, 0.5f, 0.5f, 0.5f};
    const __m128 one = _mm_set_ps(1.0f, 1.0f, 1.0f, 1.0f);
    const __m128 half = o32_loadp(half_values_);
    const __m128 x = a;
    const __m128 y0 = r32_invsqrt_est(x);
    __m128 y0x = r32_mul(y0, x);
    const __m128 y0half = r32_mul(y0, half);
    y0x = r32_muladd(r32_muladd(r32_neg(y0), y0x, one), y0half, y0);
    return o32_select(y0, y0x, r32_cmpeq(y0x, y0x));
}
__forceinline __m128 Real4Inv(const __m128 a) { return r32_inv(a); }
__forceinline __m128 Real4InvSqrtRef(const __m128 a) { return r32_invsqrt_ref(a); }
}}
namespace NRadEngine { namespace NRadSimd {
__forceinline __m128 r32_sqrt(const __m128 a) { return _mm_sqrt_ps(a); }
__forceinline __m128 Real4SqrtRef(const __m128 a) { return r32_sqrt(a); }
__forceinline __m128 r32_clamp(const __m128 a, const __m128 lo, const __m128 hi) { return r32_max(lo, r32_min(hi, a)); }
__forceinline __m128 r32_saturate(const __m128 a) { return r32_clamp(a, _mm_setzero_ps(), _mm_set_ps1(1.0f)); }
}}
