#include "types.h"
#include "os/thread/csysthread.h"
#include "essentials/memorytypes.h"
#include "threading/cspinlock.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocator.h"
#include "essentials/csharedallocator.h"
#include "engine/libs/essentials/inspect.h"
#include "essentials/csharedmemorylock.h"

namespace NRadEngine {

CSharedAllocator::CSharedAllocator()
    : iface(nullptr), handle(nullptr)
{
}

}
namespace NRadEngine {

CSharedAllocator::~CSharedAllocator()
{
    Shutdown();
}

}

namespace NRadEngine {
void CSharedAllocator::Initialize(CAllocator *parent_, void *base, unsigned __int64 size, const char *name, CAllocator *dbgalloc)
{
    (void)dbgalloc;
    CAllocator::Initialize(parent_, name);
    iface = &CMemoryContext::DefaultSharedAllocator();
    if (iface->create) {
        CSharedMemoryLock l_;
        handle = iface->create(base, size, name);
    }
}
}
namespace NRadEngine {
void CSharedAllocator::Shutdown()
{
    if (iface->destroy) {
        CSharedMemoryLock l_;
        iface->destroy(handle);
    }
    CAllocator::Shutdown();
    iface = nullptr;
}
}

namespace NRadEngine {

void *CSharedAllocator::Alloc(unsigned __int64 size)
{
    CSharedMemoryLock l_;
    void *mem = iface->alloc(handle, size);
    return mem;
}

}

namespace NRadEngine {
void *CSharedAllocator::ReAlloc(const void *memory, unsigned __int64 size)
{
    CSharedMemoryLock l_;
    void *mem = iface->realloc(handle, memory, size);
    return mem;
}
}

namespace NRadEngine {
void *CSharedAllocator::Calloc(unsigned __int64 num, unsigned __int64 size)
{
    CSharedMemoryLock l_;
    void *mem = iface->calloc(handle, num, size);
    return mem;
}
}

namespace NRadEngine {
void *CSharedAllocator::ReCalloc(const void *memory, unsigned __int64 num, unsigned __int64 size)
{
    CSharedMemoryLock l_;
    void *mem = iface->recalloc(handle, memory, num, size);
    return mem;
}
}

namespace NRadEngine {
void *CSharedAllocator::AllocAligned(unsigned __int64 alignment, unsigned __int64 size)
{
    CSharedMemoryLock l_;
    void *mem = iface->allocaligned(handle, alignment, size);
    return mem;
}
}

namespace NRadEngine {
void CSharedAllocator::Free(const void *memory)
{
    CSharedMemoryLock l_;
    iface->free(handle, memory);
}
}

namespace NRadEngine {
void CSharedAllocator::FreeAligned(const void *memory)
{
    CSharedMemoryLock l_;
    iface->freealigned(handle, memory);
}
}

namespace NRadEngine {
unsigned __int64 CSharedAllocator::Used() const
{
    if (iface->memused)
        return iface->memused(handle);
    return 0;
}
}
namespace NRadEngine {

unsigned __int64 CSharedAllocator::Available() const
{
    return 0;
}
}

namespace NRadEngine {
void CSharedAllocator::Stats(SAllocatorStats &stats) const
{
    if (iface->stats)
        iface->stats(handle, &stats);
}
}
namespace NRadEngine {
void CSharedAllocator::WriteAllocations() const
{
    if (iface->writeallocations) {
        CSharedMemoryLock l_;
        iface->writeallocations(handle, nullptr, 0, label);
    }
}
}
