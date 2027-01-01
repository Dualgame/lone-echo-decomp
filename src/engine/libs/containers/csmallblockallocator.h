#pragma once

#include "engine/libs/essentials/callocator.h"
#include <stddef.h>
namespace NRadEngine { class CSpinLock; }
namespace NRadEngine { struct SDynamicSBA; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SAllocatorStats; }
namespace NRadEngine { class CStringTable; }
namespace NRadEngine {
class CSmallBlockAllocator : public ::NRadEngine::CAllocator {
public:
    ::NRadEngine::CSpinLock * sbalock;
    ::NRadEngine::SDynamicSBA * __restrict sba;
    unsigned __int64 maxallocationsize;
    CSmallBlockAllocator();
    virtual ~CSmallBlockAllocator();
    void Initialize(::NRadEngine::CAllocator *, const char *, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);
    void Shutdown();
    virtual void *Alloc(unsigned __int64);
    virtual void *ReAlloc(const void *, unsigned __int64);
    virtual void *Calloc(unsigned __int64, unsigned __int64);
    virtual void *ReCalloc(const void *, unsigned __int64, unsigned __int64);
    virtual void *AllocAligned(unsigned __int64, unsigned __int64);
    virtual void Free(const void *);
    virtual void FreeAligned(const void *);
    virtual unsigned __int64 Used() const;
    virtual unsigned __int64 Available() const;
    virtual void Stats(::NRadEngine::SAllocatorStats &) const;
    virtual void LogStats(::NRadEngine::CStringTable &) const;
    virtual void WriteAllocations() const;
};
}
static_assert(sizeof(::NRadEngine::CSmallBlockAllocator) == 72, "sizeof NRadEngine::CSmallBlockAllocator");
static_assert(offsetof(::NRadEngine::CSmallBlockAllocator, sbalock) == 48, "offsetof NRadEngine::CSmallBlockAllocator::sbalock");
static_assert(offsetof(::NRadEngine::CSmallBlockAllocator, sba) == 56, "offsetof NRadEngine::CSmallBlockAllocator::sba");
static_assert(offsetof(::NRadEngine::CSmallBlockAllocator, maxallocationsize) == 64, "offsetof NRadEngine::CSmallBlockAllocator::maxallocationsize");

namespace NRadEngine {
inline CSmallBlockAllocator::CSmallBlockAllocator() : sbalock(0), sba(0) {}
}

namespace NRadEngine {
inline unsigned __int64 CSmallBlockAllocator::Available() const { return 0; }
inline unsigned __int64 CSmallBlockAllocator::Used() const { return 0; }
}
