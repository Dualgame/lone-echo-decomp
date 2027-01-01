#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { class CQuat; }
namespace NRadEngine {
class CQuatPair {
public:
    ::__m128 lhs;
    ::__m128 rhs;
    CQuatPair(const ::NRadEngine::CQuat &, const ::NRadEngine::CQuat &);
};
}
static_assert(sizeof(::NRadEngine::CQuatPair) == 32, "sizeof NRadEngine::CQuatPair");
static_assert(offsetof(::NRadEngine::CQuatPair, lhs) == 0, "offsetof NRadEngine::CQuatPair::lhs");
static_assert(offsetof(::NRadEngine::CQuatPair, rhs) == 16, "offsetof NRadEngine::CQuatPair::rhs");
