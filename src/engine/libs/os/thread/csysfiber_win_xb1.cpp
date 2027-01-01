#include "os/thread/csysfiber.h"
#include <windows.h>

namespace NRadEngine {

static __declspec(thread) void *gThreadFiberID;

void *CSysFiber::CurrentFiberID() {
    if (!gThreadFiberID)
        return 0;

    void *fiberid = GetCurrentFiber();
    if (fiberid == gThreadFiberID)
        return 0;

    return fiberid;
}

void *CSysFiber::CurrentFiberContext() { return GetFiberData(); }

void *CSysFiber::CreateFiber(void (*func)(void *), void *context) {
    if (!gThreadFiberID)
        gThreadFiberID = ConvertThreadToFiber(0);

    return ::CreateFiber(0, (LPFIBER_START_ROUTINE)func, context);
}

void CSysFiber::DestroyFiber(void *fiberid) { DeleteFiber(fiberid); }

void CSysFiber::Resume(void *fiberid) { ::SwitchToFiber(fiberid); }

void CSysFiber::Suspend() { ::SwitchToFiber(gThreadFiberID); }

}
