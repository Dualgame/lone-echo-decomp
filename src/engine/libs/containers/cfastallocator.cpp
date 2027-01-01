#include "essentials/callocator.h"
#include "containers/cfastallocator.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "threading/cspinlocker.h"
#include "essentials/memorytypes.h"
#include "os/thread/csysthread.h"
#include "threading/cspinlock.h"
namespace NRadEngine {

static const unsigned int kBlockPooled = 0xfffffffe;
static const unsigned int kBlockRaw = 0xfffffffd;
static const unsigned int kBlockZero = 0xfffffffc;

struct SPhFsBlock {
    unsigned int pool;
    unsigned int next;
    static SPhFsBlock *Header(char *p) { return (SPhFsBlock *)(p - sizeof(SPhFsBlock)); }
    static char *Data(SPhFsBlock *b) { return (char *)(b + 1); }
    SPhFsPool *Pool() { return (SPhFsPool *)((char *)this - pool); }
};

struct SPhFsPool {
    CFastAllocator *owner;
    unsigned int bsize;
    unsigned int alloc;
    unsigned int deadt;
    unsigned int livec;
    char *Base() { return (char *)(this + 1); }
    unsigned int Offset(unsigned int i) { RAD_ASSERT(at < alloc); return i * (bsize + sizeof(SPhFsBlock)); }
    SPhFsBlock *Block(unsigned int i) { return (SPhFsBlock *)(Base() + Offset(i)); }
    unsigned int BlockIndex(SPhFsBlock *b) { RAD_ASSERT(b % (kPhFsBlockHeadSize + bsize) == 0); return (unsigned int)((char *)b - Base()) / (bsize + (unsigned int)sizeof(SPhFsBlock)); }
    static unsigned int PoolSize(unsigned int size, unsigned int count) {
        RAD_ASSERT(count > 0);
        return sizeof(SPhFsPool) + count * (CMath::Max((unsigned int)sizeof(SPhFsBlock), size) + sizeof(SPhFsBlock));
    }
    void Setup(CFastAllocator *o, unsigned int count, unsigned int size) {
        RAD_ASSERT(count > 0);
        owner = o;
        bsize = CMath::Max((unsigned int)sizeof(SPhFsBlock), size);
        alloc = count;
        deadt = 0;
        livec = 0;
        for (unsigned int i = 0; i < alloc; ++i) {
            unsigned int offset = Offset(i);
            SPhFsBlock *b = (SPhFsBlock *)(Base() + offset);
            b->pool = offset + sizeof(SPhFsPool);
            b->next = i < alloc - 1 ? i + 1 : 0xffffffff;
        }
    }
    unsigned int BlockSize() const { RAD_ASSERT(bsize >= kPhFsMinBlockSize); return bsize; }
    unsigned int Available() const { RAD_ASSERT(alloc >= livec); return (alloc - livec) * bsize; }
    char *Alloc() {
        RAD_ASSERT(bsize >= kPhFsMinBlockSize);
        RAD_ASSERT(alloc >= livec);
        RAD_ASSERT((livec < alloc && deadt < alloc) || (livec == alloc && deadt == kPhFsEndOfDeadList));
        RAD_ASSERT(block->next < alloc || block->next == kPhFsEndOfDeadList);
        RAD_ASSERT(livec < alloc || deadt == kPhFsEndOfDeadList);
        if (deadt == 0xffffffff) return 0;
        SPhFsBlock *b = Block(deadt);
        deadt = b->next;
        b->next = kBlockPooled;
        ++livec;
        return SPhFsBlock::Data(b);
    }
    void Free(char *p) {
        RAD_ASSERT(bsize >= kPhFsMinBlockSize);
        RAD_ASSERT(alloc >= livec);
        RAD_ASSERT(livec > 0);
        RAD_ASSERT((livec < alloc && deadt < alloc) || (livec == alloc && deadt == kPhFsEndOfDeadList));
        RAD_ASSERT(block->next == kPhFsInUseByPool);
        RAD_ASSERT(block->Pool() == this);
        SPhFsBlock *b = (SPhFsBlock *)p;
        b->next = deadt;
        deadt = BlockIndex(b);
        --livec;
    }
};

CFastAllocator::SDetails::SDetails() : rawblocks(0), mpools(0), frompow2(0), topow2(0), pow2count(0) {
    for (unsigned __int64 i = 0; i < 24; ++i)
        bused[i] = bfree[i] = bpeak[i] = bover[i] = 0;
}

inline SPhFsPool *CFastAllocator::Pool(unsigned __int64 e) { RAD_ASSERT(IsReady()); RAD_ASSERT(i < eMaxPools && pools[i] != 0xffffffff); return (SPhFsPool *)((char *)mem + pools[e]); }
inline const SPhFsPool *CFastAllocator::Pool(unsigned __int64 e) const { RAD_ASSERT(IsReady()); RAD_ASSERT(i < eMaxPools && pools[i] != 0xffffffff); return (const SPhFsPool *)((const char *)mem + pools[e]); }

}
#include "engine/libs/containers/cfastallocator.h"
namespace NRadEngine {
void *CFastAllocator::AllocateBlock(unsigned __int64 size) {
    RAD_ASSERT(IsReady());
    if (size == 0)
        return SPhFsBlock::Data((SPhFsBlock *)zerob);
    if (size <= (unsigned __int64)1 << topow2) {
        const unsigned __int64 i = CMath::Clamp(CMath::NextPowerOf2(size), frompow2, topow2) - frompow2;
        SPhFsPool *pool = Pool(i);
        RAD_ASSERT(size <= pool->BlockSize());
        char *block = pool->Alloc();
        if (block)
            return block;
        ++dstats.bover[i];
        RAD_ASSERT(pool->Available() == 0);
    }
    SPhFsBlock *raw = (SPhFsBlock *)rawa->Alloc(size + sizeof(SPhFsBlock));
    raw->pool = 0xffffffff;
    raw->next = kBlockRaw;
    ++rawc;
    return SPhFsBlock::Data(raw);
}
}

namespace NRadEngine {

void CFastAllocator::FreeBlock(const void *memory) {
    SPhFsBlock *block = SPhFsBlock::Header((char *)memory);
    switch (block->next) {
    case kBlockPooled:
        block->Pool()->Free((char *)block);
        break;
    case kBlockRaw:
        if (!rawc)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n===> ERROR: fast allocator, invalid free of raw block.\n"); } while (0);
        --rawc;
        rawa->Free(block);
        break;
    case kBlockZero:
        break;
    default:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n===> ERROR: fast allocator, unrecognized block tag (wrong allocator?).\n"); } while (0);
        break;
    }
}

unsigned __int64 CFastAllocator::AllocationSize(const void *memory) const { return BlockSize(memory); }

}

namespace NRadEngine {
inline unsigned __int64 CFastAllocator::BlockSize(const void *memory) const {
    SPhFsBlock *block = SPhFsBlock::Header((char *)memory);
    switch (block->next) {
    case kBlockPooled:
        return block->Pool()->BlockSize();
    case kBlockRaw:
        return rawa->AllocationSize(block);
    case kBlockZero:
        return 0;
    default:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n===> ERROR: fast allocator, unrecognized block tag (wrong allocator?).\n"); } while (0);
        return 0;
    }
}
}

namespace NRadEngine {
CFastAllocator::CFastAllocator()
    : CAllocator(), frompow2(0), topow2(0), pow2count(0), mem(0), memsize(0), rawc(0), lock(CMemoryContext::Current()) {
    for (unsigned __int64 i = 0; i < 24; ++i)
        pools[i] = 0xffffffff;
    SPhFsBlock *zb = (SPhFsBlock *)zerob;
    zb->pool = 0xffffffff;
    zb->next = kBlockZero;
    ((unsigned int *)zerob)[2] = ((unsigned int *)zerob)[3] = 0xdeadbeef;
    dstats = SDetails();
}
}
namespace NRadEngine {

CFastAllocator::~CFastAllocator() {
    Reset();
    Shutdown();
}
}

namespace NRadEngine {
void CFastAllocator::Setup(CAllocator *from, const char *label, unsigned __int64 fromp2, unsigned __int64 top2,
                           const unsigned __int64 (&histogram)[24]) {
    Reset();
    CAllocator::Initialize(from, label);
    frompow2 = fromp2;
    topow2 = top2;
    pow2count = topow2 - frompow2 + 1;
    for (unsigned __int64 e = 0; e < pow2count; ++e) {
        const unsigned int offset = (unsigned int)memsize;
        const unsigned int size = SPhFsPool::PoolSize(1u << (unsigned int)(frompow2 + e), (unsigned int)histogram[e]);
        pools[e] = offset;
        memsize += size;
    }
    rawa = from;
    mem = rawa->Alloc(memsize);
    for (unsigned __int64 e = 0; e < pow2count; ++e) {
        SPhFsPool *pool = Pool(e);
        pool->Setup(this, (unsigned int)histogram[e], 1u << (unsigned int)(frompow2 + e));
    }
    dstats.mpools = memsize;
    dstats.frompow2 = frompow2;
    dstats.topow2 = topow2;
    dstats.pow2count = pow2count;
}
}

namespace NRadEngine {
void CFastAllocator::Reset() {
    if (!IsReady())
        return;
    if (LiveAllocations())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "\n===> ERROR: fast allocator, reset with active allocations: %llu blocks, %llu bytes\n",
                            LiveAllocations(), Used()); } while (0);
    rawa->Free(mem);
    mem = 0;
    memsize = 0;
    for (unsigned __int64 i = 0; i < 24; ++i)
        pools[i] = 0xffffffff;
    frompow2 = topow2 = pow2count = 0;
    rawc = 0;
    rawa = 0;
    dstats = SDetails();
}
}

namespace NRadEngine {
inline unsigned int CFastAllocator::IsReady() const { RAD_ASSERT(mem == 0 || memsize > 0); return mem != 0; }
}

namespace NRadEngine {
void *CFastAllocator::Alloc(unsigned __int64 size) {
    CSpinLocker l_(lock, 0, ThreadSafe());
    return AllocateBlock(size);
}
}

namespace NRadEngine {
void *CFastAllocator::ReAlloc(const void *memory, unsigned __int64 size) {
    if (!memory)
        return Alloc(size);
    CSpinLocker l_(lock, 0, ThreadSafe());
    void *newblock = AllocateBlock(size);
    unsigned __int64 tocopy = CMath::Min(BlockSize(memory), size);
    CMemory::Copy(newblock, memory, tocopy);
    FreeBlock(memory);
    return newblock;
}
}

namespace NRadEngine {
void *CFastAllocator::Calloc(unsigned __int64 , unsigned __int64 ) {
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n===> ERROR: fast allocator, Calloc not supported.\n"); } while (0);
    return 0;
}
}

namespace NRadEngine {
void *CFastAllocator::ReCalloc(const void * , unsigned __int64 , unsigned __int64 ) {
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n===> ERROR: fast allocator, ReCalloc not supported.\n"); } while (0);
    return 0;
}
}

namespace NRadEngine {
void *CFastAllocator::AllocAligned(unsigned __int64 alignment, unsigned __int64 size) {
    CSpinLocker l_(lock, 0, ThreadSafe());
    ++rawc;
    return rawa->AllocAligned(alignment, size);
}
}

namespace NRadEngine {
void CFastAllocator::Free(const void *memory) {
    if (!memory)
        return;
    CSpinLocker l_(lock, 0, ThreadSafe());
    FreeBlock(memory);
}
}

namespace NRadEngine {
void CFastAllocator::FreeAligned(const void *memory) {
    if (!memory)
        return;
    CSpinLocker l_(lock, 0, ThreadSafe());
    if (!rawc)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n===> ERROR: fast allocator, invalid free of raw block.\n"); } while (0);
    --rawc;
    rawa->FreeAligned(memory);
}
}

namespace NRadEngine {
unsigned __int64 CFastAllocator::LiveAllocations() const {
    unsigned __int64 count = RawBlocks();
    for (unsigned __int64 e = 0; e < pow2count; ++e)
        count += Pool(e)->livec;
    return count;
}
}

namespace NRadEngine {
inline unsigned __int64 CFastAllocator::RawBlocks() const { return rawc; }
}

namespace NRadEngine {
unsigned __int64 CFastAllocator::Used() const {
    unsigned __int64 bytes = 0;
    for (unsigned __int64 e = 0; e < pow2count; ++e) {
        const SPhFsPool *pool = Pool(e);
        bytes += pool->livec * pool->bsize;
    }
    return bytes;
}
}

namespace NRadEngine {
unsigned __int64 CFastAllocator::Available() const {
    unsigned __int64 bytes = 0;
    for (unsigned __int64 e = 0; e < pow2count; ++e) {
        const SPhFsPool *pool = Pool(e);
        bytes += pool->Available();
    }
    return bytes;
}
}

namespace NRadEngine {
void CFastAllocator::Stats(SAllocatorStats &stats) const {
    stats.size = memsize;
    stats.name = label;
}
}

namespace NRadEngine {
void CFastAllocator::WriteAllocations() const {
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\n===> ERROR: fast allocator, WriteAllocations not implemented.\n"); } while (0);
}
}

namespace NRadEngine {
extern const unsigned int kPhysicsUsesFastAllocator = 1;
extern const unsigned __int64 kPhysicsFastAllocatorFromPow2 = 6;
extern const unsigned __int64 kPhysicsFastAllocatorToPow2 = 14;
extern const unsigned __int64 kPhysicsFastAllocatorPools[24] = {12000, 12000, 14000, 14000, 8000, 5000, 3000, 4000, 2000};
}
