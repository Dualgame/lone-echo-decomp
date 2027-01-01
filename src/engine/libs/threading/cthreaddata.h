#pragma once
#ifndef RAD_ASSERT_MSG
#define RAD_ASSERT_MSG(cond, msg) ((void)0)
#endif
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "os/thread/csysthread.h"
#include "threading/cthread.h"
#include "essentials/padding.h"

namespace NRadEngine {

template <class T, __int64 N> class CThreadData {
public:
    struct SInternalData {
        unsigned __int64 refcount;
        CThreadLock lock;
        int slot;
        SPad<4> pad;
    };
protected:
    static SInternalData data;
    static T *allocated;
    static void PurgeInstance();
public:
    T *cache_;
    CThreadData() { RAD_ASSERT(SlotValid()); cache_ = Instance(); }
    ~CThreadData();
    unsigned int Valid() const { return cache_ != 0; }
    const T *operator->() const { RAD_ASSERT(cache_ != 0); return cache_; }
    T *operator->() { RAD_ASSERT(cache_ != 0); return cache_; }
    operator const T *() const { return cache_; }
    operator T *() { return cache_; }
    static int Slot() { return data.slot; }
    static T *Instance() { RAD_ASSERT(SlotValid()); return (T *)CSysThread::GetTLS(data.slot); }
    static T &Instance_() { T *instance = Instance(); RAD_ASSERT(instance != 0); return *instance; }
    static unsigned int SlotValid() { return data.slot != -1 && data.refcount > 0; }
    static void InitData();
    static void InitData(T *);
    static void InitPluginSharedData();
    static void ShutdownData();
    static void PushData();
    static void SelectInstance(T *instance) { RAD_ASSERT(SlotValid()); CSysThread::SetTLS(data.slot, instance); }
    static void UnselectInstance() {
        if (SlotValid())
            CSysThread::SetTLS(data.slot, 0);
    }
};

template <class T, __int64 N> typename CThreadData<T, N>::SInternalData CThreadData<T, N>::data;
template <class T, __int64 N> inline CThreadData<T, N>::~CThreadData() {}

}

namespace NRadEngine {

template <class T, __int64 N> void CThreadData<T, N>::PurgeInstance() {
    if (data.slot == -1)
        return;
    T *inst = Instance();
    if (inst) {
        CAllocator &old = CMemoryContext::Current();
        CMemoryContext::SetCurrent(&CMemoryContext::System());
        CMemoryContext::System().Free(CMemory::Destruct(inst));
        CMemoryContext::SetCurrent(&old);
    }
    UnselectInstance();
    if (--data.refcount == 0) {
        CSysThread::DestroyTLS(data.slot);
        data.slot = -1;
        CEnvironment *environment = CGlobal<CEnvironment>::Instance();
        if (environment)
            environment->SetGlobal(T::ID(), 0, 0);
    }
}

}

namespace NRadEngine {

template <class T, __int64 N> void CThreadData<T, N>::InitData(T *instance) {
    void *global = 0;
    CEnvironment *environment = CGlobal<CEnvironment>::Instance();
    global = environment ? environment->GetGlobal(T::ID(), 0) : 0;
    if (!global) {
        RAD_ASSERT(data.refcount == 0);
        data.slot = CSysThread::CreateTLS();
        data.refcount = 0;
        if (environment)
            environment->SetGlobal(T::ID(), 0, &data);
    } else {
        const SInternalData *existing = (const SInternalData *)global;
        RAD_ASSERT(existing);
        data.refcount = existing->refcount;
        data.slot = existing->slot;
        RAD_ASSERT(data.slot != -1);
        RAD_ASSERT(data.refcount > 0);
    }
    ++data.refcount;
    SelectInstance(instance);
}

template <class T, __int64 N> void CThreadData<T, N>::PushData() {
    CGlobal<CEnvironment>::Instance()->SetGlobal(T::ID(), 0, &data);
}

template <class T, __int64 N> void CThreadData<T, N>::ShutdownData() {
    CThreadLocker l_(data.lock);
    PurgeInstance();
}

}

namespace NRadEngine {
template <class T, __int64 N> T *CThreadData<T, N>::allocated;
template <class T, __int64 N> void CThreadData<T, N>::InitData() {
    allocated = new (CMemoryContext::System().Alloc(sizeof(T))) T();
    InitData(allocated);
}
}
