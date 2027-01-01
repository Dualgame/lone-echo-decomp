#include "engine/libs/threading/clockreadwrite.h"
#include "engine/libs/os/thread/csysreadwritelock.h"
namespace NRadEngine {
CLockReadWrite::CLockReadWrite() { CSysReadWriteLock::Create(lock); }
CLockReadWrite::~CLockReadWrite() { CSysReadWriteLock::Destroy(lock); }
void CLockReadWrite::ReadLock() { CSysReadWriteLock::ReadLock(lock); }
void CLockReadWrite::WriteLock() { CSysReadWriteLock::WriteLock(lock); }
void CLockReadWrite::ReadUnlock() { CSysReadWriteLock::ReadUnlock(lock); }
void CLockReadWrite::WriteUnlock() { CSysReadWriteLock::WriteUnlock(lock); }
}
