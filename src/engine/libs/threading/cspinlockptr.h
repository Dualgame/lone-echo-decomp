#pragma once
#include "threading/cspinlock.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "threading/cspinlocker.h"

namespace NRadEngine {

class CSpinLockPtr {
public:
    CAllocator *allocator;
    CSpinLock *ptr;
    CSpinLockPtr(void *);
    CSpinLockPtr(CAllocator & = CMemoryContext::Current());
    void Create(CAllocator &);
    void Destroy();
    ~CSpinLockPtr() { Destroy(); }
    CSpinLock *operator->() const { return ptr; }
    CSpinLock &operator*() const { return *ptr; }
    CSpinLock *Pointer() const { return ptr; }
};

inline CSpinLocker::CSpinLocker(CSpinLockPtr &l, unsigned int u, unsigned int c) : lock(*l) {
    condition = c;
    unlock = u;
    if (c) {
        if (unlock)
            lock.Unlock();
        else
            lock.Lock();
    }
}

}
