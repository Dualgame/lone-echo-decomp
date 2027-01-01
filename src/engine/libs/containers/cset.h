#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "containers/ctable.h"
#include "essentials/utils.h"
#include "numerics/cmath.h"
namespace NRadEngine {
template <class T0, template <class> class C0> class CSet : public C0<T0> {
public:
    enum { eUnsorted = 4 };
    CSet() : C0<T0>() {}
    CSet(const CSet &);
    CSet(const CMemParmsT<unsigned __int64> &parms) : C0<T0>(parms) {}
    CSet &operator=(const CSet &rhs) {
        this->flags.SetTo(eUnsorted, rhs.flags.True(eUnsorted));
        C0<T0>::operator=(rhs);
        return *this;
    }
    unsigned int operator>(const CSet &) const;
    unsigned int operator<(const CSet &) const;
    unsigned int operator==(const CSet &) const;
    unsigned int operator!=(const CSet &) const;
    const T0 &operator[](__int64 index) const {
        if (index < 0)
            index += this->Used();
        RAD_ASSERT(index >= 0);
        RAD_ASSERT((unsigned __int64)index < this->Used());
        return C0<T0>::operator[](index);
    }
    unsigned int Contains(const T0 &key) const {
        unsigned __int64 pos;
        return Find(key, pos);
    }
    unsigned int Find(const T0 &key, unsigned __int64 &pos) const {
        RAD_ASSERT(this->flags.False(eUnsorted));
        pos = 0;
        unsigned __int64 minpos = 0;
        unsigned __int64 maxpos = this->Used();
        while (minpos < maxpos) {
            unsigned __int64 mid = (minpos + maxpos + 1) >> 1;
            pos = mid - 1;
            RAD_ASSERT(pos >= 0);
            RAD_ASSERT(pos < this->iused);
            if (key > *this->Item_(pos))
                minpos = mid;
            else if (*this->Item_(pos) > key)
                maxpos = pos;
            else
                return 1;
        }
        RAD_ASSERT(minpos == maxpos);
        pos = maxpos;
        return 0;
    }
    unsigned __int64 Find(const T0 &key) const {
        unsigned __int64 pos;
        unsigned int found = Find(key, pos);
        if (found)
            return pos;
        return (unsigned __int64)-1;
    }
    unsigned int FindAndRemove(const T0 &key) {
        unsigned __int64 pos;
        unsigned int found = Find(key, pos);
        if (found)
            this->Remove(pos, 1);
        return found;
    }
    unsigned int Add(const T0 &key) {
        unsigned __int64 pos;
        if (Find(key, pos))
            return 0;
        RAD_ASSERT(pos <= this->Used());
        this->Insert(pos, key, 1);
        return 1;
    }
    unsigned int AddAtIndex(const T0 &, unsigned __int64);
    unsigned int AddSet(const CSet &rhs) {
        const unsigned __int64 used = this->Used();
        Append(rhs);
        return this->Used() > used;
    }
    void AddUnsorted(const T0 &key) {
        this->flags.Set(eUnsorted);
        C0<T0>::Grow(key);
    }
    void Grow() {
        this->flags.Set(eUnsorted);
        C0<T0>::Grow();
    }
    void AddSetUnsorted(const CSet &);
    void Swap(CSet &);
    void Swap(C0<T0> &);
    void Transfer(CSet &rhs) {
        this->flags = rhs.flags;
        C0<T0>::Transfer(rhs);
    }
    void Append(const C0<T0> &rhs) {
        for (unsigned __int64 i = 0; i < rhs.Used(); ++i)
            Add(rhs[i]);
    }
    void Sort() { Sort<CompareSimpleTypes<T0, T0> >(); }
    template <class C> void Sort();
    unsigned int Sorted() const;
    unsigned int Valid() const;
    void SetSorted(unsigned int sorted) { this->flags.SetTo(eUnsorted, !sorted); }
};
template <class T0, template <class> class C0> template <class C> void CSet<T0, C0>::Sort() {
    if (this->flags.False(eUnsorted))
        return;
    C0<T0>::template Sort<C>();
    __int64 last = 0;
    for (__int64 i = 1; (unsigned __int64)i < this->iused; ++i) {
        if (C::Compare((*this)[i], (*this)[last]) != 0) {
            ++last;
            if (i != last)
                this->SwapEntries(i, last);
        }
    }
    ++last;
    this->SetUsed(CMath::Min<unsigned __int64>(last, this->Used()), 0);
    this->flags.Clear(eUnsorted);
}
}
