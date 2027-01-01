#pragma once
#include "gs/data/cgfullscreeneffectsettings.h"

namespace NRadEngine {

inline CColor3f::CColor3f(float v) : r(v), g(v), b(v) {}
inline CColor3f::CColor3f(float r_, float g_, float b_) : r(r_), g(g_), b(b_) {}

}

#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
inline CColor3f::CColor3f(const C3Vector &v) : r(v.x), g(v.y), b(v.z) {}
inline CColor3f::operator const C3Vector &() const { return *reinterpret_cast<const C3Vector *>(this); }
inline CColor3f::operator C3Vector &() { return *reinterpret_cast<C3Vector *>(this); }
}
