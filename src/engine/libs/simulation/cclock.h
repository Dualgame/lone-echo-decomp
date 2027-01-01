#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/centity.h"
#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine {
class CClock : public ::NRadEngine::CEntity {
public:
    ::NRadEngine::CTimer timer;
    unsigned __int64 totaltimeus;
    unsigned __int64 unpausedtimeus;
    float timescale;
    float timedelta;
    float timedeltainv;
    float realtimedelta;
    float unclampedrealtimedelta;
    float presleepdelta;
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    unsigned __int64 maxelapsedus;
    unsigned __int64 timedeltaus;
    unsigned __int64 realtimedeltaus;
    unsigned __int64 unclampedrealtimedeltaus;
    unsigned __int64 unclampedtimedeltaus;
    unsigned __int64 presleepdeltaus;
    unsigned __int64 fixedstepamt;
    unsigned __int64 singlestepsize;
    unsigned __int64 savedmaxelapsedus;
    CClock();
    virtual ~CClock();
    void Reset();
    virtual void HeartbeatBefore();
    void SetTimeScale(float);
    void SetFixedTimeStep(unsigned int, unsigned __int64, unsigned int);
    void WaitForTimeStep(unsigned int, unsigned __int64);
    void SetMaxElapsedUS(unsigned __int64);
    unsigned __int64 TotalTime() const;
    unsigned __int64 TotalUnpausedTime() const;
    float TotalTimeSeconds() const;
    float TotalUnpausedTimeSeconds() const;
    float CurTimeScale() const;
    float TimeDelta() const;
    float InverseDelta() const;
    unsigned __int64 TimeDeltaUs() const;
    float RealTimeDelta() const;
    unsigned __int64 RealTimeDeltaUs() const;
    float UnclampedRealTimeDelta() const;
    unsigned __int64 UnclampedRealTimeDeltaUs() const;
    unsigned __int64 UnclampedTimeDeltaUs() const;
    float PreSleepTimeDelta() const;
    unsigned __int64 PreSleepTimeDeltaUs() const;
    unsigned int UsingFixedTimeStep() const;
    unsigned int WaitingForTimeStep() const;
    unsigned __int64 TimeStepUs() const;
    unsigned int Paused() const;
    void SetPaused(unsigned int);
    unsigned __int64 SingleStepSize() const;
    unsigned int SingleStepping() const;
    void SetSingleStepSize(unsigned __int64);
    void SetSingleStepping(unsigned int);
    void SingleStep();
};
}
static_assert(sizeof(::NRadEngine::CClock) == 160, "sizeof NRadEngine::CClock");
static_assert(offsetof(::NRadEngine::CClock, timer) == 8, "offsetof NRadEngine::CClock::timer");
static_assert(offsetof(::NRadEngine::CClock, totaltimeus) == 40, "offsetof NRadEngine::CClock::totaltimeus");
static_assert(offsetof(::NRadEngine::CClock, unpausedtimeus) == 48, "offsetof NRadEngine::CClock::unpausedtimeus");
static_assert(offsetof(::NRadEngine::CClock, timescale) == 56, "offsetof NRadEngine::CClock::timescale");
static_assert(offsetof(::NRadEngine::CClock, timedelta) == 60, "offsetof NRadEngine::CClock::timedelta");
static_assert(offsetof(::NRadEngine::CClock, timedeltainv) == 64, "offsetof NRadEngine::CClock::timedeltainv");
static_assert(offsetof(::NRadEngine::CClock, realtimedelta) == 68, "offsetof NRadEngine::CClock::realtimedelta");
static_assert(offsetof(::NRadEngine::CClock, unclampedrealtimedelta) == 72, "offsetof NRadEngine::CClock::unclampedrealtimedelta");
static_assert(offsetof(::NRadEngine::CClock, presleepdelta) == 76, "offsetof NRadEngine::CClock::presleepdelta");
static_assert(offsetof(::NRadEngine::CClock, flags) == 80, "offsetof NRadEngine::CClock::flags");
static_assert(offsetof(::NRadEngine::CClock, maxelapsedus) == 88, "offsetof NRadEngine::CClock::maxelapsedus");
static_assert(offsetof(::NRadEngine::CClock, timedeltaus) == 96, "offsetof NRadEngine::CClock::timedeltaus");
static_assert(offsetof(::NRadEngine::CClock, realtimedeltaus) == 104, "offsetof NRadEngine::CClock::realtimedeltaus");
static_assert(offsetof(::NRadEngine::CClock, unclampedrealtimedeltaus) == 112, "offsetof NRadEngine::CClock::unclampedrealtimedeltaus");
static_assert(offsetof(::NRadEngine::CClock, unclampedtimedeltaus) == 120, "offsetof NRadEngine::CClock::unclampedtimedeltaus");
static_assert(offsetof(::NRadEngine::CClock, presleepdeltaus) == 128, "offsetof NRadEngine::CClock::presleepdeltaus");
static_assert(offsetof(::NRadEngine::CClock, fixedstepamt) == 136, "offsetof NRadEngine::CClock::fixedstepamt");
static_assert(offsetof(::NRadEngine::CClock, singlestepsize) == 144, "offsetof NRadEngine::CClock::singlestepsize");
static_assert(offsetof(::NRadEngine::CClock, savedmaxelapsedus) == 152, "offsetof NRadEngine::CClock::savedmaxelapsedus");
namespace NRadEngine {
inline float CClock::TotalTimeSeconds() const { return totaltimeus * 0.000001f; }
}

namespace NRadEngine {
inline float CClock::TimeDelta() const { return timedelta; }
inline unsigned __int64 CClock::TimeDeltaUs() const { return timedeltaus; }
}

namespace NRadEngine {
inline void CClock::SetFixedTimeStep(unsigned int enabled, unsigned __int64 deltaus, unsigned int wait) {
    flags.SetTo(8, enabled);
    if (enabled)
        fixedstepamt = deltaus;
    flags.SetTo(0x10, enabled && wait);
}
}

inline float NRadEngine::CClock::TotalUnpausedTimeSeconds() const { return unpausedtimeus * 0.000001f; }

inline NRadEngine::CClock::~CClock() {}

inline float NRadEngine::CClock::CurTimeScale() const { return timescale; }
inline float NRadEngine::CClock::InverseDelta() const { return timedeltainv; }
inline unsigned int NRadEngine::CClock::Paused() const { return flags.True(1); }
inline float NRadEngine::CClock::RealTimeDelta() const { return realtimedelta; }
inline unsigned __int64 NRadEngine::CClock::RealTimeDeltaUs() const { return realtimedeltaus; }
inline void NRadEngine::CClock::SetMaxElapsedUS(unsigned __int64 a0) { maxelapsedus = a0; }
inline void NRadEngine::CClock::SetPaused(unsigned int a0) { flags.SetTo(1, a0); }
inline void NRadEngine::CClock::SetTimeScale(float a0) { timescale = a0; }
inline unsigned __int64 NRadEngine::CClock::TotalTime() const { return totaltimeus; }
inline unsigned __int64 NRadEngine::CClock::TotalUnpausedTime() const { return unpausedtimeus; }
