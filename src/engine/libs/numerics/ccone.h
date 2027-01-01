#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CCone {
public:
    ::NRadEngine::C3Vector t;
    ::NRadEngine::C3Vector d;
    float h;
    float r;
    CCone(unsigned int);
    CCone(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, float);
};
}
static_assert(sizeof(::NRadEngine::CCone) == 32, "sizeof NRadEngine::CCone");
static_assert(offsetof(::NRadEngine::CCone, t) == 0, "offsetof NRadEngine::CCone::t");
static_assert(offsetof(::NRadEngine::CCone, d) == 12, "offsetof NRadEngine::CCone::d");
static_assert(offsetof(::NRadEngine::CCone, h) == 24, "offsetof NRadEngine::CCone::h");
static_assert(offsetof(::NRadEngine::CCone, r) == 28, "offsetof NRadEngine::CCone::r");

namespace NRadEngine {
inline CCone::CCone(const C3Vector &t_, const C3Vector &d_, float h_, float r_) : t(t_), d(d_), h(h_), r(r_) {}
}
