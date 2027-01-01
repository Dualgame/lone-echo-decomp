#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include <new>
#include "containers/cflags.h"
#include "containers/clinearallocator.h"
#include "containers/cmap.h"
#include "containers/cstackallocator.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemory.h"
#include "essentials/ctransferinspector.h"
#include "essentials/utils.h"
#include "essentials/padding.h"
#include "essentials/utils.h"
#include "threading/cthreaddata.h"
namespace NRadEngine {

class CAllocator;
class CLinearAllocator;
class CCompactPoolBufferBase;

struct SCompactPoolHandle {
    unsigned short index;
    unsigned short generation;
    SCompactPoolHandle() : index(0xffff), generation(0) {}
    SCompactPoolHandle(unsigned short i, unsigned short g) : index(i), generation(g) {}
    SCompactPoolHandle(unsigned int v) { *(unsigned int *)this = v; }
    unsigned int AsUint32() const { return *(const unsigned int *)this; }
    void Invalidate() { index = 0xffff; }
    unsigned int Valid() const { return index != 0xffff; }
    static __int64 Compare(const SCompactPoolHandle &a, const SCompactPoolHandle &b) {
        return CompareSimpleTypes<unsigned int, unsigned int>::Compare(a.AsUint32(), b.AsUint32());
    }
    unsigned int operator==(const SCompactPoolHandle &o) const { return Compare(*this, o) == 0; }
    unsigned int operator!=(const SCompactPoolHandle &o) const { return Compare(*this, o) != 0; }
    unsigned int operator>(const SCompactPoolHandle &o) const { return Compare(*this, o) > 0; }
};
static_assert(sizeof(::NRadEngine::SCompactPoolHandle) == 4, "sizeof NRadEngine::SCompactPoolHandle");

class CCompactPoolBase {
public:
    CLinearAllocator *allocator;
    SCompactPoolHandle *indirection;
    unsigned short *free;
    unsigned short *reverseindirection;
    CFlagsT<unsigned char, 1> *disabled;
    CCompactPoolBufferBase *buffers;
    unsigned short maxitems;
    unsigned short numitems;
    unsigned short numenabled;
    SPad<2> pad_;

    CCompactPoolBase() : pad_(0) {
        allocator = nullptr;
        indirection = nullptr;
        free = nullptr;
        reverseindirection = nullptr;
        disabled = nullptr;
        buffers = nullptr;
        maxitems = 0;
        numitems = 0;
        numenabled = 0;
    }
    ~CCompactPoolBase() {}
    SCompactPoolHandle HandleFromCompactIndex(unsigned short c) const {
        SCompactPoolHandle handle;
        handle.index = reverseindirection[c];
        handle.generation = indirection[handle.index].generation;
        return handle;
    }
    SCompactPoolHandle HandleFromSparseIndex(unsigned short s) const {
        SCompactPoolHandle handle;
        handle.index = s;
        handle.generation = indirection[s].generation;
        return handle;
    }

    SCompactPoolHandle InvalidHandle() const { return SCompactPoolHandle(); }
    unsigned int IsValidHandle(SCompactPoolHandle h) const {
        return h.index < maxitems && indirection[h.index].generation == h.generation && indirection[h.index].index < numitems;
    }
    unsigned short GetEntryIndex(SCompactPoolHandle h) const { RAD_ASSERT(IsValidHandle(h)); return indirection[h.index].index; }
    void AddBuffer(CCompactPoolBufferBase *);
    void RemoveBuffer(CCompactPoolBufferBase *);
};
static_assert(sizeof(::NRadEngine::CCompactPoolBase) == 56, "sizeof NRadEngine::CCompactPoolBase");
static_assert(sizeof(CCompactPoolBase) == 0x38, "CCompactPoolBase size");

class CCompactPoolBufferBase {
public:
    CLinearAllocator *allocator;
    CCompactPoolBase *pool;
    CCompactPoolBufferBase *next;
    CCompactPoolBufferBase() : allocator(nullptr), pool(nullptr), next(nullptr) {}
    ~CCompactPoolBufferBase() {}
    virtual void ConstructEntry(unsigned short);
    virtual void DestructEntry(unsigned short);
    virtual void TransferEntry(unsigned short, unsigned short);
    virtual void SwapEntry(unsigned short, unsigned short);
    SCompactPoolHandle HandleFromCompactIndex(unsigned short c) const { return pool->HandleFromCompactIndex(c); }
    unsigned int IsValidHandle(SCompactPoolHandle h) const { return pool->IsValidHandle(h); }
};
static_assert(sizeof(::NRadEngine::CCompactPoolBufferBase) == 32, "sizeof NRadEngine::CCompactPoolBufferBase");
static_assert(sizeof(CCompactPoolBufferBase) == 0x20, "CCompactPoolBufferBase size");

template <class T> class CCompactPoolBuffer : public CCompactPoolBufferBase {
public:
    T *entries;

    CCompactPoolBuffer() : entries(nullptr) {}
    ~CCompactPoolBuffer() { Shutdown(); }
    void Initialize(CCompactPoolBase *pool_, CAllocator &alloc);
    void Shutdown();
    virtual void ConstructEntry(unsigned short);
    virtual void DestructEntry(unsigned short);
    virtual void TransferEntry(unsigned short, unsigned short);
    virtual void SwapEntry(unsigned short, unsigned short);
    T &Get(SCompactPoolHandle h) const { RAD_ASSERT(pool); unsigned short entryidx = pool->GetEntryIndex(h); return entries[entryidx]; }
};

template <class T, class K> class CCompactPool : public CCompactPoolBase {
public:
    T *entries;
    K *owners;
    CSimpleMap<K, unsigned short> lookup;

    CCompactPool() { entries = nullptr; owners = nullptr; }
    ~CCompactPool() { Shutdown(); }
    void Initialize(unsigned __int64, CAllocator &);
    void Shutdown();
    SCompactPoolHandle Create(K);
    SCompactPoolHandle Recreate(SCompactPoolHandle, K);
    void Remove(SCompactPoolHandle);
    unsigned int Enabled(SCompactPoolHandle h) const { unsigned short entryidx = GetEntryIndex(h); return entryidx < numenabled; }
    enum { eAllDisableFlags = 0xff };
    void Enable(SCompactPoolHandle, unsigned char);
    void Disable(SCompactPoolHandle, unsigned char);
    void SwapEntry(unsigned short, unsigned short);
    T &Get(SCompactPoolHandle h) const { unsigned short entryidx = GetEntryIndex(h); return entries[entryidx]; }
    K Owner(SCompactPoolHandle h) const { unsigned short entryidx = GetEntryIndex(h); return owners[entryidx]; }

    SCompactPoolHandle HandleFromOwner(K owner) const {
        RAD_ASSERT(allocator != nullptr);
        unsigned __int64 index;
        if (lookup.FindKey(owner, index)) {
            const unsigned short entryidx = lookup.GetValue(index);
            RAD_ASSERT(entryidx < maxitems);
            const unsigned short indirectionidx = reverseindirection[entryidx];
            RAD_ASSERT(indirectionidx < maxitems);
            RAD_ASSERT(indirection[indirectionidx].index == entryidx);
            SCompactPoolHandle handle;
            handle.index = indirectionidx;
            handle.generation = indirection[indirectionidx].generation;
            return handle;
        }
        return InvalidHandle();
    }
    T *EntryFromOwner(K owner) const {
        unsigned __int64 index;
        if (lookup.FindKey(owner, index)) {
            const unsigned short entryidx = lookup.GetValue(index);
            RAD_ASSERT(entryidx < maxitems);
            return &entries[entryidx];
        }
        return 0;
    }
};

template <class T, class K> void CCompactPool<T, K>::Initialize(unsigned __int64 count, CAllocator &alloc) {
    RAD_ASSERT(count < 0xFFFF);
    Shutdown();

    if (count > 0) {
        const unsigned __int64 memsize = count * (sizeof(SCompactPoolHandle) + sizeof(unsigned short) + sizeof(unsigned short) +
                                                  sizeof(CFlagsT<unsigned char, 1>) + sizeof(T) + sizeof(K) +
                                                  sizeof(typename CSimpleMap<K, unsigned short>::Key));
        allocator = new (alloc.Alloc(sizeof(CLinearAllocator))) CLinearAllocator;
        allocator->Initialize(alloc, memsize, 0, "CCompactPool buffer", 0);
        indirection = (SCompactPoolHandle *)allocator->Alloc(count * sizeof(SCompactPoolHandle));
        free = (unsigned short *)allocator->Alloc(count * sizeof(unsigned short));
        reverseindirection = (unsigned short *)allocator->Alloc(count * sizeof(unsigned short));
        disabled = (CFlagsT<unsigned char, 1> *)allocator->Alloc(count * sizeof(CFlagsT<unsigned char, 1>));
        entries = (T *)allocator->Alloc(count * sizeof(T));
        owners = (K *)allocator->Alloc(count * sizeof(K));
        lookup.Init(count, 0, allocator);
    }

    maxitems = (unsigned short)count;
    numitems = 0;
    numenabled = 0;

    for (unsigned short i = 0; i < maxitems; ++i) {
        indirection[i] = InvalidHandle();
        free[i] = i;
        reverseindirection[i] = 0xffff;
        disabled[i] = CFlagsT<unsigned char, 1>(0);
        owners[i] = K();
    }
}

template <class T, class K> void CCompactPool<T, K>::Shutdown() {
    if (maxitems) {
        for (unsigned short i = 0; i < numitems; ++i)
            CMemory::Destruct(&entries[i]);

        if (allocator) {
            allocator->Free(indirection);
            allocator->Free(free);
            allocator->Free(reverseindirection);
            allocator->Free(disabled);
            allocator->Free(entries);
            allocator->Free(owners);
            lookup.Reset(0);

            CAllocator *parentalloc = allocator->Allocator();
            allocator->Shutdown();
            parentalloc->Free(allocator);
        } else {
            lookup.Reset(0);
        }

        indirection = nullptr;
        free = nullptr;
        reverseindirection = nullptr;
        disabled = nullptr;
        buffers = nullptr;
        entries = nullptr;
        owners = nullptr;

        maxitems = 0;
        numitems = 0;
        numenabled = 0;
    }
}

template <class T, class K> SCompactPoolHandle CCompactPool<T, K>::Create(K owner) {
    RAD_ASSERT(numitems < maxitems);
    unsigned short indirectionidx = free[numitems];
    unsigned short entryidx = numitems;

    ++numitems;

    CMemory::Construct<T>(&entries[entryidx]);
    for (CCompactPoolBufferBase *buffitr = buffers; buffitr; buffitr = buffitr->next)
        buffers->ConstructEntry(entryidx);

    reverseindirection[entryidx] = indirectionidx;
    owners[entryidx] = owner;
    lookup.AddKeySorted(owner, entryidx);

    indirection[indirectionidx].index = entryidx;

    SCompactPoolHandle handle;
    handle.index = indirectionidx;
    handle.generation = indirection[indirectionidx].generation;
    RAD_ASSERT(IsValidHandle(handle));

    disabled[entryidx] = CFlagsT<unsigned char, 1>(0);
    Enable(handle, eAllDisableFlags);

    return handle;
}

template <class T, class K> void CCompactPool<T, K>::SwapEntry(unsigned short aidx, unsigned short bidx) {
    if (aidx == bidx)
        return;
    {
        CAllocatorSelect stksel_(CThreadData<CStackAllocator, 0>::Instance());
        T tempentry;
        CTransferInspector::Transfer(tempentry, entries[aidx]);
        CTransferInspector::Transfer(entries[aidx], entries[bidx]);
        CTransferInspector::Transfer(entries[bidx], tempentry);
    }
    for (CCompactPoolBufferBase *buffitr = buffers; buffitr; buffitr = buffitr->next)
        buffers->SwapEntry(aidx, bidx);

    indirection[reverseindirection[aidx]].index = bidx;
    indirection[reverseindirection[bidx]].index = aidx;

    unsigned short tempidx = reverseindirection[aidx];
    reverseindirection[aidx] = reverseindirection[bidx];
    reverseindirection[bidx] = tempidx;

    CFlagsT<unsigned char, 1> tempdisabled = disabled[aidx];
    disabled[aidx] = disabled[bidx];
    disabled[bidx] = tempdisabled;

    K tempowner = owners[aidx];
    owners[aidx] = owners[bidx];
    owners[bidx] = tempowner;

    unsigned __int64 owneridx;
    if (lookup.FindKey(owners[aidx], owneridx))
        lookup.GetValue(owneridx) = aidx;
    if (lookup.FindKey(owners[bidx], owneridx))
        lookup.GetValue(owneridx) = bidx;
}

template <class T, class K> void CCompactPool<T, K>::Enable(SCompactPoolHandle handle, unsigned char flags) {
    unsigned short entryidx = GetEntryIndex(handle);

    disabled[entryidx].Clear(flags);
    if (disabled[entryidx].True(eAllDisableFlags))
        return;

    if (entryidx < numenabled)
        return;
    SwapEntry(entryidx, numenabled);
    ++numenabled;
}

template <class T, class K> void CCompactPool<T, K>::Disable(SCompactPoolHandle handle, unsigned char flags) {
    unsigned short entryidx = GetEntryIndex(handle);

    disabled[entryidx].SetF(CFlagsT<unsigned char, 1>(flags));
    if (disabled[entryidx].False(eAllDisableFlags))
        return;
    if (entryidx >= numenabled)
        return;
    SwapEntry(entryidx, numenabled - 1);
    --numenabled;
}

inline void CCompactPoolBase::AddBuffer(CCompactPoolBufferBase *buffer) {
    if (!buffers) {
        buffers = buffer;
    } else {
        for (CCompactPoolBufferBase *buffitr = buffers; buffitr; buffitr = buffitr->next) {
            if (buffitr == buffer)
                break;
            if (!buffitr->next) {
                buffitr->next = buffer;
                break;
            }
        }
    }
}

template <class T> void CCompactPoolBuffer<T>::Initialize(CCompactPoolBase *pool_, CAllocator &alloc) {
    Shutdown();
    pool = pool_;
    if (pool && pool->maxitems > 0) {
        pool->AddBuffer(this);
        const unsigned __int64 memsize = pool->maxitems * sizeof(T);
        allocator = new (alloc.Alloc(sizeof(CLinearAllocator))) CLinearAllocator;
        allocator->Initialize(alloc, memsize, 0, "Secondary CCompactPool buffer", 0);
        entries = (T *)allocator->Alloc(pool->maxitems * sizeof(T));
        for (unsigned short i = 0; i < pool->numitems; ++i)
            this->ConstructEntry(i);
    }
}

template <class T> void CCompactPoolBuffer<T>::SwapEntry(unsigned short a, unsigned short b) {
    CAllocatorSelect select(CThreadData<CStackAllocator, 0>::Instance());
    T temp;
    CTransferInspector::Transfer(temp, entries[a]);
    CTransferInspector::Transfer(entries[a], entries[b]);
    CTransferInspector::Transfer(entries[b], temp);
}

}

namespace NRadEngine {
template <class T>
void CCompactPoolBuffer<T>::Shutdown()
{
    if (allocator && pool && entries) {
        CCompactPoolBufferBase *buffitr = pool->buffers;
        if (buffitr == this) {
            pool->buffers = this->next;
        } else {
            while (buffitr && buffitr->next != this)
                buffitr = buffitr->next;
            if (buffitr)
                buffitr->next = this->next;
        }
        for (unsigned short i = 0; i < pool->numitems; ++i)
            CMemory::Destruct(&entries[i]);
        allocator->Free(entries);
        CAllocator *parentalloc = allocator->Allocator();
        allocator->Shutdown();
        parentalloc->Free(allocator);
    }
    pool = nullptr;
    entries = nullptr;
}
}

namespace NRadEngine {
template <class T> void CCompactPoolBuffer<T>::ConstructEntry(unsigned short i) { CMemory::Construct<T>(&entries[i]); }
template <class T> void CCompactPoolBuffer<T>::DestructEntry(unsigned short i) { CMemory::Destruct(&entries[i]); }
template <class T> void CCompactPoolBuffer<T>::TransferEntry(unsigned short a, unsigned short b) { CTransferInspector::Transfer(entries[a], entries[b]); }

template <class T, class K> SCompactPoolHandle CCompactPool<T, K>::Recreate(SCompactPoolHandle handle, K owner) {
    const unsigned short indirectionidx = handle.index;
    const unsigned short entryidx = indirection[indirectionidx].index;
    RAD_ASSERT(indirection[indirectionidx].generation == handle.generation);
    ++indirection[indirectionidx].generation;
    ++handle.generation;
    RAD_ASSERT(IsValidHandle(handle));
    lookup.RemoveKey(owners[entryidx]);
    owners[entryidx] = owner;
    if (!lookup.AddKeySorted(owner, entryidx))
        RAD_ASSERT(false);
    return handle;
}

template <class T, class K> void CCompactPool<T, K>::Remove(SCompactPoolHandle handle) {
    const unsigned short indirectionidx = handle.index;
    ++indirection[indirectionidx].generation;
    const unsigned short entryidx = indirection[indirectionidx].index;
    const unsigned short lastidx = numitems - 1;
    const unsigned short lastindirection = reverseindirection[lastidx];

    --numitems;
    if (entryidx < numenabled)
        --numenabled;

    CMemory::Destruct(&entries[entryidx]);
    CTransferInspector::Transfer(entries[entryidx], entries[lastidx]);
    for (CCompactPoolBufferBase *buffitr = buffers; buffitr; buffitr = buffitr->next) {
        buffers->DestructEntry(entryidx);
        buffers->TransferEntry(entryidx, lastidx);
    }

    lookup.RemoveKey(owners[entryidx]);
    if (entryidx < lastidx) {
        owners[entryidx] = owners[lastidx];
        reverseindirection[entryidx] = lastindirection;
        unsigned __int64 owneridx;
        lookup.FindKey(owners[entryidx], owneridx);
        lookup.GetValue(owneridx) = entryidx;
        indirection[lastindirection].index = entryidx;
    }

    free[lastidx] = indirectionidx;
    indirection[indirectionidx].index = 0xffff;
    reverseindirection[lastidx] = 0xffff;
    if (entryidx < numenabled && lastidx > numenabled)
        SwapEntry(entryidx, numenabled);
}
}

namespace NRadEngine {
inline void CCompactPoolBufferBase::ConstructEntry(unsigned short) {}
inline void CCompactPoolBufferBase::DestructEntry(unsigned short) {}
inline void CCompactPoolBufferBase::SwapEntry(unsigned short, unsigned short) {}
inline void CCompactPoolBufferBase::TransferEntry(unsigned short, unsigned short) {}
}
