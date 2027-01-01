#include <new>
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "containers/csimpletable.h"
#include "containers/cstackallocator.h"
#include "essentials/memorytypes.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {

static inline unsigned __int64 align(unsigned __int64 sz);
static inline char *align(char *p, unsigned __int64 a);
inline void CStackAllocator::RemoveLastAllocation() { allocs->RemoveLast(); }

CStackAllocator::~CStackAllocator() { Shutdown(); }

void CStackAllocator::Init(void *memory, CAllocator *parent_, CAllocator *internalallocator_, const unsigned __int64 size_,
                           const char *label_, const unsigned __int64 maxallocs) {
    CAllocator::Initialize(parent_, label_);
    allocator = internalallocator_;
    size = size_;
    mem = (char *)memory;
    allocs = RAD_NEW_IN_(*allocator, CSimpleTable<SAlloc>);
    allocs->Init(maxallocs, 0, allocator);
    CMemory::Fill(allocs->Get(), 0, allocs->Size() / 4);
}

void CStackAllocator::Shutdown() {
    if (allocs) {
        allocs->Reset(0);
        RAD_DELETE_IN_(*allocator, allocs);
        allocs = 0;
    }
    size = 0;
    CAllocator::Shutdown();
}

char *CStackAllocator::DirectAlloc(unsigned __int64 sz, unsigned __int64 alignment) {
    const unsigned __int64 asz = align(sz);
    if (allocs->Used() == 0)
        allocs->Grow(SAlloc(mem, 0));
    const SAlloc &last = allocs->GetLast();
    char *top = last.start + last.size;
    if (alignment)
        top = align(top, alignment);
    if (top + asz > mem + size) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Stack allocator ran out of memory:  %llu", top + asz - mem + size); } while (0);
        __debugbreak();
    }
    if (allocs->n >= 0x2000) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Stack allocator ran out of allocations"); } while (0);
        __debugbreak();
    }
    allocs->Grow(SAlloc(top, asz));
    return top;
}

void CStackAllocator::DirectFree() {
    RemoveLastAllocation();
    while (allocs->Used() > 1 && allocs->GetLast().size == 0)
        RemoveLastAllocation();
    if (allocs->Used() == 1)
        RemoveLastAllocation();
}

static inline unsigned __int64 align(unsigned __int64 sz) { return sz + ((0 - sz) & 3); }
static inline char *align(char *p, unsigned __int64 a) { return p + ((0 - (unsigned __int64)p) & (a - 1)); }

}
namespace NRadEngine {
void CStackAllocator::DirectFree(const char *p, unsigned int toend) {
    RAD_ASSERT(allocs && mem != 0 && size > 0);
    RAD_ASSERT(allocs->Used() > 1);
    __int64 last = allocs->Used() - 1;
    if (p == (*allocs)[last].start) {
        DirectFree();
        return;
    }
    __int64 i;
    for (i = last; i > 0; --i) {
        if ((*allocs)[i].start == p)
            break;
    }
    RAD_ASSERT(i > 0);
    if (!toend)
        last = i;
    for (__int64 j = last; j >= i; --j)
        (*allocs)[j].size = 0;
    if (toend)
        DirectFree();
}
}
namespace NRadEngine {

void CStackAllocator::WriteAllocations() const {}
}
namespace NRadEngine {

unsigned __int64 CStackAllocator::Used() const { return 0; }
}
namespace NRadEngine {
unsigned __int64 CStackAllocator::Available() const { return 0; }
}
namespace NRadEngine {

void CStackAllocator::Stats(SAllocatorStats &stats) const {
    stats.size = size;
    stats.name = label;
}
}

namespace NRadEngine {
void *CStackAllocator::Alloc(unsigned __int64 memsize) { return DirectAlloc(memsize, 0); }
}

namespace NRadEngine {
void *CStackAllocator::AllocAligned(unsigned __int64 alignment, unsigned __int64 memsize) { return DirectAlloc(memsize, alignment); }
}

namespace NRadEngine {
void *CStackAllocator::ReAlloc(const void *memory, unsigned __int64 memsize) {
    if (!memory)
        return DirectAlloc(memsize, 0);
    if (!memsize) {
        DirectFree((const char *)memory, 0);
        return 0;
    }
    if (IsTop(memory)) {
        DirectFree((const char *)memory, 0);
        return DirectAlloc(memsize, 0);
    }
    return 0;
}
}
namespace NRadEngine {

void *CStackAllocator::Calloc(unsigned __int64 , unsigned __int64 ) { return 0; }
}
namespace NRadEngine {
void *CStackAllocator::ReCalloc(const void * , unsigned __int64 , unsigned __int64 ) { return 0; }
}

namespace NRadEngine {
void CStackAllocator::Free(const void *memory) {
    if (memory)
        DirectFree((const char *)memory, 0);
}
}

namespace NRadEngine {
void CStackAllocator::FreeAligned(const void *memory) {
    if (memory)
        DirectFree((const char *)memory, 0);
}

}

namespace NRadEngine {
inline unsigned int CStackAllocator::IsTop(const void *p) const { return p == allocs->GetLast().start; }
}

namespace NRadEngine {
unsigned int CStackAllocator::MemIsInAllocator(const void *memory_, unsigned __int64 size_) const {
    if (!mem || !size)
        return 0;
    const char *begin = mem;
    const char *end = mem + size;
    if ((const char *)memory_ >= begin && (const char *)memory_ + size_ <= end)
        return 1;
    return 0;
}
}
