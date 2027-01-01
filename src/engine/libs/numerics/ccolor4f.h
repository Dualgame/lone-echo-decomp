#pragma once
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
namespace NRadEngine {
inline CColor4f::CColor4f(float v) : r(v), g(v), b(v), a(v) {}
inline CColor4f::CColor4f(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
}

#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine {
inline CColor4f::operator const C4Vector &() const { return *reinterpret_cast<const C4Vector *>(&r); }
inline CColor4f::operator C4Vector &() { return *reinterpret_cast<C4Vector *>(&r); }
inline const CColor3f &CColor4f::ToRGB() const { return *reinterpret_cast<const CColor3f *>(&r); }
}
