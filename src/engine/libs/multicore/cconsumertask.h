#pragma once

#include "engine/libs/essentials/celephantallocator.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/physics/resource/cphysicsresourceinstance.h"
namespace NRadEngine {
inline void CConsumerTask<CElephantDeferredFree>::Initialize(unsigned __int64 count, const char *taskname)
{
    entries.Initialize(count);
    CGlobal<CTaskScheduler> scheduler(0);
    taskgroup = scheduler->AddGroup();
    name = taskname;
}
inline void CConsumerTask<CElephantDeferredFree>::Shutdown()
{
    entries.Shutdown();
    CGlobal<CTaskScheduler> scheduler(0);
    scheduler->RemoveGroup(taskgroup);
}
inline void CConsumerTask<CPhDeferredDelete>::Initialize(unsigned __int64 count, const char *taskname)
{
    entries.Initialize(count);
    CGlobal<CTaskScheduler> scheduler(0);
    taskgroup = scheduler->AddGroup();
    name = taskname;
}
inline void CConsumerTask<CPhDeferredDelete>::Shutdown()
{
    entries.Shutdown();
    CGlobal<CTaskScheduler> scheduler(0);
    scheduler->RemoveGroup(taskgroup);
}
}
