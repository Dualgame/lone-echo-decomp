#pragma once
#include "engine/libs/containers/ctable.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/containers/cfreelist.h"

namespace NRadEngine {
template <class T> class CFreeListT {
public:
    struct SRange {
        T first;
        T last;
    };
    CTable<SRange> ranges;
    unsigned __int64 maxcount;
    unsigned __int64 used;
private:
    CFreeListT(const CFreeListT &);
public:
    CFreeListT();
private:
    CFreeListT & operator=(const CFreeListT &);
public:
    ~CFreeListT();
    void Init(unsigned __int64, CAllocator *);
    void Init(unsigned __int64, unsigned __int64, CAllocator *);
    void Reset();
    unsigned int AllocID(T &);
    void FreeID(T);
    unsigned int AllocRange(T &, unsigned __int64);
    void FreeRange(T, unsigned __int64);
    void FreeAll();
    unsigned int IsUsed(T) const;
    unsigned int AllUsed(T, unsigned __int64) const;
    unsigned int GetFirstUsed(T &) const;
    unsigned int GetLastUsed(T &) const;
    unsigned __int64 Fragments() const;
    unsigned __int64 LargestFreeCount() const;
    unsigned int IsFull() const;
    unsigned __int64 MaxCount() const;
    unsigned __int64 Used() const;
};
static_assert(sizeof(CFreeListT<unsigned short>) == 72, "sizeof CFreeListT<unsigned short>");
static_assert(sizeof(CFreeListT<unsigned int>) == 72, "sizeof CFreeListT<unsigned int>");
static_assert(sizeof(CFreeListT<unsigned __int64>) == 72, "sizeof CFreeListT<unsigned __int64>");
static_assert(sizeof(CFreeListT<unsigned int>::SRange) == 8, "sizeof CFreeListT<unsigned int>::SRange");
}

namespace NRadEngine {
template <class T> unsigned __int64 CFreeListT<T>::MaxCount() const { return maxcount; }
template <class T> unsigned __int64 CFreeListT<T>::Used() const { return used; }
}

namespace NRadEngine {
template <class T>
CFreeListT<T>::CFreeListT()
    : ranges(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), maxcount(0), used(0) {}
}

namespace NRadEngine {
template <class T>
void NRadEngine::CFreeListT<T>::FreeAll()
{
    ranges.RemoveAll();
    SRange range = { 0, maxcount - 1 };
    ranges.Grow(range);
    maxcount = 0;
    used = 0;
}
}

namespace NRadEngine {
template <class T> unsigned int CFreeListT<T>::GetLastUsed(T &index) const {
    RAD_ASSERT(maxcount > 0);
    if (ranges.Used() == 0) {
        index = (T)(maxcount - 1);
        return 1;
    }
    const SRange &last = ranges[ranges.Used() - 1];
    if (last.first == 0 && last.last == (T)(maxcount - 1))
        return 0;
    index = last.last == (T)(maxcount - 1) ? last.first - 1 : (T)(maxcount - 1);
    return 1;
}
template <class T> void CFreeListT<T>::Init(unsigned __int64 maxcount_, CAllocator *allocator) {
    RAD_ASSERT(maxcount == 0);
    RAD_ASSERT(maxcount_ > 0);
    RAD_ASSERT(maxcount_ <= unint(std::numeric_limits<T>::max()));
    maxcount = maxcount_;
    if (allocator)
        ranges.SetAllocator(*allocator);
    SRange range = { 0, (T)(maxcount - 1) };
    ranges.Grow(range);
}
template <class T> void CFreeListT<T>::Init(unsigned __int64 maxcount_, unsigned __int64 claimed, CAllocator *allocator) {
    RAD_ASSERT(maxcount == 0);
    RAD_ASSERT(maxcount_ > 0);
    RAD_ASSERT(maxcount_ <= unint(std::numeric_limits<T>::max()));
    maxcount = maxcount_;
    used = claimed;
    if (allocator)
        ranges.SetAllocator(*allocator);
    SRange initrange = { (T)claimed, (T)(maxcount - 1) };
    ranges.Grow(initrange);
}
template <class T> void CFreeListT<T>::Reset() {
    ranges.Reset();
    maxcount = 0;
    used = 0;
}
template <class T> unsigned int CFreeListT<T>::AllocID(T &id) { return AllocRange(id, 1); }
template <class T> unsigned int CFreeListT<T>::AllocRange(T &first, unsigned __int64 count) {
    RAD_ASSERT(count > 0);
    RAD_ASSERT(count <= maxcount);
    for (unsigned __int64 i = 0; i < ranges.Used(); ++i) {
        SRange &range = ranges[i];
        const unsigned __int64 numinrange = (unsigned __int64)(range.last - range.first) + 1;
        if (numinrange > count) {
            first = range.first;
            range.first += (T)count;
            used += count;
            return 1;
        } else if (numinrange == count) {
            first = range.first;
            ranges.Remove(i, 1);
            used += count;
            return 1;
        }
    }
    return 0;
}
template <> __forceinline unsigned int CFreeListT<unsigned __int64>::AllocRange(unsigned __int64 &first, unsigned __int64 count) {
    RAD_ASSERT(count > 0);
    RAD_ASSERT(count <= maxcount);
    for (unsigned __int64 i = 0; i < ranges.Used(); ++i) {
        SRange &range = ranges[i];
        const unsigned __int64 numinrange = (unsigned __int64)(range.last - range.first) + 1;
        if (numinrange > count) {
            first = range.first;
            range.first += count;
            used += count;
            return 1;
        } else if (numinrange == count) {
            first = range.first;
            ranges.Remove(i, 1);
            used += count;
            return 1;
        }
    }
    return 0;
}
template <class T> void CFreeListT<T>::FreeID(T id) { FreeRange(id, 1); }
template <class T> void CFreeListT<T>::FreeRange(T first, unsigned __int64 count) {
    const T last = (T)(first + count - 1);
    for (unsigned __int64 i = 0; i < ranges.Used(); ++i) {
        SRange &range = ranges[i];
        if (range.first > 0 && last < range.first - 1) {
            SRange newrange = { first, last };
            ranges.Insert(i, newrange, 1);
            used -= count;
            return;
        }
        if (range.first > 0 && last == range.first - 1) {
            range.first = first;
            used -= count;
            if (i > 0 && ranges[i - 1].last == range.first - 1) {
                range.first = ranges[i - 1].first;
                ranges.Remove(i - 1, 1);
            }
            return;
        }
        if (first == range.last + 1) {
            range.last += (T)count;
            used -= count;
            const unsigned __int64 next = i + 1;
            if (next < ranges.Used() && ranges[i + 1].first == range.last + 1) {
                range.last = ranges[i + 1].last;
                ranges.Remove(i + 1, 1);
            }
            return;
        }
    }
    SRange newrange = { first, last };
    ranges.Grow(newrange);
    used -= count;
}
}

namespace NRadEngine {
template <class T> CFreeListT<T>::~CFreeListT() { Reset(); }
template <class T> unsigned int CFreeListT<T>::IsFull() const { return used == maxcount; }
}
