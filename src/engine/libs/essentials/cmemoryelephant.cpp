#include <JRSMemory.h>
#include <stdio.h>
#include <new>
#include "types.h"
#include "essentials/padding.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "essentials/memorytypes.h"
#include "essentials/cmemoryelephant.h"
#include "os/csysheap.h"
#include "threading/cspinlock.h"
#include "threading/cspinlocker.h"
namespace NRadEngine {
static void *MemoryManagerDefaultAllocatorCB(unsigned __int64 sz, void *) {
    return CSysHeap::Alloc(sz, eSystemHeap, 0x200000, 0);
}
}

namespace NRadEngine {
static void MemoryManagerDefaultFreeCB(void *freemem, unsigned __int64 sz) {
    CSysHeap::Free(freemem, sz);
}
}

namespace NRadEngine {
static unsigned __int64 MemoryManagerDefaultSystemPageSizeCB() {
    return 0x200000;
}
}
namespace NRadEngine {

static void MemoryManagerHeapSystemCB(Elephant::cHeap *, void *, unsigned __int64, char) {}
}
namespace NRadEngine {
static void MemoryManagerNIHeapSystemCB(Elephant::cHeapNonIntrusive *, void *, unsigned __int64, char) {}
}
namespace NRadEngine {

static void ElephantLogText(const char *text) {
    (void)text;
}
}

namespace NRadEngine {
static void ElephantReportError(const char *message, unsigned int errorid) {
    static unsigned int printmemoryallocations;
    printf("Elephant reports error %u: %s\n", errorid, message);
    if (printmemoryallocations)
        Elephant::cMemoryManager::Get().ReportAll(0);
}
}
namespace NRadEngine {

static void ElephantLogToFile(void *, int, const char *, char) {}
}

namespace NRadEngine {

static __declspec(align(64)) char gElephantLock[sizeof(CSpinLock)];
static char gAllocatorInterface[sizeof(SSharedAllocatorInterface)];
static char gElephantManager[sizeof(Elephant::cMemoryManager)];
static unsigned int gInitialized;
static unsigned int gResizableMode;

static void *InternalAllocate(Elephant::cHeap *heap, void *memory, unsigned __int64 size, unsigned __int64 alignment) {
    static unsigned int reportstats = 0;
    if (reportstats)
        Elephant::cMemoryManager::Get().ReportStatistics(0);
    static unsigned int printallocations = 0;
    if (printallocations)
        Elephant::cMemoryManager::Get().ReportAll(0);
    unsigned __int64 minsize = heap->GetMinAllocationSize();
    size = (size + minsize - 1) & ~(minsize - 1);
    if (alignment < 16 || alignment == ~0ull)
        alignment = 16;
    if (memory)
        return heap->ReAllocateMemory(memory, size, (unsigned int)alignment, 0, 0, 0);
    return heap->AllocateMemory(size, (unsigned int)alignment, 0, 0, 0);
}

static void *InternalAllocate(Elephant::cHeapNonIntrusive *heap, void *memory, unsigned __int64 size, unsigned __int64 alignment) {
    static unsigned int reportstats = 0;
    if (reportstats)
        Elephant::cMemoryManager::Get().ReportStatistics(0);
    static unsigned int printallocations = 0;
    if (printallocations)
        Elephant::cMemoryManager::Get().ReportAll(0);
    unsigned __int64 minsize = heap->GetMinAllocationSize();
    size = (size + minsize - 1) & ~(minsize - 1);
    if (alignment < 16 || alignment == ~0ull)
        alignment = 16;
    if (memory)
        heap->FreeMemory(memory, 0, 0, 0);
    return heap->AllocateMemory(size, (unsigned int)alignment, 0, 0, 0);
}

void *CMemoryElephant::Alloc(Elephant::cHeap *heap, unsigned __int64 size) {
    if (size)
        return InternalAllocate(heap, 0, size, 0);
    return 0;
}

void *CMemoryElephant::ReAlloc(Elephant::cHeap *heap, const void *memory, unsigned __int64 size) {
    if (!memory)
        return Alloc(heap, size);
    if (!size) {
        Free(heap, memory);
        return 0;
    }
    return InternalAllocate(heap, (void *)memory, size, 0);
}

void *CMemoryElephant::Calloc(Elephant::cHeap *heap, unsigned __int64 num, unsigned __int64 size) {
    unsigned __int64 total = num * size;
    void *memory = Alloc(heap, total);
    CMemory::Fill(memory, 0, total);
    return memory;
}

void *CMemoryElephant::ReCalloc(Elephant::cHeap *heap, const void *memory, unsigned __int64 num, unsigned __int64 size) {
    if (!memory)
        return Calloc(heap, num, size);
    unsigned __int64 total = num * size;
    unsigned __int64 oldsize = AllocationSize(memory);
    void *newmemory = ReAlloc(heap, memory, total);
    if (oldsize < total)
        CMemory::Fill((char *)newmemory + oldsize, 0, total - oldsize);
    return newmemory;
}

void *CMemoryElephant::AllocAligned(Elephant::cHeap *heap, unsigned __int64 alignment, unsigned __int64 size) {
    if (size)
        return InternalAllocate(heap, 0, size, alignment >= 16 ? alignment : 16);
    return 0;
}

void CMemoryElephant::Free(Elephant::cHeap *heap, const void *memory) {
    if (memory)
        heap->FreeMemory((void *)memory, 0, 0, 0);
}

void CMemoryElephant::FreeAligned(Elephant::cHeap *heap, const void *memory) {
    if (memory)
        heap->FreeMemory((void *)memory, 0, 0, 0);
}

void *CMemoryElephant::Alloc(Elephant::cHeapNonIntrusive *heap, unsigned __int64 size) {
    if (size)
        return InternalAllocate(heap, 0, size, 0);
    return 0;
}

void *CMemoryElephant::ReAlloc(Elephant::cHeapNonIntrusive *heap, const void *memory, unsigned __int64 size) {
    if (!memory)
        return Alloc(heap, size);
    if (!size) {
        Free(heap, memory);
        return 0;
    }
    return InternalAllocate(heap, (void *)memory, size, 0);
}

void *CMemoryElephant::Calloc(Elephant::cHeapNonIntrusive *heap, unsigned __int64 num, unsigned __int64 size) {
    unsigned __int64 total = num * size;
    void *memory = Alloc(heap, total);
    CMemory::Fill(memory, 0, total);
    return memory;
}

void *CMemoryElephant::ReCalloc(Elephant::cHeapNonIntrusive *heap, const void *memory, unsigned __int64 num, unsigned __int64 size) {
    if (!memory)
        return Calloc(heap, num, size);
    unsigned __int64 total = num * size;
    unsigned __int64 oldsize = AllocationSize(memory);
    void *newmemory = ReAlloc(heap, memory, total);
    if (oldsize < total)
        CMemory::Fill((char *)newmemory + oldsize, 0, total - oldsize);
    return newmemory;
}

void *CMemoryElephant::AllocAligned(Elephant::cHeapNonIntrusive *heap, unsigned __int64 alignment, unsigned __int64 size) {
    if (size)
        return InternalAllocate(heap, 0, size, alignment >= 16 ? alignment : 16);
    return 0;
}

void CMemoryElephant::Free(Elephant::cHeapNonIntrusive *heap, const void *memory) {
    if (memory)
        heap->FreeMemory((void *)memory, 0, 0, 0);
}

void CMemoryElephant::FreeAligned(Elephant::cHeapNonIntrusive *heap, const void *memory) {
    if (memory)
        heap->FreeMemory((void *)memory, 0, 0, 0);
}

Elephant::cHeap *CMemoryElephant::CreateHeap(void *base, unsigned __int64 size, const char *name, const SElephantHeapSettings &options) {
    Elephant::cHeap::sHeapDetails details;
    details.systemAllocator = MemoryManagerDefaultAllocatorCB;
    details.systemFree = MemoryManagerDefaultFreeCB;
    details.systemPageSize = MemoryManagerDefaultSystemPageSizeCB;
    details.systemOpCallback = MemoryManagerHeapSystemCB;
    details.bResizeable = options.allowresize != 0;
    CSpinLocker l_(*(CSpinLock *)gElephantLock, 0, 1);
    Elephant::cHeap *heap;
    if (base) {
        details.bHeapIsSelfManaged = 1;
        details.bAllowDestructionWithAllocations = 1;
        details.bAllowNotEnoughSpaceReturn = options.allowoom != 0;
        heap = Elephant::cMemoryManager::Get().CreateHeap(base, size, name, &details);
    } else {
        heap = Elephant::cMemoryManager::Get().CreateHeap(size, name, &details);
    }
    return heap;
}

}
namespace NRadEngine {
Elephant::cHeapNonIntrusive *CMemoryElephant::CreateNIHeap(void *base, Elephant::cHeap *parent, unsigned __int64 size, const char *name,
                                                         const SElephantHeapSettings &options) {
    Elephant::cHeapNonIntrusive::sHeapDetails details;
    details.systemAllocator = MemoryManagerDefaultAllocatorCB;
    details.systemFree = MemoryManagerDefaultFreeCB;
    details.systemPageSize = MemoryManagerDefaultSystemPageSizeCB;
    details.systemOpCallback = MemoryManagerNIHeapSystemCB;
    CSpinLocker l_(*(CSpinLock *)gElephantLock, 0, 1);
    Elephant::cHeapNonIntrusive *heap;
    if (base) {
        details.bAllowDestructionWithAllocations = options.allowleaking != 0;
        details.bAllowNotEnoughSpaceReturn = options.allowoom != 0;
        heap = Elephant::cMemoryManager::Get().CreateNonIntrusiveHeap(base, size, parent, name, &details);
    } else {
        heap = Elephant::cMemoryManager::Get().CreateNonIntrusiveHeap(size, parent, name, &details);
    }
    return heap;
}
}

namespace NRadEngine {
template <class T> static void GetStats(T *heap, SAllocatorStats &stats) {
    stats.beginaddress = heap->GetAddress();
    stats.used = heap->GetMemoryUsed();
    stats.free = heap->GetTotalFreeMemory();
    stats.numallocations = heap->GetNumberOfAllocations();
    stats.maxused = heap->GetMemoryUsedMaximum();
    stats.maxnumallocations = heap->GetNumberOfAllocationsMaximum();
    stats.largestfragmentsize = heap->GetSizeOfLargestFragment();
    stats.size = heap->GetSize();
    stats.maxallowedallocationsize = heap->GetMaxAllocationSize();
    stats.minallowedallocationsize = heap->GetMinAllocationSize();
    stats.defaultalignment = heap->GetDefaultAlignment();
    stats.name = heap->GetName();
}
}

namespace NRadEngine {

void CMemoryElephant::DestroyHeap(Elephant::cHeap *heap) {
    CSpinLocker l_(*(CSpinLock *)gElephantLock, 0, 1);
    if (heap && !Elephant::cMemoryManager::Get().DestroyHeap(heap))
        heap->ReportAll(0);
}

void CMemoryElephant::DestroyHeap(Elephant::cHeapNonIntrusive *heap) {
    CSpinLocker l_(*(CSpinLock *)gElephantLock, 0, 1);
    if (heap && !Elephant::cMemoryManager::Get().DestroyNonIntrusiveHeap(heap))
        heap->ReportAll(0);
}

void CMemoryElephant::WriteAllocations(Elephant::cHeap *, void *, unsigned __int64, const char *) {
    Elephant::cMemoryManager::Get().ReportAll(0);
}

unsigned __int64 CMemoryElephant::MemoryUsed(Elephant::cHeap *heap) {
    return heap->GetMemoryUsed();
}

unsigned __int64 CMemoryElephant::MemoryUsed(Elephant::cHeapNonIntrusive *heap) {
    return heap->GetMemoryUsed();
}

unsigned __int64 CMemoryElephant::MemoryAvailable(Elephant::cHeap *heap) {
    return heap->GetTotalFreeMemory();
}

unsigned __int64 CMemoryElephant::MemoryAvailable(Elephant::cHeapNonIntrusive *heap) {
    return heap->GetTotalFreeMemory();
}

void CMemoryElephant::Stats(Elephant::cHeap *heap, SAllocatorStats &stats) {
    GetStats(heap, stats);
}

void CMemoryElephant::Stats(Elephant::cHeapNonIntrusive *heap, SAllocatorStats &stats) {
    GetStats(heap, stats);
}
unsigned __int64 CMemoryElephant::AllocationSize(const void *memory) {
    return Elephant::cMemoryManager::Get().SizeofAllocation((void *)memory);
}
unsigned int CMemoryElephant::ResizableMode() {
    return gResizableMode;
}
static void * ElephantAlloc_(void *handle, unsigned __int64 size) {
    return CMemoryElephant::Alloc((Elephant::cHeap *)handle, size);
}
static void * ElephantReAlloc_(void *handle, const void *memory, unsigned __int64 size) {
    return CMemoryElephant::ReAlloc((Elephant::cHeap *)handle, memory, size);
}
static void * ElephantCalloc_(void *handle, unsigned __int64 num, unsigned __int64 size) {
    return CMemoryElephant::Calloc((Elephant::cHeap *)handle, num, size);
}
static void * ElephantReCalloc_(void *handle, const void *memory, unsigned __int64 num, unsigned __int64 size) {
    return CMemoryElephant::ReCalloc((Elephant::cHeap *)handle, memory, num, size);
}
static void * ElephantAllocAligned_(void *handle, unsigned __int64 alignment, unsigned __int64 size) {
    return CMemoryElephant::AllocAligned((Elephant::cHeap *)handle, alignment, size);
}

static void ElephantFree_(void *handle, const void *memory) {
    CMemoryElephant::FreeAligned((Elephant::cHeap *)handle, memory);
}
static void ElephantFreeAligned_(void *handle, const void *memory) {
    CMemoryElephant::FreeAligned((Elephant::cHeap *)handle, memory);
}
static void * ElephantCreateHeap_(void *memory, unsigned __int64 size, const char *name) {
    return CMemoryElephant::CreateHeap(memory, size, name, SElephantHeapSettings());
}
static void ElephantDestroyHeap_(void *handle) {
    CMemoryElephant::DestroyHeap((Elephant::cHeap *)handle);
}
static void ElephantWriteAllocations_(void *handle, void *buffer, unsigned __int64 size, const char *filename) {
    CMemoryElephant::WriteAllocations((Elephant::cHeap *)handle, buffer, size, filename);
}

static unsigned __int64 ElephantMemoryUsed_(void *handle) {
    return CMemoryElephant::MemoryUsed((Elephant::cHeap *)handle);
}

static void ElephantStats_(void *handle, SAllocatorStats *stats) {
    GetStats((Elephant::cHeap *)handle, *stats);
}
void CMemoryElephant::Initialize(unsigned int resizablemode) {
    Elephant::cMemoryManager::Set(new (gElephantManager) Elephant::cMemoryManager);
    new (gElephantLock) CSpinLock;
    Elephant::cMemoryManager::InitializeAllocationCallbacks(MemoryManagerDefaultAllocatorCB, MemoryManagerDefaultFreeCB,
                                                            MemoryManagerDefaultSystemPageSizeCB);
    Elephant::cMemoryManager::InitializeCallbacks(ElephantLogText, ElephantReportError, ElephantLogToFile);
    gResizableMode = resizablemode;
    Elephant::cMemoryManager::Get().Initialize(resizablemode ? ~0ull : 0x800000, 0, 0, 0);
    new (gAllocatorInterface) SSharedAllocatorInterface;
    SSharedAllocatorInterface &iface = *reinterpret_cast<SSharedAllocatorInterface *>(gAllocatorInterface);
    iface.alloc = ElephantAlloc_;
    iface.realloc = ElephantReAlloc_;
    iface.calloc = ElephantCalloc_;
    iface.recalloc = ElephantReCalloc_;
    iface.allocaligned = ElephantAllocAligned_;
    iface.free = ElephantFree_;
    iface.freealigned = ElephantFreeAligned_;
    iface.create = ElephantCreateHeap_;
    iface.destroy = ElephantDestroyHeap_;
    iface.writeallocations = ElephantWriteAllocations_;
    iface.memused = ElephantMemoryUsed_;
    iface.stats = ElephantStats_;
    Elephant::cMemoryManager::Get().UserInitializePostFeatures();
    gInitialized = 1;
}

}

namespace NRadEngine {
void CMemoryElephant::Shutdown() {
    if (gInitialized) {
        Elephant::cMemoryManager::Get().Destroy();
        Elephant::cMemoryManager::Get().~cMemoryManager();
        Elephant::cMemoryManager::Set(0);
        gInitialized = 0;
    }
}
}
