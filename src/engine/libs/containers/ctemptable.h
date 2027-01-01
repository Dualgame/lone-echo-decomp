#pragma once
#include <utility>
#include <type_traits>
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/carrayview.h"
#include "engine/libs/essentials/cmemory.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
template <class T, int A> class CTempArray {
public:
    T *data;
    unsigned __int64 count;
protected:
    void RawAlloc() { data = (T *)((CAllocator *)(CStackAllocator *)CThreadData<CStackAllocator, 0>())->Alloc(Size()); }
    void Alloc() {
        if (!count)
            data = NULL;
        else {
            RawAlloc();
            ConstructArray<0, 0>(0, count);
        }
    }
    void Free() {
        if (count) {
            DestructArray<0, 0>(0, count);
            ((CAllocator *)(CStackAllocator *)CThreadData<CStackAllocator, 0>())->Free(data);
        }
    }
    template <int kConstruct, int kUnused> void ConstructArray(unsigned __int64 first, unsigned __int64 n) {}
    template <int kDestruct, int kUnused> void DestructArray(unsigned __int64 first, unsigned __int64 n) {}
    void CopyArray(const T *src) { CMemory::Copy(data, src, Size()); }
public:
    CTempArray() : data(NULL), count(0) {}
    CTempArray(unsigned __int64 n) : count(n) { Alloc(); }
    CTempArray(const CArrayView<T, 0> &src) {
        if (!src.Get()) {
            count = 0;
            data = NULL;
        } else {
            count = src.Count();
            RawAlloc();
            CopyArray(src.Get());
        }
    }
    ~CTempArray() { Free(); }
    CTempArray &operator=(CTempArray &&other) {
        if (this != &other) {
            Free();
            data = other.data;
            count = other.count;
            other.data = NULL;
            other.count = 0;
        }
        return *this;
    }
    operator CArrayView<T, 0>() { return CArrayView<T, 0>(data, count); }
    operator CArrayView<const T, 0>() const { return CArrayView<const T, 0>(data, count); }
    void Reset() {
        Free();
        data = NULL;
        count = 0;
    }
    void Reset(unsigned __int64 n);
    unsigned __int64 Count() const { return count; }
    static unsigned __int64 EntrySize() { return sizeof(T); }
    unsigned __int64 Size() const { return Count() * EntrySize(); }
    T &operator[](unsigned __int64 i) { RAD_ASSERT(i < Count()); return data[i]; }
    T *Get() const { return data; }
    char *GetString() { return (char *)data; }
    unsigned __int64 Used() const { return Count(); }
    unsigned __int64 UsedSize() const { return Used() * sizeof(T); }
};

template <class T, int A> void CTempArray<T, A>::Reset(unsigned __int64 n) {
    Free();
    count = n;
    Alloc();
}
}

namespace NRadEngine {
template <class T, __int64 N> class CTempTable : public CTempArray<T, N> {
protected:
    void ConstructEntries(T *lhs, const T *rhs, unsigned __int64 n) { CMemory::Copy(lhs, rhs, n * EntrySize()); }
    template <int kCopyable, typename std::enable_if<kCopyable != 0, int>::type = 0>
    void ConstructEntries(T *lhs, T *&&rhs, unsigned __int64 n) { CMemory::Copy(lhs, rhs, n * EntrySize()); }
    template <int kCopyable, typename std::enable_if<kCopyable == 0, int>::type = 0>
    void ConstructEntries(T *lhs, T *&&rhs, unsigned __int64 n) {
        CAllocatorSelect sel_(CThreadData<CStackAllocator, 0>::Instance());
        for (unsigned __int64 i = 0; i < n; ++i)
            new (&lhs[i]) T(std::move(rhs[i]));
    }
    unsigned __int64 used;
public:
    CTempTable(unsigned __int64 n) : CTempArray<T, N>(n), used(0) {}
    template <int kDestruct, int kUnused> void DestructEntries() {}
    ~CTempTable() { DestructEntries<0, 0>(); }
    operator CArrayView<const T, N>() const { return CArrayView<const T, N>(this->data, used); }
    void Grow() { RAD_ASSERT(used < Max()); ++used; }
    void Grow(const T &item) {
        RAD_ASSERT(used < Max());
        ConstructEntries(&(*this)[used], &item, 1);
        ++used;
    }
    void Reset() {
        DestructEntries<0, 0>();
        CTempArray<T, N>::Reset();
        used = 0;
    }
    unsigned __int64 Used() const { return used; }
    unsigned __int64 Max() const { return this->count; }
protected:
    static unsigned __int64 EntrySize() { return sizeof(T); }
public:
    unsigned __int64 UsedSize() const { return Used() * EntrySize(); }
    void Grow(T &&item) {
        RAD_ASSERT(used < Max());
        ConstructEntries<std::is_trivially_copyable<T>::value>(&CTempArray<T, N>::operator[](used), std::move(&item), 1);
        ++used;
    }
    T &operator[](unsigned __int64 i) { RAD_ASSERT(i < used); return this->Get()[i]; }
};
}
