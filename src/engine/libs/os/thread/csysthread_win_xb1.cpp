#include <windows.h>
#undef CreateMutex
#undef CreateSemaphore
#include "os/thread/csysthread_win_xb1.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {

extern const unsigned __int64 kThreadStackSize;

struct tagTHREADNAME_INFO {
    DWORD dwType;
    LPCSTR szName;
    DWORD dwThreadID;
    DWORD dwFlags;
};

static void SetThreadName(DWORD dwThreadID, const char *szThreadName) {
    tagTHREADNAME_INFO info;
    info.dwType = 0x1000;
    info.szName = szThreadName;
    info.dwThreadID = dwThreadID;
    info.dwFlags = 0;

    __try {
        RaiseException(0x406D1388, 0, sizeof(info) / sizeof(DWORD), (const ULONG_PTR *)&info);
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER
                                                                 : EXCEPTION_CONTINUE_EXECUTION) {
    }
}

void CSysThread::SpinSleep(unsigned __int64 usec) {
    LARGE_INTEGER freq;
    LARGE_INTEGER start;
    QueryPerformanceCounter(&start);
    QueryPerformanceFrequency(&freq);
    SpinSleep(start.QuadPart, freq.QuadPart, freq.QuadPart * usec / 1000000);
}
void CSysThread::Sleep(unsigned __int64 msec) {
    ::Sleep((DWORD)msec);
}

void CSysThread::SpinSleep(unsigned __int64 start, unsigned __int64 freq, unsigned __int64 waitticks) {
    const unsigned __int64 kMinYieldTicks = freq * 100 / 1000000;
    unsigned __int64 elapsedticks;
    do {
        LARGE_INTEGER end;
        QueryPerformanceCounter(&end);
        elapsedticks = end.QuadPart - start;
        if (elapsedticks + kMinYieldTicks < waitticks)
            YieldThread();
    } while (elapsedticks < waitticks);
}

void CSysThread::SetLowPriority(const unsigned __int64 &thread) {
    SetThreadPriority((HANDLE)thread, THREAD_PRIORITY_LOWEST);
}

}

namespace NRadEngine {
void CSysThread::YieldThread() {
    ::Sleep(0);
}
}

namespace NRadEngine {
void CSysThread::SetAffinityMask(const unsigned __int64 &thread, unsigned __int64 affinity) {
    SetThreadAffinityMask((HANDLE)thread, affinity);
}
}

namespace NRadEngine {
void CSysThread::CreateMutex(CSysThreadMutex &mutex) {
    InitializeCriticalSectionEx((CRITICAL_SECTION *)&mutex, 100, CRITICAL_SECTION_NO_DEBUG_INFO);
}
}

namespace NRadEngine {
void CSysThread::DestroyMutex(CSysThreadMutex &mutex) {
    DeleteCriticalSection((CRITICAL_SECTION *)&mutex);
}
}

namespace NRadEngine {
void CSysThread::LockMutex(CSysThreadMutex &mutex) {
    EnterCriticalSection((CRITICAL_SECTION *)&mutex);
}
}

namespace NRadEngine {
unsigned int CSysThread::TryLockMutex(CSysThreadMutex &mutex) {
    return TryEnterCriticalSection((CRITICAL_SECTION *)&mutex);
}
}

namespace NRadEngine {
void CSysThread::UnlockMutex(CSysThreadMutex &mutex) {
    LeaveCriticalSection((CRITICAL_SECTION *)&mutex);
}
}

namespace NRadEngine {
unsigned int CSysThread::CreateNamedMutex(unsigned __int64 &mutex, const char *name, unsigned int wait) {
    unsigned int success;
    mutex = 0;
    do {
        mutex = (unsigned __int64)CreateMutexA(NULL, TRUE, name);
        success = mutex && GetLastError() != ERROR_ALREADY_EXISTS;
        if (mutex && !success)
            CloseNamedMutex(mutex);
    } while (wait && !success);
    return success;
}
}

namespace NRadEngine {
void CSysThread::CloseNamedMutex(unsigned __int64 &mutex) {
    UnlockNamedMutex(mutex);
    CloseHandle((HANDLE)mutex);
}
}

namespace NRadEngine {
void CSysThread::UnlockNamedMutex(unsigned __int64 &mutex) {
    ReleaseMutex((HANDLE)mutex);
}
}

namespace NRadEngine {
void CSysThread::CreateCondition(unsigned __int64 &condvar) {
    InitializeConditionVariable((CONDITION_VARIABLE *)&condvar);
}
}
namespace NRadEngine {

void CSysThread::DestroyCondition(unsigned __int64 &condvar) {
    (void)condvar;
}
}

namespace NRadEngine {
unsigned int CSysThread::WaitCondition(unsigned __int64 &condvar, CSysThreadMutex &mutex, unsigned __int64 msec) {
    return SleepConditionVariableCS((CONDITION_VARIABLE *)&condvar, (CRITICAL_SECTION *)&mutex,
                                    msec == (unsigned __int64)-1 ? INFINITE : (DWORD)msec) != 0;
}
}

namespace NRadEngine {
void CSysThread::SignalConditionAll(unsigned __int64 &condvar) {
    WakeAllConditionVariable((CONDITION_VARIABLE *)&condvar);
}
}

namespace NRadEngine {
void CSysThread::CreateWaitEvent(unsigned __int64 &handle, unsigned int startsignaled, unsigned int manualreset) {
    handle = (unsigned __int64)CreateEventA(NULL, manualreset, startsignaled, NULL);
}
}

namespace NRadEngine {
void CSysThread::DestroyWaitEvent(unsigned __int64 handle) {
    CloseHandle((HANDLE)handle);
}
}

namespace NRadEngine {
unsigned int CSysThread::WaitOnEvent(unsigned __int64 handle, unsigned __int64 timeoutms) {
    timeoutms = timeoutms == (unsigned __int64)-1 ? INFINITE : (DWORD)timeoutms;
    return WaitForSingleObject((HANDLE)handle, (DWORD)timeoutms) == WAIT_OBJECT_0;
}
}

namespace NRadEngine {
void CSysThread::SignalWaitEvent(unsigned __int64 handle) {
    SetEvent((HANDLE)handle);
}
}
namespace NRadEngine {

void CSysThread::GenerateThread(unsigned __int64 &thread, unsigned __int64 &id, __int64 (*callback)(void *), void *data,
                                const char *name, unsigned __int64 stacksize) {
    if (!stacksize)
        stacksize = kThreadStackSize;
    thread = (unsigned __int64)CreateThread(NULL, stacksize, (LPTHREAD_START_ROUTINE)callback, data, 0, (DWORD *)&id);
    SetThreadName((DWORD)id, name);
}
}

namespace NRadEngine {
__int64 CSysThread::WaitForThreadToEnd(const unsigned __int64 &thread) {
    return WaitForSingleObject((HANDLE)thread, INFINITE);
}
}

namespace NRadEngine {
void CSysThread::CloseThread(const unsigned __int64 &thread) {
    WaitForThreadToEnd(thread);
    CloseHandle((HANDLE)thread);
}
}

namespace NRadEngine {
void CSysThread::GetCurThreadId(unsigned __int64 &threadid) {
    threadid = GetCurrentThreadId();
}
}

namespace NRadEngine {
int CSysThread::CreateTLS() {
    return TlsAlloc();
}
}

namespace NRadEngine {
void CSysThread::DestroyTLS(int handle) {
    TlsFree(handle);
}
}

namespace NRadEngine {
void CSysThread::SetTLS(int handle, void *data) {
    TlsSetValue(handle, data);
}
}

namespace NRadEngine {
void *CSysThread::GetTLS(int handle) {
    return TlsGetValue(handle);
}
}
