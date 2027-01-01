#pragma once

#include <stddef.h>
namespace NRadEngine { class CModel; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CDynamicMeshNode; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { struct SCullContext; }
namespace NRadEngine {
struct SRenderActorLights {
public:
    ::NRadEngine::CModel * model;
    SRenderActorLights(::NRadEngine::CModel *);
    void Render(const ::NRadEngine::SRenderContext &);
};
}
static_assert(sizeof(::NRadEngine::SRenderActorLights) == 8, "sizeof NRadEngine::SRenderActorLights");
static_assert(offsetof(::NRadEngine::SRenderActorLights, model) == 0, "offsetof NRadEngine::SRenderActorLights::model");
namespace NRadEngine {
struct SRenderParticleSystems {
public:
    ::NRadEngine::CModel * model;
    SRenderParticleSystems(::NRadEngine::CModel *);
    void Render(const ::NRadEngine::SRenderContext &);
};
}
static_assert(sizeof(::NRadEngine::SRenderParticleSystems) == 8, "sizeof NRadEngine::SRenderParticleSystems");
static_assert(offsetof(::NRadEngine::SRenderParticleSystems, model) == 0, "offsetof NRadEngine::SRenderParticleSystems::model");
namespace NRadEngine {
struct SRenderGPUParticleSystems {
public:
    ::NRadEngine::CModel * model;
    SRenderGPUParticleSystems(::NRadEngine::CModel *);
    void Render(const ::NRadEngine::SRenderContext &);
};
}
static_assert(sizeof(::NRadEngine::SRenderGPUParticleSystems) == 8, "sizeof NRadEngine::SRenderGPUParticleSystems");
static_assert(offsetof(::NRadEngine::SRenderGPUParticleSystems, model) == 0, "offsetof NRadEngine::SRenderGPUParticleSystems::model");
namespace NRadEngine {
struct SRenderLevelDecals {
public:
    ::NRadEngine::CModel * model;
    SRenderLevelDecals(::NRadEngine::CModel *);
    void Render(const ::NRadEngine::SRenderContext &);
};
}
static_assert(sizeof(::NRadEngine::SRenderLevelDecals) == 8, "sizeof NRadEngine::SRenderLevelDecals");
static_assert(offsetof(::NRadEngine::SRenderLevelDecals, model) == 0, "offsetof NRadEngine::SRenderLevelDecals::model");
namespace NRadEngine {
struct SRenderDynamicMeshShadowsFunctor {
public:
    ::NRadEngine::CDynamicMeshNode * mesh;
    SRenderDynamicMeshShadowsFunctor(::NRadEngine::CDynamicMeshNode *);
    void Render(const ::NRadEngine::SRenderContext &, const ::NRadEngine::CGLightInstance &);
};
}
static_assert(sizeof(::NRadEngine::SRenderDynamicMeshShadowsFunctor) == 8, "sizeof NRadEngine::SRenderDynamicMeshShadowsFunctor");
static_assert(offsetof(::NRadEngine::SRenderDynamicMeshShadowsFunctor, mesh) == 0, "offsetof NRadEngine::SRenderDynamicMeshShadowsFunctor::mesh");
namespace NRadEngine {
struct SRenderLevelCascadesFunctor {
public:
    ::NRadEngine::CModel * model;
    SRenderLevelCascadesFunctor(::NRadEngine::CModel *);
    void Render(const ::NRadEngine::SRenderContext &);
};
}
static_assert(sizeof(::NRadEngine::SRenderLevelCascadesFunctor) == 8, "sizeof NRadEngine::SRenderLevelCascadesFunctor");
static_assert(offsetof(::NRadEngine::SRenderLevelCascadesFunctor, model) == 0, "offsetof NRadEngine::SRenderLevelCascadesFunctor::model");
namespace NRadEngine {
struct SRenderDynamicMeshCascadeFunctor {
public:
    ::NRadEngine::CDynamicMeshNode * mesh;
    SRenderDynamicMeshCascadeFunctor(::NRadEngine::CDynamicMeshNode *);
    void Render(const ::NRadEngine::SRenderContext &);
};
}
static_assert(sizeof(::NRadEngine::SRenderDynamicMeshCascadeFunctor) == 8, "sizeof NRadEngine::SRenderDynamicMeshCascadeFunctor");
static_assert(offsetof(::NRadEngine::SRenderDynamicMeshCascadeFunctor, mesh) == 0, "offsetof NRadEngine::SRenderDynamicMeshCascadeFunctor::mesh");
namespace NRadEngine {
struct SUpdateLevelLightsTransfFunctor {
public:
    ::NRadEngine::CModel * model;
    SUpdateLevelLightsTransfFunctor(::NRadEngine::CModel *);
    void Render(const ::NRadEngine::SCullContext &);
};
}
static_assert(sizeof(::NRadEngine::SUpdateLevelLightsTransfFunctor) == 8, "sizeof NRadEngine::SUpdateLevelLightsTransfFunctor");
static_assert(offsetof(::NRadEngine::SUpdateLevelLightsTransfFunctor, model) == 0, "offsetof NRadEngine::SUpdateLevelLightsTransfFunctor::model");
namespace NRadEngine {
struct SUpdateActorLightsTransfFunctor {
public:
    ::NRadEngine::CModel * model;
    SUpdateActorLightsTransfFunctor(::NRadEngine::CModel *);
    void Render(const ::NRadEngine::SCullContext &);
};
}
static_assert(sizeof(::NRadEngine::SUpdateActorLightsTransfFunctor) == 8, "sizeof NRadEngine::SUpdateActorLightsTransfFunctor");
static_assert(offsetof(::NRadEngine::SUpdateActorLightsTransfFunctor, model) == 0, "offsetof NRadEngine::SUpdateActorLightsTransfFunctor::model");

#include "containers/csimpletable.h"
#include "containers/csimplepool.h"
#include "essentials/cglobal.h"
#include "essentials/padding.h"
#include "multicore/ctaskscheduler.h"
#include "numerics/cmath.h"
#include "scene/cupdatelists.h"
#include "threading/cthreaddata.h"
namespace NRadEngine {
template <class T> struct SSimBeforePoolTask {
    CSimplePool<T, unsigned __int64> *pool;
    float elapsed;
    unsigned int first;
    unsigned int last;
    SPad<4> _pad;
    void Main() {
        for (unsigned int i = first; i <= last; ++i)
            if (pool->InUse(i))
                (*pool)[i]->OnSimulationBefore(elapsed);
    }
};
template <class T> struct SSimPoolTask {
    CSimplePool<T, unsigned __int64> *pool;
    float elapsed;
    unsigned int first;
    unsigned int last;
    SPad<4> _pad;
    void Main() {
        for (unsigned int i = first; i <= last; ++i)
            if (pool->InUse(i))
                (*pool)[i]->OnSimulation(elapsed);
    }
};
template <class T> struct SSimAfterPoolTask {
    CSimplePool<T, unsigned __int64> *pool;
    float elapsed;
    unsigned int first;
    unsigned int last;
    SPad<4> _pad;
    void Main() {
        for (unsigned int i = first; i <= last; ++i)
            if (pool->InUse(i))
                (*pool)[i]->OnSimulationAfter(elapsed);
    }
};
template <class T> struct SSimAfterTableTask {
    CSimpleTable<T> *table;
    float elapsed;
    unsigned int first;
    unsigned int last;
    SPad<4> _pad;
    void Main() {
        for (unsigned int i = first; i <= last; ++i)
            (*table)[i]->OnSimulationAfter(elapsed);
    }
};

template <class TASK> void SafeWriteTask(TASK &task, TTaskGroup *taskgrp, TTaskGroup *syncgrp, const char *taskname) {
    CThreadData<CTaskKernel, 0> tkern;
    while (!CGlobal<CTaskScheduler>::Instance()->WriteTask(task, taskgrp, syncgrp, 0xffffffff, 0xffffffff, eTaskPriorityHigh, taskname, 0x80ff0000).Valid())
        tkern->ExecuteTask(0);
}

template <class T> static void SimulationBefore(CSimplePool<T, unsigned __int64> &table, float elapsed) {
    unsigned __int64 lastused = table.LastUsed();
    if (table.Used()) {
        for (unsigned __int64 idx = 0; idx <= lastused; ++idx) {
            if (table.InUse(idx)) {
                T node = table[idx];
                node->OnSimulationBefore(elapsed);
            }
        }
    }
}
template <class T>
static void SimulationBeforeAsync(CSimplePool<T, unsigned __int64> &pool, float elapsed, TTaskGroup *taskgrp, const char *taskname,
              unsigned __int64 tasksize) {
    if (pool.Used()) {
        if (taskgrp && CUpdateLists::enablemtproc) {
            if (!tasksize)
                tasksize = pool.LastUsed() + 1;
            unsigned __int64 lastused = pool.LastUsed();
            for (unsigned __int64 i = 0; i <= lastused; i += tasksize) {
                SSimBeforePoolTask<T> task;
                task.pool = &pool;
                task.elapsed = elapsed;
                task.first = (unsigned int)i;
                task.last = (unsigned int)CMath::Min(i + tasksize - 1, lastused);
                SafeWriteTask(task, taskgrp, nullptr, taskname);
            }
        } else {
            SimulationBefore(pool, elapsed);
        }
    }
}
template <class T> static void Simulation(CSimplePool<T, unsigned __int64> &table, float elapsed) {
    unsigned __int64 lastused = table.LastUsed();
    if (table.Used()) {
        for (unsigned __int64 idx = 0; idx <= lastused; ++idx) {
            if (table.InUse(idx)) {
                T node = table[idx];
                node->OnSimulation(elapsed);
            }
        }
    }
}
template <class T>
static void SimulationAsync(CSimplePool<T, unsigned __int64> &pool, float elapsed, TTaskGroup *taskgrp, const char *taskname,
              unsigned __int64 tasksize) {
    if (pool.Used()) {
        if (taskgrp && CUpdateLists::enablemtproc) {
            if (!tasksize)
                tasksize = pool.LastUsed() + 1;
            unsigned __int64 lastused = pool.LastUsed();
            for (unsigned __int64 i = 0; i <= lastused; i += tasksize) {
                SSimPoolTask<T> task;
                task.pool = &pool;
                task.elapsed = elapsed;
                task.first = (unsigned int)i;
                task.last = (unsigned int)CMath::Min(i + tasksize - 1, lastused);
                SafeWriteTask(task, taskgrp, nullptr, taskname);
            }
        } else {
            Simulation(pool, elapsed);
        }
    }
}
template <class T> static void SimulationAfter(CSimplePool<T, unsigned __int64> &table, float elapsed) {
    unsigned __int64 lastused = table.LastUsed();
    if (table.Used()) {
        for (unsigned __int64 idx = 0; idx <= lastused; ++idx) {
            if (table.InUse(idx)) {
                T node = table[idx];
                node->OnSimulationAfter(elapsed);
            }
        }
    }
}
template <class T> static void SimulationAfter(CSimpleTable<T> &table, float elapsed) {
    for (unsigned __int64 i = 0; i < table.Used(); ++i)
        table[i]->OnSimulationAfter(elapsed);
}
template <class T>
static void SimulationAfterAsync(CSimplePool<T, unsigned __int64> &pool, float elapsed, TTaskGroup *taskgrp, const char *taskname,
              TTaskGroup *syncgrp, unsigned __int64 tasksize) {
    if (pool.Used()) {
        if (taskgrp && CUpdateLists::enablemtproc) {
            if (!tasksize)
                tasksize = pool.LastUsed() + 1;
            unsigned __int64 lastused = pool.LastUsed();
            for (unsigned __int64 i = 0; i <= lastused; i += tasksize) {
                SSimAfterPoolTask<T> task;
                task.pool = &pool;
                task.elapsed = elapsed;
                task.first = (unsigned int)i;
                task.last = (unsigned int)CMath::Min(i + tasksize - 1, lastused);
                SafeWriteTask(task, taskgrp, syncgrp, taskname);
            }
        } else {
            SimulationAfter(pool, elapsed);
        }
    }
}
template <class T>
static void SimulationAfterAsync(CSimpleTable<T> &table, float elapsed, TTaskGroup *taskgrp, const char *taskname, TTaskGroup *syncgrp,
                          unsigned __int64 tasksize) {
    if (taskgrp && CUpdateLists::enablemtproc) {
        if (!tasksize)
            tasksize = table.Used();
        for (unsigned __int64 i = 0; i < table.Used(); i += tasksize) {
            SSimAfterTableTask<T> task;
            task.table = &table;
            task.elapsed = elapsed;
            task.first = (unsigned int)i;
            task.last = (unsigned int)CMath::Min(i + tasksize - 1, table.Used() - 1);
            SafeWriteTask(task, taskgrp, syncgrp, taskname);
        }
    } else {
        SimulationAfter(table, elapsed);
    }
}
}

#include "nodes/cmodel.h"
#include "nodes/cdynamicmeshnode.h"
namespace NRadEngine {
inline SRenderParticleSystems::SRenderParticleSystems(CModel *model_) : model(model_) {}
inline void SRenderParticleSystems::Render(const SRenderContext &context) {
    CGScene &scene = model->Scene();
    scene.RenderParticleSystems(context);
}
inline SRenderLevelCascadesFunctor::SRenderLevelCascadesFunctor(CModel *model_) : model(model_) {}
inline void SRenderLevelCascadesFunctor::Render(const SRenderContext &context) { model->RenderLevelCascade(context); }
inline SRenderDynamicMeshCascadeFunctor::SRenderDynamicMeshCascadeFunctor(CDynamicMeshNode *mesh_) : mesh(mesh_) {}
inline void SRenderDynamicMeshCascadeFunctor::Render(const SRenderContext &context) { mesh->RenderCascade(context); }

template <class T, class ARG> static void RenderTable(CSimplePool<T, unsigned __int64> &list, const ARG &arg) {
    const unsigned __int64 lastused = list.LastUsed();
    const unsigned __int64 used = list.Used();
    if (used == 0)
        return;
    for (unsigned __int64 i = 0; i <= lastused; ++i) {
        if (list.InUse(i)) {
            T node = list[i];
            if (node->Visible())
                node->Render(arg);
        }
    }
}
template <class T, class FUNCTOR> static void RenderFromPool(CSimplePool<T, unsigned __int64> &list, const SRenderContext &context) {
    const unsigned __int64 lastused = list.LastUsed();
    const unsigned __int64 used = list.Used();
    if (used == 0)
        return;
    for (unsigned __int64 i = 0; i <= lastused; ++i) {
        if (list.InUse(i)) {
            T node = list[i];
            if (node->Visible())
                FUNCTOR(node).Render(context);
        }
    }
}
template <class FUNCTOR, class ARG> static void RenderTable(CSimpleTable<CModel *> &list, const ARG &arg) {
    const unsigned __int64 used = list.Used();
    if (used == 0)
        return;
    for (unsigned __int64 i = 0; i < used; ++i) {
        CModel *node = list[i];
        FUNCTOR(node).Render(arg);
    }
}
}

#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/nodes/cdynamicmeshnode.h"
#include "engine/libs/nodes/cmodel.h"
namespace NRadEngine {
inline SRenderActorLights::SRenderActorLights(CModel *m) : model(m) {}
inline void SRenderActorLights::Render(const SRenderContext &ctxt) { CGScene &scene = model->Scene(); scene.RenderActorLights(ctxt); }
inline SRenderGPUParticleSystems::SRenderGPUParticleSystems(CModel *m) : model(m) {}
inline void SRenderGPUParticleSystems::Render(const SRenderContext &ctxt) { CGScene &scene = model->Scene(); scene.RenderGPUParticleSystems(ctxt); }
inline SRenderLevelDecals::SRenderLevelDecals(CModel *m) : model(m) {}
inline void SRenderLevelDecals::Render(const SRenderContext &ctxt) { CGScene &scene = model->Scene(); scene.RenderLevelDecals(ctxt); }
inline SRenderDynamicMeshShadowsFunctor::SRenderDynamicMeshShadowsFunctor(CDynamicMeshNode *m) : mesh(m) {}
inline void SRenderDynamicMeshShadowsFunctor::Render(const SRenderContext &ctxt, const CGLightInstance &light) { mesh->RenderShadows(ctxt, light.ShadowMapIndex()); }
inline SUpdateActorLightsTransfFunctor::SUpdateActorLightsTransfFunctor(CModel *m) : model(m) {}
inline void SUpdateActorLightsTransfFunctor::Render(const SCullContext &ctxt) { CGScene &scene = model->Scene(); scene.UpdateActorLightTransforms(ctxt.campos, model->JointCache()); }
template <class T, class FUNCTOR> static void RenderShadowsFromPool(CSimplePool<T, unsigned __int64> &pool, const CGLightInstance &light, const SRenderContext &ctxt) {
    unsigned __int64 lastused = pool.LastUsed();
    unsigned __int64 used = pool.Used();
    if (used == 0)
        return;
    for (unsigned __int64 i = 0; i <= lastused; ++i) {
        if (pool.InUse(i)) {
            T node = pool[i];
            if (node->Visible())
                FUNCTOR(node).Render(ctxt, light);
        }
    }
}
}
