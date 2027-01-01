#pragma once
#include "os/thread/csysthread.h"
#include "essentials/padding.h"

namespace NRadEngine {

class CThreadLock {
public:
    CSysThreadMutex mutex;
    CThreadLock();
    ~CThreadLock();
    void Lock() { CSysThread::LockMutex(mutex); }
    void Unlock() { CSysThread::UnlockMutex(mutex); }
};
static_assert(sizeof(::NRadEngine::CThreadLock) == 40, "sizeof NRadEngine::CThreadLock");

class CThreadLocker {
public:
    CThreadLock *lock;
    CThreadLocker(CThreadLock &mtx);
    ~CThreadLocker();
};

class CThread {
public:
    unsigned __int64 threadhandle;
    unsigned __int64 threadid;
    volatile unsigned int running;
    volatile unsigned int complete;
    volatile unsigned int started;
    SPad<4> padding;
protected:
    virtual const char *ThreadName() const;
public:
    CThread();
    virtual ~CThread();
    void Fork(unsigned __int64);
    void Join(unsigned int);
    void WaitForCompletion();
    void Sleep(unsigned __int64);
    void YieldThread();
    void SetHighPriority();
    void SetNormalPriority();
    void SetLowPriority();
    virtual void Main() = 0;
    unsigned int Running() const;
    unsigned int Complete() const { return complete; }
    unsigned int Started() const { return started; }
    unsigned __int64 ThreadHandle() const;
    void SetRunning(unsigned int value) { running = value; }
    void SetComplete(unsigned int value) { complete = value; }
    void SetStarted(unsigned int value) { started = value; }
};
static_assert(sizeof(::NRadEngine::CThread) == 40, "sizeof NRadEngine::CThread");

}

namespace NRadEngine {
inline const char *CThread::ThreadName() const { return "CThread: Unnamed"; }
}

inline unsigned int NRadEngine::CThread::Running() const { return running; }
inline unsigned __int64 NRadEngine::CThread::ThreadHandle() const { return threadhandle; }
