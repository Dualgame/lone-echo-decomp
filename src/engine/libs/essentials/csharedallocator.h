#pragma once

#include "engine/libs/essentials/callocator.h"
#include <stddef.h>
namespace NRadEngine { struct SSharedAllocatorInterface; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SAllocatorStats; }
namespace NRadEngine {
class CSharedAllocator : public ::NRadEngine::CAllocator {
public:
    ::NRadEngine::SSharedAllocatorInterface * iface;
    void *handle;
    CSharedAllocator();
    virtual ~CSharedAllocator();
    void Initialize(::NRadEngine::CAllocator *, void *, unsigned __int64, const char *, ::NRadEngine::CAllocator *);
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
    virtual void WriteAllocations() const;
};
}
static_assert(sizeof(::NRadEngine::CSharedAllocator) == 64, "sizeof NRadEngine::CSharedAllocator");
static_assert(offsetof(::NRadEngine::CSharedAllocator, iface) == 48, "offsetof NRadEngine::CSharedAllocator::iface");
static_assert(offsetof(::NRadEngine::CSharedAllocator, handle) == 56, "offsetof NRadEngine::CSharedAllocator::handle");
