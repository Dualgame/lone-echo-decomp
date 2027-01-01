#include "simulation/cclock.h"
#include "numerics/cmath.h"
#include "os/thread/csysthread.h"
#include "essentials/callocatorselect.h"
#include "profile/ctimer.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {
CClock::CClock()
    : totaltimeus(0), unpausedtimeus(0), timescale(1.0f), timedelta(0.033f), timedeltainv(30.3f), realtimedelta(0.0f), unclampedrealtimedelta(0.0f),
      presleepdelta(0.0f), flags(0), maxelapsedus(10000000), timedeltaus(0), realtimedeltaus(0), unclampedrealtimedeltaus(0), unclampedtimedeltaus(0),
      presleepdeltaus(0), fixedstepamt(33333), singlestepsize(33333), savedmaxelapsedus(10000000) {
    timer.RememberMilliSeconds();
    timer.RememberMicroSeconds();
}
}

namespace NRadEngine {

void CClock::HeartbeatBefore() {
    unsigned __int64 elapsed;
    unsigned int settimer = false;

    if (flags.True(2)) {
        elapsed = flags.True(4) ? singlestepsize : 0;
        flags.Clear(4);
    } else {
        if (flags.True(0x10)) {
            presleepdeltaus = timer.DeltaMicroSeconds();
            presleepdelta = presleepdeltaus * 0.000001f;
            if (presleepdeltaus < fixedstepamt) {
                CSysThread::PrecisionSleep(fixedstepamt - presleepdeltaus);
                if (flags.True(8)) {
                    timer.microsecs += fixedstepamt;
                    settimer = true;
                }
            }
        }
        elapsed = flags.True(8) ? fixedstepamt : timer.DeltaMicroSeconds();
    }
    if (!settimer)
        timer.microsecs = CTimer::MicroSeconds();
    unclampedrealtimedeltaus = elapsed;
    unclampedrealtimedelta = unclampedrealtimedeltaus * 0.000001f;
    unclampedtimedeltaus = (unsigned __int64)CMath::Round(unclampedrealtimedeltaus * timescale);
    elapsed = CMath::Min(maxelapsedus, elapsed);
    CSystemAllocatorSelect s_;
    timedeltaus = CMath::Min(maxelapsedus, (unsigned __int64)CMath::Round(elapsed * timescale));
    timedelta = timedeltaus * 0.000001f;
    timedeltainv = 1.0f / timedelta;
    realtimedeltaus = elapsed;
    realtimedelta = realtimedeltaus * 0.000001f;
    totaltimeus += timedeltaus;
    if (!flags.True(1))
        unpausedtimeus += timedeltaus;
}

}
