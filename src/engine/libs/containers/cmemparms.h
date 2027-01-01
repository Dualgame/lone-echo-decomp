#pragma once
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"

namespace NRadEngine {

template <class T> class CMemParmsT {
public:
    T prealloc; T expandf; CAllocator *allocator;
    CMemParmsT(T p = 0, T e = 32, CAllocator *a = CMemoryContext::CurrentPtr()) : prealloc(p), expandf(e), allocator(a) {}
    T Prealloc() const { return prealloc; }
    T ExpandF() const { return expandf; }
    CAllocator *Allocator() const { return allocator; }
};

}
