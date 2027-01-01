#pragma once

#include <stddef.h>
namespace NRadEngine { class CColorTransform; }
namespace NRadEngine { class CImVector; }
namespace NRadEngine {
class CColorTransform {
public:
    float alpha;
    CColorTransform();
    void SetAlphaMult(float);
    float AlphaMult() const;
    void Apply(::NRadEngine::CColorTransform &) const;
    ::NRadEngine::CImVector Apply(const ::NRadEngine::CImVector &) const;
};
}
static_assert(sizeof(::NRadEngine::CColorTransform) == 4, "sizeof NRadEngine::CColorTransform");
static_assert(offsetof(::NRadEngine::CColorTransform, alpha) == 0, "offsetof NRadEngine::CColorTransform::alpha");
namespace NRadEngine {
class CColorTransformStack {
public:
    static void Push();
    static void Pop();
    static void Get(::NRadEngine::CColorTransform *);
    static void ApplyTrans(const ::NRadEngine::CColorTransform *);
};
}
static_assert(sizeof(::NRadEngine::CColorTransformStack) == 1, "sizeof NRadEngine::CColorTransformStack");

#include "engine/libs/numerics/cimvector.h"
namespace NRadEngine {
inline CColorTransform::CColorTransform() : alpha(1.0f) {}
inline CImVector CColorTransform::Apply(const CImVector &color) const
{
    unsigned char newalpha = (unsigned char)(unsigned int)(alpha * color.a);
    return CImVector(color.r, color.g, color.b, newalpha);
}
}
