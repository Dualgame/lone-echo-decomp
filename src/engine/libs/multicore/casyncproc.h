#pragma once
#include "engine/libs/containers/ccallback.h"
#include "engine/libs/multicore/cringtransaction.h"
#include "engine/libs/threading/clockfreequeue.h"
#include "engine/libs/threading/cmutex.h"

namespace NRadEngine {

template <class T> class CAsyncProc {
public:
    CMutex mutex;
    CLockFreeQueue<CRingItem<T> *> queue;
    CCallback<const T &, void> proc;
    CAsyncProc(unsigned __int64);
    void Destruct_() { queue.Shutdown(); }
    ~CAsyncProc() { Destruct_(); }
    void ProcessRemaining();
    void Process(const T &, CRingBuffer &);
    void SetProc(const CCallback<const T &, void> &p) { proc = p; }
};

template <class T> CAsyncProc<T>::CAsyncProc(unsigned __int64 count) {
    queue.Initialize(count);
}

template <class T> void CAsyncProc<T>::ProcessRemaining() {
    CRingItem<T> *item;
    while (queue.Dequeue(item)) {
        proc(item->Data());
        item->Release();
    }
}

template <class T> void CAsyncProc<T>::Process(const T &record, CRingBuffer &rb) {
    CRingTransaction<T> trans(&record);
    while (1) {
        if (mutex.Lock()) {
            trans.Cancel();
            proc(record);
            ProcessRemaining();
            mutex.Unlock();
            return;
        }
        if (trans.Build(rb)) {
            if (queue.Enqueue(trans.Item()))
                return;
        }
    }
}

}
