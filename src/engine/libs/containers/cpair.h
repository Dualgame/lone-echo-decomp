#pragma once
#include "essentials/cmemory.h"

namespace NRadEngine {

template <class T0, class T1> class CPair {
    void SetPaddingToZero() {
        char *start = (char *)this;
        char *secondstart = (char *)&second;
        __int64 midpadsz = (secondstart - start) - sizeof(T0);
        if (midpadsz > 0)
            CMemory::Fill(start + sizeof(T0), 0, midpadsz);
        __int64 endpadsz = sizeof(*this) - ((secondstart - start) + sizeof(T1));
        if (endpadsz > 0)
            CMemory::Fill(start + (secondstart - start) + sizeof(T1), 0, endpadsz);
    }
public:
    T0 first;
    T1 second;
    template <class I> int Inspect(I &inspector);
    CPair() { SetPaddingToZero(); }
    CPair(const T0 &a, const T1 &b) : first(a), second(b) { SetPaddingToZero(); }
    const CPair &operator=(const CPair &p) {
        if (this != &p) {
            first = p.first;
            second = p.second;
        }
        return *this;
    }
};

template <class A, class B> inline unsigned int operator>(const CPair<A, B> &a, const CPair<A, B> &b) {
    if (a.first != b.first)
        return a.first > b.first;
    if (a.second != b.second)
        return a.second > b.second;
    return 0;
}
template <class A, class B> inline unsigned int operator<(const CPair<A, B> &a, const CPair<A, B> &b) { return b > a; }

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class T0, class T1> template <class I> int CPair<T0, T1>::Inspect(I &inspector) {
    RAD_INSPECT(first);
    RAD_INSPECT(second);
    return 0;
}
}
