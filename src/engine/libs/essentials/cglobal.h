#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"

namespace NRadEngine {

template <class T, int N = 0> class CGlobal {
protected:
    static T *instance;
public:
    unsigned __int64 _pad;
    CGlobal() {}
    CGlobal(T *p) : _pad(0) { if (p) { RAD_ASSERT(instance == 0); instance = p; } }
    ~CGlobal() {}
    static unsigned int Valid() { return instance != 0; }
    T *operator->() { RAD_ASSERT(instance != 0); RAD_ASSERT(readonly == false); return instance; }
    const T *operator->() const { RAD_ASSERT(instance != 0); return instance; }
    operator T *() { RAD_ASSERT(readonly == false); return instance; }
    operator const T *() const { return instance; }
    static void InitData();
    static void InitData(T *data) { RAD_ASSERT(instance == 0); instance = data; }
    static void ShutdownData();
    static T *Instance() { RAD_ASSERT(readonly == false); return instance; }
    static T &Instance_() { RAD_ASSERT(instance != 0); return *instance; }
    static const T *ConstInstance() { return instance; }
    static void SelectInstance(T *inst) { instance = inst; }
    static void UnselectInstance() { instance = 0; }
};

template <class T, int N> T *CGlobal<T, N>::instance;

template <class T, int N> void CGlobal<T, N>::InitData() { InitData(RAD_NEW(T)()); }

template <class T, int N> void CGlobal<T, N>::ShutdownData() {
    if (!instance)
        return;
    CMemoryContext::Current().Free(CMemory::Destruct(instance));
    instance = 0;
}

}
