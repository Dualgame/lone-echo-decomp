#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "containers/csimpletable.h"
#include "containers/cbitmap.h"
#include "numerics/cmath.h"

namespace NRadEngine {

template <class T, class I> class CSimplePool {
public:
    CSimpleTable<T> data;
    CSimpleTable<I> freeindices;
    CBitMap bitmap;
    I lastused;
    I maxsize;
    CSimplePool() : lastused(0), maxsize(0) {}
    ~CSimplePool() { Shutdown(); }
    void Initialize(I max, CAllocator *a) {
        data.Reset(1);
        freeindices.Reset(1);
        maxsize = max;
        data.Init(maxsize, 16, a);
        data.SetUsed(maxsize);
        freeindices.Init(maxsize, 16, a);
        bitmap.Setup(a, maxsize);
        for (I i = 0; i < maxsize; i++)
            freeindices.Grow(maxsize - i - 1);
        lastused = 0;
    }
    void Shutdown() { data.Reset(1); freeindices.Reset(1); bitmap.Reset(); maxsize = 0; lastused = 0; }
    void AllocTemp(CStackAllocator &stack, I max) {
        maxsize = max;
        data.AllocTemp(stack, maxsize);
        data.SetUsed(maxsize);
        freeindices.AllocTemp(stack, maxsize);
        bitmap.AllocTemp(stack, maxsize);
        for (I i = 0; i < maxsize; ++i)
            freeindices.Grow(maxsize - i - 1);
        lastused = 0;
    }
    void FreeTemp(CStackAllocator &stack) {
        data.FreeTemp(stack);
        freeindices.FreeTemp(stack);
        bitmap.FreeTemp(stack);
        maxsize = 0;
        lastused = 0;
    }
    I Grow() {
        I i = freeindices.GetLast();
        freeindices.RemoveLast();
        lastused = CMath::Max(i, lastused);
        bitmap.Set(i);
        return i;
    }
    I Grow(T v) { I i = Grow(); (*this)[i] = v; return i; }
    void Alloc(I idx) {
        for (unsigned __int64 i = 0; i < freeindices.Used(); ++i) {
            if (freeindices[i] == idx) {
                freeindices.Remove(i);
                break;
            }
        }
        lastused = CMath::Max(idx, lastused);
        bitmap.Set(idx);
    }
    void Free(I idx) {
        RAD_ASSERT(InUse(idx));
        freeindices.Grow(idx);
        bitmap.Clear(idx);
        if (idx == lastused) {
            I t = lastused + 1;
            do {
                --t;
                lastused = t;
                if (bitmap.True(t)) break;
            } while (t);
        }
    }
    unsigned __int64 Free() const { return freeindices.Used(); }
    T &operator[](I i) { return data[i]; }
    const T &operator[](I i) const { return data[i]; }
    I LastUsed() const { return lastused; }
    unsigned int InUse(I idx) const { return data.allocator && bitmap.True(idx); }
    unsigned __int64 Used() const { return maxsize - freeindices.Used(); }
    unsigned __int64 Max() const { return maxsize; }
    CAllocator *Allocator() const { return data.allocator; }
    template <class T0> int Inspect(T0 &);
};

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/inspectutils.h"
namespace NRadEngine {
template <class T, class TI> template <class I> int CSimplePool<T, TI>::Inspect(I &inspector) {
    RAD_INSPECT(data);
    RAD_INSPECT(freeindices);
    RAD_INSPECT(bitmap);
    RAD_INSPECT(lastused);
    RAD_INSPECT(maxsize);
    return 0;
}
}
