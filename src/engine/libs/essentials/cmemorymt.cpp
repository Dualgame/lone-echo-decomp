#include "essentials/memorytypes.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorymt.h"
#include <stdlib.h>
namespace NRadEngine {
inline void *CMemoryMT::Alloc(unsigned __int64 size)
{
    if (size)
        return malloc(size);
    return 0;
}
inline void *CMemoryMT::ReAlloc(const void *memory, unsigned __int64 size)
{
    if (memory) return realloc((void *)memory, size);
    return Alloc(size);
}
inline void *CMemoryMT::Calloc(unsigned __int64 num, unsigned __int64 size) { return calloc(num, size); }
inline void *CMemoryMT::ReCalloc(const void *memory, unsigned __int64, unsigned __int64 size) { return realloc((void *)memory, size); }
inline void *CMemoryMT::AllocAligned(unsigned __int64 alignment, unsigned __int64 size)
{
    if (!size) return 0;
    void *p1 = Alloc(size + sizeof(void *) + alignment);
    if (!p1) return 0;
    unsigned __int64 addr = (unsigned __int64)p1 + alignment + sizeof(void *);
    if (alignment)
        addr -= addr % alignment;
    ((void **)addr)[-1] = p1;
    return (void *)addr;
}
inline void CMemoryMT::Free(const void *memory) { if (memory) free((void *)memory); }
inline void CMemoryMT::FreeAligned(const void *memory) { if (memory) free(((void **)memory)[-1]); }

static __declspec(align(8)) char gAllocatorInterface[sizeof(SSharedAllocatorInterface)];

static void *_Alloc(void *, unsigned __int64 size) { return CMemoryMT::Alloc(size); }
static void *_ReAlloc(void *, const void *memory, unsigned __int64 size) { return CMemoryMT::ReAlloc(memory, size); }
static void *_Calloc(void *, unsigned __int64 num, unsigned __int64 size) { return CMemoryMT::Calloc(num, size); }
static void *_ReCalloc(void *, const void *memory, unsigned __int64 num, unsigned __int64 size) { return CMemoryMT::ReCalloc(memory, num, size); }
static void *_AllocAligned(void *, unsigned __int64 alignment, unsigned __int64 size) { return CMemoryMT::AllocAligned(alignment, size); }
static void _Free(void *, const void *memory) { CMemoryMT::Free(memory); }
static void _FreeAligned(void *, const void *memory) { CMemoryMT::FreeAligned(memory); }

SSharedAllocatorInterface *CMemoryMT::Interface()
{
    return (SSharedAllocatorInterface *)gAllocatorInterface;
}
}
namespace NRadEngine {
void CMemoryMT::Initialize()
{
    CMemory::Construct<SSharedAllocatorInterface>(gAllocatorInterface);
    SSharedAllocatorInterface *sharedallocator = (SSharedAllocatorInterface *)gAllocatorInterface;
    sharedallocator->alloc = _Alloc;
    sharedallocator->realloc = _ReAlloc;
    sharedallocator->calloc = _Calloc;
    sharedallocator->recalloc = _ReCalloc;
    sharedallocator->allocaligned = _AllocAligned;
    sharedallocator->free = _Free;
    sharedallocator->freealigned = _FreeAligned;
}
}
namespace NRadEngine {
void CMemoryMT::Shutdown()
{
}
}
