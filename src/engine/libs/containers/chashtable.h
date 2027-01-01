#pragma once
#include <utility>
#include "containers/ctable.h"
#include "essentials/callocatorselect.h"
#include "containers/cmemparms.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "essentials/padding.h"
namespace NRadEngine {
template <bool B, class R> struct SPaddedVarNoPadIf {};
template <class R> struct SPaddedVarNoPadIf<true, R> {
    typedef R Type;
};
template <class T, unsigned __int64 Align, class P> struct SPaddedVar {
    T var;
    SPad<Align - sizeof(T) % Align> pad;
    SPaddedVar() = default;
    explicit SPaddedVar(const T &v) : var(v) {}
    operator T &() { return var; }
    operator const T &() const { return var; }
    T &operator*() { return var; }
    const T &operator*() const { return var; }
    T *operator->() { return &var; }
    const T *operator->() const { return &var; }
};
template <class T, unsigned __int64 Align>
struct SPaddedVar<T, Align, typename SPaddedVarNoPadIf<sizeof(T) % (Align ? Align : 1) == 0, void>::Type> {
    T var;
    SPaddedVar() = default;
    explicit SPaddedVar(const T &v) : var(v) {}
    operator T &() { return var; }
    operator const T &() const { return var; }
    T &operator*() { return var; }
    const T &operator*() const { return var; }
    T *operator->() { return &var; }
    const T *operator->() const { return &var; }
};
}

namespace NRadEngine {

template <class T0> inline unsigned short CastHashKey(const unsigned __int64 &k) { return (unsigned short)k; }

template <class T, class K, unsigned short (*H)(const K &)> class CHashTable {
public:
    struct SRecord {
        unsigned short next, alive, nextlive, prevlive;
        SPaddedVar<K, 8, void> key;
        SPaddedVar<T, 8, void> item;
    };
    CTable<unsigned short> hash;
    CTable<SRecord *> records;
    unsigned short deadlist, livelist, deadcount, livecount;
    unsigned int itemsper, pagesize;
protected:
    void AllocPage() {
        CAllocatorSelect msel(records.Allocator());
        SRecord *rec = (SRecord *)CMemoryContext::Current().Alloc(pagesize);
        records.Grow(rec);
        unsigned short idx = (unsigned short)(itemsper * records.Used());
        deadcount += (unsigned short)itemsper;
        for (SRecord *cur = rec + itemsper; cur != rec;) {
            --cur;
            cur->alive = 0;
            cur->nextlive = 0xffff;
            cur->prevlive = 0xffff;
            cur->next = deadlist;
            deadlist = --idx;
        }
    }
    void FreePages();
    SRecord &RecordAt(unsigned __int64 idx) const { return records[idx / itemsper][idx % itemsper]; }
public:
    CHashTable(const CMemParmsT<unsigned __int64> &dp)
        : hash(CMemParmsT<unsigned __int64>(0, 0x20, &CMemoryContext::Current())),
          records(CMemParmsT<unsigned __int64>(0, 0x20, &CMemoryContext::Current())), deadlist(0xffff),
          livelist(0xffff), deadcount(0), livecount(0) {
        itemsper = (unsigned int)(dp.expandf ? dp.expandf : dp.prealloc ? dp.prealloc : 1);
        pagesize = itemsper * sizeof(SRecord);
        hash.Reset(0x1000, 0);
        CMemory::Fill(hash.GetString(), 0xff, hash.Size());
        for (unsigned __int64 prepage = (dp.Prealloc() + itemsper - 1) / itemsper; prepage; --prepage)
            AllocPage();
    }
    CHashTable(bool) : deadlist(0xffff), livelist(0xffff), deadcount(0), livecount(0), itemsper(0), pagesize(0) {}
    ~CHashTable() {
        CAllocatorSelect msel(records.Allocator());
        while (livelist != 0xffff) {
            SRecord &r = records[livelist / itemsper][livelist % itemsper];
            livelist = r.nextlive;
            CMemory::Destruct(&r.key);
            CMemory::Destruct(&*r.item);
        }
        FreePages();
    }
    void Setup(const CMemParmsT<unsigned __int64> &dp) {
        DestroyAll();
        itemsper = (unsigned int)(dp.ExpandF() ? dp.ExpandF() : dp.Prealloc() ? dp.Prealloc() : 1);
        pagesize = itemsper * sizeof(SRecord);
        records.Setup(CMemParmsT<unsigned __int64>(0, 0x20, dp.Allocator()));
        hash.SetAllocator(*dp.Allocator());
        hash.Reset(0x1000, 0);
        CMemory::Fill(hash.GetString(), 0xff, hash.Size());
        const unsigned __int64 prepages = (dp.Prealloc() + itemsper - 1) / itemsper;
        for (unsigned __int64 i = 0; i < prepages; ++i)
            AllocPage();
    }
    unsigned __int64 LiveCount() const { return livecount; }
    unsigned __int64 Find(const K &k) const {
        unsigned short index = hash[H(k) & 0xfff];
        while (index != 0xffff) {
            SRecord &r = RecordAt(index);
            if (r.key.var == k)
                return index;
            index = r.next;
        }
        return (unsigned __int64)-1;
    }
    unsigned __int64 Next(unsigned __int64 idx) const {
        unsigned short next = idx == (unsigned __int64)-1 ? livelist : RecordAt(idx).nextlive;
        return next == 0xffff ? (unsigned __int64)-1 : next;
    }
    unsigned int Exists(const K &k) const { return Find(k) != (unsigned __int64)-1; }
    const K &KeyAtIndex(unsigned __int64 idx) const { return RecordAt(idx).key; }
    const K &KeyAtItem(const T &item) const {
        return *reinterpret_cast<const SPaddedVar<K, 8, void> *>(reinterpret_cast<const char *>(&item) - sizeof(SPaddedVar<K, 8, void>));
    }
    T &ItemAtIndex(unsigned __int64 idx) const { return RecordAt(idx).item; }
    T *Resolve(const K &k) const {
        const unsigned __int64 idx = Find(k);
        return idx == (unsigned __int64)-1 ? 0 : &ItemAtIndex(idx);
    }
    unsigned int Destroy(const K &key) {
        CAllocatorSelect msel(records.Allocator());
        unsigned short *index = &hash[H(key) & 0xfff];
        while (*index != 0xffff) {
            SRecord &rec = RecordAt(*index);
            if (rec.key == key) {
                if (rec.prevlive == 0xffff)
                    livelist = rec.nextlive;
                else
                    RecordAt(rec.prevlive).nextlive = rec.nextlive;
                if (rec.nextlive != 0xffff)
                    RecordAt(rec.nextlive).prevlive = rec.prevlive;
                const unsigned short cur = *index;
                *index = rec.next;
                rec.next = deadlist;
                deadlist = cur;
                --livecount;
                ++deadcount;
                CMemory::Destruct(&rec.key);
                rec.alive = 0;
                rec.nextlive = 0xffff;
                rec.prevlive = 0xffff;
                CMemory::Destruct(&rec.item.var);
                return 1;
            }
            index = &rec.next;
        }
        return 0;
    }
    void DestroyAll();
    void DiscardAll() {
        CMemory::Fill(hash.GetString(), 0xff, hash.Size());
        FreePages();
    }
    struct SIter {
        const CHashTable &ht;
        unsigned __int64 iter;
        unsigned __int64 next;
        unsigned int operator!=(const SIter &rhs) const { return &ht != &rhs.ht || iter != rhs.iter; }
        SIter &operator++() {
            iter = next;
            next = ht.Next(iter);
            return *this;
        }
        T &operator*() { return ht.ItemAtIndex(iter); }
        SIter(const CHashTable &table, unsigned __int64 idx) : ht(table), iter(idx), next(table.Next(idx)) {}
    };
    SIter begin() { return SIter(*this, Next((unsigned __int64)-1)); }
    SIter end() { return SIter(*this, (unsigned __int64)-1); }
    template <class... A> T &FindOrCreate(const K &key, unsigned int *existed, A &&... args) {
        CAllocatorSelect msel(records.Allocator());
        unsigned short *index = &hash[H(key) & 0xfff];
        while (*index != 0xffff) {
            SRecord &rec = RecordAt(*index);
            if (rec.key == key) {
                if (existed)
                    *existed = 1;
                return rec.item;
            }
            index = &rec.next;
        }
        if (existed)
            *existed = 0;
        if (deadlist == 0xffff) {
            AllocPage();
            RAD_ASSERT(deadlist != 0xffff);
        }
        *index = deadlist;
        const unsigned short savedidx = *index;
        deadlist = RecordAt(deadlist).next;
        --deadcount;
        SRecord &rec = RecordAt(savedidx);
        CMemory::Construct<K>(&rec.key, key);
        rec.next = 0xffff;
        rec.alive = 1;
        rec.nextlive = livelist;
        rec.prevlive = 0xffff;
        livelist = savedidx;
        if (rec.nextlive != 0xffff)
            RecordAt(rec.nextlive).prevlive = savedidx;
        ++livecount;
        CMemory::Construct<T>(&rec.item, std::forward<A>(args)...);
        return rec.item;
    }
    template <class... A> T &FindOrCreate(const K &key, A &&... args) {
        unsigned int existed;
        return FindOrCreate(key, &existed, std::forward<A>(args)...);
    }
};

template <class T, class K, unsigned short (*H)(const K &)> void CHashTable<T, K, H>::FreePages() {
    CAllocatorSelect msel(records.Allocator());
    for (unsigned __int64 i = 0; i < records.iused; ++i) {
        CMemoryContext::Current().Free(records[i]);
        records[i] = 0;
    }
    deadcount = livecount = 0;
    deadlist = livelist = 0xffff;
    records.iused = 0;
}

}

#include "engine/libs/containers/ctemptable.h"
namespace NRadEngine {
template <class T, class K, unsigned short (*H)(const K &)> void CHashTable<T, K, H>::DestroyAll() {
    CAllocatorSelect msel(records.Allocator());
    CTempArray<SRecord *, 0> cached(records.Used());
    CMemory::Copy(cached.Get(), records.Get(), cached.Size());
    unsigned __int64 live = livelist;
    CMemory::Fill(hash.GetString(), 0xff, hash.Size());
    records.RemoveAll();
    deadcount = 0;
    livecount = 0;
    deadlist = 0xffff;
    livelist = 0xffff;
    while (live != 0xffff) {
        SRecord &r = cached[live / itemsper][live % itemsper];
        live = r.nextlive;
        CMemory::Destruct(&r.key);
        CMemory::Destruct(&r.item.var);
    }
    for (unsigned __int64 i = 0; i < cached.Used(); ++i) {
        CMemoryContext::Current().Free(cached[i]);
        cached[i] = 0;
    }
}
}
