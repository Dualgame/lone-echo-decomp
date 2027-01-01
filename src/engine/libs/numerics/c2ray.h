#pragma once

#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C2Ray; }
namespace NRadEngine {
class C2Ray {
public:
    ::NRadEngine::C2Vector origin;
    ::NRadEngine::C2Vector dir;
    C2Ray(bool);
    C2Ray(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &);
    void To(::NRadEngine::C2Vector &, ::NRadEngine::C2Vector &) const;
    void From(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &);
    void FromN(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &);
    ::NRadEngine::C2Ray Clipped(float, float) const;
    ::NRadEngine::C2Vector At(float) const;
};
}
static_assert(sizeof(::NRadEngine::C2Ray) == 16, "sizeof NRadEngine::C2Ray");
static_assert(offsetof(::NRadEngine::C2Ray, origin) == 0, "offsetof NRadEngine::C2Ray::origin");
static_assert(offsetof(::NRadEngine::C2Ray, dir) == 8, "offsetof NRadEngine::C2Ray::dir");
