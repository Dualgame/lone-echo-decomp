#include "os/thread/csysreadwritelock.h"
#include "os/thread/csysthreadtypes.h"
#include <windows.h>

namespace NRadEngine {

void CSysReadWriteLock::Create(TSysThreadSrwLock &lock) {
    InitializeSRWLock((PSRWLOCK)&lock);
}

void CSysReadWriteLock::Destroy(TSysThreadSrwLock &) {
}

}

namespace NRadEngine {
void CSysReadWriteLock::ReadLock(TSysThreadSrwLock &lock) {
    AcquireSRWLockShared((PSRWLOCK)&lock);
}
}

namespace NRadEngine {
void CSysReadWriteLock::WriteLock(TSysThreadSrwLock &lock) {
    AcquireSRWLockExclusive((PSRWLOCK)&lock);
}
}

namespace NRadEngine {
void CSysReadWriteLock::ReadUnlock(TSysThreadSrwLock &lock) {
    ReleaseSRWLockShared((PSRWLOCK)&lock);
}
}

namespace NRadEngine {
void CSysReadWriteLock::WriteUnlock(TSysThreadSrwLock &lock) {
    ReleaseSRWLockExclusive((PSRWLOCK)&lock);
}
}
