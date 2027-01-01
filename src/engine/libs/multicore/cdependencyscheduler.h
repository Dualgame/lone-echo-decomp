#pragma once

#include "engine/libs/containers/cgraph.h"
#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include <stddef.h>
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct SDependencyTask; }
namespace NRadEngine { struct TTaskGroupPadded; }
namespace NRadEngine {
struct SDependencyTask {
    SDependencyTask();
    ::NRadEngine::STask task;
    unsigned int vertex;
    unsigned int itemoffset;
    unsigned int numitemspertask;
    unsigned int numitems;
    void *usermem;
};
}
static_assert(sizeof(::NRadEngine::SDependencyTask) == 80, "sizeof NRadEngine::SDependencyTask");
static_assert(offsetof(::NRadEngine::SDependencyTask, task) == 0, "offsetof NRadEngine::SDependencyTask::task");
static_assert(offsetof(::NRadEngine::SDependencyTask, vertex) == 56, "offsetof NRadEngine::SDependencyTask::vertex");
static_assert(offsetof(::NRadEngine::SDependencyTask, itemoffset) == 60, "offsetof NRadEngine::SDependencyTask::itemoffset");
static_assert(offsetof(::NRadEngine::SDependencyTask, numitemspertask) == 64, "offsetof NRadEngine::SDependencyTask::numitemspertask");
static_assert(offsetof(::NRadEngine::SDependencyTask, numitems) == 68, "offsetof NRadEngine::SDependencyTask::numitems");
static_assert(offsetof(::NRadEngine::SDependencyTask, usermem) == 72, "offsetof NRadEngine::SDependencyTask::usermem");
namespace NRadEngine {
class CDependencyScheduler {
public:
    ::NRadEngine::CTaskKernel * taskkernel;
    ::NRadEngine::CGraphT<::NRadEngine::CVertex,::NRadEngine::CEdge> dag;
    ::NRadEngine::CTable<::NRadEngine::SDependencyTask *> tasks;
    ::NRadEngine::CSimpleTable<::NRadEngine::TTaskGroupPadded> groups;
    ::NRadEngine::CSimpleTable<unsigned int> vertexstate;
    ::NRadEngine::CSimplePool<unsigned int,unsigned __int64> running;
protected:
    void RunTask(unsigned int, unsigned int);
public:
    CDependencyScheduler();
    void Initialize(::NRadEngine::CTaskKernel &);
    void Reset();
    void AddTask(::NRadEngine::SDependencyTask &);
    void AddTask(::NRadEngine::SDependencyTask *, unsigned __int64, void *);
    void AddDependency(::NRadEngine::SDependencyTask &, ::NRadEngine::SDependencyTask &);
    void RunTasks(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CDependencyScheduler) == 672, "sizeof NRadEngine::CDependencyScheduler");
static_assert(offsetof(::NRadEngine::CDependencyScheduler, taskkernel) == 0, "offsetof NRadEngine::CDependencyScheduler::taskkernel");
static_assert(offsetof(::NRadEngine::CDependencyScheduler, dag) == 8, "offsetof NRadEngine::CDependencyScheduler::dag");
static_assert(offsetof(::NRadEngine::CDependencyScheduler, tasks) == 432, "offsetof NRadEngine::CDependencyScheduler::tasks");
static_assert(offsetof(::NRadEngine::CDependencyScheduler, groups) == 488, "offsetof NRadEngine::CDependencyScheduler::groups");
static_assert(offsetof(::NRadEngine::CDependencyScheduler, vertexstate) == 520, "offsetof NRadEngine::CDependencyScheduler::vertexstate");
static_assert(offsetof(::NRadEngine::CDependencyScheduler, running) == 552, "offsetof NRadEngine::CDependencyScheduler::running");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SDependencyTask::SDependencyTask() : vertex(0xffffffff), itemoffset(0), numitemspertask(0), numitems(0), usermem(nullptr) {}
