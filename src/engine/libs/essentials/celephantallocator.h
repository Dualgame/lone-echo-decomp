#pragma once

#include "engine/libs/essentials/callocator.h"
#include "engine/libs/threading/clockfreequeue.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CElephantAllocator; }
namespace Elephant { class cHeap; }
namespace Elephant { class cHeapNonIntrusive; }
namespace NRadEngine { template <class T0> class CConsumerTask; }
namespace NRadEngine { class CElephantDeferredFree; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SElephantHeapSettings; }
namespace NRadEngine { struct SAllocatorStats; }
namespace NRadEngine { class CSpinLockPtr; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine {
class CElephantDeferredFree {
public:
    ::NRadEngine::CElephantAllocator * allocator;
    const void * memory;
    unsigned __int64 aligned;
    CElephantDeferredFree();
    CElephantDeferredFree(::NRadEngine::CElephantAllocator *, const void *, unsigned __int64);
    void Consume();
};
}
static_assert(sizeof(::NRadEngine::CElephantDeferredFree) == 24, "sizeof NRadEngine::CElephantDeferredFree");
static_assert(offsetof(::NRadEngine::CElephantDeferredFree, allocator) == 0, "offsetof NRadEngine::CElephantDeferredFree::allocator");
static_assert(offsetof(::NRadEngine::CElephantDeferredFree, memory) == 8, "offsetof NRadEngine::CElephantDeferredFree::memory");
static_assert(offsetof(::NRadEngine::CElephantDeferredFree, aligned) == 16, "offsetof NRadEngine::CElephantDeferredFree::aligned");
namespace NRadEngine {
class CElephantAllocator : public ::NRadEngine::CAllocator {
public:
    ::Elephant::cHeap * heap;
    ::Elephant::cHeapNonIntrusive * niheap;
    void *memory;
    unsigned __int64 size;
    unsigned int resizable;
    unsigned int padding;
    ::NRadEngine::CSpinLockPtr lock;
private:
    static ::NRadEngine::CConsumerTask<::NRadEngine::CElephantDeferredFree> deferredtask;
public:
    CElephantAllocator(void *);
    CElephantAllocator();
    virtual ~CElephantAllocator();
    void *Memory();
    void Initialize(::NRadEngine::CAllocator *, void *, unsigned __int64, const char *, const ::NRadEngine::SElephantHeapSettings &);
    void Shutdown();
    virtual void *Alloc(unsigned __int64);
    virtual void *ReAlloc(const void *, unsigned __int64);
    virtual void *Calloc(unsigned __int64, unsigned __int64);
    virtual void *ReCalloc(const void *, unsigned __int64, unsigned __int64);
    virtual void *AllocAligned(unsigned __int64, unsigned __int64);
    virtual void Free(const void *);
    virtual void FreeAligned(const void *);
    void DirectFree(const void *);
    void DirectFreeAligned(const void *);
    virtual unsigned __int64 Used() const;
    virtual unsigned __int64 Available() const;
    virtual void Stats(::NRadEngine::SAllocatorStats &) const;
    virtual void WriteAllocations() const;
    unsigned int Resizable() const;
    virtual unsigned __int64 AllocationSize(const void *) const;
    virtual unsigned int MemIsInAllocator(const void *, unsigned __int64) const;
    virtual unsigned int IsElephantAllocator() const;
    ::Elephant::cHeap * Heap();
    ::Elephant::cHeapNonIntrusive * NIHeap();
    ::NRadEngine::CSpinLockPtr & Lock();
    static ::NRadEngine::CConsumerTask<::NRadEngine::CElephantDeferredFree> & DeferredFree();
};
}
static_assert(sizeof(::NRadEngine::CElephantAllocator) == 104, "sizeof NRadEngine::CElephantAllocator");
static_assert(offsetof(::NRadEngine::CElephantAllocator, heap) == 48, "offsetof NRadEngine::CElephantAllocator::heap");
static_assert(offsetof(::NRadEngine::CElephantAllocator, niheap) == 56, "offsetof NRadEngine::CElephantAllocator::niheap");
static_assert(offsetof(::NRadEngine::CElephantAllocator, memory) == 64, "offsetof NRadEngine::CElephantAllocator::memory");
static_assert(offsetof(::NRadEngine::CElephantAllocator, size) == 72, "offsetof NRadEngine::CElephantAllocator::size");
static_assert(offsetof(::NRadEngine::CElephantAllocator, resizable) == 80, "offsetof NRadEngine::CElephantAllocator::resizable");
static_assert(offsetof(::NRadEngine::CElephantAllocator, padding) == 84, "offsetof NRadEngine::CElephantAllocator::padding");
static_assert(offsetof(::NRadEngine::CElephantAllocator, lock) == 88, "offsetof NRadEngine::CElephantAllocator::lock");
typedef ::NRadEngine::CConsumerTask<::NRadEngine::CElephantDeferredFree> NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree;
namespace NRadEngine {
template <> class CConsumerTask<::NRadEngine::CElephantDeferredFree> {
public:
    volatile __int64 active;
    ::NRadEngine::TTaskGroup * taskgroup;
    ::NRadEngine::CLockFreeQueue<::NRadEngine::CElephantDeferredFree> entries;
    const char * name;
    unsigned __int64 threadid;
private:
    static void Task_Consumer(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
public:
    CConsumerTask();
    void Initialize(unsigned __int64, const char *);
    void Shutdown();
    void Start();
    void StopAndSync();
    unsigned int Append(const ::NRadEngine::CElephantDeferredFree &);
    unsigned int IsRunning() const;
};
}
static_assert(sizeof(::NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree) == 376, "sizeof NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree, active) == 0, "offsetof NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree::active");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree, taskgroup) == 8, "offsetof NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree::taskgroup");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree, entries) == 16, "offsetof NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree::entries");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree, name) == 360, "offsetof NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree::name");
static_assert(offsetof(::NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree, threadid) == 368, "offsetof NRadEngine_CConsumerTask_NRadEngine_CElephantDeferredFree::threadid");

#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/threading/cthreaddata.h"
namespace NRadEngine {
inline void *CElephantAllocator::Memory() { return memory; }
inline CElephantDeferredFree::CElephantDeferredFree(CElephantAllocator *a, const void *p, unsigned __int64 n) : allocator(a), memory(p), aligned(n) {}
inline unsigned int CConsumerTask<CElephantDeferredFree>::IsRunning() const { return active == 1; }
inline unsigned int CConsumerTask<CElephantDeferredFree>::Append(const CElephantDeferredFree &entry) {
    CThreadData<CTaskKernel, 0> kernel;
    return kernel.Valid() && kernel->CoreID() == threadid && active == 1 && entries.Enqueue(entry);
}
}

namespace NRadEngine {
inline unsigned int CElephantAllocator::Resizable() const { return resizable; }
}

inline NRadEngine::CConsumerTask<NRadEngine::CElephantDeferredFree> &NRadEngine::CElephantAllocator::DeferredFree() { return deferredtask; }

#include "engine/libs/os/csysheap.h"
namespace NRadEngine {
struct SElephantHeapSettings;
CElephantAllocator *CreateElephantAllocator(void *, unsigned __int64, ESysHeapType, const char *, void *, const SElephantHeapSettings &);
void DestroyElephantAllocator(CAllocator &);
}

namespace NRadEngine {
inline CConsumerTask<CElephantDeferredFree>::CConsumerTask() : active(0), taskgroup(0), name(0), threadid(static_cast<unsigned __int64>(-1)) {}
}

namespace NRadEngine {
inline CElephantAllocator::CElephantAllocator(void *lockmemory)
    : heap(nullptr), niheap(nullptr), memory(nullptr), size(0), resizable(0), padding(0), lock(lockmemory) {}
}
