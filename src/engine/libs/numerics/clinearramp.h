#pragma once

#include <stddef.h>
namespace NRadEngine { template <class T0> class CLinearRamp; }
typedef ::NRadEngine::CLinearRamp<float> NRadEngine_CLinearRamp_float;
namespace NRadEngine {
template <> class CLinearRamp<float> {
public:
    float ispeed;
    float c;
    float g;
protected:
    float Normalize(const float &) const;
    float Magnitude(const float &) const;
    unsigned int IsEqual(const float &, const float &) const;
public:
    CLinearRamp(float = 0.0f, float = 0.0f, float = 0.0f);
    const float & Current() const;
    const float & Goal() const;
    unsigned int AtGoal() const;
    float InverseSpeed() const;
    void SetGoal(const float &);
    void SetCurrent(const float &);
    void SetInverseSpeed(float);
    void ResetCurrent();
    void Reset(const float &);
    void Offset(const float &);
    void TimeStep(float);
    float TimeStepWithOverrun(float);
};
}
static_assert(sizeof(::NRadEngine_CLinearRamp_float) == 12, "sizeof NRadEngine_CLinearRamp_float");
static_assert(offsetof(::NRadEngine_CLinearRamp_float, ispeed) == 0, "offsetof NRadEngine_CLinearRamp_float::ispeed");
static_assert(offsetof(::NRadEngine_CLinearRamp_float, c) == 4, "offsetof NRadEngine_CLinearRamp_float::c");
static_assert(offsetof(::NRadEngine_CLinearRamp_float, g) == 8, "offsetof NRadEngine_CLinearRamp_float::g");
namespace NRadEngine {
inline CLinearRamp<float>::CLinearRamp(float ispeed_, float c_, float g_) : ispeed(ispeed_), c(c_), g(g_) {}
}

namespace NRadEngine {
inline void CLinearRamp<float>::TimeStep(float dt) { TimeStepWithOverrun(dt); }
inline const float &CLinearRamp<float>::Current() const { return c; }
inline const float &CLinearRamp<float>::Goal() const { return g; }
inline void CLinearRamp<float>::SetGoal(const float &goal) { g = goal; }
inline void CLinearRamp<float>::SetInverseSpeed(float inversespeed) { ispeed = inversespeed; }
inline void CLinearRamp<float>::Reset(const float &value) { c = g = value; }
}

#include "engine/libs/numerics/cmath.h"
#include <float.h>
namespace NRadEngine {
inline unsigned int CLinearRamp<float>::IsEqual(const float &a, const float &b) const { return CMath::FuzzyCmpEQ(a, b, 4.0f * FLT_EPSILON); }
inline unsigned int CLinearRamp<float>::AtGoal() const { return IsEqual(c, g); }
inline void CLinearRamp<float>::SetCurrent(const float &value) { c = value; }
}

#include <math.h>
namespace NRadEngine {
inline float CLinearRamp<float>::Normalize(const float &v) const { return CMath::Sign(v); }
inline float CLinearRamp<float>::Magnitude(const float &v) const { return CMath::Abs(v); }
inline float CLinearRamp<float>::TimeStepWithOverrun(float elapsed) {
    if (IsEqual(c, g)) {
        c = g;
        return elapsed;
    }
    if (CMath::FuzzyCmpEQ(ispeed, 0.0f, 4.0f * FLT_EPSILON)) {
        c = g;
        return elapsed;
    }
    const float diff = g - c;
    const float prog = elapsed / ispeed;
    const float motion = prog * Normalize(diff);
    const float overrun = Magnitude(motion) - Magnitude(diff);
    if (overrun > -FLT_EPSILON) {
        c = g;
        return overrun * ispeed;
    }
    c += motion;
    return 0.0f;
}
}
