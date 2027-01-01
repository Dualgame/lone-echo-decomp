#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SInterpolatedState; }
namespace NRadEngine { class CParticleState; }
namespace NRadEngine { class CInterpolateParticleStatesTask; }
namespace NRadEngine {
struct SInterpolatedState {
public:
    ::NRadEngine::C3Vector pos;
    unsigned int color;
    float scale;
    float distance;
    ::NRadEngine::C2Vector uvmin;
    ::NRadEngine::C2Vector uvmax;
    float uvscale;
    float uvangle;
    ::NRadEngine::CQuaternion ori;
    float age;
    unsigned int operator==(const ::NRadEngine::SInterpolatedState &) const;
    unsigned int operator>(const ::NRadEngine::SInterpolatedState &) const;
};
}
static_assert(sizeof(::NRadEngine::SInterpolatedState) == 68, "sizeof NRadEngine::SInterpolatedState");
static_assert(offsetof(::NRadEngine::SInterpolatedState, pos) == 0, "offsetof NRadEngine::SInterpolatedState::pos");
static_assert(offsetof(::NRadEngine::SInterpolatedState, color) == 12, "offsetof NRadEngine::SInterpolatedState::color");
static_assert(offsetof(::NRadEngine::SInterpolatedState, scale) == 16, "offsetof NRadEngine::SInterpolatedState::scale");
static_assert(offsetof(::NRadEngine::SInterpolatedState, distance) == 20, "offsetof NRadEngine::SInterpolatedState::distance");
static_assert(offsetof(::NRadEngine::SInterpolatedState, uvmin) == 24, "offsetof NRadEngine::SInterpolatedState::uvmin");
static_assert(offsetof(::NRadEngine::SInterpolatedState, uvmax) == 32, "offsetof NRadEngine::SInterpolatedState::uvmax");
static_assert(offsetof(::NRadEngine::SInterpolatedState, uvscale) == 40, "offsetof NRadEngine::SInterpolatedState::uvscale");
static_assert(offsetof(::NRadEngine::SInterpolatedState, uvangle) == 44, "offsetof NRadEngine::SInterpolatedState::uvangle");
static_assert(offsetof(::NRadEngine::SInterpolatedState, ori) == 48, "offsetof NRadEngine::SInterpolatedState::ori");
static_assert(offsetof(::NRadEngine::SInterpolatedState, age) == 64, "offsetof NRadEngine::SInterpolatedState::age");
namespace NRadEngine {
class CInterpolateParticleStatesTask {
public:
    float interpolation;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::SInterpolatedState * states;
    const ::NRadEngine::CTable<::NRadEngine::CParticleState> * particles;
    CInterpolateParticleStatesTask(const ::NRadEngine::CTable<::NRadEngine::CParticleState> *);
    CInterpolateParticleStatesTask(float, ::NRadEngine::SInterpolatedState *, const ::NRadEngine::CTable<::NRadEngine::CParticleState> *);
    static void Execute(::NRadEngine::CInterpolateParticleStatesTask &);
};
}
static_assert(sizeof(::NRadEngine::CInterpolateParticleStatesTask) == 24, "sizeof NRadEngine::CInterpolateParticleStatesTask");
static_assert(offsetof(::NRadEngine::CInterpolateParticleStatesTask, interpolation) == 0, "offsetof NRadEngine::CInterpolateParticleStatesTask::interpolation");
static_assert(offsetof(::NRadEngine::CInterpolateParticleStatesTask, _pad) == 4, "offsetof NRadEngine::CInterpolateParticleStatesTask::_pad");
static_assert(offsetof(::NRadEngine::CInterpolateParticleStatesTask, states) == 8, "offsetof NRadEngine::CInterpolateParticleStatesTask::states");
static_assert(offsetof(::NRadEngine::CInterpolateParticleStatesTask, particles) == 16, "offsetof NRadEngine::CInterpolateParticleStatesTask::particles");

inline unsigned int NRadEngine::SInterpolatedState::operator>(const SInterpolatedState &o) const { return distance < o.distance; }

inline NRadEngine::CInterpolateParticleStatesTask::CInterpolateParticleStatesTask(const ::NRadEngine::CTable<::NRadEngine::CParticleState> *a0) : interpolation(0.0f), _pad(0), states(nullptr), particles(a0) {}

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/simulation/particles/cparticlestate.h"
namespace NRadEngine {
inline void CInterpolateParticleStatesTask::Execute(CInterpolateParticleStatesTask &data)
{
    RAD_ASSERT(0.0f <= data.interpolation && data.interpolation <= 1.0f);
    RAD_ASSERT(data.states != 0);
    RAD_ASSERT(data.particles != 0);
    RAD_ASSERT((data.particles->Used() % 2) == 0);
    SInterpolatedState *state = data.states;
    const CTable<CParticleState> &particles = *data.particles;
    const unsigned __int64 count = data.particles->Used();
    for (unsigned __int64 i = 0; i < count; i += 2) {
        const float t = data.interpolation;
        const CParticleState &from = particles[i];
        const CParticleState &to = particles[i + 1];
        state->pos = C3Vector::Lerp(t, from.pos, to.pos);
        state->color = CImVector(CMath::Lerp(t, from.col.r, to.col.r), CMath::Lerp(t, from.col.g, to.col.g), CMath::Lerp(t, from.col.b, to.col.b), CMath::Lerp(t, from.col.a, to.col.a));
        state->scale = CMath::Lerp(t, from.scale, to.scale);
        state->uvscale = CMath::Lerp(t, from.uvscale, to.uvscale);
        state->uvangle = CMath::Lerp(t, from.uvangle, to.uvangle);
        state->uvmin = C3Vector::Lerp(t, from.uvmin, to.uvmin);
        state->uvmax = C3Vector::Lerp(t, from.uvmax, to.uvmax);
        state->ori = CQuaternion::Slerp(t, from.ori, to.ori);
        state->age = CMath::Lerp(t, from.age, to.age);
        ++state;
    }
}
}
