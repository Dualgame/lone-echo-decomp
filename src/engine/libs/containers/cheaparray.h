#pragma once

#include "containers/ctemparray.h"
namespace NRadEngine {
class CAllocator;
template <class T0, __int64 N1> class CHeapArray {
public:
    T0 *entries;
    unsigned __int64 count;
    CAllocator *allocator;
protected:
    void RawAlloc();
    void Alloc();
    void Free();
public:
    CHeapArray();
    CHeapArray(unsigned __int64, CAllocator *);
    CHeapArray(const CArrayView<T0, 0> &, CAllocator *);
    CHeapArray(const CArrayView<const T0, 0> &, CAllocator *);
    CHeapArray(const T0 *, unsigned __int64, CAllocator *);
    CHeapArray(T0 *&&, unsigned __int64, CAllocator *);
    CHeapArray(const CHeapArray &);
    CHeapArray(CHeapArray &&);
    ~CHeapArray();
    CHeapArray &operator=(const CHeapArray &);
    CHeapArray &operator=(CHeapArray &&);
    operator CArrayView<T0, 0>();
    operator CArrayView<const T0, 0>() const;
    void Reset();
    void Reset(unsigned __int64, CAllocator *);
    CAllocator *Allocator() const;
    unsigned __int64 Count() const;
    static unsigned __int64 EntrySize();
    unsigned __int64 Size() const;
    T0 &operator[](unsigned __int64);
    const T0 &operator[](unsigned __int64) const;
    T0 *Get();
    const T0 *Get() const;
    T0 *GetEnd();
    const T0 *GetEnd() const;
    char *GetString();
    const char *GetString() const;
    unsigned __int64 Used() const;
    unsigned __int64 UsedSize() const;
    T0 *begin();
    const T0 *begin() const;
    T0 *end();
    const T0 *end() const;
protected:
    template <__int64 M0, __int64 M1> void ConstructArray();
    template <__int64 M0, __int64 M1> void DestructArray();
};
}

namespace NRadEngine {
template <class T0, __int64 N1> inline T0 &CHeapArray<T0, N1>::operator[](unsigned __int64 i) { RAD_ASSERT(i < Count()); return entries[i]; }
template <class T0, __int64 N1> inline const T0 &CHeapArray<T0, N1>::operator[](unsigned __int64 i) const { RAD_ASSERT(i < Count()); return entries[i]; }
template <class T0, __int64 N1> inline unsigned __int64 CHeapArray<T0, N1>::Used() const { return count; }
}

#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine {
template <class T0, __int64 N1> inline CHeapArray<T0, N1>::CHeapArray() : entries(0), count(0), allocator(0) {}
template <class T0, __int64 N1> inline CHeapArray<T0, N1>::~CHeapArray() { Free(); }
template <class T0, __int64 N1> inline CHeapArray<T0, N1>::operator CArrayView<T0, 0>() { return CArrayView<T0, 0>(entries, count); }
template <class T0, __int64 N1> inline unsigned __int64 CHeapArray<T0, N1>::Count() const { return count; }
template <class T0, __int64 N1> inline unsigned __int64 CHeapArray<T0, N1>::EntrySize() { return sizeof(T0); }
template <class T0, __int64 N1> inline unsigned __int64 CHeapArray<T0, N1>::Size() const { return Count() * EntrySize(); }
template <class T0, __int64 N1> inline T0 *CHeapArray<T0, N1>::Get() { return entries; }
template <class T0, __int64 N1> inline const T0 *CHeapArray<T0, N1>::Get() const { return entries; }
template <class T0, __int64 N1> inline T0 *CHeapArray<T0, N1>::GetEnd() { return Get() + Count(); }
template <class T0, __int64 N1> inline const T0 *CHeapArray<T0, N1>::GetEnd() const { return Get() + Count(); }
template <class T0, __int64 N1> inline T0 *CHeapArray<T0, N1>::begin() { return Get(); }
template <class T0, __int64 N1> inline const T0 *CHeapArray<T0, N1>::begin() const { return Get(); }
template <class T0, __int64 N1> inline T0 *CHeapArray<T0, N1>::end() { return GetEnd(); }
template <class T0, __int64 N1> inline const T0 *CHeapArray<T0, N1>::end() const { return GetEnd(); }
template <class T0, __int64 N1> template <__int64 M0, __int64 M1> inline void CHeapArray<T0, N1>::ConstructArray() {
    CAllocatorSelect select(allocator);
    for (unsigned __int64 i = 0; i < count; ++i) {
        CMemory::Construct<T0>(&entries[i]);
    }
}
template <class T0, __int64 N1> template <__int64 M0, __int64 M1> inline void CHeapArray<T0, N1>::DestructArray() {
    CAllocatorSelect select(allocator);
    for (unsigned __int64 i = count - 1; i != static_cast<unsigned __int64>(-1); --i) {
        CMemory::Destruct(&entries[i]);
    }
}
template <class T0, __int64 N1> inline void CHeapArray<T0, N1>::RawAlloc() { entries = static_cast<T0 *>(allocator->Alloc(Size())); }
template <class T0, __int64 N1> inline void CHeapArray<T0, N1>::Alloc() {
    if (count == 0) {
        entries = 0;
    } else {
        RawAlloc();
        ConstructArray<N1, 0>();
    }
}
template <class T0, __int64 N1> inline void CHeapArray<T0, N1>::Free() {
    if (count > 0) {
        DestructArray<N1, 0>();
        allocator->Free(entries);
    }
}
template <> template <> inline void CHeapArray<unsigned char, 0>::ConstructArray<0, 0>() {}
template <> template <> inline void CHeapArray<unsigned char, 0>::DestructArray<0, 0>() {}
template <class T0, __int64 N1> inline char *CHeapArray<T0, N1>::GetString() { return (char *)entries; }
template <class T0, __int64 N1> inline const char *CHeapArray<T0, N1>::GetString() const { return (const char *)entries; }
template <class T0, __int64 N1> inline CHeapArray<T0, N1>::CHeapArray(unsigned __int64 n, CAllocator *alloc) : count(n), allocator(alloc) { Alloc(); }
template <class T0, __int64 N1> inline CHeapArray<T0, N1> &CHeapArray<T0, N1>::operator=(CHeapArray &&rhs) {
    RAD_ASSERT(this != &rhs);
    Free();
    entries = rhs.entries;
    count = rhs.count;
    allocator = rhs.allocator;
    rhs.entries = 0;
    rhs.count = 0;
    rhs.allocator = 0;
    return *this;
}
template <class T0, __int64 N1> void CHeapArray<T0, N1>::Reset() {
    Free();
    entries = 0;
    count = 0;
    allocator = 0;
}
template <class T0, __int64 N1> inline void CHeapArray<T0, N1>::Reset(unsigned __int64 newcount, CAllocator *alloc) {
    Free();
    count = newcount;
    allocator = alloc;
    Alloc();
}
}
