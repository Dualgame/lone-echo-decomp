#pragma once

namespace NRadEngine {
class CSysFiber {
public:
    static void *CurrentFiberID();
    static void *CurrentFiberContext();
    static void *CreateFiber(void (*)(void *), void *);
    static void DestroyFiber(void *);
    static void Resume(void *);
    static void Suspend();
    static void SwitchToFiber(void *);
};
}
static_assert(sizeof(::NRadEngine::CSysFiber) == 1, "sizeof NRadEngine::CSysFiber");
