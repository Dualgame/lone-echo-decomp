#pragma once

namespace NRadEngine { struct SSharedAllocatorInterface; }
namespace NRadEngine {
class CMemoryMT {
public:
    static void *Alloc(unsigned __int64);
    static void *ReAlloc(const void *, unsigned __int64);
    static void *Calloc(unsigned __int64, unsigned __int64);
    static void *ReCalloc(const void *, unsigned __int64, unsigned __int64);
    static void *AllocAligned(unsigned __int64, unsigned __int64);
    static void Free(const void *);
    static void FreeAligned(const void *);
    static ::NRadEngine::SSharedAllocatorInterface * Interface();
    static void Initialize();
    static void Shutdown();
};
}
static_assert(sizeof(::NRadEngine::CMemoryMT) == 1, "sizeof NRadEngine::CMemoryMT");
