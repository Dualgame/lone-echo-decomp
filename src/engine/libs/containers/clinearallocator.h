#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "essentials/callocator.h"
#include "essentials/utils.h"
#include "essentials/cmemorycontext.h"
#include "essentials/utils.h"

namespace NRadEngine {

struct SAllocatorStats;

class CLinearAllocator : public CAllocator {
public:
    char *mem;
    unsigned __int64 used;
    unsigned __int64 size;
    unsigned __int64 alignment;
    CAllocator *allocator;
    CLinearAllocator() : mem(0), used(0), size(0), alignment(0), allocator(0) {}
    ~CLinearAllocator();
    void Initialize(CAllocator &, unsigned __int64, unsigned __int64, const char *, unsigned int);
    void Initialize(void *, unsigned __int64, unsigned __int64, const char *, CAllocator *);
    void Shutdown();
    CAllocator *Allocator() const { return allocator; }
    void Detach(CAllocator *&, void *&, unsigned __int64 &);
    void *DirectAlloc(unsigned __int64 memsize) {
        memsize = alignment ? align(memsize, alignment) : memsize;
        unsigned __int64 oldused = used;
        if (memsize > size - used) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Linear allocator %s is out of memory (used: %llu, available: %llu, requested: %llu)",
                                Label(), used, Available(), memsize); } while (0);
            __debugbreak();
            return 0;
        }
        used = oldused + memsize;
        return mem + oldused;
    }
    void DirectFree(const void *);
    void FreeAll() { RAD_ASSERT(numallocs == 0); used = 0; }

    void Reset() { used = 0; }
    virtual void *Alloc(unsigned __int64);
    virtual void *ReAlloc(const void *, unsigned __int64);
    virtual void *Calloc(unsigned __int64, unsigned __int64);
    virtual void *ReCalloc(const void *, unsigned __int64, unsigned __int64);
    virtual void *AllocAligned(unsigned __int64, unsigned __int64);
    virtual void Free(const void *);
    virtual void FreeAligned(const void *);
    virtual unsigned __int64 Used() const { return used; }
    virtual unsigned __int64 Available() const { return size - used; }
    virtual void Stats(SAllocatorStats &) const;
    virtual void WriteAllocations() const;
    virtual unsigned int MemIsInAllocator(const void *, unsigned __int64) const;
    void *Memory() { return mem; }
    unsigned int MemWithinBounds(const void *memory_, unsigned __int64 size_) const {
        if (mem && size) {
            const char *begin = mem;
            const char *end = mem + size;
            return (const char *)memory_ >= begin && (const char *)memory_ + size_ <= end;
        }
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::CLinearAllocator) == 88, "sizeof NRadEngine::CLinearAllocator");

inline CLinearAllocator::~CLinearAllocator() {
    Shutdown();
}

}
