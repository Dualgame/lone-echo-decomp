#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/scene/crendertasks.h"
#include "scene/crendertasks.h"
#include "multicore/ctaskkernel.h"
#include "multicore/cdependencyscheduler.h"
#include "containers/csimpletable.h"
#include "nodes/cskinningfeature.h"
#include "nodes/cmodel.h"
#include "gui/gui.h"
#include "containers/ctable.h"
#include "gs/cgdyninstancemanager.h"
#include "gs/cgscene.h"
#include "gs/cgshadowmappool.h"
#include "scene/cupdatelists.h"
#include "gs/cglightinstance.h"
#include "scene/ctaskfunctors.h"
#include "gs/compute/cggpupsystemrenderer.h"
#include "nodes/clight.h"
#include "nodes/cdynamicmeshnode.h"
#include "nodes/clevel.h"
#include "gs/cfrustumculler.h"
#include "nodes/cgpuparticlesystemnode.h"
#include "engine/libs/gs/cglevelcache.h"
#include "engine/libs/gs/cgvisibility.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/cstackallocator.h"
#include <math.h>
#include "gs/cgsceneresource.h"
#include "essentials/cglobal.h"
#include "essentials/safecast.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CDependencyTaskFunctor::CDependencyTaskFunctor() : scheduler(nullptr), dtasks(nullptr) {}

namespace NRadEngine {
void CDependencyTaskFunctor::SetScheduler(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) {
    scheduler = &scheduler_;
    dtasks = &dtasks_;
}
}

namespace NRadEngine {
void CDependencyTaskFunctor::ScheduleTasks(void (*entry_)(CTaskKernel &, const STask &), const char *taskname,
                                           unsigned int numitempertask, unsigned int numitems, void *usermem) {
    SDependencyTask task;
    task.task.callback = entry_;
    task.task.mem = this;
    task.task.pname = taskname;
    task.numitems = numitems;
    task.numitemspertask = numitempertask;
    task.vertex = 0xffffffff;
    const unsigned int numtasks = (unsigned int)CMath::Ceil(1.0f * numitems / numitempertask);
    if (!numtasks)
        return;
    const unsigned __int64 used = dtasks->Used();
    dtasks->Grow(task, numtasks);
    SDependencyTask *dtask = &(*dtasks)[used];
    scheduler->AddTask(dtask, numtasks, usermem);
}
}
namespace NRadEngine {
CUpdateLightBounds::CUpdateLightBounds(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CUpdateLightBounds::SetData(CSimpleTable<CModel *> & models_)
{
    models = &models_;
}
}

namespace NRadEngine {
void CUpdateLightBounds::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CUpdateLightBounds*>(d.usermem);
    auto& models = *t.models;
    for (unsigned __int64 i = 0; i < d.numitemspertask; ++i) {
        auto model = models[d.itemoffset + i];
        model->scene.UpdateLightBoundings(model->JointCache());
    }
}
}
namespace NRadEngine {
CComputeLevelVisTask::CComputeLevelVisTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CComputeLevelVisTask::SetData(CSimpleTable<CModel *> & renderedlevels_, const CSimpleTable<SCullContext> & contexts_)
{
    renderedlevels = &renderedlevels_;
    contexts = &contexts_;
}
}

namespace NRadEngine {
void CComputeLevelVisTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& dtask = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& task = *static_cast<CComputeLevelVisTask*>(dtask.usermem);
    CGScene& scene = (*task.renderedlevels)[dtask.itemoffset]->Scene();
    for (unsigned __int64 i = 0; i < task.contexts->Used(); ++i) {
        scene.ComputeLevelVisibility((*task.contexts)[i]);
    }
}
}
namespace NRadEngine {
CAddTextureStreamingSamplesTask::CAddTextureStreamingSamplesTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CAddTextureStreamingSamplesTask::SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> & models_, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> & contexts_) {
    models = &models_;
    contexts = &contexts_;
}
}

namespace NRadEngine {
void CAddTextureStreamingSamplesTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& dtask = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& task = *static_cast<CAddTextureStreamingSamplesTask*>(dtask.usermem);
    for (const SCullContext& context : *task.contexts) {
        for (unsigned __int64 i = 0; i < dtask.numitemspertask; ++i) {
            CModel* model = (*task.models)[dtask.itemoffset + i];
            model->Scene().AddTextureStreamingSamples(context);
        }
    }
}
}
namespace NRadEngine {
CDynInstanceTexStreamingTask::CDynInstanceTexStreamingTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), dyninstmgr(nullptr), contexts(nullptr) {}
}

namespace NRadEngine {
void CDynInstanceTexStreamingTask::SetData(const ::NRadEngine::CGDynInstanceManager * dyninstmgr_, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> & contexts_) {
    contexts = &contexts_;
    dyninstmgr = dyninstmgr_;
}
}

namespace NRadEngine {
void CDynInstanceTexStreamingTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CDynInstanceTexStreamingTask &task = *(CDynInstanceTexStreamingTask *)dtask.usermem;
    const unsigned __int64 numcontexts = task.contexts->Used();
    const unsigned __int64 numslots = task.dyninstmgr->NumInstanceSlots();
    for (unsigned __int64 i = 0; i < numcontexts; ++i)
        for (unsigned __int64 slotidx = 0; slotidx < numslots; ++slotidx)
            task.dyninstmgr->AddTextureStreamingSamples((*task.contexts)[i], slotidx);
}
}

namespace NRadEngine {
CComputeActorVis::CComputeActorVis(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), renderedactors(nullptr), visibleactors(nullptr), visibleactorbounds(nullptr), contexts(nullptr) {}
}

namespace NRadEngine {
void CComputeActorVis::SetData(::NRadEngine::CSimpleTable<::NRadEngine::CModel *> & renderedactors_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> & visibleactors_, ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> & visibleactorbounds_, const ::NRadEngine::CSimpleTable<::NRadEngine::SCullContext> & contexts_) {
    renderedactors = &renderedactors_;
    visibleactors = &visibleactors_;
    visibleactorbounds = &visibleactorbounds_;
    contexts = &contexts_;
}
}

namespace NRadEngine {
void CComputeActorVis::Run(CTaskKernel &kernel, const STask &taskdata)
{
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CComputeActorVis &task = *static_cast<CComputeActorVis *>(dtask.usermem);
    const unsigned __int64 actorcount = dtask.numitemspertask;
    if (actorcount == 0)
        return;
    CSimpleTable<CModel *> &renderedactors = *task.renderedactors;
    CSimpleTable<CModel *> &visibleactors = *task.visibleactors;
    CSimpleTable<CSphere> &visibleactorbounds = *task.visibleactorbounds;
    unsigned __int64 actorwriteoffset = dtask.itemoffset;
    CGlobal<CGLevelCache> levelcache(nullptr);
    RAD_ASSERT(levelcache.Instance() != nullptr);
    if (!levelcache->HasVis()) {
        SActorVisResult visresult;
        visresult.vpmask = 0xffff;
        for (unsigned __int64 renderactoridx = 0; renderactoridx < actorcount; ++renderactoridx) {
            CModel *actor = renderedactors[renderactoridx + dtask.itemoffset];
            visibleactors[actorwriteoffset] = actor;
            visibleactorbounds[actorwriteoffset] = actor->GetActorBoundSphere();
            actor->Scene().SetActorVisibility(visresult);
            const CSimpleTable<SCullContext> &contexts = *task.contexts;
            for (unsigned __int64 ctxtidx = 0; ctxtidx < contexts.Used(); ++ctxtidx)
                actor->Scene().ComputeActorFrustumVisibility(contexts[ctxtidx]);
            ++actorwriteoffset;
        }
        return;
    }

    RAD_ASSERT(CGlobalStackAlloc::Instance() != nullptr);
    CStackAllocator &salloc = *CThreadData<CStackAllocator, 0>::Instance();
    CSimpleTable<CSphere> actorspheres;
    CSimpleTable<SActorVisResult> actorvisresults;
    CSimpleTable<unsigned __int64> actorindices;
    actorspheres.AllocTemp(salloc, actorcount);
    actorvisresults.AllocTemp(salloc, actorcount);
    actorindices.AllocTemp(salloc, actorcount);
    const SCullContext *cullctxts = task.contexts->Get();
    const unsigned __int64 numcullctxts = task.contexts->Used();
    for (unsigned __int64 renderactoridx = 0; renderactoridx < actorcount; ++renderactoridx) {
        const unsigned __int64 globalactoridx = renderactoridx + dtask.itemoffset;
        CModel *actor = renderedactors[globalactoridx];
        CGScene &scene = actor->Scene();
        const unsigned int regionquery = scene.SimpleActorVisibilityCheck(cullctxts, numcullctxts);
        const unsigned int hasvis = scene.ActorVisibility();
        if (regionquery) {
            SActorVisResult visresult;
            scene.ActorVisibility(visresult);
            actorspheres.Grow(scene.TransformedBoundingSphere());
            actorvisresults.Grow(visresult);
            actorindices.Grow(globalactoridx);
        } else if (hasvis) {
            visibleactors[actorwriteoffset] = actor;
            visibleactorbounds[actorwriteoffset] = actor->GetActorBoundSphere();
            ++actorwriteoffset;
        }
    }

    levelcache->QueryVisRegions(actorspheres, actorvisresults, 0, actorspheres.Used());
    const unsigned __int64 numactorspheres = actorspheres.Used();
    for (unsigned __int64 actorsphereidx = 0; actorsphereidx < numactorspheres; ++actorsphereidx) {
        CModel *actor = renderedactors[actorindices[actorsphereidx]];
        if (!actor->Scene().UseActorVis())
            actorvisresults[actorsphereidx].vpmask = 0xffff;
        if (actorvisresults[actorsphereidx].vpmask) {
            visibleactors[actorwriteoffset] = actor;
            visibleactorbounds[actorwriteoffset] = actor->GetActorBoundSphere();
            ++actorwriteoffset;
        }
        actor->Scene().SetActorVisibility(actorvisresults[actorsphereidx]);
    }

    const unsigned __int64 usedrenderedactors = actorwriteoffset - dtask.itemoffset;
    for (unsigned __int64 i = 0; i < usedrenderedactors; ++i) {
        CModel *actor = visibleactors[i + dtask.itemoffset];
        if (actor) {
            const CSimpleTable<SCullContext> &contexts = *task.contexts;
            for (unsigned __int64 ctxtidx = 0; ctxtidx < contexts.Used(); ++ctxtidx) {
                if (actor->Scene().ActorVisibility(contexts[ctxtidx].viewportidx))
                    actor->Scene().ComputeActorFrustumVisibility(contexts[ctxtidx]);
            }
        }
    }
    actorspheres.FreeTemp(salloc);
    actorvisresults.FreeTemp(salloc);
    actorindices.FreeTemp(salloc);
}
}
NRadEngine::CLevelFrustumCullingTask::CLevelFrustumCullingTask() {}
namespace NRadEngine {
void CLevelFrustumCullingTask::SetData(CSimpleTable<CModel *> & renderedlevels_, const SCullContext & ctxt_)
{
    renderedlevels = &renderedlevels_;
    ctxt = &ctxt_;
}
}

namespace NRadEngine {
void CLevelFrustumCullingTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CLevelFrustumCullingTask &task = *(CLevelFrustumCullingTask *)dtask.usermem;
    (*task.renderedlevels)[dtask.itemoffset]->Scene().ComputeLevelFrustumVisibility(*task.ctxt);
}
}
NRadEngine::CLevelInstancesFrustumCullingTask::CLevelInstancesFrustumCullingTask() {}
namespace NRadEngine {
void CLevelInstancesFrustumCullingTask::SetData(CSimpleTable<CModel *> & renderedlevels_, const SCullContext & ctxt_)
{
    renderedlevels = &renderedlevels_;
    ctxt = &ctxt_;
}
}

namespace NRadEngine {
void CLevelInstancesFrustumCullingTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CLevelInstancesFrustumCullingTask &task = *(CLevelInstancesFrustumCullingTask *)dtask.usermem;
    (*task.renderedlevels)[dtask.itemoffset]->Scene().ComputeLevelInstancesFrustumVisibility(*task.ctxt);
}
}
NRadEngine::CLevelCamDistFadeTask::CLevelCamDistFadeTask() {}
namespace NRadEngine {
void CLevelCamDistFadeTask::SetData(CSimpleTable<CModel *> & renderedlevels_, const SCullContext & ctxt_)
{
    renderedlevels = &renderedlevels_;
    ctxt = &ctxt_;
}
}

namespace NRadEngine {
void CLevelCamDistFadeTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CLevelCamDistFadeTask &task = *(CLevelCamDistFadeTask *)dtask.usermem;
    (*task.renderedlevels)[dtask.itemoffset]->Scene().ComputeLevelMeshCamDistFade(*task.ctxt);
}
}
NRadEngine::CLevelInstancesCamDistFadeTask::CLevelInstancesCamDistFadeTask() {}
namespace NRadEngine {
void CLevelInstancesCamDistFadeTask::SetData(CSimpleTable<CModel *> & renderedlevels_, const SCullContext & ctxt_)
{
    renderedlevels = &renderedlevels_;
    ctxt = &ctxt_;
}
}

namespace NRadEngine {
void CLevelInstancesCamDistFadeTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CLevelInstancesCamDistFadeTask &task = *(CLevelInstancesCamDistFadeTask *)dtask.usermem;
    (*task.renderedlevels)[dtask.itemoffset]->Scene().ComputeLevelInstancesCamDistFade(*task.ctxt);
}
}
namespace NRadEngine {
CUpdateLevelLightTransfTask::CUpdateLevelLightTransfTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CUpdateLevelLightTransfTask::SetData(CSimpleTable<CModel *> & renderedlevels_, const SCullContext & ctxt_)
{
    renderedlevels = &renderedlevels_;
    ctxt = &ctxt_;
}
}

namespace NRadEngine {
void CUpdateLevelLightTransfTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CUpdateLevelLightTransfTask*>(d.usermem);
    auto& levels = *t.renderedlevels;
    auto ctxt = t.ctxt;
    auto count = levels.Used();
    if (count)
        for (unsigned __int64 i = 0; i < count; ++i)
            levels[i]->scene.UpdateLevelLightTransforms(ctxt->campos);
}
}
namespace NRadEngine {
CUpdateActorLightTransfTask::CUpdateActorLightTransfTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CUpdateActorLightTransfTask::SetData(CSimpleTable<CModel *> & visibleactors_, const SCullContext & ctxt_)
{
    visibleactors = &visibleactors_;
    ctxt = &ctxt_;
}
}

namespace NRadEngine {
void CUpdateActorLightTransfTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    CUpdateActorLightTransfTask &task = *static_cast<CUpdateActorLightTransfTask *>(taskdata.mem);
    RenderTable<SUpdateActorLightsTransfFunctor>(*task.visibleactors, *task.ctxt);
}
}
namespace NRadEngine {
CQueryIrradianceTask::CQueryIrradianceTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CQueryIrradianceTask::SetData(CSimpleTable<CModel *> & visibleactors_)
{
    visibleactors = &visibleactors_;
}
}

namespace NRadEngine {
void CQueryIrradianceTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CQueryIrradianceTask*>(d.usermem);
    auto& models = *t.visibleactors;
    for (unsigned __int64 i = 0; i < d.numitemspertask; ++i) {
        auto model = models[d.itemoffset + i];
        model->Scene().QueryIrradiance();
    }
}
}
namespace NRadEngine {
CApplyReflectionProbesTask::CApplyReflectionProbesTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CApplyReflectionProbesTask::SetData(CSimpleTable<CModel *> & visibleactors_)
{
    visibleactors = &visibleactors_;
}
}

namespace NRadEngine {
void CApplyReflectionProbesTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CApplyReflectionProbesTask*>(d.usermem);
    auto& visibleactors = *t.visibleactors;
    for (unsigned __int64 i = 0; i < d.numitemspertask; ++i)
        visibleactors[d.itemoffset + i]->Scene().ApplyReflectionProbes();
}
}
namespace NRadEngine {
CQueryParticleIrradianceTask::CQueryParticleIrradianceTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CQueryParticleIrradianceTask::SetData(CSimplePool<CGPUParticleSystemNode *,unsigned __int64> & particles_)
{
    particles = &particles_;
}
}

namespace NRadEngine {
void CQueryParticleIrradianceTask::Run(CTaskKernel&,const STask& taskdata) {
    auto& dtask=*static_cast<SDependencyTask*>(taskdata.mem);
    auto& particles=*static_cast<CQueryParticleIrradianceTask*>(dtask.usermem)->particles;
    for(unsigned __int64 i=0;i<dtask.numitemspertask;++i) {
        unsigned __int64 idx=dtask.itemoffset+i;
        if(particles.InUse(idx)) particles[idx]->ParticleEffect().QueryIrradiance();
    }
}
}
namespace NRadEngine {
CApplyParticleReflectionProbesTask::CApplyParticleReflectionProbesTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CApplyParticleReflectionProbesTask::SetData(CSimplePool<CGPUParticleSystemNode *,unsigned __int64> & particles_)
{
    particles = &particles_;
}
}

namespace NRadEngine {
void CApplyParticleReflectionProbesTask::Run(CTaskKernel&,const STask& taskdata) {
    auto& dtask=*static_cast<SDependencyTask*>(taskdata.mem);
    auto& particles=*static_cast<CApplyParticleReflectionProbesTask*>(dtask.usermem)->particles;
    for(unsigned __int64 i=0;i<dtask.numitemspertask;++i) {
        unsigned __int64 idx=dtask.itemoffset+i;
        if(particles.InUse(idx)) particles[idx]->ParticleEffect().ApplyReflectionProbes();
    }
}
}
namespace NRadEngine {
CApplyDynInstanceReflectionProbesTask::CApplyDynInstanceReflectionProbesTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CApplyDynInstanceReflectionProbesTask::SetData(::NRadEngine::CGDynInstanceManager * instmgr_) {
    instmgr = instmgr_;
}
}

namespace NRadEngine {
void CApplyDynInstanceReflectionProbesTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CApplyDynInstanceReflectionProbesTask &task = *(CApplyDynInstanceReflectionProbesTask *)dtask.usermem;
    CGDynInstanceManager *instmgr = task.instmgr;
    for (unsigned __int64 i = 0; i < dtask.numitemspertask; ++i)
    {
        unsigned __int64 idx = dtask.itemoffset + i;
        instmgr->ApplyReflectionProbes(idx);
    }
}
}

namespace NRadEngine {
void CRenderTaskFunctor::SetupContext(CRenderTaskFunctor &task, SRenderContext *ctxt, CTable<CGRenderCollector *> &rendercollectors, unsigned int coreid) {
    ctxt->collector = rendercollectors[coreid];
}
}
namespace NRadEngine {
CLevelShadowMeshesRenderTask::CLevelShadowMeshesRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}

namespace NRadEngine {
void CLevelShadowMeshesRenderTask::SetData(::NRadEngine::SRenderContext * rendercontext_, const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> * shadowlights_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels_, ::NRadEngine::CSimpleTable<unsigned short> * levellightids_, ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > * cullingstrings_) {
    rendercontext = rendercontext_;
    shadowlights = shadowlights_;
    renderedlevels = renderedlevels_;
    levellightids = levellightids_;
    cullingstrings = cullingstrings_;
}
}

namespace NRadEngine {
void CLevelShadowMeshesRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CLevelShadowMeshesRenderTask &task = *static_cast<CLevelShadowMeshesRenderTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    const CFixedTable<CGLightInstance *, 16> &shadowlights = *task.shadowlights;
    CSimpleTable<CModel *> &renderedlevels = *task.renderedlevels;
    CSimpleTable<unsigned short> &levellightids = *task.levellightids;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    unsigned short llidx = levellightids[dtask.itemoffset];
    unsigned short levelidx = llidx >> 8;
    CModel *level = renderedlevels[levelidx];
    unsigned char lightidx = llidx & 0xff;
    const CGLightInstance &shadowlight = *shadowlights[lightidx];
    CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = (*task.cullingstrings)[dtask.itemoffset];
    unsigned int lightneedsshadows = 0;
    level->RenderLevelMeshesShadows(ctxt, shadowlight, lightneedsshadows, cullingstr);
    levellightids[dtask.itemoffset] |= lightneedsshadows << 15;
}
}
namespace NRadEngine {
CLevelShadowInstancesRenderTask::CLevelShadowInstancesRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CLevelShadowInstancesRenderTask::SetData(::NRadEngine::SRenderContext * rendercontext_, const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> * shadowlights_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels_, ::NRadEngine::CSimpleTable<unsigned short> * lightshadowmask_) {
    rendercontext = rendercontext_;
    shadowlights = shadowlights_;
    renderedlevels = renderedlevels_;
    lightshadowmask = lightshadowmask_;
}
}

namespace NRadEngine {
void CLevelShadowInstancesRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CLevelShadowInstancesRenderTask &task = *static_cast<CLevelShadowInstancesRenderTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    const CFixedTable<CGLightInstance *, 16> &shadowlights = *task.shadowlights;
    CSimpleTable<CModel *> &renderedlevels = *task.renderedlevels;
    CSimpleTable<unsigned short> &lightshadowmask = *task.lightshadowmask;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    unsigned short &lightmask = lightshadowmask[dtask.itemoffset];
    lightmask = 0;
    CModel *level = renderedlevels[dtask.itemoffset];
    for (unsigned __int64 i = 0; i < shadowlights.Used(); ++i) {
        const CGLightInstance &shadowlight = *shadowlights[i];
        if (!shadowlight.Light().CastLevelShadows()) {
            continue;
        }
        unsigned int lightneedsshadows = 0;
        level->RenderLevelInstancesShadows(ctxt, shadowlight, lightneedsshadows);
        lightmask |= uint16_(lightneedsshadows << i);
    }
}
}
namespace NRadEngine {
CActorShadowRenderTask::CActorShadowRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}

namespace NRadEngine {
void CActorShadowRenderTask::SetData(::NRadEngine::SRenderContext * rendercontext_, ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> * shadowlights_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * culledactors_, ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> * visibleactorbounds_, ::NRadEngine::CSimplePool<::NRadEngine::CDynamicMeshNode *,unsigned __int64> * dynamicmeshes_) {
    rendercontext = rendercontext_;
    shadowlights = shadowlights_;
    visibleactors = visibleactors_;
    culledactors = culledactors_;
    visibleactorbounds = visibleactorbounds_;
    dynamicmeshes = dynamicmeshes_;
}
}

namespace NRadEngine {
void CActorShadowRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CActorShadowRenderTask &task = *static_cast<CActorShadowRenderTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    CSimpleTable<CGLightInstance *> &shadowlights = *task.shadowlights;
    CSimpleTable<CModel *> &visibleactors = *task.visibleactors;
    CSimpleTable<CModel *> &culledactors = *task.culledactors;
    CSimpleTable<CSphere> &visibleactorbounds = *task.visibleactorbounds;
    CSimplePool<CDynamicMeshNode *, unsigned __int64> &dynamicmeshes = *task.dynamicmeshes;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    const unsigned __int64 lightidx = dtask.itemoffset;
    const unsigned __int64 numactors = visibleactors.Used();
    if (shadowlights.Used() == 0) {
        return;
    }
    CGLightInstance &light = *shadowlights[lightidx];
    if (numactors) {
        const unsigned __int64 culledoffset = lightidx * numactors;
        unsigned __int64 culledindex = 0;
        CFrustumCuller culler;
        culler.Prepare(light.ShadowViewProj(), 0);
        for (unsigned __int64 i = 0; i < numactors; ++i) {
            if (culler.SphereVisible(visibleactorbounds[i])) {
                culledactors[culledoffset + culledindex] = visibleactors[i];
                ++culledindex;
            }
        }
        for (unsigned __int64 i = 0; i < culledindex; ++i) {
            culledactors[culledoffset + i]->RenderActorShadows(ctxt, light);
        }
    }
    RenderShadowsFromPool<CDynamicMeshNode *, SRenderDynamicMeshShadowsFunctor>(dynamicmeshes, light, ctxt);
}
}
namespace NRadEngine {
CMeshParticleShadowRenderTask::CMeshParticleShadowRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors), shadowlights(nullptr), psysrenderer(nullptr) {}
}
namespace NRadEngine {
void CMeshParticleShadowRenderTask::SetData(SRenderContext * rendercontext_, CSimpleTable<CGLightInstance *> * shadowlights_, const CGGPUPSystemRenderer * psysrenderer_)
{
    rendercontext = rendercontext_;
    shadowlights = shadowlights_;
    psysrenderer = psysrenderer_;
}
}

namespace NRadEngine {
void CMeshParticleShadowRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CMeshParticleShadowRenderTask &task = *static_cast<CMeshParticleShadowRenderTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    const CSimpleTable<CGLightInstance *> &lights = *task.shadowlights;
    const unsigned __int64 numlights = lights.Used();
    const unsigned __int64 numpertask = dtask.numitemspertask;
    for (unsigned __int64 i = 0; i < numpertask; ++i) {
        unsigned __int64 idx = dtask.itemoffset + i;
        if (idx >= numlights) {
            break;
        }
        CGLightInstance &light = *lights[idx];
        task.psysrenderer->RenderMeshShadows(ctxt, light);
    }
}
}
namespace NRadEngine {
CDynInstanceShadowRenderTask::CDynInstanceShadowRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors), shadowlights(nullptr), dyninstmgr(nullptr) {}
}
namespace NRadEngine {
void CDynInstanceShadowRenderTask::SetData(::NRadEngine::SRenderContext * rendercontext_, ::NRadEngine::CSimpleTable<::NRadEngine::CGLightInstance *> * shadowlights_, const ::NRadEngine::CGDynInstanceManager * dyninstmgr_) {
    rendercontext = rendercontext_;
    shadowlights = shadowlights_;
    dyninstmgr = dyninstmgr_;
}
}

namespace NRadEngine {
void CDynInstanceShadowRenderTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CDynInstanceShadowRenderTask*>(d.usermem);
    SRenderContext ctx = *t.rendercontext;
    ctx.collector = (*t.rendercollectors)[kernel.coreid];
    auto& lights = *t.shadowlights;
    auto count = lights.Used();
    auto n = d.numitemspertask;
    for (unsigned __int64 i = 0; i < n; ++i) {
        auto index = d.itemoffset + i;
        if (index >= count) break;
        t.dyninstmgr->RenderShadows(ctx, *lights[index]);
    }
}
}
namespace NRadEngine {
CMainLevelRenderTask::CMainLevelRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CMainLevelRenderTask::SetData(SRenderContext * rendercontext_, CSimpleTable<CModel *> * renderedlevels_)
{
    rendercontext = rendercontext_;
    renderedlevels = renderedlevels_;
}
}

namespace NRadEngine {
void CMainLevelRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CMainLevelRenderTask &task = *static_cast<CMainLevelRenderTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    CSimpleTable<CModel *> &renderedlevels = *task.renderedlevels;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    renderedlevels[dtask.itemoffset]->RenderLevelMeshes(ctxt);
}
}
namespace NRadEngine {
CMainLevelInstancingRenderTask::CMainLevelInstancingRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CMainLevelInstancingRenderTask::SetData(SRenderContext * rendercontext_, CSimpleTable<CModel *> * renderedlevels_)
{
    rendercontext = rendercontext_;
    renderedlevels = renderedlevels_;
}
}

namespace NRadEngine {
void CMainLevelInstancingRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CMainLevelInstancingRenderTask &task = *(CMainLevelInstancingRenderTask *)dtask.usermem;
    SRenderContext ctxt = *task.rendercontext;
    CSimpleTable<CModel *> &renderedlevels = *task.renderedlevels;
    ctxt.collector = (*task.rendercollectors)[kernel.coreid];
    renderedlevels[dtask.itemoffset]->scene.RenderInstancing(ctxt);
}
}
namespace NRadEngine {
CMainActorRenderTask::CMainActorRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CMainActorRenderTask::SetData(::NRadEngine::SRenderContext * modelcontext_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors_) {
    rendercontext = modelcontext_;
    visibleactors = visibleactors_;
}
}

namespace NRadEngine {
void CMainActorRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CMainActorRenderTask &task = *static_cast<CMainActorRenderTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    CSimpleTable<CModel *> &visibleactors = *task.visibleactors;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    for (unsigned __int64 i = 0; i < dtask.numitemspertask; ++i) {
        visibleactors[dtask.itemoffset + i]->RenderActorMeshes(ctxt);
    }
}
}
namespace NRadEngine {
CMainParticleMeshRenderTask::CMainParticleMeshRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors), psysrenderer(nullptr) {}
}
namespace NRadEngine {
void CMainParticleMeshRenderTask::SetData(SRenderContext * rendercontext_, const CGGPUPSystemRenderer * psysrenderer_)
{
    rendercontext = rendercontext_;
    psysrenderer = psysrenderer_;
}
}

namespace NRadEngine {
void CMainParticleMeshRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CMainParticleMeshRenderTask &task = *static_cast<CMainParticleMeshRenderTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    task.psysrenderer->RenderMeshes(ctxt);
}
}
namespace NRadEngine {
CMainDynInstanceRenderTask::CMainDynInstanceRenderTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors), dyninstmgr(nullptr) {}
}
namespace NRadEngine {
void CMainDynInstanceRenderTask::SetData(SRenderContext * rendercontext_, const CGDynInstanceManager * dyninstmgr_)
{
    rendercontext = rendercontext_;
    dyninstmgr = dyninstmgr_;
}
}

namespace NRadEngine {
void CMainDynInstanceRenderTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CMainDynInstanceRenderTask*>(d.usermem);
    SRenderContext ctx = *t.rendercontext;
    ctx.collector = (*t.rendercollectors)[kernel.coreid];
    t.dyninstmgr->Render(ctx);
}
}
NRadEngine::CAOVolumeRenderTask::CAOVolumeRenderTask() : rendercontext(nullptr), cullctxt(nullptr), visibleactors(nullptr) {}

namespace NRadEngine {
void CAOVolumeRenderTask::SetData(const ::NRadEngine::SCullContext & cullctxt_, const ::NRadEngine::SRenderContext & renderctxt_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * visibleactors_) {
    cullctxt = &cullctxt_;
    rendercontext = &renderctxt_;
    visibleactors = visibleactors_;
}
}

namespace NRadEngine {
void CAOVolumeRenderTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CAOVolumeRenderTask &task = *(CAOVolumeRenderTask *)dtask.usermem;
    SRenderContext ctxt = *task.rendercontext;
    CSimpleTable<CModel *> &visibleactors = *task.visibleactors;
    const unsigned __int64 used = visibleactors.Used();
    if (used == 0)
        return;
    CGlobal<CGComputeLighting> complight(0);
    const unsigned __int64 viewport = task.cullctxt->viewportidx;
    for (unsigned __int64 i = 0; i < used; ++i) {
        if (complight->viewports[viewport].aovolumes.Used() == 128)
            break;
        CModel *node = visibleactors[i];
        CGScene &scene = node->Scene();
        if (scene.Data().AOVolumes().Used())
            scene.RenderAOVolumes(*task.cullctxt, ctxt, node->JointCache());
    }
}
}
namespace NRadEngine {
CComputeDynInstanceBSphereTask::CComputeDynInstanceBSphereTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), dyninstmgr(nullptr) {}
}
namespace NRadEngine {
void CComputeDynInstanceBSphereTask::SetData(CGDynInstanceManager * dyninstmgr_)
{
    dyninstmgr = dyninstmgr_;
}
}

namespace NRadEngine {
void CComputeDynInstanceBSphereTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CComputeDynInstanceBSphereTask &task = *(CComputeDynInstanceBSphereTask *)dtask.usermem;
    for (unsigned int i = 0; i < dtask.numitemspertask; ++i)
        task.dyninstmgr->ComputeBoundingSpheres(dtask.itemoffset + i);
}
}
namespace NRadEngine {
CQueryDynInstanceVisTask::CQueryDynInstanceVisTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), dyninstmgr(nullptr) {}
}
namespace NRadEngine {
void CQueryDynInstanceVisTask::SetData(CGDynInstanceManager * dyninstmgr_)
{
    dyninstmgr = dyninstmgr_;
}
}

namespace NRadEngine {
void CQueryDynInstanceVisTask::Run(CTaskKernel &, const STask &taskdata) {
    auto &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    auto &task = *static_cast<CQueryDynInstanceVisTask *>(dtask.usermem);
    task.dyninstmgr->QueryVisibility(dtask.itemoffset, dtask.numitemspertask);
}
}
namespace NRadEngine {
CCullDynInstanceTask::CCullDynInstanceTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), dyninstmgr(nullptr), contexts(nullptr) {}
}
namespace NRadEngine {
void CCullDynInstanceTask::SetData(CGDynInstanceManager * dyninstmgr_, const CSimpleTable<SCullContext> & contexts_)
{
    dyninstmgr = dyninstmgr_;
    contexts = &contexts_;
}
}

namespace NRadEngine {
void CCullDynInstanceTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CCullDynInstanceTask*>(d.usermem);
    for (unsigned int i = 0; i < d.numitemspertask; ++i) {
        t.dyninstmgr->CullInstanceTypes((*t.contexts)[d.itemoffset + i]);
    }
}
}
namespace NRadEngine {
CCullDynInstanceShadowTask::CCullDynInstanceShadowTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), dyninstmgr(nullptr), shadowlights(nullptr) {}
}
namespace NRadEngine {
void CCullDynInstanceShadowTask::SetData(CGDynInstanceManager * dyninstmgr_, const CFixedTable<CGLightInstance *,16> & shadowlights_)
{
    dyninstmgr = dyninstmgr_;
    shadowlights = &shadowlights_;
}
}

namespace NRadEngine {
void CCullDynInstanceShadowTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CCullDynInstanceShadowTask*>(d.usermem);
    for (unsigned int i = 0; i < d.numitemspertask; ++i) {
        const CGLightInstance& light = *(*t.shadowlights)[d.itemoffset + i];
        t.dyninstmgr->CullInstanceTypesShadow(light);
    }
}
}
namespace NRadEngine {
void CCullDynInstanceCascadeTask::SetData(::NRadEngine::CGDynInstanceManager * dyninstmgr_, const ::NRadEngine::CGLightInstance & dirlight_, unsigned __int64 vpidx_) {
    dyninstmgr = dyninstmgr_;
    dirlight = &dirlight_;
    vpidx = vpidx_;
}
}

namespace NRadEngine {
void CCullDynInstanceCascadeTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CCullDynInstanceCascadeTask*>(d.usermem);
    for (unsigned int i = 0; i < d.numitemspertask; ++i) {
        unsigned int cascadeidx = d.itemoffset + i;
        t.dyninstmgr->CullInstanceTypesCascade(*t.dirlight, t.vpidx, cascadeidx);
    }
}
}

namespace NRadEngine {
CCullLevelInstancesShadowTask::CCullLevelInstancesShadowTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), shadowlights(nullptr), renderedlevels(nullptr), cullingstrings(nullptr) {}
}
namespace NRadEngine {
void CCullLevelInstancesShadowTask::SetData(const CFixedTable<CGLightInstance *,16> * shadowlights_, CSimpleTable<CModel *> * renderedlevels_, CSimpleTable<CSimpleTable<CFlagsT<unsigned int,1> > > * cullingstrings_)
{
    shadowlights = shadowlights_;
    renderedlevels = renderedlevels_;
    cullingstrings = cullingstrings_;
}
}

namespace NRadEngine {
void CCullLevelInstancesShadowTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CCullLevelInstancesShadowTask &task = *(CCullLevelInstancesShadowTask *)dtask.usermem;
    const auto &renderedlevels = *task.renderedlevels;
    const auto &shadowlights = *task.shadowlights;
    const unsigned int numlights = uint32_(shadowlights.Used());
    const unsigned int levelidx = dtask.itemoffset / numlights;
    const unsigned int lightidx = dtask.itemoffset % numlights;
    const CGLightInstance &light = *shadowlights[lightidx];
    CGScene &level = renderedlevels[levelidx]->scene;
    auto &cullingstr = (*task.cullingstrings)[dtask.itemoffset];
    level.CullLevelInstancesShadow(light, cullingstr);
}
}
NRadEngine::CCullLevelInstancesCascadeTask::CCullLevelInstancesCascadeTask() {}

namespace NRadEngine {
void CCullLevelInstancesCascadeTask::SetData(const ::NRadEngine::CGLightInstance & dirlight_, ::NRadEngine::CSimpleTable<::NRadEngine::CModel *> * renderedlevels_, ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > * cullingstrings_, unsigned int vpidx_, unsigned int stroffset_) {
    dirlight = &dirlight_;
    cullingstrings = cullingstrings_;
    renderedlevels = renderedlevels_;
    vpidx = vpidx_;
    stroffset = stroffset_;
}
}

namespace NRadEngine {
void CCullLevelInstancesCascadeTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    SDependencyTask& dtask = *static_cast<SDependencyTask*>(taskdata.mem);
    CCullLevelInstancesCascadeTask& task = *static_cast<CCullLevelInstancesCascadeTask*>(dtask.usermem);
    unsigned __int64 numcascades64 = CGShadowMapPool::CascadeCountForViewport(task.vpidx);
    unsigned int numcascades = numcascades64 == (unsigned __int64)-1 ? (unsigned int)-1 : (unsigned int)numcascades64;
    unsigned int cascadeindex = dtask.itemoffset / numcascades;
    CSimpleTable<CFlagsT<unsigned int, 1> >& cullingstr = (*task.cullingstrings)[task.stroffset + dtask.itemoffset];
    CGScene& levelscn = (*task.renderedlevels)[cascadeindex]->Scene();
    levelscn.CullLevelInstancesCascade(task.vpidx, *task.dirlight, dtask.itemoffset % numcascades, cullingstr);
}
}
namespace NRadEngine {
CCullActorCascadeTask::CCullActorCascadeTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CCullActorCascadeTask::SetData(CSimpleTable<CModel *> * visibleactors_, CSimpleTable<CBox> * actorboxes_)
{
    visibleactors = visibleactors_;
    actorboxes = actorboxes_;
}
}

namespace NRadEngine {
void CCullActorCascadeTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CCullActorCascadeTask &task = *(CCullActorCascadeTask *)dtask.usermem;
    CSimpleTable<CModel *> &actors = *task.visibleactors;
    CSimpleTable<CBox> &boxes = *task.actorboxes;
    for (unsigned int i = 0; i < dtask.numitemspertask; ++i)
    {
        const unsigned int itemindex = i + dtask.itemoffset;
        CBox &box = boxes[itemindex];
        CModel *actor = actors[itemindex];
        actor->scene.GetActorCascadeCullBox(box);
    }
}
}
namespace NRadEngine {
CUpdateInstanceLODBufferTask::CUpdateInstanceLODBufferTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_), renderedlevels(nullptr) {}
}
namespace NRadEngine {
void CUpdateInstanceLODBufferTask::SetData(CSimpleTable<CModel *> * renderedlevels_)
{
    renderedlevels = renderedlevels_;
}
}

namespace NRadEngine {
void CUpdateInstanceLODBufferTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *(SDependencyTask *)taskdata.mem;
    CUpdateInstanceLODBufferTask &task = *(CUpdateInstanceLODBufferTask *)dtask.usermem;
    const unsigned int count = uint32_(task.renderedlevels->Used());
    (*task.renderedlevels)[dtask.itemoffset % count]->scene.UpdateLODFadeBuffer(dtask.itemoffset / count);
}
}

NRadEngine::CUpdateInstanceVisTask::CUpdateInstanceVisTask() : level(nullptr), vpidx(0) {}
namespace NRadEngine {
void CUpdateInstanceVisTask::SetData(CModel * level_, unsigned __int64 vpidx_)
{
    level = level_;
    vpidx = vpidx_;
}
}

namespace NRadEngine {
void CUpdateInstanceVisTask::Run(CTaskKernel &, const STask &task) {
    auto *dt = static_cast<SDependencyTask *>(task.mem);
    auto *self = static_cast<CUpdateInstanceVisTask *>(dt->usermem);
    auto &scene = self->level->Scene();
    for (unsigned i = 0; i < dt->numitemspertask; ++i)
        scene.UpdateVisibleInstanceBuffer(self->vpidx, dt->itemoffset + i);
}
}
NRadEngine::CUpdateInstanceVisShadowTask::CUpdateInstanceVisShadowTask() : light(nullptr), level(nullptr), cullstr(nullptr) {}
namespace NRadEngine {
void CUpdateInstanceVisShadowTask::SetData(const CGLightInstance * light_, CModel * level_, const CSimpleTable<CFlagsT<unsigned int,1> > * cullstr_)
{
    light = light_;
    level = level_;
    cullstr = cullstr_;
}
}

namespace NRadEngine {
void CUpdateInstanceVisShadowTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    SDependencyTask& dtask = *static_cast<SDependencyTask*>(taskdata.mem);
    CUpdateInstanceVisShadowTask& task = *static_cast<CUpdateInstanceVisShadowTask*>(dtask.usermem);
    CGScene& level = task.level->Scene();
    for (unsigned int i = 0; i < dtask.numitemspertask; ++i)
        level.UpdateVisibleInstanceBufferShadow(dtask.itemoffset + i, *task.light, *task.cullstr);
}
}

NRadEngine::CUpdateInstanceVisCascadeTask::CUpdateInstanceVisCascadeTask() : dirlight(nullptr), level(nullptr), cullstr(nullptr), cascadeidx(0), vpidx(0) {}

namespace NRadEngine {
void CUpdateInstanceVisCascadeTask::SetData(const ::NRadEngine::CGLightInstance & dirlight_, ::NRadEngine::CModel * level_, const ::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > * cullstr_, unsigned int cascadeidx_, unsigned int vpidx_) {
    dirlight = &dirlight_;
    level = level_;
    cullstr = cullstr_;
    cascadeidx = cascadeidx_;
    vpidx = vpidx_;
}
}

namespace NRadEngine {
void CUpdateInstanceVisCascadeTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    SDependencyTask& dtask = *static_cast<SDependencyTask*>(taskdata.mem);
    CUpdateInstanceVisCascadeTask& task = *static_cast<CUpdateInstanceVisCascadeTask*>(dtask.usermem);
    for (unsigned int i = 0; i < dtask.numitemspertask; ++i) {
        unsigned int meshidx = dtask.itemoffset + i;
        task.level->Scene().UpdateVisibleInstanceBufferCascade(task.vpidx, meshidx, *task.dirlight, task.cascadeidx, *task.cullstr);
    }
}
}
namespace NRadEngine {
CRenderActorCascadeTask::CRenderActorCascadeTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CRenderActorCascadeTask::SetData(SRenderContext * rendercontext_, CSimpleTable<CModel *> * visibleactors_, CSimpleTable<unsigned int> * actorindices_)
{
    rendercontext = rendercontext_;
    visibleactors = visibleactors_;
    actorindices = actorindices_;
}
}

namespace NRadEngine {
void CRenderActorCascadeTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CRenderActorCascadeTask*>(d.usermem);
    SRenderContext ctxt = *t.rendercontext;
    ctxt.collector = (*t.rendercollectors)[kernel.coreid];
    auto& actors = *t.visibleactors;
    auto& actorindices = *t.actorindices;
    for (unsigned int i = 0; i < d.numitemspertask; ++i) {
        const unsigned int itemindex = d.itemoffset + i;
        actors[actorindices[itemindex]]->Scene().RenderActorCascade(ctxt, itemindex);
    }
}
}
namespace NRadEngine {
CRenderMeshParticleCascadeTask::CRenderMeshParticleCascadeTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors), psysrenderer(nullptr) {}
}
namespace NRadEngine {
void CRenderMeshParticleCascadeTask::SetData(SRenderContext * rendercontext_, const CGGPUPSystemRenderer * psysrenderer_)
{
    rendercontext = rendercontext_;
    psysrenderer = psysrenderer_;
}
}

namespace NRadEngine {
void CRenderMeshParticleCascadeTask::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CRenderMeshParticleCascadeTask &task = *static_cast<CRenderMeshParticleCascadeTask *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    task.psysrenderer->RenderMeshCascadeShadows(ctxt);
}
}
namespace NRadEngine {
CRenderDynInstanceCascadeTask::CRenderDynInstanceCascadeTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors), dyninstmgr(nullptr) {}
}
namespace NRadEngine {
void CRenderDynInstanceCascadeTask::SetData(SRenderContext * rendercontext_, const CGDynInstanceManager * dyninstmgr_)
{
    rendercontext = rendercontext_;
    dyninstmgr = dyninstmgr_;
}
}

namespace NRadEngine {
void CRenderDynInstanceCascadeTask::Run(CTaskKernel& kernel, const STask& taskdata) {
    auto& d = *static_cast<SDependencyTask*>(taskdata.mem);
    auto& t = *static_cast<CRenderDynInstanceCascadeTask*>(d.usermem);
    SRenderContext ctx = *t.rendercontext;
    ctx.collector = (*t.rendercollectors)[kernel.coreid];
    t.dyninstmgr->RenderCascadeShadows(ctx);
}
}
namespace NRadEngine {
CRenderLevels::CRenderLevels(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CRenderLevels::SetData(SRenderContext * rendercontext_, CSimplePool<CLevel *,unsigned __int64> & levels_, CSimpleTable<CModel *> * renderedlevels_)
{
    rendercontext = rendercontext_;
    levels = &levels_;
    renderedlevels = renderedlevels_;
}
}

namespace NRadEngine {
void CRenderLevels::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CRenderLevels &task = *static_cast<CRenderLevels *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    CSimplePool<CLevel *, unsigned __int64> &levels = *task.levels;
    CSimpleTable<CModel *> &renderedlevels = *task.renderedlevels;
    RenderTable<SRenderLevelDecals>(renderedlevels, ctxt);
    RenderTable(levels, ctxt);
}
}
namespace NRadEngine {
CRenderGPUParticles::CRenderGPUParticles(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CRenderGPUParticles::SetData(SRenderContext * rendercontext_, CSimplePool<CGPUParticleSystemNode *,unsigned __int64> * gpupsystems_, CSimpleTable<CModel *> * renderedlevels_, CSimpleTable<CModel *> * visibleactors_)
{
    visibleactors = visibleactors_;
    rendercontext = rendercontext_;
    gpupsystems = gpupsystems_;
    renderedlevels = renderedlevels_;
}
}

namespace NRadEngine {
void CRenderGPUParticles::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CRenderGPUParticles &task = *static_cast<CRenderGPUParticles *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    CSimplePool<CGPUParticleSystemNode *, unsigned __int64> &gpupsystems = *task.gpupsystems;
    CSimpleTable<CModel *> &renderedlevels = *task.renderedlevels;
    CSimpleTable<CModel *> &visibleactors = *task.visibleactors;
    RenderTable<SRenderGPUParticleSystems>(renderedlevels, ctxt);
    RenderTable<SRenderGPUParticleSystems>(visibleactors, ctxt);
    RenderTable(gpupsystems, ctxt);
}
}
namespace NRadEngine {
CRenderNonModels::CRenderNonModels(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_, CTable<CGRenderCollector *> *collectors) : CRenderTaskFunctor(scheduler_, dtasks_, collectors) {}
}
namespace NRadEngine {
void CRenderNonModels::SetData(SRenderContext * rendercontext_, CSimpleTable<CModel *> * visibleactors_, CSimplePool<CLight *,unsigned __int64> * lights_, CSimplePool<CDynamicMeshNode *,unsigned __int64> * dynamicmeshes_)
{
    dynamicmeshes = dynamicmeshes_;
    rendercontext = rendercontext_;
    visibleactors = visibleactors_;
    lights = lights_;
}
}

namespace NRadEngine {
void CRenderNonModels::Run(CTaskKernel &kernel, const STask &taskdata) {
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CRenderNonModels &task = *static_cast<CRenderNonModels *>(dtask.usermem);
    SRenderContext ctxt = *task.rendercontext;
    SetupContext(task, &ctxt, *task.rendercollectors, kernel.CoreID());
    CSimpleTable<CModel *> &visibleactors = *task.visibleactors;
    CSimplePool<CLight *, unsigned __int64> &lights = *task.lights;
    CSimplePool<CDynamicMeshNode *, unsigned __int64> &dynamicmeshes = *task.dynamicmeshes;
    RenderTable<SRenderActorLights>(visibleactors, ctxt);
    RenderTable(lights, ctxt);
    RenderTable(dynamicmeshes, ctxt);
}
}
namespace NRadEngine {
CUpdateBoneCacheTask::CUpdateBoneCacheTask(CDependencyScheduler &scheduler_, CTable<SDependencyTask> &dtasks_) : CDependencyTaskFunctor(scheduler_, dtasks_) {}
}
namespace NRadEngine {
void CUpdateBoneCacheTask::SetData(CSimpleTable<CSkinningFeature *> & skinningfeatures_)
{
    skinningfeatures = &skinningfeatures_;
}
}

namespace NRadEngine {
void CUpdateBoneCacheTask::Run(CTaskKernel &kernel, const STask &taskdata)
{
    SDependencyTask &dtask = *static_cast<SDependencyTask *>(taskdata.mem);
    CUpdateBoneCacheTask &task = *static_cast<CUpdateBoneCacheTask *>(dtask.usermem);
    for (unsigned __int64 i = 0; i < dtask.numitemspertask; ++i) {
        CSkinningFeature *skinning = (*task.skinningfeatures)[dtask.itemoffset + i];
        skinning->UpdateBoneCache();
    }
}
}
