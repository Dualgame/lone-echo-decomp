#pragma once

#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine {
class CParticle {
public:
    float age;
    float lifei;
    float imass;
    float scale;
    float r;
    float g;
    float b;
    float a;
    ::NRadEngine::C2Vector uvmin;
    ::NRadEngine::C2Vector uvmax;
    float uvscale;
    float uvangle;
    float conservepos;
    float conserverot;
    ::NRadEngine::CQuaternion agv;
    CParticle();
    ~CParticle();
    float Age() const;
    float AgeS() const;
    float TotalLifeS() const;
    float TotalLifeS_() const;
    float InitialInverseMass() const;
    float InitialScale() const;
    float InitialRed() const;
    float InitialGreen() const;
    float InitialBlue() const;
    float InitialAlpha() const;
    const ::NRadEngine::C2Vector & InitialUVMin() const;
    const ::NRadEngine::C2Vector & InitialUVMax() const;
    float InitialUVScale() const;
    float InitialUVAngle() const;
    const ::NRadEngine::CQuaternion & InitialAngVel() const;
};
}
static_assert(sizeof(::NRadEngine::CParticle) == 80, "sizeof NRadEngine::CParticle");
static_assert(offsetof(::NRadEngine::CParticle, age) == 0, "offsetof NRadEngine::CParticle::age");
static_assert(offsetof(::NRadEngine::CParticle, lifei) == 4, "offsetof NRadEngine::CParticle::lifei");
static_assert(offsetof(::NRadEngine::CParticle, imass) == 8, "offsetof NRadEngine::CParticle::imass");
static_assert(offsetof(::NRadEngine::CParticle, scale) == 12, "offsetof NRadEngine::CParticle::scale");
static_assert(offsetof(::NRadEngine::CParticle, r) == 16, "offsetof NRadEngine::CParticle::r");
static_assert(offsetof(::NRadEngine::CParticle, g) == 20, "offsetof NRadEngine::CParticle::g");
static_assert(offsetof(::NRadEngine::CParticle, b) == 24, "offsetof NRadEngine::CParticle::b");
static_assert(offsetof(::NRadEngine::CParticle, a) == 28, "offsetof NRadEngine::CParticle::a");
static_assert(offsetof(::NRadEngine::CParticle, uvmin) == 32, "offsetof NRadEngine::CParticle::uvmin");
static_assert(offsetof(::NRadEngine::CParticle, uvmax) == 40, "offsetof NRadEngine::CParticle::uvmax");
static_assert(offsetof(::NRadEngine::CParticle, uvscale) == 48, "offsetof NRadEngine::CParticle::uvscale");
static_assert(offsetof(::NRadEngine::CParticle, uvangle) == 52, "offsetof NRadEngine::CParticle::uvangle");
static_assert(offsetof(::NRadEngine::CParticle, conservepos) == 56, "offsetof NRadEngine::CParticle::conservepos");
static_assert(offsetof(::NRadEngine::CParticle, conserverot) == 60, "offsetof NRadEngine::CParticle::conserverot");
static_assert(offsetof(::NRadEngine::CParticle, agv) == 64, "offsetof NRadEngine::CParticle::agv");
