#pragma once

#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace Elephant { class cHeap; }
namespace Elephant { class cHeapNonIntrusive; }
namespace NRadEngine { struct SElephantHeapSettings; }
namespace NRadEngine { struct SAllocatorStats; }
namespace NRadEngine { struct SSharedAllocatorInterface; }
namespace NRadEngine {
struct SElephantHeapSettings {
public:
    unsigned int allowleaking;
    unsigned int allowresize;
    unsigned int allowoom;
    unsigned int gpumemory;
    ::NRadEngine::CAllocator * bookkeeping;
    SElephantHeapSettings();
};
}
static_assert(sizeof(::NRadEngine::SElephantHeapSettings) == 24, "sizeof NRadEngine::SElephantHeapSettings");
static_assert(offsetof(::NRadEngine::SElephantHeapSettings, allowleaking) == 0, "offsetof NRadEngine::SElephantHeapSettings::allowleaking");
static_assert(offsetof(::NRadEngine::SElephantHeapSettings, allowresize) == 4, "offsetof NRadEngine::SElephantHeapSettings::allowresize");
static_assert(offsetof(::NRadEngine::SElephantHeapSettings, allowoom) == 8, "offsetof NRadEngine::SElephantHeapSettings::allowoom");
static_assert(offsetof(::NRadEngine::SElephantHeapSettings, gpumemory) == 12, "offsetof NRadEngine::SElephantHeapSettings::gpumemory");
static_assert(offsetof(::NRadEngine::SElephantHeapSettings, bookkeeping) == 16, "offsetof NRadEngine::SElephantHeapSettings::bookkeeping");
namespace NRadEngine {
class CMemoryElephant {
public:
    static void *Alloc(::Elephant::cHeap *, unsigned __int64);
    static void *Alloc(::Elephant::cHeapNonIntrusive *, unsigned __int64);
    static void *ReAlloc(::Elephant::cHeap *, const void *, unsigned __int64);
    static void *ReAlloc(::Elephant::cHeapNonIntrusive *, const void *, unsigned __int64);
    static void *Calloc(::Elephant::cHeap *, unsigned __int64, unsigned __int64);
    static void *Calloc(::Elephant::cHeapNonIntrusive *, unsigned __int64, unsigned __int64);
    static void *ReCalloc(::Elephant::cHeap *, const void *, unsigned __int64, unsigned __int64);
    static void *ReCalloc(::Elephant::cHeapNonIntrusive *, const void *, unsigned __int64, unsigned __int64);
    static void *AllocAligned(::Elephant::cHeap *, unsigned __int64, unsigned __int64);
    static void *AllocAligned(::Elephant::cHeapNonIntrusive *, unsigned __int64, unsigned __int64);
    static void Free(::Elephant::cHeap *, const void *);
    static void Free(::Elephant::cHeapNonIntrusive *, const void *);
    static void FreeAligned(::Elephant::cHeap *, const void *);
    static void FreeAligned(::Elephant::cHeapNonIntrusive *, const void *);
    static ::Elephant::cHeap * CreateHeap(void *, unsigned __int64, const char *, const ::NRadEngine::SElephantHeapSettings &);
    static ::Elephant::cHeapNonIntrusive * CreateNIHeap(void *, ::Elephant::cHeap *, unsigned __int64, const char *, const ::NRadEngine::SElephantHeapSettings &);
    static void DestroyHeap(::Elephant::cHeap *);
    static void DestroyHeap(::Elephant::cHeapNonIntrusive *);
    static void WriteAllocations(::Elephant::cHeap *, void *, unsigned __int64, const char *);
    static unsigned __int64 MemoryUsed(::Elephant::cHeap *);
    static unsigned __int64 MemoryUsed(::Elephant::cHeapNonIntrusive *);
    static unsigned __int64 MemoryAvailable(::Elephant::cHeap *);
    static unsigned __int64 MemoryAvailable(::Elephant::cHeapNonIntrusive *);
    static void Stats(::Elephant::cHeap *, ::NRadEngine::SAllocatorStats &);
    static void Stats(::Elephant::cHeapNonIntrusive *, ::NRadEngine::SAllocatorStats &);
    static unsigned __int64 AllocationSize(const void *);
    static unsigned int ResizableMode();
    static ::NRadEngine::SSharedAllocatorInterface * Interface();
    static void Initialize(unsigned int);
    static void Shutdown();
    static const unsigned __int64 kInternalMemory;
};
}
static_assert(sizeof(::NRadEngine::CMemoryElephant) == 1, "sizeof NRadEngine::CMemoryElephant");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SElephantHeapSettings::SElephantHeapSettings() : allowleaking(0), allowresize(0), allowoom(0), gpumemory(0), bookkeeping(nullptr) {}
