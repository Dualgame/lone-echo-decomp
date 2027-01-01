#include "engine/libs/essentials/inspect.h"
#include "engine/libs/profile/ctimer.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/os/csystime.h"
namespace NRadEngine {
unsigned __int64 CProfileTimer::frequency = CSysTime::GetTicksPerSecond();
}

namespace NRadEngine {
static unsigned __int64 d_(unsigned __int64 now, unsigned __int64 last) {
    if (now < last)
        return now + (0xffffffffffffffffull - last) + 1;
    return now - last;
}
}

namespace NRadEngine {
unsigned __int64 CTimer::Seconds() { return MicroSeconds() / 1000000; }
}

namespace NRadEngine {
unsigned __int64 CTimer::MilliSeconds() { return MicroSeconds() / 1000; }
}
namespace NRadEngine {
static unsigned int forced = 0;
}
namespace NRadEngine {
static unsigned __int64 forcedtime = 0;
}
namespace NRadEngine {
unsigned __int64 CTimer::MicroSeconds() {
    if (forced != 0) return forcedtime;
    return CSysTime::GetInstructionCounter() * 1000000 / CSysTime::GetTicksPerSecond();
}
}

namespace NRadEngine {
unsigned __int64 CTimer::DeltaSeconds() const { const unsigned __int64 last = seconds; return Seconds() - last; }
}

namespace NRadEngine {
unsigned __int64 CTimer::DeltaMilliSeconds() const {
    const unsigned __int64 last = SavedMilliSeconds();
    return d_(MilliSeconds(), last);
}
}

namespace NRadEngine {
unsigned __int64 CTimer::DeltaMicroSeconds() const { const unsigned __int64 last = microsecs; return MicroSeconds() - last; }
}

namespace NRadEngine {
float CTimer::DeltaSecondsF() const { return (float)DeltaMilliSeconds() * 0.001f; }
}

namespace NRadEngine {
unsigned __int64 CProfileTimer::Delta() const { const unsigned __int64 start = counter; return Sample() - start; }
}
