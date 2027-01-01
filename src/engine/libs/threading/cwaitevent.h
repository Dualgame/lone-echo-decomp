#pragma once
#include "os/thread/csysthread_win_xb1.h"

namespace NRadEngine {

class CWaitEvent {
public:
    unsigned __int64 h;
    CWaitEvent() : h(0) {}
    ~CWaitEvent() { Shutdown(); }
    void Initialize(unsigned int, unsigned int);
    void Shutdown();
    unsigned int WaitOnEvent(unsigned __int64);
    void SignalEvent();
    void ResetEvent();
    unsigned int Initialized() const { return h != 0; }
    unsigned int Signaled() const;
};
static_assert(sizeof(::NRadEngine::CWaitEvent) == 8, "sizeof NRadEngine::CWaitEvent");
static_assert(sizeof(CWaitEvent) == 8, "sizeof CWaitEvent");

}
