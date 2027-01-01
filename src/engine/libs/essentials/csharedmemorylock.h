#pragma once
#include "threading/cspinlocker.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {
class CSharedMemoryLock {
public:
    CSpinLocker locker;
    CSharedMemoryLock() : locker(CMemoryContext::Lock(), 0, 1) {}
    ~CSharedMemoryLock() {}
};
static_assert(sizeof(::NRadEngine::CSharedMemoryLock) == 16, "sizeof NRadEngine::CSharedMemoryLock");
}
