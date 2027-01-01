#pragma once

#include <new>
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/threading/cthreaddata.h"
namespace NRadEngine {
template <class T, class F> struct ParallelMapTaskData {
    T *begin;
    unsigned __int64 count;
    const F *callback;
};
template <class T, class F> inline void ParallelMapFunction(T *entries, unsigned __int64 count, const F &callback) {
    while (count--) {
        callback(*entries);
        ++entries;
    }
}
template <class T, class F> void ParallelMapTask(CTaskKernel &, const STask &task) {
    const ParallelMapTaskData<T, F> *data = (const ParallelMapTaskData<T, F> *)task.mem;
    ParallelMapFunction(data->begin, data->count, *data->callback);
}
template <class T, class F> void ParallelMap(T *items, unsigned __int64 count, const F &callback) {
    if (items == 0 || count == 0)
        return;
    CGlobal<CTaskScheduler> scheduler(0);
    const unsigned int numcores = scheduler->UsedKernels();
    RAD_ASSERT(numcores > 0);
    CThreadData<CStackAllocator, 0> alloc;
    ParallelMapTaskData<T, F> *elements = alloc->AllocConstruct<ParallelMapTaskData<T, F> >(numcores);
    const unsigned int span = (unsigned int)count / numcores;
    TTaskGroup group(0);
    unsigned int core = 0;
    for (; core < numcores - 1; ++core) {
        ParallelMapTaskData<T, F> *data = elements++;
        data->begin = items + core * span;
        data->count = span;
        data->callback = &callback;
        scheduler->AddTask(&ParallelMapTask<T, F>, data, 0, &group, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "ParallelMap", 0x800000ff);
    }
    ParallelMapFunction(items + core * span, count - core * span, callback);
    CThreadData<CTaskKernel, 0>()->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "<sync>");
    alloc->DirectFree();
}
template <class T, class F> inline void ParallelMap(CTable<T> &table, const F &f) {
    if (table.Used() > 0)
        ParallelMap(table.Get(), table.Used(), f);
}
}
