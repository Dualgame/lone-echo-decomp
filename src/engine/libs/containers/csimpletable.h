#pragma once
#include <utility>
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include "containers/cmemparms.h"
#include "essentials/utils.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {

class CStackAllocator;

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
template <class T> class CSimpleTable {
public:
    CAllocator *allocator;
    T *data;
    unsigned __int64 n;
    unsigned __int64 max;
    CSimpleTable() : allocator(0), data(0), n(0), max(0) { Init(0, 0, CMemoryContext::CurrentPtr()); }
    CSimpleTable(unsigned __int64 prealloc, CAllocator *a) : allocator(0), data(0), n(0), max(0) { Init(prealloc, 0, a); }
    explicit CSimpleTable(const CMemParmsT<unsigned __int64> &p) : allocator(0), data(0), n(0), max(0) { Init(p.Prealloc(), 0, p.Allocator()); }
    CSimpleTable(const CSimpleTable &rhs) : allocator(0), data(0), n(0), max(0) {
        Init(rhs.max, 0, CMemoryContext::CurrentPtr());
        n = rhs.n;
        if (n > 0)
            CMemory::Copy(data, rhs.data, n * sizeof(T));
    }
    ~CSimpleTable() { Reset(0); }
    CSimpleTable &operator=(const CSimpleTable &rhs) {
        if (this != &rhs) {
            if (max != rhs.max)
                Init(rhs.max, 0, CMemoryContext::CurrentPtr());
            n = rhs.n;
            if (n > 0)
                CMemory::Copy(data, rhs.data, n * sizeof(T));
        }
        return *this;
    }
    void Init(unsigned __int64 limit, unsigned __int64 alignment, CAllocator *alloc);
    void InitConstruct(unsigned __int64 limit, unsigned __int64 used, CAllocator *alloc) {
        Init(limit, used, alloc);
        SetUsed(limit);
        for (unsigned __int64 i = 0; i < limit; ++i)
            CMemory::Construct<T>(GetEntry(i));
    }
    void Setup(const CMemParmsT<unsigned __int64> &p) { Init(p.Prealloc(), 0, p.Allocator()); }
    void Reset(unsigned int aligned) {
        if (!ReadOnly()) {
            if (data)
                aligned ? (allocator->FreeAligned(data), 0) : (allocator->Free(data), 0);
            allocator = 0;
            data = 0;
            n = 0;
            max = 0;
        } else {
            Detach();
        }
    }
    void Resize(unsigned __int64 limit, unsigned __int64 alignment) {
        RAD_ASSERT(ReadOnly() == false);
        RAD_ASSERT(data != 0);
        RAD_ASSERT(n <= limit);
        if (limit == max)
            return;
        if (limit == 0) {
            Reset(0);
            return;
        }
        max = limit;
        const unsigned __int64 size = limit * sizeof(T);
        if (alignment == 0) {
            data = (T *)allocator->ReAlloc(data, size);
        } else {
            T *newdata = (T *)allocator->AllocAligned(alignment, size);
            CMemory::Copy(newdata, data, n * sizeof(T));
            allocator->FreeAligned(data);
            data = newdata;
        }
    }
    void AllocTemp(CStackAllocator &stack, unsigned __int64 count);
    void FreeTemp(CStackAllocator &stack) {
        stack.FreeAligned(data);
        Detach();
    }
    void FreeTemp() { RAD_ASSERT(allocator != 0); FreeTemp(*(CStackAllocator *)allocator); }
    void Attach(void *mem, unsigned __int64 size) {
        RAD_ASSERT(mem != 0);
        RAD_ASSERT(size > 0);
        RAD_ASSERT(size % sizeof(T) == 0);
        Reset(0);
        data = (T *)mem;
        n = size / sizeof(T);
        max = n;
    }
    void Detach() {
        RAD_ASSERT(IsValid());
        allocator = 0;
        data = 0;
        n = 0;
        max = 0;
    }
    void Grow(const T &v) { RAD_ASSERT(ReadOnly() == false); RAD_ASSERT(data != 0); RAD_ASSERT(n < max); data[n++] = v; }
    void Grow() { RAD_ASSERT(ReadOnly() == false); RAD_ASSERT(data != 0); RAD_ASSERT(n < max); ++n; }
    void GrowAll() { RAD_ASSERT(ReadOnly() == false); RAD_ASSERT(data != 0); RAD_ASSERT(n + Unused() <= max); n += Unused(); }
    void Insert(unsigned __int64 at, const T &entry) {
        RAD_ASSERT(ReadOnly() == false);
        RAD_ASSERT(data != 0);
        RAD_ASSERT(n < max);
        RAD_ASSERT(at <= n);
        if (at < n)
            CMemory::Move(data + at + 1, data + at, (n - at) * sizeof(T));
        data[at] = entry;
        ++n;
    }
    void Insert(unsigned __int64 index, const T *v) {
        RAD_ASSERT(ReadOnly() == false);
        RAD_ASSERT(data != 0);
        RAD_ASSERT(n < max);
        RAD_ASSERT(index <= n);
        if (index < n)
            CMemory::Move(data + index + 1, data + index, (n - index) * sizeof(T));
        if (v)
            data[index] = *v;
        ++n;
    }
    void Remove(unsigned __int64 at) {
        RAD_ASSERT(ReadOnly() == false);
        RAD_ASSERT(data != 0);
        RAD_ASSERT(at < n);
        unsigned __int64 next = at + 1;
        if (next < n)
            CMemory::Move(&data[at], &data[next], (n - next) * sizeof(T));
        --n;
    }
    void RemoveLast() { RAD_ASSERT(ReadOnly() == false); if (n > 0) --n; }
    void RemoveAll() { RAD_ASSERT(ReadOnly() == false); n = 0; }
    void Swap(CSimpleTable &o) {
        NRadEngine::swap(allocator, o.allocator);
        NRadEngine::swap(data, o.data);
        NRadEngine::swap(n, o.n);
        NRadEngine::swap(max, o.max);
    }
    void Transfer(CSimpleTable &rhs) {
        Reset(0);
        allocator = rhs.allocator;
        data = rhs.data;
        n = rhs.n;
        max = rhs.max;
        rhs.Detach();
    }
    T &GetLast() const { RAD_ASSERT(data != 0); RAD_ASSERT(n > 0); return data[n - 1]; }
    T *GetEntry(unsigned __int64 i) const { RAD_ASSERT(data != 0); RAD_ASSERT(i < n); return data + i; }
    unsigned __int64 Used() const { return n; }
    unsigned __int64 Unused() const { return max - n; }
    void SetUsed(unsigned __int64 used) { RAD_ASSERT(used <= max); n = used; }
    unsigned __int64 Last() const { RAD_ASSERT(n > 0); return n - 1; }
    unsigned __int64 Max() const { return max; }
    unsigned int Full() const { return n == max; }
    unsigned int IsEmpty() const { return n == 0; }
    void Remove(unsigned __int64 at, unsigned __int64 count) {
        const unsigned __int64 next = at + count;
        if (next < n)
            CMemory::Move(&data[at], &data[next], (n - next) * sizeof(T));
        n -= count;
    }
    T &operator[](unsigned __int64 i) const { RAD_ASSERT(data != 0); RAD_ASSERT(i < n); return data[i]; }
    unsigned __int64 Size() const { return max * sizeof(T); }
    T *Get() const { return data; }
    unsigned int ReadOnly() const { return !allocator && data; }
    template <class F> void Sort(const F &comparefn) {
        RAD_ASSERT(ReadOnly() == false);
        NRadEngine::Sort<F, T, T *>(data, n, comparefn);
    }
    template <class C = T> void Sort() {
        const auto comparefn = [](const T &l, const T &r) { return C::Compare(l, r); };
        Sort(comparefn);
    }
    template <class T2, class K> __forceinline unsigned int BinarySearch(const K &key, unsigned __int64 &index) const {
        if (!n) {
            index = 0;
            return 0;
        }
        return NRadEngine::BinarySearch<T2, T *, K>(data, n, key, index);
    }
    template <class K> __forceinline unsigned int BinarySearch(const K &key, unsigned __int64 &index) const {
        if (!n) {
            index = 0;
            return 0;
        }
        return NRadEngine::BinarySearch(data, n, key, index);
    }
    template <class K> unsigned __int64 BinarySearch(const K &key) const {
        if (!n)
            return (unsigned __int64)-1;
        return NRadEngine::BinarySearch(data, n, key);
    }
    template <class T2, class K> unsigned __int64 BinarySearch(const K &key) const {
        if (!n)
            return (unsigned __int64)-1;
        return NRadEngine::BinarySearch(data, n, key);
    }
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(allocator);
        RAD_INSPECT(data);
        RAD_INSPECT(n);
        RAD_INSPECT(max);
        return 0;
    }
    T *begin() const { return data; }
    T *end() const { return data + n; }
};

template <class T> void CSimpleTable<T>::Init(unsigned __int64 limit, unsigned __int64 alignment, CAllocator *alloc) {
    Reset(0);
    if (limit == 0)
        return;
    allocator = alloc;
    max = limit;
    RAD_ASSERT(allocator != 0);
    const unsigned __int64 size = limit * sizeof(T);
    data = (T *)(alignment ? allocator->AllocAligned(alignment, size) : allocator->Alloc(size));
}
template <class T> void CSimpleTable<T>::AllocTemp(CStackAllocator &stack, unsigned __int64 count) {
    const unsigned __int64 bytes = count * sizeof(T);
    Attach(stack.AllocAligned(__alignof(T), bytes), bytes);
    n = 0;
    allocator = &stack;
}

}

#include "containers/cstackallocator.h"
