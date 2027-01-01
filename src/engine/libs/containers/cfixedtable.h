#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"

#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {

template <class T, __int64 N> class CFixedTable {
public:
    T data[N];
    unsigned int used;
    unsigned int _pad;
    CFixedTable() : used(0), _pad(0) {}
    ~CFixedTable() {}
    const T &operator[](unsigned __int64 i) const { RAD_ASSERT(used <= maxsize); RAD_ASSERT(i < used); return data[i]; }
    T &operator[](unsigned __int64 i) { RAD_ASSERT(used <= maxsize); RAD_ASSERT(i < used); return data[i]; }
    CFixedTable &operator=(const CFixedTable &rhs) {
        if (this != &rhs) {
            used = rhs.used;
            if (used > 0)
                CMemory::Copy(data, rhs.data, used * sizeof(T));
        }
        return *this;
    }
    void Grow() { RAD_ASSERT(used + 1 <= maxsize); ++used; }
    void Grow(const T &v) {
        RAD_ASSERT(used + 1 <= maxsize);
        ++used;
        GetLast() = v;
    }
    void Grow(const T &v, unsigned __int64 count) {
        RAD_ASSERT(used + (unsigned int)count <= maxsize);
        const unsigned int at = used;
        used += (unsigned int)count;
        for (unsigned __int64 i = at; i < used; ++i)
            (*this)[i] = v;
    }
    void GrowByCount(unsigned __int64 count) { RAD_ASSERT(used + static_cast<uint32>(count) <= maxsize); used += (unsigned int)count; }
    void GrowAll() { used = (unsigned int)N; }
    void Insert(unsigned __int64 at, const T &v, unsigned __int64 count) {
        if (at >= used) {
            Grow(v, count);
            return;
        }
        const unsigned __int64 tail = used - at;
        GrowByCount(count);
        if (tail > 0)
            CMemory::Move(data + at + count, data + at, tail * sizeof(T));
        for (const unsigned __int64 end = CMath::Min(at + count, (unsigned __int64)used); at < end; ++at)
            data[at] = v;
    }
    void Remove(unsigned __int64 at) {
        RAD_ASSERT(at < used);
        for (unsigned __int64 i = at; i < used - 1; ++i)
            data[i] = data[i + 1];
        --used;
    }
    void RemoveLast() { if (used > 0) --used; }
    void RemoveAll() { SetUsed(0); }
    void SetUsed(unsigned __int64 n) { RAD_ASSERT((unsigned int)n <= maxsize); used = (unsigned int)n < (unsigned int)N ? (unsigned int)n : (unsigned int)N; }
    static constexpr unsigned __int64 Max() { return N; }
    static unsigned __int64 Size() { return sizeof(data); }
    unsigned __int64 Used() const { return used; }
    unsigned __int64 Last() const { return used - 1; }
    unsigned int Empty() const { return used == 0; }
    unsigned int Full() const { return used == N; }
    T &GetLast() { return data[used - 1]; }
    const T &GetLast() const { return data[used - 1]; }
    T *Get() { return data; }
    void *DataPointer() { return data; }
    const T *begin() const { if (!used) return NULL; return data; }
    const T *end() const { if (!used) return NULL; return data + used; }
    template <__int64 N1> void Append(const CFixedTable<T, N1> &other) {
        RAD_ASSERT(used + other.Used() <= maxsize);
        for (unsigned __int64 i = 0; i < other.Used(); ++i)
            Grow(other[i]);
    }
    template <class F, class K> unsigned __int64 BinarySearch(const K &key, const F &f) const {
        if (used == 0)
            return (unsigned __int64)-1;
        const T *items = data;
        return NRadEngine::BinarySearch(items, used, key, f);
    }
    template <class F, class K> unsigned int BinarySearch(const K &key, unsigned __int64 &index, const F &f) const {
        if (used == 0) {
            index = 0;
            return 0;
        }
        const T *items = data;
        return NRadEngine::BinarySearch(items, used, key, index, f);
    }
    template <class F> void Sort(const F &comparefn) {
        if (used != 0)
            NRadEngine::Sort<F, T, T *>(data, used, comparefn);
    }
    template <class C> void Sort() {
        if (used == 0)
            return;
        NRadEngine::Sort<C, T, T *>(data, used);
    }
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, data, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
        RAD_INSPECT_REPORT(used);
        RAD_INSPECT_REPORT(_pad);
        return 0;
    }
};

}

namespace NRadEngine {
template <class T0> class CFixedTable16 : public CFixedTable<T0, 16> {};
}
