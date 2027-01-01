#pragma once

namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CMathUtil {
public:
protected:
    static float sqdistto__(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, unsigned int &);
public:
    static float lerp_(float, float, float);
    static unsigned int fuint_n(float);
    static unsigned int fuint_(float);
    static unsigned int fuint_pi(float);
    static int fint_(float);
    static int fint_n(float);
    static int fint_pi(float);
    static int fint_mi(float);
    static int fint_si(float);
    static unsigned int rotl_(unsigned int, unsigned int);
    static unsigned int rotr_(unsigned int, unsigned int);
    static int iclamp_(int, unsigned int);
    static int iclamp_(int, int, int);
    static float accelstep_(float, float, float, float, float);
    static float sqdistto_(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static ::NRadEngine::C3Vector ClosestPointToTriangle(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static float DistanceToTriangle(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static float SqDistanceToTriangle(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static unsigned int ptinside_(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static ::NRadEngine::C3Vector closestto_(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static void accelerate_(float &, float, float &, float);
    static double log2_(double);
    static float log2_(float);
    static double exp2_(double);
    static float exp2_(float);
    static short ftol_round_n32768_32767_(float);
    static short ftol_n32767_32767_(float);
    static unsigned int ftol_round_0_256_(float);
    static unsigned int ftol_0_256_(float);
    static unsigned int ftol_0_1_(float);
    static unsigned int ispowerof2_(unsigned int);
    static float bstep_(float, float, float);
    static float gammai_(float, float);
    static float gamma_(float, float);
    static float bias_(float, float);
    static float gain_(float, float);
    template <class T> static T smoothcd_(const T &, const T &, T &, float, float);
};
}
static_assert(sizeof(::NRadEngine::CMathUtil) == 1, "sizeof NRadEngine::CMathUtil");
#include "engine/libs/containers/cmemblock.h"
namespace NRadEngine {
inline unsigned int CMathUtil::fuint_n(float r) { RAD_ASSERT(r >= .0f); return (unsigned int)(r + 0.5f); }
inline unsigned int CMathUtil::fuint_pi(float r) { RAD_ASSERT(r >= .0f); return (unsigned int)(r + 0.99999f); }
inline float CMathUtil::lerp_(float t, float a, float b) { return a + (b - a) * t; }
}
namespace NRadEngine {
__forceinline float CMathUtil::accelstep_(float x, float a, float b, float c, float d) {
    if (x < a)
        return 0.0f;
    if (x >= d)
        return 1.0f;
    float invrange = 1.0f / (d - a);
    x = (x - a) * invrange;
    float accel = (b - a) * invrange;
    float decel = (d - c) * invrange;
    float h = 2.0f / (2.0f - accel - decel);
    if (x < accel && a < b)
        return 0.5f * h / accel * x * x;
    else if (x < 1.0f - decel || d <= c)
        return h * x - 0.5f * h * accel;
    else
        return 0.5f * h / decel * (2.0f * x - x * x - 1.0f) + 1.0f;
}
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
template <class T> __forceinline T CMathUtil::smoothcd_(const T &from, const T &to, T &vel, float smoothtime, float dt) {
    if (CMath::FuzzyCmpEQ(smoothtime, 0.0f, 4.76837158e-07f)) {
        vel = T(0.0f);
        return to;
    }
    if (CMath::FuzzyCmpEQ(dt, 0.0f, 4.76837158e-07f))
        return from;
    const float omega = 2.0f / smoothtime;
    const float x = omega * dt;
    const float exp = 1.0f / CMath::Exp(x);
    const T v = vel;
    const T delta = from - to;
    const T temp = (v + omega * delta) * dt;
    vel = (v - omega * temp) * exp;
    return to + (delta + temp) * exp;
}
}
