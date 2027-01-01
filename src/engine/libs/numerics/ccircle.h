#pragma once

#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
class CCircle {
public:
    ::NRadEngine::C2Vector c;
    float r;
    CCircle(bool);
    CCircle(const ::NRadEngine::C2Vector &, float);
};
}
static_assert(sizeof(::NRadEngine::CCircle) == 12, "sizeof NRadEngine::CCircle");
static_assert(offsetof(::NRadEngine::CCircle, c) == 0, "offsetof NRadEngine::CCircle::c");
static_assert(offsetof(::NRadEngine::CCircle, r) == 8, "offsetof NRadEngine::CCircle::r");
