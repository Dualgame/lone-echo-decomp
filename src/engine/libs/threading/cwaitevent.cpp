#include "engine/libs/threading/cwaitevent.h"
#include "engine/libs/os/thread/csysthread.h"

namespace NRadEngine {
void CWaitEvent::Initialize(unsigned int startsignaled, unsigned int manualreset) { CSysThread::CreateWaitEvent(h, startsignaled, manualreset); }
}

void NRadEngine::CWaitEvent::Shutdown() {
    if (Initialized()) {
        CSysThread::DestroyWaitEvent(h);
        h = 0;
    }
}

namespace NRadEngine {
unsigned int CWaitEvent::WaitOnEvent(unsigned __int64 timeoutms) { return CSysThread::WaitOnEvent(h, timeoutms); }
}

namespace NRadEngine {
void CWaitEvent::SignalEvent() { CSysThread::SignalWaitEvent(h); }
}
