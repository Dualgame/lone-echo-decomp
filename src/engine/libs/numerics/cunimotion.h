#pragma once

#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CRange; }
namespace NRadEngine {
class CUniMotion {
public:
    enum EAccType : int { eNone = 0, eAccelerate = 1, eDecelerate = 2, eDual = 3, ePositive = 4, eNegative = 5 };
    ::NRadEngine::CRange umlow;
    ::NRadEngine::CRange ummiddle;
    ::NRadEngine::CRange umhigh;
    ::NRadEngine::CRange umstlow;
    ::NRadEngine::CRange umstmiddle;
    ::NRadEngine::CRange umsthigh;
    ::NRadEngine::CRange ummaxvelocity;
    ::NRadEngine::CRange umacceleration;
    ::NRadEngine::CUniMotion::EAccType umacceltype;
    float pulse;
    float origin;
    float destination;
    float position;
    float maxvelocity;
    float acceleration;
    float stability;
    unsigned int phase;
    float subpulse;
    float suborigin;
    float subdestination;
    float subvelocity;
    float subaccel;
    float substep;
    float subcount;
    float g0;
    float g1;
    unsigned int usem;
    unsigned char lastr;
    unsigned char padding[3];
protected:
    void SetUpTime();
    void EV_None();
    void EV_Accelerate();
    void EV_Decelerate();
    void EV_Dual();
    void EV_DualReversed();
    void EV_Positive();
    void EV_Negative();
    unsigned int SubMoving() const;
    void Move();
    void Stay();
    void Event();
    void SubEvent();
public:
    CUniMotion(float, const ::NRadEngine::CRange &, const ::NRadEngine::CRange &, const ::NRadEngine::CRange &, const ::NRadEngine::CRange &, const ::NRadEngine::CRange &, ::NRadEngine::CUniMotion::EAccType, unsigned int);
    void Reset();
    void SetUMLow(const ::NRadEngine::CRange &);
    void SetUMMiddle(const ::NRadEngine::CRange &);
    void SetUMHigh(const ::NRadEngine::CRange &);
    void SetUMStabilityLow(const ::NRadEngine::CRange &);
    void SetUMStabilityMiddle(const ::NRadEngine::CRange &);
    void SetUMStabilityHigh(const ::NRadEngine::CRange &);
    void SetUMMaxVelocity(const ::NRadEngine::CRange &);
    void SetUMAcceleration(const ::NRadEngine::CRange &);
    void SetUMAccelerationType(::NRadEngine::CUniMotion::EAccType);
    void SetUMUseMiddle(unsigned int);
    ::NRadEngine::CRange UMLow() const;
    ::NRadEngine::CRange UMMiddle() const;
    ::NRadEngine::CRange UMHigh() const;
    ::NRadEngine::CRange UMStabilityLow() const;
    ::NRadEngine::CRange UMStabilityMiddle() const;
    ::NRadEngine::CRange UMStabilityHigh() const;
    ::NRadEngine::CRange UMMaxVelocity() const;
    ::NRadEngine::CRange UMAcceleration() const;
    ::NRadEngine::CUniMotion::EAccType UMAccelerationType() const;
    unsigned int UMUsingMiddle() const;
    unsigned int Moving() const;
    unsigned int Stable() const;
    float EventPulse() const;
    float SubEventPulse() const;
    float Position() const;
    float Velocity() const;
    float MaxVelocity() const;
    float AvVelocity() const;
    float Acceleration() const;
    float Origin() const;
    float Destination() const;
    float SubOrigin() const;
    float SubDestination() const;
    float Stability() const;
    void TimeUnit();
    void WarpPosition(float);
};
}
static_assert(sizeof(::NRadEngine::CUniMotion) == 144, "sizeof NRadEngine::CUniMotion");
static_assert(offsetof(::NRadEngine::CUniMotion, umlow) == 0, "offsetof NRadEngine::CUniMotion::umlow");
static_assert(offsetof(::NRadEngine::CUniMotion, ummiddle) == 8, "offsetof NRadEngine::CUniMotion::ummiddle");
static_assert(offsetof(::NRadEngine::CUniMotion, umhigh) == 16, "offsetof NRadEngine::CUniMotion::umhigh");
static_assert(offsetof(::NRadEngine::CUniMotion, umstlow) == 24, "offsetof NRadEngine::CUniMotion::umstlow");
static_assert(offsetof(::NRadEngine::CUniMotion, umstmiddle) == 32, "offsetof NRadEngine::CUniMotion::umstmiddle");
static_assert(offsetof(::NRadEngine::CUniMotion, umsthigh) == 40, "offsetof NRadEngine::CUniMotion::umsthigh");
static_assert(offsetof(::NRadEngine::CUniMotion, ummaxvelocity) == 48, "offsetof NRadEngine::CUniMotion::ummaxvelocity");
static_assert(offsetof(::NRadEngine::CUniMotion, umacceleration) == 56, "offsetof NRadEngine::CUniMotion::umacceleration");
static_assert(offsetof(::NRadEngine::CUniMotion, umacceltype) == 64, "offsetof NRadEngine::CUniMotion::umacceltype");
static_assert(offsetof(::NRadEngine::CUniMotion, pulse) == 68, "offsetof NRadEngine::CUniMotion::pulse");
static_assert(offsetof(::NRadEngine::CUniMotion, origin) == 72, "offsetof NRadEngine::CUniMotion::origin");
static_assert(offsetof(::NRadEngine::CUniMotion, destination) == 76, "offsetof NRadEngine::CUniMotion::destination");
static_assert(offsetof(::NRadEngine::CUniMotion, position) == 80, "offsetof NRadEngine::CUniMotion::position");
static_assert(offsetof(::NRadEngine::CUniMotion, maxvelocity) == 84, "offsetof NRadEngine::CUniMotion::maxvelocity");
static_assert(offsetof(::NRadEngine::CUniMotion, acceleration) == 88, "offsetof NRadEngine::CUniMotion::acceleration");
static_assert(offsetof(::NRadEngine::CUniMotion, stability) == 92, "offsetof NRadEngine::CUniMotion::stability");
static_assert(offsetof(::NRadEngine::CUniMotion, phase) == 96, "offsetof NRadEngine::CUniMotion::phase");
static_assert(offsetof(::NRadEngine::CUniMotion, subpulse) == 100, "offsetof NRadEngine::CUniMotion::subpulse");
static_assert(offsetof(::NRadEngine::CUniMotion, suborigin) == 104, "offsetof NRadEngine::CUniMotion::suborigin");
static_assert(offsetof(::NRadEngine::CUniMotion, subdestination) == 108, "offsetof NRadEngine::CUniMotion::subdestination");
static_assert(offsetof(::NRadEngine::CUniMotion, subvelocity) == 112, "offsetof NRadEngine::CUniMotion::subvelocity");
static_assert(offsetof(::NRadEngine::CUniMotion, subaccel) == 116, "offsetof NRadEngine::CUniMotion::subaccel");
static_assert(offsetof(::NRadEngine::CUniMotion, substep) == 120, "offsetof NRadEngine::CUniMotion::substep");
static_assert(offsetof(::NRadEngine::CUniMotion, subcount) == 124, "offsetof NRadEngine::CUniMotion::subcount");
static_assert(offsetof(::NRadEngine::CUniMotion, g0) == 128, "offsetof NRadEngine::CUniMotion::g0");
static_assert(offsetof(::NRadEngine::CUniMotion, g1) == 132, "offsetof NRadEngine::CUniMotion::g1");
static_assert(offsetof(::NRadEngine::CUniMotion, usem) == 136, "offsetof NRadEngine::CUniMotion::usem");
static_assert(offsetof(::NRadEngine::CUniMotion, lastr) == 140, "offsetof NRadEngine::CUniMotion::lastr");
static_assert(offsetof(::NRadEngine::CUniMotion, padding) == 141, "offsetof NRadEngine::CUniMotion::padding");

#include "engine/libs/numerics/crange.h"
inline void NRadEngine::CUniMotion::SetUMStabilityLow(const NRadEngine::CRange &r) { umstlow = r; }
inline void NRadEngine::CUniMotion::SetUMStabilityHigh(const NRadEngine::CRange &r) { umsthigh = r; }

inline unsigned int NRadEngine::CUniMotion::Moving() const { return destination != position; }
inline unsigned int NRadEngine::CUniMotion::SubMoving() const { return position != subdestination; }

inline unsigned int NRadEngine::CUniMotion::Stable() const { return phase == 0 && stability > 0.0f; }
inline void NRadEngine::CUniMotion::Stay() {
    stability -= 1.0f;
    if (stability < 0.0f)
        stability = 0.0f;
}

inline float NRadEngine::CUniMotion::Position() const { return position; }
