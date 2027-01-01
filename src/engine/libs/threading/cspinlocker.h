#pragma once
#include "threading/cspinlock.h"

namespace NRadEngine {

class CSpinLockPtr;

class CSpinLocker {
public:
    CSpinLock &lock;
    unsigned int unlock;
    unsigned int condition;
    CSpinLocker(CSpinLock &l, unsigned int u, unsigned int c) : lock(l) {
        condition = c;
        unlock = u;
        if (c) {
            if (unlock)
                lock.Unlock();
            else
                lock.Lock();
        }
    }
    inline CSpinLocker(CSpinLockPtr &l, unsigned int u, unsigned int c);
    ~CSpinLocker() {
        if (condition) {
            if (unlock)
                lock.Lock();
            else
                lock.Unlock();
        }
    }
    unsigned int Condition() const { return condition; }
    CSpinLock &Lock() { return lock; }
};
static_assert(sizeof(::NRadEngine::CSpinLocker) == 16, "sizeof NRadEngine::CSpinLocker");

}
