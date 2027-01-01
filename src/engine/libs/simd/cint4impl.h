#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { class CInt4; }
namespace NRadEngine {
class CInt4Pair {
public:
    ::__m128 lhs;
    ::__m128 rhs;
    CInt4Pair(const ::NRadEngine::CInt4 &, const ::NRadEngine::CInt4 &);
};
}
static_assert(sizeof(::NRadEngine::CInt4Pair) == 32, "sizeof NRadEngine::CInt4Pair");
static_assert(offsetof(::NRadEngine::CInt4Pair, lhs) == 0, "offsetof NRadEngine::CInt4Pair::lhs");
static_assert(offsetof(::NRadEngine::CInt4Pair, rhs) == 16, "offsetof NRadEngine::CInt4Pair::rhs");
