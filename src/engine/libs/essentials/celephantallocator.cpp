#include "types.h"
#include "os/csysheap.h"
#include "essentials/cmemoryelephant.h"
#include "essentials/memorytypes.h"
#include "essentials/cmemorycontext.h"
#include "os/thread/csysthread.h"
#include "threading/cspinlock.h"
#include "threading/cspinlocker.h"
#include "multicore/ctaskkernel.h"
#include "threading/cthreaddata.h"
#include "essentials/callocator.h"
#include "essentials/celephantallocator.h"

namespace NRadEngine {

CConsumerTask<CElephantDeferredFree> CElephantAllocator::deferredtask;

CElephantAllocator::CElephantAllocator()
    : heap(nullptr), niheap(nullptr), memory(nullptr), size(0), resizable(0), padding(0), lock(CMemoryContext::Current())
{
}

CElephantAllocator::~CElephantAllocator()
{
    Shutdown();
}

void CElephantAllocator::Initialize(CAllocator *parentalloc, void *addr, unsigned __int64 size_, const char *label_, const SElephantHeapSettings &options)
{
    CAllocator::Initialize(parentalloc, label_);
    flags.Clear(eBypassFrees);
    if (options.allowleaking)
        flags.Set(eAllowBypassFrees);
    memory = addr;
    size = size_;
    if (!options.gpumemory) {
        heap = CMemoryElephant::CreateHeap(addr, size_, label_, options);
    } else {
        CElephantAllocator *parent_ = static_cast<CElephantAllocator *>(options.bookkeeping);
        niheap = CMemoryElephant::CreateNIHeap(addr, parent_->heap, size_, label_, options);
    }
    resizable = options.allowresize;
}

void CElephantAllocator::Shutdown()
{
    if (heap) {
        CMemoryElephant::DestroyHeap(heap);
        heap = nullptr;
    }
    if (niheap) {
        CMemoryElephant::DestroyHeap(niheap);
        niheap = nullptr;
    }
    memory = nullptr;
    CAllocator::Shutdown();
}

void *CElephantAllocator::Alloc(unsigned __int64 memsize)
{
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (heap)
        return CMemoryElephant::Alloc(heap, memsize);
    return CMemoryElephant::Alloc(niheap, memsize);
}

}
namespace NRadEngine {
void *CElephantAllocator::ReAlloc(const void *memptr, unsigned __int64 memsize)
{
    if (memptr && memsize == 0 && deferredtask.IsRunning() && deferredtask.Append(CElephantDeferredFree(this, memptr, 0)))
        return nullptr;
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (heap)
        return CMemoryElephant::ReAlloc(heap, memptr, memsize);
    return CMemoryElephant::ReAlloc(niheap, memptr, memsize);
}
}
namespace NRadEngine {

void *CElephantAllocator::Calloc(unsigned __int64 num, unsigned __int64 memsize)
{
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (heap)
        return CMemoryElephant::Calloc(heap, num, memsize);
    return CMemoryElephant::Calloc(niheap, num, memsize);
}

void *CElephantAllocator::ReCalloc(const void *memptr, unsigned __int64 num, unsigned __int64 memsize)
{
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (heap)
        return CMemoryElephant::ReCalloc(heap, memptr, num, memsize);
    return CMemoryElephant::ReCalloc(niheap, memptr, num, memsize);
}

void *CElephantAllocator::AllocAligned(unsigned __int64 alignment, unsigned __int64 memsize)
{
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (heap)
        return CMemoryElephant::AllocAligned(heap, alignment, memsize);
    return CMemoryElephant::AllocAligned(niheap, alignment, memsize);
}

}
namespace NRadEngine {
void CElephantAllocator::Free(const void *memptr)
{
    if (flags.True(eBypassFrees))
        return;
    if (deferredtask.IsRunning() && deferredtask.Append(CElephantDeferredFree(this, memptr, 0)))
        return;
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (heap)
        CMemoryElephant::Free(heap, memptr);
    else
        CMemoryElephant::Free(niheap, memptr);
}
}
namespace NRadEngine {
void CElephantAllocator::FreeAligned(const void *memptr)
{
    if (flags.True(eBypassFrees))
        return;
    if (deferredtask.IsRunning() && deferredtask.Append(CElephantDeferredFree(this, memptr, 1)))
        return;
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (heap)
        CMemoryElephant::FreeAligned(heap, memptr);
    else
        CMemoryElephant::FreeAligned(niheap, memptr);
}
}

namespace NRadEngine {

unsigned __int64 CElephantAllocator::Used() const
{
    if (heap)
        return CMemoryElephant::MemoryUsed(heap);
    return CMemoryElephant::MemoryUsed(niheap);
}

}

namespace NRadEngine {
unsigned __int64 CElephantAllocator::Available() const
{
    if (heap)
        return CMemoryElephant::MemoryAvailable(heap);
    return CMemoryElephant::MemoryAvailable(niheap);
}
}

namespace NRadEngine {
void CElephantAllocator::Stats(SAllocatorStats &stats) const
{
    if (heap)
        CMemoryElephant::Stats(heap, stats);
    else
        CMemoryElephant::Stats(niheap, stats);
}
}

namespace NRadEngine {
void CElephantAllocator::WriteAllocations() const
{
    if (heap)
        CMemoryElephant::WriteAllocations(heap, nullptr, 0, label);
}
}

namespace NRadEngine {
unsigned __int64 CElephantAllocator::AllocationSize(const void *memptr) const
{
    return CMemoryElephant::AllocationSize(memptr);
}
}

namespace NRadEngine {
unsigned int CElephantAllocator::MemIsInAllocator(const void *memory_, unsigned __int64 size_) const
{
    if (memory && size && memory_ >= memory && (const char *)memory_ + size_ <= (const char *)memory + size)
        return 1;
    return 0;
}
}
namespace NRadEngine {

unsigned int CElephantAllocator::IsElephantAllocator() const
{
    return 1;
}
}

namespace NRadEngine {
CElephantAllocator *CreateElephantAllocator(void *allocatormem, unsigned __int64 size, ESysHeapType type, const char *name, void *lockmemory, const SElephantHeapSettings &settings)
{
    CElephantAllocator *allocator = new (allocatormem) CElephantAllocator(lockmemory);
    void *memory = nullptr;
    if (!settings.allowresize)
        memory = CSysHeap::Alloc(size, type, 0, 0);
    allocator->Initialize(nullptr, memory, size, name, settings);
    return allocator;
}
}
namespace NRadEngine {
void DestroyElephantAllocator(CAllocator &allocator)
{
    CElephantAllocator &elephant = static_cast<CElephantAllocator &>(allocator);
    SAllocatorStats stats;
    elephant.Stats(stats);
    void *memory = elephant.Memory();
    elephant.~CElephantAllocator();
    CSysHeap::Free(memory, stats.size);
}
}
