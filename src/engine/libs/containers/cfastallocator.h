#pragma once

#include "engine/libs/essentials/callocator.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SPhFsPool; }
namespace NRadEngine { struct SAllocatorStats; }
namespace NRadEngine {
class CFastAllocator : public ::NRadEngine::CAllocator {
public:
    struct SDetails;
    struct SDetails {
    public:
        unsigned __int64 rawblocks;
        unsigned __int64 mpools;
        unsigned __int64 frompow2;
        unsigned __int64 topow2;
        unsigned __int64 pow2count;
        unsigned int bused[24];
        unsigned int bfree[24];
        unsigned int bpeak[24];
        unsigned int bover[24];
        SDetails();
    };
    unsigned int pools[24];
    unsigned __int64 frompow2;
    unsigned __int64 topow2;
    unsigned __int64 pow2count;
    void *mem;
    unsigned __int64 memsize;
    unsigned __int64 rawc;
    char zerob[16];
    ::NRadEngine::CAllocator * rawa;
    ::NRadEngine::CSpinLockPtr lock;
    ::NRadEngine::CFastAllocator::SDetails dstats;
protected:
    ::NRadEngine::SPhFsPool * Pool(unsigned __int64);
    const ::NRadEngine::SPhFsPool * Pool(unsigned __int64) const;
    void *AllocateBlock(unsigned __int64);
    void FreeBlock(const void *);
    unsigned __int64 BlockSize(const void *) const;
public:
    CFastAllocator();
    virtual ~CFastAllocator();
    static unsigned __int64 CalculateTotalSize(unsigned __int64, unsigned __int64, unsigned __int64 (&)[24]);
    void Setup(::NRadEngine::CAllocator *, const char *, unsigned __int64, unsigned __int64, const unsigned __int64 (&)[24]);
    void Reset();
    unsigned int IsReady() const;
    virtual void *Alloc(unsigned __int64);
    virtual void *ReAlloc(const void *, unsigned __int64);
    virtual void *Calloc(unsigned __int64, unsigned __int64);
    virtual void *ReCalloc(const void *, unsigned __int64, unsigned __int64);
    virtual void *AllocAligned(unsigned __int64, unsigned __int64);
    virtual void Free(const void *);
    virtual void FreeAligned(const void *);
    unsigned __int64 LiveAllocations() const;
    unsigned __int64 RawBlocks() const;
    virtual unsigned __int64 Used() const;
    virtual unsigned __int64 Available() const;
    unsigned __int64 Overhead() const;
    virtual void Stats(::NRadEngine::SAllocatorStats &) const;
    virtual void WriteAllocations() const;
    void UpdateDetailedStats();
    void ResetDetailedStatsPeak();
    const ::NRadEngine::CFastAllocator::SDetails & DetailedStats() const;
    virtual unsigned __int64 AllocationSize(const void *) const;
};
}
static_assert(sizeof(::NRadEngine::CFastAllocator) == 656, "sizeof NRadEngine::CFastAllocator");
static_assert(offsetof(::NRadEngine::CFastAllocator, pools) == 48, "offsetof NRadEngine::CFastAllocator::pools");
static_assert(offsetof(::NRadEngine::CFastAllocator, frompow2) == 144, "offsetof NRadEngine::CFastAllocator::frompow2");
static_assert(offsetof(::NRadEngine::CFastAllocator, topow2) == 152, "offsetof NRadEngine::CFastAllocator::topow2");
static_assert(offsetof(::NRadEngine::CFastAllocator, pow2count) == 160, "offsetof NRadEngine::CFastAllocator::pow2count");
static_assert(offsetof(::NRadEngine::CFastAllocator, mem) == 168, "offsetof NRadEngine::CFastAllocator::mem");
static_assert(offsetof(::NRadEngine::CFastAllocator, memsize) == 176, "offsetof NRadEngine::CFastAllocator::memsize");
static_assert(offsetof(::NRadEngine::CFastAllocator, rawc) == 184, "offsetof NRadEngine::CFastAllocator::rawc");
static_assert(offsetof(::NRadEngine::CFastAllocator, zerob) == 192, "offsetof NRadEngine::CFastAllocator::zerob");
static_assert(offsetof(::NRadEngine::CFastAllocator, rawa) == 208, "offsetof NRadEngine::CFastAllocator::rawa");
static_assert(offsetof(::NRadEngine::CFastAllocator, lock) == 216, "offsetof NRadEngine::CFastAllocator::lock");
static_assert(offsetof(::NRadEngine::CFastAllocator, dstats) == 232, "offsetof NRadEngine::CFastAllocator::dstats");
static_assert(sizeof(::NRadEngine::CFastAllocator::SDetails) == 424, "sizeof NRadEngine::CFastAllocator::SDetails");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, rawblocks) == 0, "offsetof NRadEngine::CFastAllocator::SDetails::rawblocks");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, mpools) == 8, "offsetof NRadEngine::CFastAllocator::SDetails::mpools");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, frompow2) == 16, "offsetof NRadEngine::CFastAllocator::SDetails::frompow2");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, topow2) == 24, "offsetof NRadEngine::CFastAllocator::SDetails::topow2");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, pow2count) == 32, "offsetof NRadEngine::CFastAllocator::SDetails::pow2count");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, bused) == 40, "offsetof NRadEngine::CFastAllocator::SDetails::bused");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, bfree) == 136, "offsetof NRadEngine::CFastAllocator::SDetails::bfree");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, bpeak) == 232, "offsetof NRadEngine::CFastAllocator::SDetails::bpeak");
static_assert(offsetof(::NRadEngine::CFastAllocator::SDetails, bover) == 328, "offsetof NRadEngine::CFastAllocator::SDetails::bover");
