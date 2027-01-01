#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SInterpolatedState; }
namespace NRadEngine { class CCalculateParticleDistanceTask; }
namespace NRadEngine {
class CCalculateParticleDistanceTask {
public:
    ::NRadEngine::C3Vector eyepos;
    unsigned int _pad;
    ::NRadEngine::SInterpolatedState * states;
    unsigned __int64 count;
    CCalculateParticleDistanceTask();
    static void Execute(::NRadEngine::CCalculateParticleDistanceTask &);
};
}
static_assert(sizeof(::NRadEngine::CCalculateParticleDistanceTask) == 32, "sizeof NRadEngine::CCalculateParticleDistanceTask");
static_assert(offsetof(::NRadEngine::CCalculateParticleDistanceTask, eyepos) == 0, "offsetof NRadEngine::CCalculateParticleDistanceTask::eyepos");
static_assert(offsetof(::NRadEngine::CCalculateParticleDistanceTask, _pad) == 12, "offsetof NRadEngine::CCalculateParticleDistanceTask::_pad");
static_assert(offsetof(::NRadEngine::CCalculateParticleDistanceTask, states) == 16, "offsetof NRadEngine::CCalculateParticleDistanceTask::states");
static_assert(offsetof(::NRadEngine::CCalculateParticleDistanceTask, count) == 24, "offsetof NRadEngine::CCalculateParticleDistanceTask::count");

#include "engine/libs/gs/tasks/cinterpolateparticlestatestask.h"
inline NRadEngine::CCalculateParticleDistanceTask::CCalculateParticleDistanceTask() : eyepos(0.0f), _pad(0), states(nullptr), count(0) {}
inline void NRadEngine::CCalculateParticleDistanceTask::Execute(::NRadEngine::CCalculateParticleDistanceTask &data)
{
    for (unsigned __int64 i = 0; i < data.count; ++i)
        data.states[i].distance = (data.eyepos - data.states[i].pos).SquaredMag();
}
