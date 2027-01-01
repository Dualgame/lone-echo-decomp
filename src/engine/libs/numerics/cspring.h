#pragma once

#include "engine/libs/numerics/cmathutil.h"
namespace NRadEngine {
template <class T> class CSpring {
public:
    T c;
    T g;
    T v;
    float s;
protected:
    CSpring(T current, float smoothtime) : c(current), g(current), v(current), s(smoothtime) {}
public:
    CSpring(float smoothtime = 0.0f) : c(0.0f), g(0.0f), v(0.0f), s(smoothtime) {}
    const T &Current() const { return c; }
    const T &Goal() const { return g; }
    const T &Velocity() const;
    const float &SmoothTime() const;
    void SetGoal(const T &goal) { g = goal; }
    void SetSmoothTime(float smoothtime) { s = smoothtime; }
    void SetVelocity(const T &);
    void ResetCurrent() { c = g; }
    void Reset(const T &goal) { g = goal; c = g; v = T(0.0f); }
    void Offset(const T &);
    void TimeStep(float);
};
static_assert(sizeof(CSpring<float>) == 16, "sizeof CSpring<float>");
}

#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CSpring; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine {
class CSpringQ : public ::NRadEngine::CSpring<::NRadEngine::CQuaternion> {
public:
    CSpringQ(float = 0.0f);
    void Reset(const ::NRadEngine::CQuaternion &);
    void TimeStep(float);
};
}
static_assert(sizeof(::NRadEngine::CSpringQ) == 52, "sizeof NRadEngine::CSpringQ");
namespace NRadEngine {
inline void CSpringQ::Reset(const CQuaternion &q) {
    g = q;
    c = g;
    v = CQuaternion();
}
}
namespace NRadEngine {
inline CSpringQ::CSpringQ(float smoothtime) : CSpring<CQuaternion>(CQuaternion(), smoothtime) {}
}

namespace NRadEngine {
inline void CSpringQ::TimeStep(float dt) { c.FastSmoothCD(g, v, s, dt); }
}

namespace NRadEngine {
template <class T> inline void CSpring<T>::TimeStep(float dt) { c = CMathUtil::smoothcd_(c, g, v, s, dt); }
}
