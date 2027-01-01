#pragma once

#include "engine/libs/os/thread/csysthreadtypes.h"
#include <stddef.h>
namespace NRadEngine {
class CLockReadWrite {
public:
    ::NRadEngine::TSysThreadSrwLock lock;
    CLockReadWrite();
    ~CLockReadWrite();
    void ReadLock();
    void WriteLock();
    unsigned int AttemptReadLock();
    unsigned int AttemptWriteLock();
    void ReadUnlock();
    void WriteUnlock();
};
}
static_assert(sizeof(::NRadEngine::CLockReadWrite) == 8, "sizeof NRadEngine::CLockReadWrite");
static_assert(offsetof(::NRadEngine::CLockReadWrite, lock) == 0, "offsetof NRadEngine::CLockReadWrite::lock");
namespace NRadEngine {
template <class L> class CWriteLockerT {
public:
    L &lock;
    CWriteLockerT(L &l) : lock(l) { lock.WriteLock(); }
    ~CWriteLockerT() { lock.WriteUnlock(); }
};
template <class L> class CReadLockerT {
public:
    L &lock;
    CReadLockerT(L &l) : lock(l) { lock.ReadLock(); }
    ~CReadLockerT() { lock.ReadUnlock(); }
};
}
