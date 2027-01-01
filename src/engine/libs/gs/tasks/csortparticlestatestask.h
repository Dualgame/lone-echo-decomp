#pragma once

#include <stddef.h>
namespace NRadEngine { struct SInterpolatedState; }
namespace NRadEngine { class CSortParticleStatesTask; }
namespace NRadEngine {
class CSortParticleStatesTask {
public:
    ::NRadEngine::SInterpolatedState * states;
    unsigned __int64 count;
    CSortParticleStatesTask();
    static void Execute(::NRadEngine::CSortParticleStatesTask &);
};
}
static_assert(sizeof(::NRadEngine::CSortParticleStatesTask) == 16, "sizeof NRadEngine::CSortParticleStatesTask");
static_assert(offsetof(::NRadEngine::CSortParticleStatesTask, states) == 0, "offsetof NRadEngine::CSortParticleStatesTask::states");
static_assert(offsetof(::NRadEngine::CSortParticleStatesTask, count) == 8, "offsetof NRadEngine::CSortParticleStatesTask::count");

#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/tasks/cinterpolateparticlestatestask.h"
inline void NRadEngine::CSortParticleStatesTask::Execute(::NRadEngine::CSortParticleStatesTask &data)
{
    if (data.count == 0)
        return;
    Sort<CompareSimpleTypes<SInterpolatedState, SInterpolatedState>, SInterpolatedState>(data.states, data.count);
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSortParticleStatesTask::CSortParticleStatesTask() : states(nullptr), count(0) {}
