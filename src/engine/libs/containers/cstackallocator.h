#pragma once
#include "essentials/callocator.h"
#include "essentials/csymbol64.h"

namespace NRadEngine {
template <class T> class CSimpleTable;

class CStackAllocator : public CAllocator {
public:
    struct SAlloc {
        char *start;
        unsigned __int64 size;
        SAlloc(char *s, unsigned __int64 sz) : start(s), size(sz) {}
    };
    unsigned __int64 size;
    char *mem;
    CSimpleTable<SAlloc> *allocs;
    CAllocator *allocator;
protected:
    void RemoveLastAllocation();
public:
    CStackAllocator();
    virtual ~CStackAllocator();
    static CSymbol64 ID();
    void Init(void *, CAllocator *, CAllocator *, const unsigned __int64, const char *, const unsigned __int64);
    void Shutdown();
    char *Memory();
    const char *Memory() const;
    unsigned __int64 Size() const;
    char *DirectAlloc(unsigned __int64, unsigned __int64);
    void DirectFree(const char *, unsigned int);
    void DirectFree();
    template <class T> T *AllocConstruct(unsigned __int64);
    unsigned int CanAlloc(const unsigned __int64) const;
    virtual void *Alloc(unsigned __int64);
    virtual void *ReAlloc(const void *, unsigned __int64);
    virtual void *Calloc(unsigned __int64, unsigned __int64);
    virtual void *ReCalloc(const void *, unsigned __int64, unsigned __int64);
    virtual void *AllocAligned(unsigned __int64, unsigned __int64);
    virtual void Free(const void *);
    virtual void FreeAligned(const void *);
    virtual unsigned __int64 Used() const;
    virtual unsigned __int64 Available() const;
    virtual void Stats(SAllocatorStats &) const;
    virtual void WriteAllocations() const;
    virtual unsigned int MemIsInAllocator(const void *, unsigned __int64) const;
    unsigned __int64 Allocations() const;
    unsigned int IsTop(const void *) const;
};
static_assert(sizeof(::NRadEngine::CStackAllocator) == 80, "sizeof NRadEngine::CStackAllocator");

inline CStackAllocator::CStackAllocator() : size(0), mem(0), allocs(0), allocator(0) {}
inline char *CStackAllocator::Memory() { return mem; }
template <class T> T *CStackAllocator::AllocConstruct(unsigned __int64 count) {
    if (count == 0)
        return 0;
    T *mem = (T *)DirectAlloc(count * sizeof(T), 0);
    if (mem == 0)
        return 0;
    for (unsigned __int64 i = 0; i < count; ++i)
        new (mem + i) T();
    return mem;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CStackAllocator::ID() { return RAD_SYM("CStackAllocator"); }
