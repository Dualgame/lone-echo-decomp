#include "engine/libs/containers/csmallblockallocator.h"
#include "essentials/padding.h"
#include "containers/csimpletable.h"
#include "containers/cfreelist.h"
#include "essentials/cmemorycontext.h"
#include "essentials/memorytypes.h"
#include "os/thread/csysthread.h"
#include "threading/cspinlocker.h"
#include "containers/cstringtable.h"
#include "essentials/callocator.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "containers/csmallblockallocator.h"
#include "threading/cspinlock.h"

namespace NRadEngine {

struct SSBAPage {
public:
    SSBAPage * prevpage;
    SSBAPage * nextpage;
    CFreeListT<unsigned short> freelist;
    unsigned short sizeindex;
    unsigned short allocatedblocks;
    unsigned short full;
    unsigned short prealloced;
    unsigned __int64 sbaheader;
};
struct SDynamicSBA {
public:
    CAllocator * allocator;
    unsigned __int64 pagesize;
    unsigned __int64 maxallocsize;
    unsigned __int64 granularity;
    unsigned __int64 bincount;
    SSBAPage sentinelpage;
    SSBAPage * freepages;
    SSBAPage * fullpages;
    CSimpleTable<SSBAPage *> partialpages;
    unsigned __int64 preallocpagecount;
    char *preallocmem;
    unsigned int freenewpages;
    SPad<4> pad_;
protected:
    void PreallocateFreePages(unsigned __int64);
    SSBAPage * AllocatePage();
    void *AllocateFromPage(SSBAPage *, unsigned __int64);
public:
    void Initialize(CAllocator *, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);
    void Shutdown();
    void *Alloc(unsigned __int64);
    void *ReAlloc(const void *, unsigned __int64);
    void Free(const void *);
    unsigned int Mapped(const void *);
    unsigned __int64 AllocationSize(const void *);
    void LogStats(CStringTable &) const;
    void WriteAllocations() const;
    void Stats(SAllocatorStats &, const char *) const;
};

static const unsigned __int64 kSBAPageHeader = 0x123456789abcdefull;

void SDynamicSBA::PreallocateFreePages(unsigned __int64 pagecount_) {
    if (!pagecount_) {
        preallocmem = 0;
        return;
    }

    unsigned __int64 totalsize = pagesize * pagecount_;
    preallocmem = (char *)allocator->AllocAligned(pagesize, totalsize);
    preallocpagecount = pagecount_;

    for (unsigned __int64 scan = 0; scan < pagecount_; ++scan) {
        SSBAPage *page = (SSBAPage *)(preallocmem + scan * pagesize);
        CMemory::Construct<CFreeListT<unsigned short> >(&page->freelist);
        page->prevpage = 0;
        page->nextpage = 0;
        page->sizeindex = 0;
        page->allocatedblocks = 0;
        page->full = 0;
        page->prealloced = 1;
        page->sbaheader = kSBAPageHeader;

        if (freepages) {
            page->nextpage = freepages;
            freepages->prevpage = page;
        }
        freepages = page;
    }
}

SSBAPage *SDynamicSBA::AllocatePage() {
    SSBAPage *page = 0;
    if (freepages) {
        page = freepages;
        if (freepages->nextpage)
            freepages->nextpage->prevpage = 0;
        freepages = freepages->nextpage;
        page->sbaheader = kSBAPageHeader;
        page->freelist.Reset();
    } else {
        page = (SSBAPage *)allocator->AllocAligned(pagesize, pagesize);
        CMemory::Construct<CFreeListT<unsigned short> >(&page->freelist);
        page->prealloced = 0;
        page->sbaheader = kSBAPageHeader;
    }
    return page;
}
__forceinline void *SDynamicSBA::AllocateFromPage(SSBAPage *page, unsigned __int64 size) {
    if (!page->freelist.IsFull()) {
        ++page->allocatedblocks;
        unsigned short id;
        page->freelist.AllocID(id);
        return (char *)page + id * size;
    }
    return 0;
}

void SDynamicSBA::Initialize(CAllocator *allocator_, unsigned __int64 pagesize_, unsigned __int64 maxallocsize_,
                             unsigned __int64 granularity_, unsigned __int64 prealloccount_, unsigned int freenewpages_) {
    allocator = allocator_;
    pagesize = pagesize_;
    maxallocsize = maxallocsize_;

    granularity = granularity_;
    bincount = maxallocsize / granularity;
    freenewpages = freenewpages_;

    partialpages.Init(bincount, 0, allocator);
    partialpages.SetUsed(bincount);

    sentinelpage.prevpage = 0;
    sentinelpage.nextpage = 0;
    sentinelpage.sizeindex = 0;
    sentinelpage.full = 0;
    sentinelpage.sbaheader = kSBAPageHeader;

    freepages = 0;
    fullpages = 0;
    for (unsigned __int64 scan = 0; scan < bincount; ++scan)
        partialpages[scan] = &sentinelpage;

    PreallocateFreePages(prealloccount_);
}
}

namespace NRadEngine {
void SDynamicSBA::Shutdown() {
    RAD_ASSERT(fullpages == 0);
    for (unsigned __int64 scan = 0; scan < bincount; ++scan)
        RAD_ASSERT(partialpages[scan] == &sentinelpage);

    SSBAPage *nextpage = freepages;
    while (nextpage) {
        SSBAPage *curpage = nextpage;
        nextpage = nextpage->nextpage;

        CMemory::Destruct(&curpage->freelist);

        if (!curpage->prealloced)
            allocator->FreeAligned(curpage);
    }
    freepages = 0;

    if (preallocmem) {
        for (unsigned __int64 scan = 0; scan < preallocpagecount; ++scan) {
            SSBAPage *page = (SSBAPage *)(preallocmem + scan * pagesize);
            CMemory::Destruct(&page->freelist);
        }
        allocator->FreeAligned(preallocmem);
    }
    preallocmem = 0;
}
}
namespace NRadEngine {
}

namespace NRadEngine {
void *SDynamicSBA::Alloc(unsigned __int64 size) {
    if (!size)
        return 0;

    const unsigned __int64 sizeindex = (size - 1 + granularity) / granularity - 1;
    SSBAPage *__restrict page = partialpages[sizeindex];

    size = (size - 1 + granularity) & ~(granularity - 1);
    if (!size)
        size = granularity;

    void *ptr = AllocateFromPage(page, size);
    if (ptr)
        return ptr;

    SSBAPage *__restrict nextpage = page->nextpage;
    if (page != &sentinelpage) {
        page->nextpage = fullpages;
        if (page->nextpage)
            page->nextpage->prevpage = page;
        fullpages = page;
        page->full = 1;
    }

    if (nextpage) {
        page = nextpage;
        page->prevpage = 0;
        partialpages[sizeindex] = page;
        return AllocateFromPage(page, size);
    }

    SSBAPage *__restrict newpage = AllocatePage();
    if (!newpage) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failed to allocate page in the small block allocator."); } while (0);
        fullpages = page->nextpage;
        if (fullpages)
            fullpages->prevpage = 0;
        page->full = 0;
        page->nextpage = 0;
        WriteAllocations();
        return 0;
    }

    page = newpage;
    partialpages[sizeindex] = page;
    const unsigned __int64 N = (sizeof(SSBAPage) + size - 1) / size;
    page->sizeindex = (unsigned short)sizeindex;
    page->full = 0;
    page->nextpage = 0;
    page->prevpage = 0;
    page->allocatedblocks = 0;
    const unsigned __int64 maxallocations = pagesize / size;
    page->freelist.Init(maxallocations, N, allocator);
    return AllocateFromPage(page, size);
}
}
namespace NRadEngine {

void SDynamicSBA::Free(const void *memory) {
    if (!memory)
        return;

    SSBAPage *__restrict page = (SSBAPage *)((unsigned __int64)memory & ~(pagesize - 1));

    unsigned __int64 size = (page->sizeindex + 1) * granularity;
    page->freelist.FreeID((unsigned short)(((unsigned __int64)memory - (unsigned __int64)page) / size));

    unsigned short n = page->allocatedblocks;
    --n;
    page->allocatedblocks = n;

    if (page->full) {
        page->full = 0;

        if (page != fullpages) {
            if (page->prevpage)
                page->prevpage->nextpage = page->nextpage;
            if (page->nextpage)
                page->nextpage->prevpage = page->prevpage;
        } else {
            fullpages = page->nextpage;
            if (fullpages)
                fullpages->prevpage = 0;
        }

        page->prevpage = 0;
        page->nextpage = 0;
        SSBAPage *head = partialpages[page->sizeindex];
        if (head != &sentinelpage) {
            page->prevpage = head;
            page->nextpage = head->nextpage;
            head->nextpage = page;
            if (page->nextpage)
                page->nextpage->prevpage = page;
        } else {
            partialpages[page->sizeindex] = page;
        }
    }

    if (n == 0) {
        if (page->prevpage)
            page->prevpage->nextpage = page->nextpage;
        if (page->nextpage)
            page->nextpage->prevpage = page->prevpage;

        if (partialpages[page->sizeindex] == page) {
            partialpages[page->sizeindex] = page->nextpage;
            if (!partialpages[page->sizeindex])
                partialpages[page->sizeindex] = &sentinelpage;
            else
                partialpages[page->sizeindex]->prevpage = 0;
        }

        if (!freenewpages || page->prealloced) {
            page->prevpage = 0;
            page->nextpage = freepages;
            freepages = page;
        } else {
            CMemory::Destruct(&page->freelist);
            allocator->FreeAligned(page);
        }
    }
}

inline unsigned __int64 SDynamicSBA::AllocationSize(const void *memory) {
    SSBAPage *__restrict page = reinterpret_cast<SSBAPage *>(reinterpret_cast<unsigned __int64>(memory) & ~(pagesize - 1));
    RAD_ASSERT(page->sbaheader == kSBAPageHeader);
    return (page->sizeindex + 1ull) * granularity;
}

void SDynamicSBA::LogStats(CStringTable &strtable) const {
    strtable.Grow("== Small Block Allocator Stats ==");
    strtable.Grow("");

    unsigned __int64 fullpagecount = 0;
    SSBAPage *nextfullpage = fullpages;
    while (nextfullpage) {
        nextfullpage = nextfullpage->nextpage;
        ++fullpagecount;
    }
    strtable.SPrintF("FullPageCount : %llu", fullpagecount);
    strtable.Grow("");

    for (unsigned __int64 scan = 0; scan < bincount; ++scan) {
        SSBAPage *nextpage = partialpages[scan];
        if (nextpage && nextpage != &sentinelpage) {
            unsigned __int64 usage = 0;
            unsigned __int64 totalpages = 0;
            unsigned __int64 blocksize = (scan + 1) * granularity;
            strtable.SPrintF("Blocksize %llu:", blocksize);
            while (nextpage && nextpage != &sentinelpage) {
                unsigned __int64 used = nextpage->freelist.Used();
                float percent = (float)used / (float)nextpage->freelist.maxcount * 100.0f;
                if (percent < 90.0f)
                    strtable.SPrintF("|    Used: (%.02f%%) %llu/%llu", percent, used, nextpage->freelist.maxcount);
                nextpage = nextpage->nextpage;
                ++totalpages;
                usage += used;
            }
            strtable.SPrintF("| Usage: %.02f/%.02f (KiB)", (float)(usage * blocksize) / 1024.0f,
                             (float)(pagesize * totalpages) / 1024.0f);
        }
    }
}

void SDynamicSBA::WriteAllocations() const {
    CStringTable tbl;
    LogStats(tbl);
    for (unsigned __int64 i = 0; i < tbl.Used(); ++i) {
        const char *str = tbl.GetEntry(i);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s", str); } while (0);
    }
}

inline void SDynamicSBA::Stats(SAllocatorStats &stats, const char *name) const {
    stats.beginaddress = preallocmem;
    stats.maxallowedallocationsize = maxallocsize;
    stats.minallowedallocationsize = 4;
    stats.defaultalignment = 0;
    stats.name = name;
}
CSmallBlockAllocator::~CSmallBlockAllocator() {
}

void CSmallBlockAllocator::Initialize(CAllocator *parent_, const char *label_, unsigned __int64 pagesize_,
                                      unsigned __int64 maxallocsize_, unsigned __int64 granularity_,
                                      unsigned __int64 prealloccount_, unsigned int freepages_) {
    CAllocator::Initialize(parent_, label_);

    maxallocationsize = maxallocsize_;

    sbalock = RAD_NEW_IN_(CMemoryContext::Current(), CSpinLock);
    sba = new (CMemoryContext::Current().Alloc(sizeof(SDynamicSBA))) SDynamicSBA();
    sba->Initialize(parent_, pagesize_, maxallocsize_, granularity_, prealloccount_, freepages_);
}

void CSmallBlockAllocator::Shutdown() {
    sba->Shutdown();
    RAD_DELETE_IN_(CMemoryContext::Current(), sba);
    sba = 0;

    RAD_DELETE_IN_(CMemoryContext::Current(), sbalock);
    sbalock = 0;
}
void CSmallBlockAllocator::LogStats(CStringTable &tbl) const {
    sba->LogStats(tbl);
}
void CSmallBlockAllocator::WriteAllocations() const {
    sba->WriteAllocations();
}
void *CSmallBlockAllocator::Alloc(unsigned __int64 memsize) {
    CSpinLocker l_(*sbalock, 0, 1);
    return sba->Alloc(memsize);
}
void *CSmallBlockAllocator::ReAlloc(const void *memory, unsigned __int64 memsize) {
    if (!memory)
        return Alloc(memsize);
    if (!memsize) {
        Free(memory);
        return 0;
    }

    CSpinLocker l_(*sbalock, 0, 1);

    void *newaddr = sba->Alloc(memsize);

    unsigned __int64 oldsize = sba->AllocationSize(memory);
    unsigned __int64 copysize = CMath::Min<unsigned __int64>(oldsize, memsize);
    CMemory::Copy(newaddr, memory, copysize);

    sba->Free(memory);

    return newaddr;
}

void *CSmallBlockAllocator::Calloc(unsigned __int64 num, unsigned __int64 memsize) {
    (void)num;
    (void)memsize;
    return 0;
}
void *CSmallBlockAllocator::ReCalloc(const void *memory, unsigned __int64 num, unsigned __int64 memsize) {
    (void)memory;
    (void)num;
    (void)memsize;
    return 0;
}
void *CSmallBlockAllocator::AllocAligned(unsigned __int64 alignment, unsigned __int64 memsize) {
    (void)alignment;
    (void)memsize;
    return 0;
}

}

namespace NRadEngine {
void CSmallBlockAllocator::Free(const void *memory) {
    CSpinLocker l_(*sbalock, 0, 1);
    sba->Free(memory);
}
}
namespace NRadEngine {

void CSmallBlockAllocator::FreeAligned(const void *memory) {
    (void)memory;
}
}

namespace NRadEngine {
void CSmallBlockAllocator::Stats(SAllocatorStats &stats) const {
    if (sba)
        sba->Stats(stats, Label());
}
}
