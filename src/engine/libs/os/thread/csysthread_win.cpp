#include "engine/libs/essentials/inspect.h"
#include "os/thread/csysthread.h"
#include <windows.h>

namespace NRadEngine {

}
namespace NRadEngine {
void CSysThread::PrecisionSleep(unsigned __int64 usec) {

    if (usec == 0) {
        YieldThread();
        return;
    }

    LARGE_INTEGER start;
    LARGE_INTEGER freq;
    LARGE_INTEGER end;
    LARGE_INTEGER wait;
    QueryPerformanceCounter(&start);
    QueryPerformanceFrequency(&freq);
    const unsigned __int64 waitticks = freq.QuadPart * usec / 1000000;

    if (usec < 2000) {
        SpinSleep(start.QuadPart, freq.QuadPart, waitticks);
        return;
    }
    HANDLE timer = CreateWaitableTimerA(nullptr, TRUE, nullptr);
    if (!timer) {
        SpinSleep(start.QuadPart, freq.QuadPart, waitticks);
        return;
    }

    const unsigned __int64 kMaxSleepTicks = freq.QuadPart * 2000ull / 1000000;
    wait.QuadPart = -1;

    QueryPerformanceCounter(&end);

    while ((unsigned __int64)(end.QuadPart - start.QuadPart) + kMaxSleepTicks <= waitticks) {

        if (!SetWaitableTimerEx(timer, &wait, 0, nullptr, nullptr, nullptr, 0))
            break;

        WaitForSingleObject(timer, 2);
        QueryPerformanceCounter(&end);
    }
    CloseHandle(timer);

    SpinSleep(start.QuadPart, freq.QuadPart, waitticks);
}
}
namespace NRadEngine {

}
