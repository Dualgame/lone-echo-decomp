#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CCapsule; }
namespace NRadEngine {
class CCapsule {
public:
    ::NRadEngine::C3Vector p0;
    ::NRadEngine::C3Vector p1;
    float r;
    CCapsule(unsigned int);
    CCapsule(const ::NRadEngine::C3Vector & = ::NRadEngine::C3Vector::zero, const ::NRadEngine::C3Vector & = ::NRadEngine::C3Vector::zero, float = 0.0f);
    CCapsule(const ::NRadEngine::CRay &, float);
    unsigned int Intersects(const ::NRadEngine::C3Vector &) const;
    unsigned int Intersects(const ::NRadEngine::CSphere &) const;
    unsigned int Intersects(const ::NRadEngine::CCapsule &) const;
};
}
static_assert(sizeof(::NRadEngine::CCapsule) == 28, "sizeof NRadEngine::CCapsule");
static_assert(offsetof(::NRadEngine::CCapsule, p0) == 0, "offsetof NRadEngine::CCapsule::p0");
static_assert(offsetof(::NRadEngine::CCapsule, p1) == 12, "offsetof NRadEngine::CCapsule::p1");
static_assert(offsetof(::NRadEngine::CCapsule, r) == 24, "offsetof NRadEngine::CCapsule::r");
namespace NRadEngine {
inline CCapsule::CCapsule(const C3Vector &a, const C3Vector &b, float radius) : p0(a), p1(b), r(radius) {}
}
