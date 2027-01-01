#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CCylinder; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine {
class CCylinder {
public:
    ::NRadEngine::C3Vector base;
    ::NRadEngine::C3Vector axis;
    float radius;
    CCylinder(unsigned int);
    CCylinder(const ::NRadEngine::C3Vector &center = ::NRadEngine::C3Vector(0.0f), const ::NRadEngine::C3Vector &axis = ::NRadEngine::C3Vector::unity, float radius = 0.0f);
    void Get(::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &, float &) const;
    void Set(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    unsigned int Intersects(const ::NRadEngine::C3Vector &) const;
    unsigned int Intersects(const ::NRadEngine::CSphere &) const;
    unsigned int Encloses(const ::NRadEngine::C3Vector &) const;
    unsigned int Encloses(const ::NRadEngine::CSphere &) const;
    float Height() const;
    float Radius() const;
    float Diameter() const;
    float Area() const;
    float Volume() const;
    ::NRadEngine::CSphere Bounds() const;
    ::NRadEngine::CCylinder Transform(const ::NRadEngine::CTransfQ &) const;
    ::NRadEngine::CCylinder Transform(const ::NRadEngine::CTransfQS &) const;
};
}
static_assert(sizeof(::NRadEngine::CCylinder) == 28, "sizeof NRadEngine::CCylinder");
static_assert(offsetof(::NRadEngine::CCylinder, base) == 0, "offsetof NRadEngine::CCylinder::base");
static_assert(offsetof(::NRadEngine::CCylinder, axis) == 12, "offsetof NRadEngine::CCylinder::axis");
static_assert(offsetof(::NRadEngine::CCylinder, radius) == 24, "offsetof NRadEngine::CCylinder::radius");

namespace NRadEngine {
inline CCylinder::CCylinder(const C3Vector &center, const C3Vector &axis, float radius) : base(center), axis(axis), radius(radius) {}
}

inline float NRadEngine::CCylinder::Height() const { return axis.Mag(); }
