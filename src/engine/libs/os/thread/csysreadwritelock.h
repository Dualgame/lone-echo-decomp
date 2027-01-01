#pragma once

namespace NRadEngine { struct TSysThreadSrwLock; }
namespace NRadEngine {
class CSysReadWriteLock {
public:
    static void Create(::NRadEngine::TSysThreadSrwLock &);
    static void Destroy(::NRadEngine::TSysThreadSrwLock &);
    static void ReadLock(::NRadEngine::TSysThreadSrwLock &);
    static void WriteLock(::NRadEngine::TSysThreadSrwLock &);
    static unsigned int AttemptReadLock(::NRadEngine::TSysThreadSrwLock &);
    static unsigned int AttemptWriteLock(::NRadEngine::TSysThreadSrwLock &);
    static void ReadUnlock(::NRadEngine::TSysThreadSrwLock &);
    static void WriteUnlock(::NRadEngine::TSysThreadSrwLock &);
};
}
static_assert(sizeof(::NRadEngine::CSysReadWriteLock) == 1, "sizeof NRadEngine::CSysReadWriteLock");
