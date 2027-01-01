#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CDependencyScheduler; }
namespace NRadEngine { struct SDependencyTask; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { struct SCullContext; }
namespace NRadEngine { class CGDynInstanceManager; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CGPUParticleSystemNode; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class CRenderTaskFunctor; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CDynamicMeshNode; }
namespace NRadEngine { class CGGPUPSystemRenderer; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CLevel; }
namespace NRadEngine { class CLight; }
namespace NRadEngine { class CSkinningFeature; }
namespace NRadEngine {
class CDependencyTaskFunctor {
public:
    ::NRadEngine::CDependencyScheduler * scheduler;
    ::NRadEngine::CTable<::NRadEngine::SDependencyTask> * dtasks;
    CDependencyTaskFunctor();
    CDependencyTaskFunctor(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetScheduler(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void ScheduleTasks(void (*)(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &), const char *, unsigned int, unsigned int, void *);
};
}
static_assert(sizeof(::NRadEngine::CDependencyTaskFunctor) == 16, "sizeof NRadEngine::CDependencyTaskFunctor");
static_assert(offsetof(::NRadEngine::CDependencyTaskFunctor, scheduler) == 0, "offsetof NRadEngine::CDependencyTaskFunctor::scheduler");
static_assert(offsetof(::NRadEngine::CDependencyTaskFunctor, dtasks) == 8, "offsetof NRadEngine::CDependencyTaskFunctor::dtasks");
namespace NRadEngine {
class CUpdateLightBounds : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * models;
    CUpdateLightBounds(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateLightBounds) == 24, "sizeof NRadEngine::CUpdateLightBounds");
static_assert(offsetof(::NRadEngine::CUpdateLightBounds, models) == 16, "offsetof NRadEngine::CUpdateLightBounds::models");
namespace NRadEngine {
class CComputeLevelVisTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> * contexts;
    CComputeLevelVisTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CComputeLevelVisTask) == 32, "sizeof NRadEngine::CComputeLevelVisTask");
static_assert(offsetof(::NRadEngine::CComputeLevelVisTask, renderedlevels) == 16, "offsetof NRadEngine::CComputeLevelVisTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CComputeLevelVisTask, contexts) == 24, "offsetof NRadEngine::CComputeLevelVisTask::contexts");
namespace NRadEngine {
class CAddTextureStreamingSamplesTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * models;
    const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> * contexts;
    CAddTextureStreamingSamplesTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CAddTextureStreamingSamplesTask) == 32, "sizeof NRadEngine::CAddTextureStreamingSamplesTask");
static_assert(offsetof(::NRadEngine::CAddTextureStreamingSamplesTask, models) == 16, "offsetof NRadEngine::CAddTextureStreamingSamplesTask::models");
static_assert(offsetof(::NRadEngine::CAddTextureStreamingSamplesTask, contexts) == 24, "offsetof NRadEngine::CAddTextureStreamingSamplesTask::contexts");
namespace NRadEngine {
class CDynInstanceTexStreamingTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    const ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> * contexts;
    CDynInstanceTexStreamingTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(const ::NRadEngine::CGDynInstanceManager *, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CDynInstanceTexStreamingTask) == 32, "sizeof NRadEngine::CDynInstanceTexStreamingTask");
static_assert(offsetof(::NRadEngine::CDynInstanceTexStreamingTask, dyninstmgr) == 16, "offsetof NRadEngine::CDynInstanceTexStreamingTask::dyninstmgr");
static_assert(offsetof(::NRadEngine::CDynInstanceTexStreamingTask, contexts) == 24, "offsetof NRadEngine::CDynInstanceTexStreamingTask::contexts");
namespace NRadEngine {
class CComputeActorVis : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedactors;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> * visibleactorbounds;
    const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> * contexts;
    CComputeActorVis(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> &, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CComputeActorVis) == 48, "sizeof NRadEngine::CComputeActorVis");
static_assert(offsetof(::NRadEngine::CComputeActorVis, renderedactors) == 16, "offsetof NRadEngine::CComputeActorVis::renderedactors");
static_assert(offsetof(::NRadEngine::CComputeActorVis, visibleactors) == 24, "offsetof NRadEngine::CComputeActorVis::visibleactors");
static_assert(offsetof(::NRadEngine::CComputeActorVis, visibleactorbounds) == 32, "offsetof NRadEngine::CComputeActorVis::visibleactorbounds");
static_assert(offsetof(::NRadEngine::CComputeActorVis, contexts) == 40, "offsetof NRadEngine::CComputeActorVis::contexts");
namespace NRadEngine {
class CLevelFrustumCullingTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    const ::NRadEngine::SCullContext * ctxt;
    CLevelFrustumCullingTask();
    CLevelFrustumCullingTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::SCullContext &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CLevelFrustumCullingTask) == 32, "sizeof NRadEngine::CLevelFrustumCullingTask");
static_assert(offsetof(::NRadEngine::CLevelFrustumCullingTask, renderedlevels) == 16, "offsetof NRadEngine::CLevelFrustumCullingTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CLevelFrustumCullingTask, ctxt) == 24, "offsetof NRadEngine::CLevelFrustumCullingTask::ctxt");
namespace NRadEngine {
class CLevelInstancesFrustumCullingTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    const ::NRadEngine::SCullContext * ctxt;
    CLevelInstancesFrustumCullingTask();
    CLevelInstancesFrustumCullingTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::SCullContext &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CLevelInstancesFrustumCullingTask) == 32, "sizeof NRadEngine::CLevelInstancesFrustumCullingTask");
static_assert(offsetof(::NRadEngine::CLevelInstancesFrustumCullingTask, renderedlevels) == 16, "offsetof NRadEngine::CLevelInstancesFrustumCullingTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CLevelInstancesFrustumCullingTask, ctxt) == 24, "offsetof NRadEngine::CLevelInstancesFrustumCullingTask::ctxt");
namespace NRadEngine {
class CLevelCamDistFadeTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    const ::NRadEngine::SCullContext * ctxt;
    CLevelCamDistFadeTask();
    CLevelCamDistFadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::SCullContext &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CLevelCamDistFadeTask) == 32, "sizeof NRadEngine::CLevelCamDistFadeTask");
static_assert(offsetof(::NRadEngine::CLevelCamDistFadeTask, renderedlevels) == 16, "offsetof NRadEngine::CLevelCamDistFadeTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CLevelCamDistFadeTask, ctxt) == 24, "offsetof NRadEngine::CLevelCamDistFadeTask::ctxt");
namespace NRadEngine {
class CLevelInstancesCamDistFadeTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    const ::NRadEngine::SCullContext * ctxt;
    CLevelInstancesCamDistFadeTask();
    CLevelInstancesCamDistFadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::SCullContext &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CLevelInstancesCamDistFadeTask) == 32, "sizeof NRadEngine::CLevelInstancesCamDistFadeTask");
static_assert(offsetof(::NRadEngine::CLevelInstancesCamDistFadeTask, renderedlevels) == 16, "offsetof NRadEngine::CLevelInstancesCamDistFadeTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CLevelInstancesCamDistFadeTask, ctxt) == 24, "offsetof NRadEngine::CLevelInstancesCamDistFadeTask::ctxt");
namespace NRadEngine {
class CUpdateLevelLightTransfTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    const ::NRadEngine::SCullContext * ctxt;
    CUpdateLevelLightTransfTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::SCullContext &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateLevelLightTransfTask) == 32, "sizeof NRadEngine::CUpdateLevelLightTransfTask");
static_assert(offsetof(::NRadEngine::CUpdateLevelLightTransfTask, renderedlevels) == 16, "offsetof NRadEngine::CUpdateLevelLightTransfTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CUpdateLevelLightTransfTask, ctxt) == 24, "offsetof NRadEngine::CUpdateLevelLightTransfTask::ctxt");
namespace NRadEngine {
class CUpdateActorLightTransfTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    const ::NRadEngine::SCullContext * ctxt;
    CUpdateActorLightTransfTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &, const ::NRadEngine::SCullContext &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateActorLightTransfTask) == 32, "sizeof NRadEngine::CUpdateActorLightTransfTask");
static_assert(offsetof(::NRadEngine::CUpdateActorLightTransfTask, visibleactors) == 16, "offsetof NRadEngine::CUpdateActorLightTransfTask::visibleactors");
static_assert(offsetof(::NRadEngine::CUpdateActorLightTransfTask, ctxt) == 24, "offsetof NRadEngine::CUpdateActorLightTransfTask::ctxt");
namespace NRadEngine {
class CQueryIrradianceTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    CQueryIrradianceTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CQueryIrradianceTask) == 24, "sizeof NRadEngine::CQueryIrradianceTask");
static_assert(offsetof(::NRadEngine::CQueryIrradianceTask, visibleactors) == 16, "offsetof NRadEngine::CQueryIrradianceTask::visibleactors");
namespace NRadEngine {
class CApplyReflectionProbesTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    CApplyReflectionProbesTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CApplyReflectionProbesTask) == 24, "sizeof NRadEngine::CApplyReflectionProbesTask");
static_assert(offsetof(::NRadEngine::CApplyReflectionProbesTask, visibleactors) == 16, "offsetof NRadEngine::CApplyReflectionProbesTask::visibleactors");
namespace NRadEngine {
class CQueryParticleIrradianceTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimplePool<::NRadEngine::CGPUParticleSystemNode *,unsigned __int64> * particles;
    CQueryParticleIrradianceTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimplePool<::NRadEngine::CGPUParticleSystemNode *,unsigned __int64> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CQueryParticleIrradianceTask) == 24, "sizeof NRadEngine::CQueryParticleIrradianceTask");
static_assert(offsetof(::NRadEngine::CQueryParticleIrradianceTask, particles) == 16, "offsetof NRadEngine::CQueryParticleIrradianceTask::particles");
namespace NRadEngine {
class CApplyParticleReflectionProbesTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimplePool<::NRadEngine::CGPUParticleSystemNode *,unsigned __int64> * particles;
    CApplyParticleReflectionProbesTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimplePool<::NRadEngine::CGPUParticleSystemNode *,unsigned __int64> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CApplyParticleReflectionProbesTask) == 24, "sizeof NRadEngine::CApplyParticleReflectionProbesTask");
static_assert(offsetof(::NRadEngine::CApplyParticleReflectionProbesTask, particles) == 16, "offsetof NRadEngine::CApplyParticleReflectionProbesTask::particles");
namespace NRadEngine {
class CApplyDynInstanceReflectionProbesTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CGDynInstanceManager * instmgr;
    CApplyDynInstanceReflectionProbesTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CGDynInstanceManager *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CApplyDynInstanceReflectionProbesTask) == 24, "sizeof NRadEngine::CApplyDynInstanceReflectionProbesTask");
static_assert(offsetof(::NRadEngine::CApplyDynInstanceReflectionProbesTask, instmgr) == 16, "offsetof NRadEngine::CApplyDynInstanceReflectionProbesTask::instmgr");
namespace NRadEngine {
class CRenderTaskFunctor : public ::NRadEngine::CDependencyTaskFunctor {
public:
    const ::NRadEngine::SRenderContext * rendercontext;
    ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> * rendercollectors;
    CRenderTaskFunctor(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    static void SetupContext(::NRadEngine::CRenderTaskFunctor &, ::NRadEngine::SRenderContext *, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CRenderTaskFunctor) == 32, "sizeof NRadEngine::CRenderTaskFunctor");
static_assert(offsetof(::NRadEngine::CRenderTaskFunctor, rendercontext) == 16, "offsetof NRadEngine::CRenderTaskFunctor::rendercontext");
static_assert(offsetof(::NRadEngine::CRenderTaskFunctor, rendercollectors) == 24, "offsetof NRadEngine::CRenderTaskFunctor::rendercollectors");
namespace NRadEngine {
class CLevelShadowMeshesRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> * shadowlights;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    ::NRadEngine::CSimpleTable<unsigned short> * levellightids;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > * cullingstrings;
    CLevelShadowMeshesRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<unsigned short> *, ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CLevelShadowMeshesRenderTask) == 64, "sizeof NRadEngine::CLevelShadowMeshesRenderTask");
static_assert(offsetof(::NRadEngine::CLevelShadowMeshesRenderTask, shadowlights) == 32, "offsetof NRadEngine::CLevelShadowMeshesRenderTask::shadowlights");
static_assert(offsetof(::NRadEngine::CLevelShadowMeshesRenderTask, renderedlevels) == 40, "offsetof NRadEngine::CLevelShadowMeshesRenderTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CLevelShadowMeshesRenderTask, levellightids) == 48, "offsetof NRadEngine::CLevelShadowMeshesRenderTask::levellightids");
static_assert(offsetof(::NRadEngine::CLevelShadowMeshesRenderTask, cullingstrings) == 56, "offsetof NRadEngine::CLevelShadowMeshesRenderTask::cullingstrings");
namespace NRadEngine {
class CLevelShadowInstancesRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> * shadowlights;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    ::NRadEngine::CSimpleTable<unsigned short> * lightshadowmask;
    CLevelShadowInstancesRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<unsigned short> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CLevelShadowInstancesRenderTask) == 56, "sizeof NRadEngine::CLevelShadowInstancesRenderTask");
static_assert(offsetof(::NRadEngine::CLevelShadowInstancesRenderTask, shadowlights) == 32, "offsetof NRadEngine::CLevelShadowInstancesRenderTask::shadowlights");
static_assert(offsetof(::NRadEngine::CLevelShadowInstancesRenderTask, renderedlevels) == 40, "offsetof NRadEngine::CLevelShadowInstancesRenderTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CLevelShadowInstancesRenderTask, lightshadowmask) == 48, "offsetof NRadEngine::CLevelShadowInstancesRenderTask::lightshadowmask");
namespace NRadEngine {
class CActorShadowRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> * shadowlights;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * culledactors;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> * visibleactorbounds;
    ::NRadEngine::CSimplePool<::NRadEngine::CDynamicMeshNode *,unsigned __int64> * dynamicmeshes;
    CActorShadowRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> *, ::NRadEngine::CSimplePool<::NRadEngine::CDynamicMeshNode *,unsigned __int64> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CActorShadowRenderTask) == 72, "sizeof NRadEngine::CActorShadowRenderTask");
static_assert(offsetof(::NRadEngine::CActorShadowRenderTask, shadowlights) == 32, "offsetof NRadEngine::CActorShadowRenderTask::shadowlights");
static_assert(offsetof(::NRadEngine::CActorShadowRenderTask, visibleactors) == 40, "offsetof NRadEngine::CActorShadowRenderTask::visibleactors");
static_assert(offsetof(::NRadEngine::CActorShadowRenderTask, culledactors) == 48, "offsetof NRadEngine::CActorShadowRenderTask::culledactors");
static_assert(offsetof(::NRadEngine::CActorShadowRenderTask, visibleactorbounds) == 56, "offsetof NRadEngine::CActorShadowRenderTask::visibleactorbounds");
static_assert(offsetof(::NRadEngine::CActorShadowRenderTask, dynamicmeshes) == 64, "offsetof NRadEngine::CActorShadowRenderTask::dynamicmeshes");
namespace NRadEngine {
class CMeshParticleShadowRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> * shadowlights;
    const ::NRadEngine::CGGPUPSystemRenderer * psysrenderer;
    CMeshParticleShadowRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> *, const ::NRadEngine::CGGPUPSystemRenderer *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CMeshParticleShadowRenderTask) == 48, "sizeof NRadEngine::CMeshParticleShadowRenderTask");
static_assert(offsetof(::NRadEngine::CMeshParticleShadowRenderTask, shadowlights) == 32, "offsetof NRadEngine::CMeshParticleShadowRenderTask::shadowlights");
static_assert(offsetof(::NRadEngine::CMeshParticleShadowRenderTask, psysrenderer) == 40, "offsetof NRadEngine::CMeshParticleShadowRenderTask::psysrenderer");
namespace NRadEngine {
class CDynInstanceShadowRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> * shadowlights;
    const ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    CDynInstanceShadowRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> *, const ::NRadEngine::CGDynInstanceManager *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CDynInstanceShadowRenderTask) == 48, "sizeof NRadEngine::CDynInstanceShadowRenderTask");
static_assert(offsetof(::NRadEngine::CDynInstanceShadowRenderTask, shadowlights) == 32, "offsetof NRadEngine::CDynInstanceShadowRenderTask::shadowlights");
static_assert(offsetof(::NRadEngine::CDynInstanceShadowRenderTask, dyninstmgr) == 40, "offsetof NRadEngine::CDynInstanceShadowRenderTask::dyninstmgr");
namespace NRadEngine {
class CMainLevelRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    CMainLevelRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CMainLevelRenderTask) == 40, "sizeof NRadEngine::CMainLevelRenderTask");
static_assert(offsetof(::NRadEngine::CMainLevelRenderTask, renderedlevels) == 32, "offsetof NRadEngine::CMainLevelRenderTask::renderedlevels");
namespace NRadEngine {
class CMainLevelInstancingRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    CMainLevelInstancingRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CMainLevelInstancingRenderTask) == 40, "sizeof NRadEngine::CMainLevelInstancingRenderTask");
static_assert(offsetof(::NRadEngine::CMainLevelInstancingRenderTask, renderedlevels) == 32, "offsetof NRadEngine::CMainLevelInstancingRenderTask::renderedlevels");
namespace NRadEngine {
class CMainActorRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    CMainActorRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CMainActorRenderTask) == 40, "sizeof NRadEngine::CMainActorRenderTask");
static_assert(offsetof(::NRadEngine::CMainActorRenderTask, visibleactors) == 32, "offsetof NRadEngine::CMainActorRenderTask::visibleactors");
namespace NRadEngine {
class CMainParticleMeshRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    const ::NRadEngine::CGGPUPSystemRenderer * psysrenderer;
    CMainParticleMeshRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, const ::NRadEngine::CGGPUPSystemRenderer *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CMainParticleMeshRenderTask) == 40, "sizeof NRadEngine::CMainParticleMeshRenderTask");
static_assert(offsetof(::NRadEngine::CMainParticleMeshRenderTask, psysrenderer) == 32, "offsetof NRadEngine::CMainParticleMeshRenderTask::psysrenderer");
namespace NRadEngine {
class CMainDynInstanceRenderTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    const ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    CMainDynInstanceRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, const ::NRadEngine::CGDynInstanceManager *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CMainDynInstanceRenderTask) == 40, "sizeof NRadEngine::CMainDynInstanceRenderTask");
static_assert(offsetof(::NRadEngine::CMainDynInstanceRenderTask, dyninstmgr) == 32, "offsetof NRadEngine::CMainDynInstanceRenderTask::dyninstmgr");
namespace NRadEngine {
class CAOVolumeRenderTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    const ::NRadEngine::SRenderContext * rendercontext;
    const ::NRadEngine::SCullContext * cullctxt;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    CAOVolumeRenderTask();
    CAOVolumeRenderTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(const ::NRadEngine::SCullContext &, const ::NRadEngine::SRenderContext &, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CAOVolumeRenderTask) == 40, "sizeof NRadEngine::CAOVolumeRenderTask");
static_assert(offsetof(::NRadEngine::CAOVolumeRenderTask, rendercontext) == 16, "offsetof NRadEngine::CAOVolumeRenderTask::rendercontext");
static_assert(offsetof(::NRadEngine::CAOVolumeRenderTask, cullctxt) == 24, "offsetof NRadEngine::CAOVolumeRenderTask::cullctxt");
static_assert(offsetof(::NRadEngine::CAOVolumeRenderTask, visibleactors) == 32, "offsetof NRadEngine::CAOVolumeRenderTask::visibleactors");
namespace NRadEngine {
class CComputeDynInstanceBSphereTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    CComputeDynInstanceBSphereTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CGDynInstanceManager *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CComputeDynInstanceBSphereTask) == 24, "sizeof NRadEngine::CComputeDynInstanceBSphereTask");
static_assert(offsetof(::NRadEngine::CComputeDynInstanceBSphereTask, dyninstmgr) == 16, "offsetof NRadEngine::CComputeDynInstanceBSphereTask::dyninstmgr");
namespace NRadEngine {
class CQueryDynInstanceVisTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    CQueryDynInstanceVisTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CGDynInstanceManager *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CQueryDynInstanceVisTask) == 24, "sizeof NRadEngine::CQueryDynInstanceVisTask");
static_assert(offsetof(::NRadEngine::CQueryDynInstanceVisTask, dyninstmgr) == 16, "offsetof NRadEngine::CQueryDynInstanceVisTask::dyninstmgr");
namespace NRadEngine {
class CCullDynInstanceTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> * contexts;
    CCullDynInstanceTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CGDynInstanceManager *, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CCullDynInstanceTask) == 32, "sizeof NRadEngine::CCullDynInstanceTask");
static_assert(offsetof(::NRadEngine::CCullDynInstanceTask, dyninstmgr) == 16, "offsetof NRadEngine::CCullDynInstanceTask::dyninstmgr");
static_assert(offsetof(::NRadEngine::CCullDynInstanceTask, contexts) == 24, "offsetof NRadEngine::CCullDynInstanceTask::contexts");
namespace NRadEngine {
class CCullDynInstanceShadowTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> * shadowlights;
    CCullDynInstanceShadowTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CGDynInstanceManager *, const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CCullDynInstanceShadowTask) == 32, "sizeof NRadEngine::CCullDynInstanceShadowTask");
static_assert(offsetof(::NRadEngine::CCullDynInstanceShadowTask, dyninstmgr) == 16, "offsetof NRadEngine::CCullDynInstanceShadowTask::dyninstmgr");
static_assert(offsetof(::NRadEngine::CCullDynInstanceShadowTask, shadowlights) == 24, "offsetof NRadEngine::CCullDynInstanceShadowTask::shadowlights");
namespace NRadEngine {
class CCullDynInstanceCascadeTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    const ::NRadEngine::CGLightInstance * dirlight;
    unsigned __int64 vpidx;
    CCullDynInstanceCascadeTask();
    CCullDynInstanceCascadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CGDynInstanceManager *, const ::NRadEngine::CGLightInstance &, unsigned __int64);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CCullDynInstanceCascadeTask) == 40, "sizeof NRadEngine::CCullDynInstanceCascadeTask");
static_assert(offsetof(::NRadEngine::CCullDynInstanceCascadeTask, dyninstmgr) == 16, "offsetof NRadEngine::CCullDynInstanceCascadeTask::dyninstmgr");
static_assert(offsetof(::NRadEngine::CCullDynInstanceCascadeTask, dirlight) == 24, "offsetof NRadEngine::CCullDynInstanceCascadeTask::dirlight");
static_assert(offsetof(::NRadEngine::CCullDynInstanceCascadeTask, vpidx) == 32, "offsetof NRadEngine::CCullDynInstanceCascadeTask::vpidx");
namespace NRadEngine {
class CCullLevelInstancesShadowTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> * shadowlights;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > * cullingstrings;
    CCullLevelInstancesShadowTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CCullLevelInstancesShadowTask) == 40, "sizeof NRadEngine::CCullLevelInstancesShadowTask");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesShadowTask, shadowlights) == 16, "offsetof NRadEngine::CCullLevelInstancesShadowTask::shadowlights");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesShadowTask, renderedlevels) == 24, "offsetof NRadEngine::CCullLevelInstancesShadowTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesShadowTask, cullingstrings) == 32, "offsetof NRadEngine::CCullLevelInstancesShadowTask::cullingstrings");
namespace NRadEngine {
class CCullLevelInstancesCascadeTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    const ::NRadEngine::CGLightInstance * dirlight;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > * cullingstrings;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    unsigned int vpidx;
    unsigned int stroffset;
    CCullLevelInstancesCascadeTask();
    CCullLevelInstancesCascadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(const ::NRadEngine::CGLightInstance &, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > *, unsigned int, unsigned int);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CCullLevelInstancesCascadeTask) == 48, "sizeof NRadEngine::CCullLevelInstancesCascadeTask");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesCascadeTask, dirlight) == 16, "offsetof NRadEngine::CCullLevelInstancesCascadeTask::dirlight");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesCascadeTask, cullingstrings) == 24, "offsetof NRadEngine::CCullLevelInstancesCascadeTask::cullingstrings");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesCascadeTask, renderedlevels) == 32, "offsetof NRadEngine::CCullLevelInstancesCascadeTask::renderedlevels");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesCascadeTask, vpidx) == 40, "offsetof NRadEngine::CCullLevelInstancesCascadeTask::vpidx");
static_assert(offsetof(::NRadEngine::CCullLevelInstancesCascadeTask, stroffset) == 44, "offsetof NRadEngine::CCullLevelInstancesCascadeTask::stroffset");
namespace NRadEngine {
class CCullActorCascadeTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    ::NRadEngine::CSimpleTable<::NRadEngine::CBox> * actorboxes;
    CCullActorCascadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<::NRadEngine::CBox> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CCullActorCascadeTask) == 32, "sizeof NRadEngine::CCullActorCascadeTask");
static_assert(offsetof(::NRadEngine::CCullActorCascadeTask, visibleactors) == 16, "offsetof NRadEngine::CCullActorCascadeTask::visibleactors");
static_assert(offsetof(::NRadEngine::CCullActorCascadeTask, actorboxes) == 24, "offsetof NRadEngine::CCullActorCascadeTask::actorboxes");
namespace NRadEngine {
class CUpdateInstanceLODBufferTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    CUpdateInstanceLODBufferTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateInstanceLODBufferTask) == 24, "sizeof NRadEngine::CUpdateInstanceLODBufferTask");
static_assert(offsetof(::NRadEngine::CUpdateInstanceLODBufferTask, renderedlevels) == 16, "offsetof NRadEngine::CUpdateInstanceLODBufferTask::renderedlevels");
namespace NRadEngine {
class CUpdateInstanceVisTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CModel * level;
    unsigned __int64 vpidx;
    CUpdateInstanceVisTask();
    CUpdateInstanceVisTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CModel *, unsigned __int64);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateInstanceVisTask) == 32, "sizeof NRadEngine::CUpdateInstanceVisTask");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisTask, level) == 16, "offsetof NRadEngine::CUpdateInstanceVisTask::level");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisTask, vpidx) == 24, "offsetof NRadEngine::CUpdateInstanceVisTask::vpidx");
namespace NRadEngine {
class CUpdateInstanceVisShadowTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    const ::NRadEngine::CGLightInstance * light;
    ::NRadEngine::CModel * level;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > * cullstr;
    CUpdateInstanceVisShadowTask();
    CUpdateInstanceVisShadowTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(const ::NRadEngine::CGLightInstance *, ::NRadEngine::CModel *, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateInstanceVisShadowTask) == 40, "sizeof NRadEngine::CUpdateInstanceVisShadowTask");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisShadowTask, light) == 16, "offsetof NRadEngine::CUpdateInstanceVisShadowTask::light");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisShadowTask, level) == 24, "offsetof NRadEngine::CUpdateInstanceVisShadowTask::level");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisShadowTask, cullstr) == 32, "offsetof NRadEngine::CUpdateInstanceVisShadowTask::cullstr");
namespace NRadEngine {
class CUpdateInstanceVisCascadeTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    const ::NRadEngine::CGLightInstance * dirlight;
    ::NRadEngine::CModel * level;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > * cullstr;
    unsigned int cascadeidx;
    unsigned int vpidx;
    CUpdateInstanceVisCascadeTask();
    CUpdateInstanceVisCascadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(const ::NRadEngine::CGLightInstance &, ::NRadEngine::CModel *, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > *, unsigned int, unsigned int);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateInstanceVisCascadeTask) == 48, "sizeof NRadEngine::CUpdateInstanceVisCascadeTask");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisCascadeTask, dirlight) == 16, "offsetof NRadEngine::CUpdateInstanceVisCascadeTask::dirlight");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisCascadeTask, level) == 24, "offsetof NRadEngine::CUpdateInstanceVisCascadeTask::level");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisCascadeTask, cullstr) == 32, "offsetof NRadEngine::CUpdateInstanceVisCascadeTask::cullstr");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisCascadeTask, cascadeidx) == 40, "offsetof NRadEngine::CUpdateInstanceVisCascadeTask::cascadeidx");
static_assert(offsetof(::NRadEngine::CUpdateInstanceVisCascadeTask, vpidx) == 44, "offsetof NRadEngine::CUpdateInstanceVisCascadeTask::vpidx");
namespace NRadEngine {
class CRenderActorCascadeTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    ::NRadEngine::CSimpleTable<unsigned int> * actorindices;
    CRenderActorCascadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<unsigned int> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CRenderActorCascadeTask) == 48, "sizeof NRadEngine::CRenderActorCascadeTask");
static_assert(offsetof(::NRadEngine::CRenderActorCascadeTask, visibleactors) == 32, "offsetof NRadEngine::CRenderActorCascadeTask::visibleactors");
static_assert(offsetof(::NRadEngine::CRenderActorCascadeTask, actorindices) == 40, "offsetof NRadEngine::CRenderActorCascadeTask::actorindices");
namespace NRadEngine {
class CRenderMeshParticleCascadeTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    const ::NRadEngine::CGGPUPSystemRenderer * psysrenderer;
    CRenderMeshParticleCascadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, const ::NRadEngine::CGGPUPSystemRenderer *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CRenderMeshParticleCascadeTask) == 40, "sizeof NRadEngine::CRenderMeshParticleCascadeTask");
static_assert(offsetof(::NRadEngine::CRenderMeshParticleCascadeTask, psysrenderer) == 32, "offsetof NRadEngine::CRenderMeshParticleCascadeTask::psysrenderer");
namespace NRadEngine {
class CRenderDynInstanceCascadeTask : public ::NRadEngine::CRenderTaskFunctor {
public:
    const ::NRadEngine::CGDynInstanceManager * dyninstmgr;
    CRenderDynInstanceCascadeTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, const ::NRadEngine::CGDynInstanceManager *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CRenderDynInstanceCascadeTask) == 40, "sizeof NRadEngine::CRenderDynInstanceCascadeTask");
static_assert(offsetof(::NRadEngine::CRenderDynInstanceCascadeTask, dyninstmgr) == 32, "offsetof NRadEngine::CRenderDynInstanceCascadeTask::dyninstmgr");
namespace NRadEngine {
class CRenderLevels : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimplePool<::NRadEngine::CLevel *,unsigned __int64> * levels;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    CRenderLevels(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimplePool<::NRadEngine::CLevel *,unsigned __int64> &, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CRenderLevels) == 48, "sizeof NRadEngine::CRenderLevels");
static_assert(offsetof(::NRadEngine::CRenderLevels, levels) == 32, "offsetof NRadEngine::CRenderLevels::levels");
static_assert(offsetof(::NRadEngine::CRenderLevels, renderedlevels) == 40, "offsetof NRadEngine::CRenderLevels::renderedlevels");
namespace NRadEngine {
class CRenderGPUParticles : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimplePool<::NRadEngine::CGPUParticleSystemNode *,unsigned __int64> * gpupsystems;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels;
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    CRenderGPUParticles(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimplePool<::NRadEngine::CGPUParticleSystemNode *,unsigned __int64> *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CRenderGPUParticles) == 56, "sizeof NRadEngine::CRenderGPUParticles");
static_assert(offsetof(::NRadEngine::CRenderGPUParticles, gpupsystems) == 32, "offsetof NRadEngine::CRenderGPUParticles::gpupsystems");
static_assert(offsetof(::NRadEngine::CRenderGPUParticles, renderedlevels) == 40, "offsetof NRadEngine::CRenderGPUParticles::renderedlevels");
static_assert(offsetof(::NRadEngine::CRenderGPUParticles, visibleactors) == 48, "offsetof NRadEngine::CRenderGPUParticles::visibleactors");
namespace NRadEngine {
class CRenderNonModels : public ::NRadEngine::CRenderTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors;
    ::NRadEngine::CSimplePool<::NRadEngine::CLight *,unsigned __int64> * lights;
    ::NRadEngine::CSimplePool<::NRadEngine::CDynamicMeshNode *,unsigned __int64> * dynamicmeshes;
    CRenderNonModels(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &, ::NRadEngine::CTable<::NRadEngine::CGRenderCollector *> *);
    void SetData(::NRadEngine::SRenderContext *, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> *, ::NRadEngine::CSimplePool<::NRadEngine::CLight *,unsigned __int64> *, ::NRadEngine::CSimplePool<::NRadEngine::CDynamicMeshNode *,unsigned __int64> *);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CRenderNonModels) == 56, "sizeof NRadEngine::CRenderNonModels");
static_assert(offsetof(::NRadEngine::CRenderNonModels, visibleactors) == 32, "offsetof NRadEngine::CRenderNonModels::visibleactors");
static_assert(offsetof(::NRadEngine::CRenderNonModels, lights) == 40, "offsetof NRadEngine::CRenderNonModels::lights");
static_assert(offsetof(::NRadEngine::CRenderNonModels, dynamicmeshes) == 48, "offsetof NRadEngine::CRenderNonModels::dynamicmeshes");
namespace NRadEngine {
class CUpdateBoneCacheTask : public ::NRadEngine::CDependencyTaskFunctor {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::CSkinningFeature *> * skinningfeatures;
    CUpdateBoneCacheTask(::NRadEngine::CDependencyScheduler &, ::NRadEngine::CTable<::NRadEngine::SDependencyTask> &);
    void SetData(::NRadEngine::CSimpleTable<::NRadEngine::CSkinningFeature *> &);
    static void Run(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::CUpdateBoneCacheTask) == 24, "sizeof NRadEngine::CUpdateBoneCacheTask");
static_assert(offsetof(::NRadEngine::CUpdateBoneCacheTask, skinningfeatures) == 16, "offsetof NRadEngine::CUpdateBoneCacheTask::skinningfeatures");

#include "containers/cmemblock.h"
namespace NRadEngine {
template <class T> class CDependencyTaskFunctorList {
public:
    CSimpleTable<T> list;
    unsigned int temp;
    SPad<4> pad_;
    CDependencyTaskFunctorList() : temp(0), pad_(0) {}
    CDependencyTaskFunctorList(CDependencyScheduler &scheduler, CTable<SDependencyTask> &dtasks, unsigned __int64 count, CStackAllocator &alloc) : pad_(0) {
        Initialize(scheduler, dtasks, count, alloc);
    }
    ~CDependencyTaskFunctorList() { Shutdown(); }
    void Initialize(CDependencyScheduler &scheduler, CTable<SDependencyTask> &dtasks, unsigned __int64 count, CStackAllocator &alloc) {
        RAD_ASSERT(count > 0);
        list.AllocTemp(alloc, count);
        for (unsigned __int64 i = 0; i < count; ++i) {
            list.Grow(T());
            list.GetLast().SetScheduler(scheduler, dtasks);
        }
        temp = 1;
    }
    void Shutdown() {
        if (!list.Max())
            return;
        if (temp)
            list.FreeTemp();
        else
            list.Reset(0);
    }
    void ScheduleTasks(void (*entry)(CTaskKernel &, const STask &), const char *taskname, unsigned int numitemspertask, unsigned int numitemsperfunctor) {
        for (T &functor : list)
            functor.ScheduleTasks(entry, taskname, numitemspertask, numitemsperfunctor, &functor);
    }
    const CSimpleTable<T> &List() { return list; }
};
}

namespace NRadEngine {
inline CDependencyTaskFunctor::CDependencyTaskFunctor(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : scheduler(&scheduler_), dtasks(&dtasks_) {}
inline CRenderTaskFunctor::CRenderTaskFunctor(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors)
    : CDependencyTaskFunctor(scheduler_, dtasks_), rendercollectors(collectors) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CCullDynInstanceCascadeTask::CCullDynInstanceCascadeTask() : dyninstmgr(nullptr), dirlight(nullptr), vpidx(0) {}
