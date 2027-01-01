#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
class CPhPagedPool; struct SPhPageHeader;
template <class T0> class CPhPagedTableAccess;
template <class T0> class CPhPagedTable {
    friend class CPhPagedTableAccess<T0>;
public:
    CPhPagedPool *pool;
    SPhPageHeader *root;
    SPhPageHeader *lastp;
    unsigned __int64 pages;
    unsigned __int64 used;
    unsigned __int64 tag;
protected:
    static unsigned __int64 ParentPage(unsigned __int64);
    SPhPageHeader *FindPage(unsigned __int64) const;
    void AddPage();
    unsigned __int64 Add();
    const T0 &CoItem(const SPhPageHeader *, unsigned __int64) const;
    T0 &Item(const SPhPageHeader *, unsigned __int64) const;
public:
    CPhPagedTable(CPhPagedPool *p = 0) : pool(p), root(0), lastp(0), pages(0), used(0) { RAD_ASSERT(pool == 0 || EntrySize() <= pool->PageSize()); tag = p ? p->Tag() : 0xffffffffffffffff; }
    void Reset() { root = 0; lastp = 0; pages = 0; used = 0; tag = pool ? pool->Tag() : 0xffffffffffffffff; }
    void Reset(CPhPagedPool *p) { pool = p; Reset(); }
    unsigned __int64 EntrySize() const;
    unsigned __int64 Used() const { return used; }
    void SetUsed(unsigned __int64);
    unsigned int Valid() const;
    T0 &Get(unsigned __int64);
    const T0 &Get(unsigned __int64) const;
    T0 &Last();
    const T0 &Last() const;
    T0 &Grow(const T0 &);
    T0 &Grow(const T0 *);
    const CPhPagedPool *Pool() const;
};
}

#include "engine/libs/containers/cmemblock.h"
#include <stddef.h>
namespace NRadEngine { struct SPhPageHeader; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine {
struct SPhPageHeader {
public:
    ::NRadEngine::SPhPageHeader * children[2];
    static unsigned __int64 TotalSize(unsigned __int64);
    unsigned char *Memory() const;
    template <class T0> T0 &Item(unsigned __int64 i) const;
    const unsigned char * CoMemory() const;
};
}
static_assert(sizeof(::NRadEngine::SPhPageHeader) == 16, "sizeof NRadEngine::SPhPageHeader");
static_assert(offsetof(::NRadEngine::SPhPageHeader, children) == 0, "offsetof NRadEngine::SPhPageHeader::children");
namespace NRadEngine {
class CPhPagedPool {
public:
    ::NRadEngine::CMemBlock pages;
    unsigned __int64 pagesize;
    unsigned __int64 total;
    volatile __int64 used;
    unsigned __int64 tag;
    CPhPagedPool();
    void Construct_(unsigned __int64 size, unsigned __int64 newpagesize, CAllocator *allocator) {
        CMemBlock block(size, allocator);
        pages.Swap(block);
        used = 0;
        pagesize = newpagesize;
        total = size / SPhPageHeader::TotalSize(pagesize);
        tag = 0;
    }
    void Destruct_() {
        pages.~CMemBlock();
        pagesize = 0;
        used = 0;
        total = 0;
        tag = 0xffffffffffffffff;
    }
    unsigned __int64 Allocated() const;
    unsigned __int64 UsedPages() const;
    unsigned __int64 FreePages() const;
    unsigned __int64 PageSize() const;
    template <class T0> unsigned __int64 ItemsPerPage() const;
    unsigned __int64 Tag() const;
    ::NRadEngine::SPhPageHeader * AllocatePage();
    void Reset(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CPhPagedPool) == 56, "sizeof NRadEngine::CPhPagedPool");
static_assert(offsetof(::NRadEngine::CPhPagedPool, pages) == 0, "offsetof NRadEngine::CPhPagedPool::pages");
static_assert(offsetof(::NRadEngine::CPhPagedPool, pagesize) == 24, "offsetof NRadEngine::CPhPagedPool::pagesize");
static_assert(offsetof(::NRadEngine::CPhPagedPool, total) == 32, "offsetof NRadEngine::CPhPagedPool::total");
static_assert(offsetof(::NRadEngine::CPhPagedPool, used) == 40, "offsetof NRadEngine::CPhPagedPool::used");
static_assert(offsetof(::NRadEngine::CPhPagedPool, tag) == 48, "offsetof NRadEngine::CPhPagedPool::tag");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline unsigned __int64 CPhPagedPool::Tag() const { return tag; }
inline unsigned __int64 SPhPageHeader::TotalSize(unsigned __int64 size) { return size + sizeof(SPhPageHeader); }
inline void CPhPagedPool::Reset(unsigned __int64 newpagesize) {
    RAD_ASSERT(SPhPageHeader::TotalSize(newpagesize) <= pages.Size());
    used = 0;
    pagesize = newpagesize;
    total = pages.Size() / SPhPageHeader::TotalSize(pagesize);
    if (++tag == (unsigned __int64)-1)
        tag = 0;
}
}
namespace NRadEngine {
inline unsigned char *SPhPageHeader::Memory() const { return (unsigned char *)(this + 1); }
inline unsigned __int64 CPhPagedPool::PageSize() const { return pagesize; }
template <class T0> inline unsigned __int64 CPhPagedPool::ItemsPerPage() const { return pagesize / sizeof(T0); }
template <class T0> inline unsigned __int64 CPhPagedTable<T0>::ParentPage(unsigned __int64 page) { return (page - 1) / 2; }
template <class T0> SPhPageHeader *CPhPagedTable<T0>::FindPage(unsigned __int64 page) const {
    RAD_ASSERT(p < pages);
    RAD_ASSERT(tag != (unsigned __int64)-1 && tag == pool->Tag());
    if (page == 0)
        return root;
    SPhPageHeader *parent = FindPage(ParentPage(page));
    return parent->children[page & 1];
}
template <class T0> inline T0 &CPhPagedTable<T0>::Get(unsigned __int64 i) {
    RAD_ASSERT(lastp != 0 && pages > 0 && i < used);
    RAD_ASSERT(tag != (unsigned __int64)-1 && tag == pool->Tag());
    const unsigned __int64 ipp = pool->template ItemsPerPage<T0>();
    const unsigned __int64 page = i / ipp;
    const unsigned __int64 index = i - page * ipp;
    return FindPage(page)->template Item<T0>(index);
}
}

#include "os/thread/csysthread_win_xb1.h"
namespace NRadEngine {
template <class T0> inline T0 &SPhPageHeader::Item(unsigned __int64 i) const { return ((T0 *)Memory())[i]; }
template <class T0> inline T0 &CPhPagedTable<T0>::Item(const SPhPageHeader *page, unsigned __int64 i) const { RAD_ASSERT(locali < pool->PageSize() / sizeof(T)); RAD_ASSERT(tag != (unsigned __int64)-1 && tag == pool->Tag()); return page->template Item<T0>(i); }
inline CPhPagedPool::CPhPagedPool() : pages(0, CMemoryContext::CurrentPtr()), total(0), used(0), tag(0xffffffffffffffff) {}
inline SPhPageHeader *CPhPagedPool::AllocatePage() {
    RAD_ASSERT(total > 0 && unint(used) < total);
    const __int64 index = CSysThread::AtomicIncrementVariable64(&used);
    SPhPageHeader *page = (SPhPageHeader *)((char *)pages.Get() + index * SPhPageHeader::TotalSize(pagesize));
    page->children[0] = page->children[1] = 0;
    return page;
}
template <class T0> void CPhPagedTable<T0>::AddPage() {
    lastp = pool->AllocatePage();
    if (!root)
        root = lastp;
    else
        FindPage(ParentPage(pages))->children[pages & 1] = lastp;
    ++pages;
}
template <class T0> unsigned __int64 CPhPagedTable<T0>::Add() {
    RAD_ASSERT(tag != (unsigned __int64)-1 && tag == pool->Tag());
    const unsigned __int64 ipp = pool->template ItemsPerPage<T0>();
    const unsigned __int64 index = used % ipp;
    if (used == pages * ipp)
        AddPage();
    ++used;
    return index;
}
template <class T0> T0 &CPhPagedTable<T0>::Grow(const T0 &entry) {
    RAD_ASSERT(pool != 0);
    RAD_ASSERT(tag != (unsigned __int64)-1 && tag == pool->Tag());
    if (!used)
        tag = pool->Tag();
    const unsigned __int64 index = Add();
    T0 &item = lastp->template Item<T0>(index);
    item = entry;
    return item;
}
template <class T0> T0 &CPhPagedTable<T0>::Grow(const T0 *entry) {
    RAD_ASSERT(pool != 0);
    RAD_ASSERT(tag != (unsigned __int64)-1 && tag == pool->Tag());
    if (!used)
        tag = pool->Tag();
    const unsigned __int64 index = Add();
    T0 &item = lastp->template Item<T0>(index);
    if (entry)
        item = *entry;
    return item;
}
template <class T0> inline unsigned int CPhPagedTable<T0>::Valid() const { return tag != 0xffffffffffffffff && pool && tag == pool->Tag(); }
template <class T0> class CPhPagedTableAccess {
public:
    const CPhPagedTable<T0> *table;
    SPhPageHeader *page;
    unsigned __int64 globali;
    unsigned __int64 locali;
    unsigned __int64 pagei;
    CPhPagedTableAccess(const CPhPagedTable<T0> &t)
        : table(&t), page(0), globali(0xffffffffffffffff), locali(0xffffffffffffffff), pagei(0xffffffffffffffff) {}
    unsigned int SetBefore(unsigned __int64 i) {
        if (i >= table->Used())
            return 0;
        if (i == 0) {
            page = 0;
            return 1;
        }
        const unsigned __int64 ipp = table->pool->template ItemsPerPage<T0>();
        globali = i - 1;
        pagei = globali / ipp;
        locali = globali - pagei * ipp;
        page = table->FindPage(pagei);
        return 1;
    }
    unsigned int Next() {
        if (!page) {
            if (!table->Used())
                return 0;
            page = table->root;
            locali = 0;
            globali = 0;
            pagei = 0;
            return 1;
        }
        RAD_ASSERT(table->used >= 1);
        if (globali >= table->used - 1)
            return 0;
        const unsigned __int64 itemsperpage = table->pool->template ItemsPerPage<T0>();
        RAD_ASSERT(locali < itemsperpage);
        ++globali;
        ++locali;
        if (locali == itemsperpage) {
            locali = 0;
            page = table->FindPage(++pagei);
        }
        return 1;
    }
    T0 &Current() { return table->Item(page, locali); }
};
}

inline unsigned __int64 NRadEngine::CPhPagedPool::Allocated() const { return pages.Size(); }
