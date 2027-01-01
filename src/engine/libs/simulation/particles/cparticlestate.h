#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cimvector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { class CParticleState; }
namespace NRadEngine {
class CParticleState {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::CImVector col;
    float imass;
    float scale;
    ::NRadEngine::C2Vector uvmin;
    ::NRadEngine::C2Vector uvmax;
    float uvscale;
    float uvangle;
    ::NRadEngine::CQuaternion ori;
    float age;
    ::NRadEngine::CFlagsT<unsigned int,1> states;
    CParticleState();
    ~CParticleState();
    unsigned int Collided() const;
    void SetCollided(unsigned int);
    void LinearComb(float, const ::NRadEngine::CParticleState &, const ::NRadEngine::CParticleState &, const ::NRadEngine::CFlagsT<unsigned int,1> &);
};
}
static_assert(sizeof(::NRadEngine::CParticleState) == 72, "sizeof NRadEngine::CParticleState");
static_assert(offsetof(::NRadEngine::CParticleState, pos) == 0, "offsetof NRadEngine::CParticleState::pos");
static_assert(offsetof(::NRadEngine::CParticleState, col) == 12, "offsetof NRadEngine::CParticleState::col");
static_assert(offsetof(::NRadEngine::CParticleState, imass) == 16, "offsetof NRadEngine::CParticleState::imass");
static_assert(offsetof(::NRadEngine::CParticleState, scale) == 20, "offsetof NRadEngine::CParticleState::scale");
static_assert(offsetof(::NRadEngine::CParticleState, uvmin) == 24, "offsetof NRadEngine::CParticleState::uvmin");
static_assert(offsetof(::NRadEngine::CParticleState, uvmax) == 32, "offsetof NRadEngine::CParticleState::uvmax");
static_assert(offsetof(::NRadEngine::CParticleState, uvscale) == 40, "offsetof NRadEngine::CParticleState::uvscale");
static_assert(offsetof(::NRadEngine::CParticleState, uvangle) == 44, "offsetof NRadEngine::CParticleState::uvangle");
static_assert(offsetof(::NRadEngine::CParticleState, ori) == 48, "offsetof NRadEngine::CParticleState::ori");
static_assert(offsetof(::NRadEngine::CParticleState, age) == 64, "offsetof NRadEngine::CParticleState::age");
static_assert(offsetof(::NRadEngine::CParticleState, states) == 68, "offsetof NRadEngine::CParticleState::states");

inline unsigned int NRadEngine::CParticleState::Collided() const { return states.True(1); }
inline void NRadEngine::CParticleState::SetCollided(unsigned int a0) { states.SetTo(1, a0); }
