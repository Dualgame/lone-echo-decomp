#pragma once

namespace NRadEngine { enum ESysHeapType : int; }
namespace NRadEngine {
enum ESysHeapType : int { eSystemHeap = 0, eSharedHeap = 1, eGpuHeap = 2, eGpuReadOnlyHeap = 3 };
}
namespace NRadEngine {
class CSysHeap {
public:
    static void Initialize();
    static void Shutdown();
    static void *Alloc(unsigned __int64, ::NRadEngine::ESysHeapType, unsigned __int64, unsigned __int64);
    static void *VAlloc(void *, unsigned __int64, unsigned int, unsigned int);
    static void Free(void *, unsigned __int64);
    static void VFree(void *, unsigned __int64, unsigned int);
    static void VLock(void *, unsigned __int64);
    static void VUnlock(void *, unsigned __int64);
    static unsigned __int64 PhysicalAvailableMemory();
    static unsigned __int64 PhysicalTotalMemory();
};
}
static_assert(sizeof(::NRadEngine::CSysHeap) == 1, "sizeof NRadEngine::CSysHeap");
