#include "containers/clinearallocator.h"
#include "essentials/memorytypes.h"

namespace NRadEngine {

void CLinearAllocator::Initialize(CAllocator &alloc, unsigned __int64 size_, unsigned __int64 alignment_, const char *name,
                                  unsigned int attachtoparent)
{
    mem = (char *)alloc.AllocAligned(alignment_, size_);
    if (mem) {
        alignment = alignment_;
        size = size_;
        allocator = &alloc;
        const char *allocname = !name ? "Linear Allocator" : name;
        CAllocator::Initialize(attachtoparent ? allocator : 0, allocname);
    }
}

void CLinearAllocator::Initialize(void *memory, unsigned __int64 size_, unsigned __int64 algn, const char *name, CAllocator *parent_)
{
    if (memory && size_) {
        size = size_;
        mem = (char *)memory;
        alignment = algn;
        allocator = 0;
        CAllocator::Initialize(parent_, !name ? "Linear Allocator" : name);
    }
}

void CLinearAllocator::Shutdown()
{
    if (mem) {
        if (allocator) {
            allocator->FreeAligned(mem);
            mem = 0;
        }
        alignment = 0;
        size = 0;
        allocator = 0;
        CAllocator::Shutdown();
    }
}

}

namespace NRadEngine {
void *CLinearAllocator::Alloc(unsigned __int64 memsize)
{
    return DirectAlloc(memsize);
}
}

namespace NRadEngine {
void *CLinearAllocator::ReAlloc(const void *memory, unsigned __int64 memsize)
{
    if (!memory)
        return DirectAlloc(memsize);
    return 0;
}
}
namespace NRadEngine {

void *CLinearAllocator::Calloc(unsigned __int64 , unsigned __int64 ) { return 0; }
}
namespace NRadEngine {
void *CLinearAllocator::ReCalloc(const void * , unsigned __int64 , unsigned __int64 ) { return 0; }
}

namespace NRadEngine {
void *CLinearAllocator::AllocAligned(unsigned __int64 align_, unsigned __int64 allocsize)
{
    if (align_ > alignment) {
        unsigned __int64 pad = (0 - (unsigned __int64)(mem + used)) & (align_ - 1);
        if (pad > size - used)
            return 0;
        used += pad;
    }
    return DirectAlloc(allocsize);
}
}
namespace NRadEngine {

void CLinearAllocator::Free(const void * ) {}
}
namespace NRadEngine {
void CLinearAllocator::FreeAligned(const void * ) {}
}

namespace NRadEngine {
void CLinearAllocator::Stats(SAllocatorStats &stats) const
{
    stats.beginaddress = mem;
    stats.used = used;
    stats.free = size - used;
    stats.numallocations = 0;
    stats.maxused = 0;
    stats.maxnumallocations = 0;
    stats.largestfragmentsize = 0;
    stats.size = size;
    stats.maxallowedallocationsize = size;
    stats.minallowedallocationsize = 0;
    stats.defaultalignment = alignment;
    stats.lostsize = 0;
    stats.name = label;
}
}
namespace NRadEngine {

void CLinearAllocator::WriteAllocations() const {}
}

namespace NRadEngine {
unsigned int CLinearAllocator::MemIsInAllocator(const void *memory_, unsigned __int64 size_) const
{
    return MemWithinBounds(memory_, size_);
}
}
