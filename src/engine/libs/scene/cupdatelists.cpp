#include "scene/cupdatelists.h"
#include "gs/cglevelcache.h"
#include "gs/cgscene.h"
#include "nodes/cmodel.h"
#include "essentials/cglobal.h"
#include "scene/ctaskfunctors.h"
#include "nodes/clevel.h"
#include "nodes/canimationfeature.h"
#include "nodes/cphysicsfeature.h"
#include "nodes/cskinningfeature.h"
#include "nodes/cparticlesystemnode.h"
#include "nodes/cgpuparticlesystemnode.h"
#include "audio/caudioshape.h"
#include "audio/csoundemitter.h"
#include "engine/libs/audio/csoundvolume.h"
#include "audio/csoundlistener.h"
#include "audio/csoundlistenerlocator.h"
#include "nodes/cattachmentfeature.h"
#include "gs/cgrenderconfig.h"
#include "essentials/cmemorycontext.h"
#include "multicore/ctaskkernel.h"
#include "multicore/ctaskscheduler.h"
#include "threading/cspinlocker.h"
#include "threading/cthreaddata.h"
#include "containers/cfixedtable.h"
#include "containers/cstackallocator.h"
#include "essentials/safecast.h"
#include "gs/compute/cggpupsystemrenderer.h"
#include "gs/cggpuparticleeffectinstance.h"
#include "gs/cgirradiancevolumes.h"
#include "gs/cglightinstance.h"
#include "gs/cgparticlerenderer.h"
#include "gs/cgrenderer.h"
#include "gs/cgs.h"
#include "gs/cgshadowmappool.h"
#include "gs/cgdyninstancemanager.h"
#include "gs/cgstaticinstance.h"
#include "gs/compute/cgcomputelighting.h"
#include "gui/gui.h"
#include "nodes/cdynamicmeshnode.h"
#include "nodes/clight.h"
#include "numerics/cbox.h"
#include "scene/crendertasks.h"

namespace NRadEngine {
static void UpdateLightTransforms(CSimplePool<CLight *, unsigned __int64> &list, const SCullContext &ctxt)
{
    const unsigned __int64 lastused = list.LastUsed();
    const unsigned __int64 used = list.Used();
    if (used == 0)
        return;
    for (unsigned __int64 i = 0; i <= lastused; ++i)
    {
        if (list.InUse(i))
        {
            CLight *light = list[i];
            if (light->Visible())
                light->UpdateTransform(ctxt);
        }
    }
}
}

namespace NRadEngine {
void CUpdateLists::AddLevelsToCache()
{
    unsigned __int64 used = renderedlevels.Used();
    if (!used)
        return;
    CGlobal<CGLevelCache> levelcache(0);
    for (unsigned __int64 i = 0; i < used; ++i) {
        CModel *model = renderedlevels[i];
        const CGScene *scene = &model->Scene();
        levelcache->AddLevel(scene);
    }
}
}

namespace NRadEngine {
void CUpdateLists::CollectModels()
{
    actorsandlevels.RemoveAll();
    renderedlevels.RemoveAll();
    renderedactors.RemoveAll();
    visibleactors.RemoveAll();
    visibleactorbounds.RemoveAll();
    animationfeatures.RemoveAll();
    skinningfeatures.RemoveAll();
    physicsfeatures.RemoveAll();
    attachmentfeatures.RemoveAll();

    const unsigned __int64 levelslastused = levels.LastUsed();
    const unsigned __int64 modelslastused = models.LastUsed();
    const unsigned __int64 levelsused = levels.Used();
    const unsigned __int64 modelsused = models.Used();
    if (modelsused == 0 && levelsused == 0)
        return;

    actorsandlevels.SetUsed(modelsused + levelsused);

    unsigned __int64 actualused = 0;
    for (unsigned __int64 i = 0; i <= levelslastused; ++i)
    {
        if (levels.InUse(i))
        {
            CLevel *level = levels[i];
            if (level->Visible())
            {
                CModel *model = level->Model();
                if (model && model->Initialized() && model->ShouldRender())
                {
                    actorsandlevels[actualused] = model;
                    renderedlevels.Grow(model);
                    ++actualused;
                }
            }
        }
    }

    for (unsigned __int64 i = 0; i <= modelslastused; ++i)
    {
        if (models.InUse(i))
        {
            CModel *model = models[i];
            if (model->Visible() && model->Initialized() && model->ShouldRender())
            {
                actorsandlevels[actualused] = model;
                renderedactors.Grow(model);
                ++actualused;
            }
        }
    }

    actorsandlevels.SetUsed(actualused);
    animationfeatures.SetUsed(actualused);
    skinningfeatures.SetUsed(actualused);
    physicsfeatures.SetUsed(actualused);
    attachmentfeatures.SetUsed(actualused);

    unsigned __int64 numanimfeatures = 0;
    unsigned __int64 numskinningfeatures = 0;
    unsigned __int64 numphysicsfeatures = 0;
    unsigned __int64 numattachmentfeatures = 0;
    for (unsigned __int64 i = 0; i < actualused; ++i)
    {
        CModel *model = actorsandlevels[i];
        CAnimationFeature *animf = model->Animation();
        CSkinningFeature *skinf = model->Skinning();
        CPhysicsFeature *phyf = model->Physics();
        CAttachmentFeature *attachf = model->Attachments();

        if (animf && !animf->ManualUpdate())
            animationfeatures[numanimfeatures++] = animf;
        if (skinf)
            skinningfeatures[numskinningfeatures++] = skinf;
        if (phyf)
            physicsfeatures[numphysicsfeatures++] = phyf;
        if (attachf && !attachf->ManualUpdate() && attachf->HasAttachments())
            attachmentfeatures[numattachmentfeatures++] = attachf;
    }

    animationfeatures.SetUsed(numanimfeatures);
    skinningfeatures.SetUsed(numskinningfeatures);
    physicsfeatures.SetUsed(numphysicsfeatures);
    attachmentfeatures.SetUsed(numattachmentfeatures);

    collectedmodels = 1;
}
}

namespace NRadEngine {
void CUpdateLists::Initialize()
{
    const unsigned __int64 maxnodes = 8192;
    audioshapes.Initialize(maxnodes, CMemoryContext::CurrentPtr());
    soundemitters.Initialize(maxnodes, CMemoryContext::CurrentPtr());
    soundlisteners.Initialize(maxnodes, CMemoryContext::CurrentPtr());
    soundlistenerlocators.Initialize(maxnodes, CMemoryContext::CurrentPtr());
    dynamicmeshes.Initialize(maxnodes, CMemoryContext::CurrentPtr());
    gpupsystems.Initialize(maxnodes, CMemoryContext::CurrentPtr());
    lights.Initialize(maxnodes, CMemoryContext::CurrentPtr());
    psystems.Initialize(maxnodes, CMemoryContext::CurrentPtr());

    const unsigned __int64 maxlevels = 8192;
    const unsigned __int64 maxmodels = 8192;
    const unsigned __int64 maxactorsandlevels = maxlevels + maxmodels;
    levels.Initialize(maxlevels, CMemoryContext::CurrentPtr());
    models.Initialize(maxmodels, CMemoryContext::CurrentPtr());
    actorsandlevels.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    renderedactors.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    renderedlevels.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    visibleactors.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    visibleactorbounds.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    animationfeatures.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    attachmentfeatures.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    physicsfeatures.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());
    skinningfeatures.Init(maxactorsandlevels, 0, CMemoryContext::CurrentPtr());

    CSkinningFeature::InitializeTaskGroup();

    collectedmodels = 0;

    if (CThreadData<CTaskKernel, 0>::SlotValid() && CThreadData<CTaskKernel, 0>::Instance())
        depscheduler.Initialize(*CThreadData<CTaskKernel, 0>::Instance());

    taskgrp = nullptr;
    taskgrp2 = nullptr;
    CGlobal<CTaskScheduler> scheduler(nullptr);
    if (CGlobal<CTaskScheduler>::Instance())
    {
        taskgrp = scheduler->AddGroup();
        taskgrp2 = scheduler->AddGroup();
    }

    const unsigned __int64 maxdependencytasks = 8192;
    dtasks.Reserve(maxdependencytasks);
    dtasks.SetExpansion(0);

    CAllocator *allocator = CMemoryContext::CurrentPtr();
    cullcontexts.Init(CGRenderConfig::MaxViewports(), 0, allocator);
}
}

namespace NRadEngine {
void CUpdateLists::Shutdown()
{
    CSkinningFeature::ShutdownTaskGroup();

    audioshapes.Shutdown();
    soundemitters.Shutdown();
    soundlisteners.Shutdown();
    soundlistenerlocators.Shutdown();
    dynamicmeshes.Shutdown();
    gpupsystems.Shutdown();
    lights.Shutdown();
    models.Shutdown();
    psystems.Shutdown();
    levels.Shutdown();

    actorsandlevels.Reset(0);
    renderedactors.Reset(0);
    renderedlevels.Reset(0);
    visibleactors.Reset(0);
    visibleactorbounds.Reset(0);
    animationfeatures.Reset(0);
    attachmentfeatures.Reset(0);
    physicsfeatures.Reset(0);
    skinningfeatures.Reset(0);

    if (taskgrp)
    {
        CGlobal<CTaskScheduler> scheduler(nullptr);
        scheduler->RemoveGroup(taskgrp);
        scheduler->RemoveGroup(taskgrp2);
    }

    cullcontexts.Reset(0);
}
}

namespace NRadEngine {
void CUpdateLists::OnSimulationBefore(float elapsed)
{
    cullcontexts.SetUsed(0);

    SimulationBeforeAsync(levels, elapsed, taskgrp, "Levels Simulation Before", 1);
    SimulationBeforeAsync(models, elapsed, taskgrp, "Models Simulation Before", 25);
    SimulationBeforeAsync(audioshapes, elapsed, taskgrp, "AudioShapes Simulation Before", 1);
    SimulationBeforeAsync(soundemitters, elapsed, taskgrp, "SEmitter Simulation Before", 0);

    if (taskgrp)
    {
        CThreadData<CTaskKernel, 0> tkern;
        tkern->SyncOnGroup(taskgrp, eTaskGroupSyncGroupOnly, "<sync>");
    }
}
}

namespace NRadEngine {
void CUpdateLists::OnSimulation(float elapsed)
{
    SimulationAsync(levels, elapsed, taskgrp, "Levels Simulation", 1);
    SimulationAsync(models, elapsed, taskgrp, "Models Simulation", 25);

    if (taskgrp)
    {
        CThreadData<CTaskKernel, 0> tkern;
        tkern->SyncOnGroup(taskgrp, eTaskGroupSyncGroupOnly, "<sync>");
    }
}
}

namespace NRadEngine {
void CUpdateLists::OnSimulationAfter(float elapsed)
{
    CollectModels();

    SimulationAfterAsync(animationfeatures, elapsed, taskgrp2, "AnimationFeature Simulation After", nullptr, 25);
    SimulationAfterAsync(soundemitters, elapsed, taskgrp, "SEmitter Simulation After", nullptr, 0);
    SimulationAfterAsync(psystems, elapsed, taskgrp, "PSystems Simulation After", nullptr, 0);
    SimulationAfterAsync(gpupsystems, elapsed, taskgrp, "GPUPSystem Simulation After", nullptr, 25);
    SimulationAfterAsync(actorsandlevels, elapsed, taskgrp, "Models Simulation After", nullptr, 10);
    SimulationAfterAsync(soundlisteners, elapsed, taskgrp, "SoundListener Simulation After", nullptr, 25);
    SimulationAfterAsync(soundlistenerlocators, elapsed, taskgrp, "SoundListenerLocator Simulation After", nullptr, 25);
    SimulationAfterAsync(physicsfeatures, elapsed, taskgrp, "PhysicsFeature Simulation After", nullptr, 25);
    SimulationAfterAsync(skinningfeatures, elapsed, taskgrp, "SkinningFeature Simulation After", taskgrp2, 25);

    if (taskgrp)
    {
        CThreadData<CTaskKernel, 0> tkern;
        tkern->SyncOnGroup(taskgrp, eTaskGroupSyncGroupOnly, "<sync>");
    }

    for (unsigned __int64 i = 0; i < gpupsystems.LastUsed() + 1; ++i)
    {
        if (gpupsystems.InUse(i))
            gpupsystems[i]->ParticleEffect().PostUpdate();
    }
}
}

namespace NRadEngine {
static void AllocInstanceCullStrings(CStackAllocator &salloc, const CSimpleTable<CModel *> &levels, unsigned int numshadowlights, unsigned int numvps, unsigned int rendercascades,
                                     CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &shadowcullstrs, CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &cascadecullstrs)
{
    const unsigned int numlevels = uint32_(levels.Used());
    const unsigned int numshadowstrs = numlevels * numshadowlights;
    if (numshadowstrs > 0)
    {
        shadowcullstrs.AllocTemp(salloc, numshadowstrs);
        shadowcullstrs.SetUsed(numshadowstrs);
        for (CSimpleTable<CFlagsT<unsigned int, 1> > &cullstr : shadowcullstrs)
            CMemory::Construct<CSimpleTable<CFlagsT<unsigned int, 1> > >(&cullstr);

        for (unsigned int levelidx = 0; levelidx < numlevels; ++levelidx)
        {
            const unsigned __int64 instancestrsize = levels[levelidx]->Scene().CalculateInstanceStrSize();
            if (instancestrsize == 0)
                continue;
            for (unsigned int lightidx = 0; lightidx < numshadowlights; ++lightidx)
            {
                const unsigned int stridx = levelidx * numshadowlights + lightidx;
                CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = shadowcullstrs[stridx];
                cullingstr.AllocTemp(salloc, instancestrsize);
                cullingstr.SetUsed(instancestrsize);
            }
        }
    }

    if (!rendercascades)
        return;

    unsigned int numcascadestrs = 0;
    for (unsigned int vpidx = 0; vpidx < numvps; ++vpidx)
    {
        const unsigned int numcascades = uint32_(CGShadowMapPool::CascadeCountForViewport(vpidx));
        numcascadestrs += numlevels * numcascades;
    }

    if (numcascadestrs > 0)
    {
        cascadecullstrs.AllocTemp(salloc, numcascadestrs);
        cascadecullstrs.SetUsed(numcascadestrs);
        for (CSimpleTable<CFlagsT<unsigned int, 1> > &cullstr : cascadecullstrs)
            CMemory::Construct<CSimpleTable<CFlagsT<unsigned int, 1> > >(&cullstr);

        unsigned int stridx = 0;
        for (unsigned int vpidx = 0; vpidx < numvps; ++vpidx)
        {
            const unsigned int numcascades = uint32_(CGShadowMapPool::CascadeCountForViewport(vpidx));
            for (unsigned int levelidx = 0; levelidx < numlevels; ++levelidx)
            {
                const unsigned __int64 instancestrsize = levels[levelidx]->Scene().CalculateInstanceStrSize();
                if (instancestrsize == 0)
                {
                    stridx += numcascades;
                    continue;
                }
                for (unsigned int cascadeidx = 0; cascadeidx < numcascades; ++cascadeidx)
                {
                    CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cascadecullstrs[stridx++];
                    cullingstr.AllocTemp(salloc, instancestrsize);
                    cullingstr.SetUsed(instancestrsize);
                }
            }
        }
    }
}
}

namespace NRadEngine {
static void FreeInstanceCullStrings(CStackAllocator &salloc, CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &shadowstrs, CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &cascadestrs)
{
    if (shadowstrs.Used() > 0)
    {
        for (CSimpleTable<CFlagsT<unsigned int, 1> > &cullstr : shadowstrs)
        {
            cullstr.FreeTemp(salloc);
            CMemory::Destruct(&cullstr);
        }
        shadowstrs.FreeTemp(salloc);
    }

    if (cascadestrs.Used() > 0)
    {
        for (CSimpleTable<CFlagsT<unsigned int, 1> > &cullstr : cascadestrs)
        {
            cullstr.FreeTemp(salloc);
            CMemory::Destruct(&cullstr);
        }
        cascadestrs.FreeTemp(salloc);
    }
}
}

namespace NRadEngine {
static void CompactBoxArray(CSimpleTable<CBox> &actorcascadeboxes, CSimpleTable<unsigned int> &visibleactorcascadeindices)
{
    unsigned __int64 writeoffset = 0;
    for (unsigned __int64 i = 0; i < actorcascadeboxes.Used(); ++i)
    {
        const CBox &box = actorcascadeboxes[i];
        if (box.NotInvalid())
        {
            if (i != writeoffset)
                actorcascadeboxes[writeoffset] = box;
            ++writeoffset;
            visibleactorcascadeindices.Grow(uint32_(i));
        }
    }
    actorcascadeboxes.SetUsed(writeoffset);
}
}

namespace NRadEngine {
static void PrepareShadowTasksData(const CFixedTable<CGLightInstance *, 16> &shadowlights, unsigned __int64 visibleactorscount, CSimpleTable<CModel *> &levels,
                                   CSimpleTable<CGLightInstance *> &actorshadowlights, CSimpleTable<CModel *> &culledactors, CSimpleTable<unsigned short> &levellightids,
                                   CSimpleTable<unsigned short> &lightshadowmasks, CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &lvlmeshshadowcullstrs, CStackAllocator &salloc)
{
    if (shadowlights.Used())
    {
        actorshadowlights.AllocTemp(salloc, shadowlights.Used());
        for (CGLightInstance *shadowlight : shadowlights)
        {
            if (shadowlight->Light().CastActorShadows())
                actorshadowlights.Grow(shadowlight);
        }
    }

    const unsigned __int64 actorshadowlightscount = actorshadowlights.Used();
    if (visibleactorscount && actorshadowlightscount)
    {
        const unsigned __int64 totalelements = visibleactorscount * actorshadowlightscount;
        culledactors.AllocTemp(salloc, totalelements);
        culledactors.SetUsed(totalelements);
    }

    const unsigned __int64 levelcount = levels.Used();
    const unsigned __int64 shadowlightused = shadowlights.Used();
    if (shadowlightused && levelcount)
    {
        const unsigned __int64 totaltasks = shadowlightused * levelcount;
        levellightids.AllocTemp(salloc, totaltasks);
        lvlmeshshadowcullstrs.AllocTemp(salloc, totaltasks);
        lvlmeshshadowcullstrs.SetUsed(totaltasks);
        for (unsigned __int64 i = 0; i < totaltasks; ++i)
            CMemory::Construct<CSimpleTable<CFlagsT<unsigned int, 1> > >(&lvlmeshshadowcullstrs[i]);

        unsigned __int64 stridx = 0;
        for (unsigned __int64 i = 0; i < shadowlightused; ++i)
        {
            CGLightInstance *shadowlight = shadowlights[i];
            if (!shadowlight->Light().CastLevelShadows())
                continue;
            for (unsigned __int64 l = 0; l < levelcount; ++l)
            {
                unsigned short llidx = uint16_(i);
                llidx |= l << 8;
                levellightids.Grow(llidx);
                const unsigned __int64 meshstrsize = levels[l]->Scene().CalculateMeshStrSize();
                if (meshstrsize)
                {
                    lvlmeshshadowcullstrs[stridx].AllocTemp(salloc, meshstrsize);
                    lvlmeshshadowcullstrs[stridx].SetUsed(meshstrsize);
                }
                ++stridx;
            }
        }

        lightshadowmasks.AllocTemp(salloc, levelcount);
        lightshadowmasks.SetUsed(levelcount);
    }
}
}

namespace NRadEngine {
static void FreeShadowTasksData(CSimpleTable<CGLightInstance *> &actorshadowlights, CSimpleTable<CModel *> &culledactors, CSimpleTable<unsigned short> &levellightids,
                                CSimpleTable<unsigned short> &lightshadowmasks, CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > &lvlmeshshadowcullstrs, CStackAllocator &salloc)
{
    if (actorshadowlights.Used())
        actorshadowlights.FreeTemp(salloc);
    if (culledactors.Used())
        culledactors.FreeTemp(salloc);
    if (levellightids.Used())
        levellightids.FreeTemp(salloc);
    if (lightshadowmasks.Used())
        lightshadowmasks.FreeTemp(salloc);
    if (lvlmeshshadowcullstrs.Used())
    {
        for (CSimpleTable<CFlagsT<unsigned int, 1> > &cullstr : lvlmeshshadowcullstrs)
        {
            if (cullstr.Used())
                cullstr.FreeTemp(salloc);
            CMemory::Destruct(&cullstr);
        }
        lvlmeshshadowcullstrs.FreeTemp(salloc);
    }
}
}

namespace NRadEngine {
static void SetUsedShadowLights(const CSimpleTable<unsigned short> &levellightids, const CSimpleTable<unsigned short> &lightshadowmasks, const CFixedTable<CGLightInstance *, 16> &shadowlights)
{
    for (unsigned __int64 i = 0; i < levellightids.Used(); ++i)
    {
        const unsigned short levellightid = levellightids[i];
        const unsigned int needsdraw = levellightid >> 15;
        if (needsdraw)
        {
            const unsigned int lightidx = levellightid & 0xff;
            shadowlights[lightidx]->SetNeedsShadowDraw();
        }
    }

    for (unsigned __int64 i = 0; i < lightshadowmasks.Used(); ++i)
    {
        const unsigned short perlevelshadowmask = lightshadowmasks[i];
        for (unsigned __int64 l = 0; l < 16; ++l)
        {
            const unsigned int needsdraw = perlevelshadowmask & (1 << l);
            if (needsdraw)
                shadowlights[l]->SetNeedsShadowDraw();
        }
    }
}
}

namespace NRadEngine {
void CUpdateLists::Render(CGRenderer &renderer)
{
    RAD_ASSERT(cullcontexts.Used() > 0);

    CGlobal<CTaskScheduler> scheduler(nullptr);

    if (!collectedmodels)
        CollectModels();

    AddLevelsToCache();

    UpdateLightTransforms(lights, cullcontexts[0]);

    CGlobal<CGDynInstanceManager> dyninstmgr(nullptr);
    dyninstmgr->PrepareRenderData();
    const unsigned int numdyninstslots = dyninstmgr->NumInstanceSlots();

    for (unsigned __int64 i = 0; i < dtasks.Used(); ++i)
        dtasks[i].vertex = 0xffffffff;
    dtasks.RemoveAll();

    const unsigned int numlevels = uint32_(renderedlevels.Used());

    CComputeLevelVisTask computelevelvis(depscheduler, dtasks);
    computelevelvis.ScheduleTasks(&CComputeLevelVisTask::Run, "Compute level visibility", 1, numlevels, &computelevelvis);
    computelevelvis.SetData(renderedlevels, cullcontexts);

    CUpdateLightBounds updatelevellightboundstask(depscheduler, dtasks);
    updatelevellightboundstask.ScheduleTasks(&CUpdateLightBounds::Run, "Update Level Light Bounds", 1, numlevels, &updatelevellightboundstask);
    updatelevellightboundstask.SetData(renderedlevels);

    CUpdateLightBounds updateactorlightboundstask(depscheduler, dtasks);
    updateactorlightboundstask.ScheduleTasks(&CUpdateLightBounds::Run, "Update Actor Light Bounds", 50, uint32_(renderedactors.Used()), &updateactorlightboundstask);
    updateactorlightboundstask.SetData(renderedactors);

    CComputeDynInstanceBSphereTask computedyninsbspherestask(depscheduler, dtasks);
    computedyninsbspherestask.ScheduleTasks(&CComputeDynInstanceBSphereTask::Run, "Update Dynamic Instance BSpheres", 5, numdyninstslots, &computedyninsbspherestask);
    computedyninsbspherestask.SetData(dyninstmgr);

    depscheduler.RunTasks(1);

    {
        CGlobal<CGLevelCache> levelcache(nullptr);
        levelcache->FlattenRegions();
    }

    for (CModel *level : renderedlevels)
        level->Scene().UpdateLevelProbeTransforms();

    const __int64 visactorsgrow = renderedactors.Used() - visibleactors.Used();
    if (visactorsgrow > 0)
    {
        const unsigned __int64 size = visactorsgrow;
        visibleactors.Resize(size, 0);
        visibleactorbounds.Resize(size, 0);
        visibleactors.SetUsed(renderedactors.Used());
        visibleactorbounds.SetUsed(renderedactors.Used());
    }

    for (unsigned __int64 i = 0; i < visibleactors.Used(); ++i)
        visibleactors[i] = nullptr;

    CStackAllocator &salloc = CThreadData<CStackAllocator, 0>::Instance_();
    const unsigned __int64 numcullingcontexts = cullcontexts.Used();

    CDependencyTaskFunctorList<CLevelInstancesFrustumCullingTask> instfrustumcullingtasks(depscheduler, dtasks, numcullingcontexts, salloc);
    CDependencyTaskFunctorList<CLevelFrustumCullingTask> levelfrustumcullingtasks(depscheduler, dtasks, numcullingcontexts, salloc);
    CDependencyTaskFunctorList<CLevelInstancesCamDistFadeTask> instcamdistfadetasks(depscheduler, dtasks, numcullingcontexts, salloc);
    CDependencyTaskFunctorList<CLevelCamDistFadeTask> levelcamdistfadetasks(depscheduler, dtasks, numcullingcontexts, salloc);
    for (unsigned __int64 i = 0; i < numcullingcontexts; ++i)
    {
        const SCullContext &ctxt = cullcontexts[i];
        instfrustumcullingtasks.List()[i].SetData(renderedlevels, ctxt);
        levelfrustumcullingtasks.List()[i].SetData(renderedlevels, ctxt);
        instcamdistfadetasks.List()[i].SetData(renderedlevels, ctxt);
        levelcamdistfadetasks.List()[i].SetData(renderedlevels, ctxt);
    }
    instfrustumcullingtasks.ScheduleTasks(&CLevelInstancesFrustumCullingTask::Run, "Level Instances Frustum Culling", 1, numlevels);
    levelfrustumcullingtasks.ScheduleTasks(&CLevelFrustumCullingTask::Run, "Level Frustum Culling", 1, numlevels);
    instfrustumcullingtasks.ScheduleTasks(&CLevelInstancesCamDistFadeTask::Run, "Level Instances Camera Distance Fade", 1, numlevels);
    levelfrustumcullingtasks.ScheduleTasks(&CLevelCamDistFadeTask::Run, "Level Camera Distance Fade", 1, numlevels);

    CAddTextureStreamingSamplesTask addtexstreamingtasklvls(depscheduler, dtasks);
    addtexstreamingtasklvls.ScheduleTasks(&CAddTextureStreamingSamplesTask::Run, "Add Texture Streaming Samples (Levels)", 64, numlevels, &addtexstreamingtasklvls);
    addtexstreamingtasklvls.SetData(renderedlevels, cullcontexts);

    CAddTextureStreamingSamplesTask addtexstreamingtaskactors(depscheduler, dtasks);
    addtexstreamingtaskactors.ScheduleTasks(&CAddTextureStreamingSamplesTask::Run, "Add Texture Streaming Samples (Actors)", 64, (unsigned int)renderedactors.Used(), &addtexstreamingtaskactors);
    addtexstreamingtaskactors.SetData(renderedactors, cullcontexts);

    CComputeActorVis actorvisibility(depscheduler, dtasks);
    actorvisibility.ScheduleTasks(&CComputeActorVis::Run, "Actor Visibility", 40, uint32_(renderedactors.Used()), &actorvisibility);
    actorvisibility.SetData(renderedactors, visibleactors, visibleactorbounds, cullcontexts);

    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();

    CQueryDynInstanceVisTask dyninsvisibility(depscheduler, dtasks);
    dyninsvisibility.ScheduleTasks(&CQueryDynInstanceVisTask::Run, "Dynamic Instance Vis", 16, numdyninstslots, &dyninsvisibility);
    dyninsvisibility.SetData(dyninstmgr);

    CCullDynInstanceTask dyninstculling(depscheduler, dtasks);
    dyninstculling.ScheduleTasks(&CCullDynInstanceTask::Run, "Dynamic Instance Type Culling", 1, numviewports, &dyninstculling);
    dyninstculling.SetData(dyninstmgr, cullcontexts);

    depscheduler.RunTasks(1);

    instfrustumcullingtasks.Shutdown();
    levelfrustumcullingtasks.Shutdown();
    instcamdistfadetasks.Shutdown();
    levelcamdistfadetasks.Shutdown();

    CGS::LockBoneCaches();

    TTaskGroup *computeskinninggroup = CSkinningFeature::ComputeBoneCacheTaskGroup();
    if (computeskinninggroup)
    {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(computeskinninggroup, eTaskGroupSyncGroupOnly, "<sync>");
    }

    CGlobal<CGLevelCache> levelcache(nullptr);
    levelcache->FreeFlattenedRegions();

    CSimpleTable<CSkinningFeature *> visibleskinning;
    if (visibleactors.Used())
        visibleskinning.AllocTemp(salloc, visibleactors.Used());

    unsigned __int64 writeoffset = 0;
    for (unsigned __int64 i = 0; i < visibleactors.Used(); ++i)
    {
        CModel *currenctactor = visibleactors[i];
        if (currenctactor)
        {
            if (i != writeoffset)
            {
                visibleactors[writeoffset] = currenctactor;
                visibleactorbounds[writeoffset] = visibleactorbounds[i];
            }
            CSkinningFeature *skinning = currenctactor->Skinning();
            if (skinning && skinning->NeedsBoneCacheUpdate())
                visibleskinning.Grow(skinning);
            ++writeoffset;
        }
    }
    visibleactors.SetUsed(writeoffset);
    visibleactorbounds.SetUsed(writeoffset);

    const unsigned int numvisibleactors = uint32_(visibleactors.Used());

    CUpdateLevelLightTransfTask levellighttransf(depscheduler, dtasks);
    levellighttransf.ScheduleTasks(&CUpdateLevelLightTransfTask::Run, "Update Level Light Transforms", 1, 1, &levellighttransf);
    levellighttransf.SetData(renderedlevels, cullcontexts[0]);

    CApplyReflectionProbesTask applyreflectionprobes(depscheduler, dtasks);
    applyreflectionprobes.ScheduleTasks(&CApplyReflectionProbesTask::Run, "Apply Reflection Probes", 15, numvisibleactors, &applyreflectionprobes);
    applyreflectionprobes.SetData(visibleactors);

    CApplyReflectionProbesTask applyreflectionprobeslevels(depscheduler, dtasks);
    applyreflectionprobeslevels.ScheduleTasks(&CApplyReflectionProbesTask::Run, "Apply Reflection Probes (levels)", 1, numlevels, &applyreflectionprobeslevels);
    applyreflectionprobeslevels.SetData(renderedlevels);

    CApplyParticleReflectionProbesTask applypsysreflectionprobes(depscheduler, dtasks);
    applypsysreflectionprobes.ScheduleTasks(&CApplyParticleReflectionProbesTask::Run, "Apply Particle Reflection Probes", 15, (unsigned int)gpupsystems.LastUsed() + 1, &applypsysreflectionprobes);
    applypsysreflectionprobes.SetData(gpupsystems);

    CApplyDynInstanceReflectionProbesTask applydyninstreflprobes(depscheduler, dtasks);
    applydyninstreflprobes.ScheduleTasks(&CApplyDynInstanceReflectionProbesTask::Run, "Apply Dynamic Instance Reflection Probes", 1, (unsigned int)dyninstmgr->NumInstanceSlots(), &applydyninstreflprobes);
    applydyninstreflprobes.SetData(dyninstmgr);

    CDynInstanceTexStreamingTask dyninsttexstreaming(depscheduler, dtasks);
    dyninsttexstreaming.SetData(dyninstmgr, cullcontexts);
    dyninsttexstreaming.ScheduleTasks(&CDynInstanceTexStreamingTask::Run, "Dynamic Instance Tex Streaming Samples", 1, 1, &dyninsttexstreaming);

    CUpdateActorLightTransfTask updateactorlighttransfs(depscheduler, dtasks);
    updateactorlighttransfs.ScheduleTasks(&CUpdateActorLightTransfTask::Run, "Update Actor Light Transforms", 1, 1, nullptr);
    updateactorlighttransfs.SetData(visibleactors, cullcontexts[0]);

    depscheduler.RunTasks(1);

    for (unsigned __int64 i = 0; i < visibleactors.Used(); ++i)
    {
        if (visibleactors[i]->HasMeshWithMorphs())
            visibleactors[i]->SubmitBlendShapeBuffers();
    }

    CGlobal<CGComputeLighting> computelighting(nullptr);
    const CGLightInstance *primarydirlight = computelighting->ComputePrimaryDirLight();

    CGlobal<CGShadowMapPool> shadowmappool(nullptr);
    shadowmappool->AssignShadowMapsToLights(primarydirlight);

    const unsigned int numkernels = scheduler->UsedKernels();
    if (!perthreadcollectors.Used() && scheduler)
        perthreadcollectors.Grow((CGRenderCollector *)nullptr, numkernels);
    for (unsigned int i = 0; i < numkernels; ++i)
        perthreadcollectors[i] = renderer.GetRenderCollector();

    SRenderContext localcontext;
    localcontext.renderer = &renderer;
    localcontext.collector = perthreadcollectors[0];
    localcontext.primarydirlight = primarydirlight;
    localcontext.campos = cullcontexts[0].campos;

    for (unsigned __int64 i = 0; i < renderedlevels.Used(); ++i)
    {
        CGScene &lvlscene = renderedlevels[i]->Scene();
        lvlscene.AddLevelRenderContext(renderer, primarydirlight);
        lvlscene.AddParticleRenderContexts(renderer);
        lvlscene.RenderLevelLights(localcontext);
    }

    for (unsigned __int64 i = 0; i < renderedlevels.Used(); ++i)
    {
        CGScene &lvlscene = renderedlevels[i]->Scene();
        lvlscene.RenderLevelAtmosphericVolumes();
    }

    CQueryIrradianceTask updateirradiance(depscheduler, dtasks);
    updateirradiance.ScheduleTasks(&CQueryIrradianceTask::Run, "Update Irradiance", 10, numvisibleactors, &updateirradiance);
    updateirradiance.SetData(visibleactors);

    CQueryIrradianceTask updateirradiancelevels(depscheduler, dtasks);
    updateirradiancelevels.ScheduleTasks(&CQueryIrradianceTask::Run, "Update Irradiance (levels)", 1, numlevels, &updateirradiancelevels);
    updateirradiancelevels.SetData(renderedlevels);

    CQueryParticleIrradianceTask updatepsysirradiance(depscheduler, dtasks);
    updatepsysirradiance.ScheduleTasks(&CQueryParticleIrradianceTask::Run, "Update Particle Irradiance", 10, (unsigned int)gpupsystems.LastUsed() + 1, &updatepsysirradiance);
    updatepsysirradiance.SetData(gpupsystems);

    const CFixedTable<CGLightInstance *, 16> &shadowlights = shadowmappool->ShadowLights();
    const unsigned int rendercascades = primarydirlight && primarydirlight->ShadowStrength() > 0.0f;
    const unsigned int numshadowlights = uint32_(shadowlights.Used());

    CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > cascadeinstcullstrs;
    CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > shadowinstcullstrs;
    AllocInstanceCullStrings(salloc, renderedlevels, numshadowlights, numviewports, rendercascades, shadowinstcullstrs, cascadeinstcullstrs);

    CCullLevelInstancesShadowTask cullinstancesshadowtask(depscheduler, dtasks);
    const unsigned int numcullinstshadowtasks = numlevels * numshadowlights;
    if (numcullinstshadowtasks > 0)
    {
        cullinstancesshadowtask.SetData(&shadowlights, &renderedlevels, &shadowinstcullstrs);
        cullinstancesshadowtask.ScheduleTasks(&CCullLevelInstancesShadowTask::Run, "Cull Shadow Instances", 1, numcullinstshadowtasks, &cullinstancesshadowtask);
    }

    CDependencyTaskFunctorList<CCullLevelInstancesCascadeTask> cullinstancescascadetasks;
    if (rendercascades)
    {
        cullinstancescascadetasks.Initialize(depscheduler, dtasks, numviewports, salloc);
        unsigned int cullstroffset = 0;
        for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx)
        {
            const unsigned int numcascades = uint32_(CGShadowMapPool::CascadeCountForViewport(vpidx));
            CCullLevelInstancesCascadeTask &task = cullinstancescascadetasks.List()[vpidx];
            task.SetData(*primarydirlight, &renderedlevels, &cascadeinstcullstrs, vpidx, cullstroffset);
            task.ScheduleTasks(&CCullLevelInstancesCascadeTask::Run, "Cull Cascade Instances", 1, numcascades * numlevels, &task);
            cullstroffset += numcascades * numlevels;
        }
    }

    CCullDynInstanceShadowTask dyninstcullingshadow(depscheduler, dtasks);
    dyninstcullingshadow.ScheduleTasks(&CCullDynInstanceShadowTask::Run, "Dynamic Instance Type Culling - Shadow", 1, uint32_(shadowlights.Used()), &dyninstcullingshadow);
    dyninstcullingshadow.SetData(dyninstmgr, shadowlights);

    CDependencyTaskFunctorList<CCullDynInstanceCascadeTask> dyninstcullingcascadetasks;
    if (rendercascades)
    {
        dyninstcullingcascadetasks.Initialize(depscheduler, dtasks, numviewports, salloc);
        for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx)
        {
            const unsigned int numcascades = uint32_(CGShadowMapPool::CascadeCountForViewport(vpidx));
            CCullDynInstanceCascadeTask &task = dyninstcullingcascadetasks.List()[vpidx];
            task.SetData(dyninstmgr, *primarydirlight, vpidx);
            task.ScheduleTasks(&CCullDynInstanceCascadeTask::Run, "Dynamic Instance Type Culling - Cascade", 1, numcascades, &task);
        }
    }

    CUpdateBoneCacheTask updatebonecachetask(depscheduler, dtasks);
    updatebonecachetask.ScheduleTasks(&CUpdateBoneCacheTask::Run, "Update Bone Cache", 16, (unsigned int)visibleskinning.Used(), &updatebonecachetask);
    updatebonecachetask.SetData(visibleskinning);

    depscheduler.RunTasks(1);

    CGIrradianceVolumes::ClearForceRefresh();

    cullinstancescascadetasks.Shutdown();
    visibleskinning.FreeTemp(salloc);

    for (unsigned __int64 i = 0; i < visibleactors.Used(); ++i)
    {
        CGScene &actorscene = visibleactors[i]->Scene();
        actorscene.AddActorRenderContext(renderer);
        actorscene.AddParticleRenderContexts(renderer);
    }

    for (unsigned __int64 i = 0; i < numlevels; ++i)
    {
        CGScene &level = renderedlevels[i]->Scene();
        level.AddParticleRenderContexts(renderer);
    }

    for (unsigned __int64 i = 0, n = gpupsystems.LastUsed(); n != (unsigned __int64)-1 && i <= n; ++i)
    {
        if (gpupsystems.InUse(i))
            gpupsystems[i]->ParticleEffect().AddRenderUniformsContext(renderer);
    }

    dyninstmgr->AddRenderUniformsContext(renderer);

    SRenderContext particlecontext = localcontext;
    particlecontext.collector = localcontext.renderer->GetRenderCollector();
    RenderTable<SRenderParticleSystems>(renderedlevels, particlecontext);
    RenderTable<SRenderParticleSystems>(visibleactors, particlecontext);
    RenderTable(psystems, particlecontext);

    for (CModel *level : renderedlevels)
        level->Scene().BeginUpdateInstanceBuffers();

    CUpdateInstanceLODBufferTask instlodbuffertask(depscheduler, dtasks);
    instlodbuffertask.SetData(&renderedlevels);
    instlodbuffertask.ScheduleTasks(&CUpdateInstanceLODBufferTask::Run, "Update LOD Fade Buffer", 1, numlevels * numviewports, &instlodbuffertask);

    CDependencyTaskFunctorList<CUpdateInstanceVisTask> instvistasks;
    if (numlevels > 0)
    {
        instvistasks.Initialize(depscheduler, dtasks, numlevels * numviewports, salloc);
        unsigned __int64 taskidx = 0;
        for (unsigned int levelidx = 0; levelidx < numlevels; ++levelidx)
        {
            CModel *level = renderedlevels[levelidx];
            const unsigned int nummeshes = uint32_(level->Scene().Instances().NumTotalMeshes());
            for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx)
            {
                CUpdateInstanceVisTask &task = instvistasks.List()[taskidx];
                task.SetData(renderedlevels[levelidx], vpidx);
                task.ScheduleTasks(&CUpdateInstanceVisTask::Run, "Update Instance Vis Buffer", 50, nummeshes, &task);
                ++taskidx;
            }
        }
    }

    CDependencyTaskFunctorList<CUpdateInstanceVisShadowTask> instvisshadowtasks;
    if (numshadowlights > 0 && numlevels > 0)
    {
        instvisshadowtasks.Initialize(depscheduler, dtasks, numlevels * numshadowlights, salloc);
        unsigned __int64 taskidx = 0;
        for (unsigned int levelidx = 0; levelidx < numlevels; ++levelidx)
        {
            CModel *level = renderedlevels[levelidx];
            const unsigned int nummeshes = uint32_(level->Scene().Instances().NumTotalMeshes());
            for (unsigned int lightidx = 0; lightidx < numshadowlights; ++lightidx)
            {
                CUpdateInstanceVisShadowTask &task = instvisshadowtasks.List()[taskidx];
                task.SetData(shadowlights[lightidx], level, &shadowinstcullstrs[taskidx]);
                task.ScheduleTasks(&CUpdateInstanceVisShadowTask::Run, "Update Instance Vis Buffer - Shadow", 100, nummeshes, &task);
                ++taskidx;
            }
        }
    }

    CDependencyTaskFunctorList<CUpdateInstanceVisCascadeTask> instviscascadetasks;
    if (rendercascades && numlevels > 0)
    {
        const unsigned __int64 numtasks = cascadeinstcullstrs.Used();
        instviscascadetasks.Initialize(depscheduler, dtasks, numtasks, salloc);
        unsigned __int64 taskidx = 0;
        for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx)
        {
            const unsigned int numcascades = uint32_(CGShadowMapPool::CascadeCountForViewport(vpidx));
            for (unsigned int levelidx = 0; levelidx < numlevels; ++levelidx)
            {
                CModel *level = renderedlevels[levelidx];
                const unsigned int nummeshes = uint32_(level->Scene().Instances().NumTotalMeshes());
                for (unsigned int cascadeidx = 0; cascadeidx < numcascades; ++cascadeidx)
                {
                    CUpdateInstanceVisCascadeTask &task = instviscascadetasks.List()[taskidx];
                    task.SetData(*primarydirlight, level, &cascadeinstcullstrs[taskidx], cascadeidx, vpidx);
                    task.ScheduleTasks(&CUpdateInstanceVisCascadeTask::Run, "Cull Cascade Instances", 100, nummeshes, &task);
                    ++taskidx;
                }
            }
        }
    }

    CSimpleTable<unsigned int> visibleactorcascadeindices;
    CSimpleTable<CBox> actorcascadeboxes;
    CCullActorCascadeTask cullcascadeactorstask(depscheduler, dtasks);
    if (rendercascades && numvisibleactors)
    {
        actorcascadeboxes.AllocTemp(salloc, numvisibleactors);
        actorcascadeboxes.SetUsed(numvisibleactors);
        visibleactorcascadeindices.AllocTemp(salloc, numvisibleactors);
        cullcascadeactorstask.SetData(&visibleactors, &actorcascadeboxes);
        cullcascadeactorstask.ScheduleTasks(&CCullActorCascadeTask::Run, "Cull Cascade Actors", 25, numvisibleactors, &cullcascadeactorstask);
    }

    depscheduler.RunTasks(1);

    FreeInstanceCullStrings(salloc, shadowinstcullstrs, cascadeinstcullstrs);
    instvistasks.Shutdown();
    instvisshadowtasks.Shutdown();
    instviscascadetasks.Shutdown();

    for (CModel *level : renderedlevels)
        level->Scene().EndUpdateInstanceBuffers();

    CSimpleTable<CGLightInstance *> actorshadowlights;
    CSimpleTable<CModel *> culledactors;
    CSimpleTable<unsigned short> levellightids;
    CSimpleTable<unsigned short> lightshadowmasks;
    CSimpleTable<CSimpleTable<CFlagsT<unsigned int, 1> > > lvlmeshshadowcullstrs;
    PrepareShadowTasksData(shadowlights, numvisibleactors, renderedlevels, actorshadowlights, culledactors, levellightids, lightshadowmasks, lvlmeshshadowcullstrs, salloc);
    const unsigned int numactorshadowlights = uint32_(actorshadowlights.Used());

    CMainLevelInstancingRenderTask maininstancesrendertask(depscheduler, dtasks, &perthreadcollectors);
    maininstancesrendertask.ScheduleTasks(&CMainLevelInstancingRenderTask::Run, "Main Instances Render", 1, numlevels, &maininstancesrendertask);
    maininstancesrendertask.SetData(&localcontext, &renderedlevels);

    CLevelShadowInstancesRenderTask levelshadowinstancestask(depscheduler, dtasks, &perthreadcollectors);
    levelshadowinstancestask.ScheduleTasks(&CLevelShadowInstancesRenderTask::Run, "Shadow Level Instances Render", 1, uint32_(lightshadowmasks.Used()), &levelshadowinstancestask);
    levelshadowinstancestask.SetData(&localcontext, &shadowlights, &renderedlevels, &lightshadowmasks);

    CMainLevelRenderTask mainlevelrendertask(depscheduler, dtasks, &perthreadcollectors);
    mainlevelrendertask.ScheduleTasks(&CMainLevelRenderTask::Run, "Main Level Render", 1, numlevels, &mainlevelrendertask);
    mainlevelrendertask.SetData(&localcontext, &renderedlevels);

    CDependencyTaskFunctorList<CAOVolumeRenderTask> aovolumetasks(depscheduler, dtasks, numcullingcontexts, salloc);
    for (unsigned __int64 i = 0; i < numcullingcontexts; ++i) {
        const SCullContext &ctxt = cullcontexts[i];
        aovolumetasks.List()[i].SetData(ctxt, localcontext, &visibleactors);
    }
    aovolumetasks.ScheduleTasks(&CAOVolumeRenderTask::Run, "AO Volume Render", 1, 1);

    CLevelShadowMeshesRenderTask levelshadowrendertask(depscheduler, dtasks, &perthreadcollectors);
    levelshadowrendertask.ScheduleTasks(&CLevelShadowMeshesRenderTask::Run, "Shadow Level Meshes Render", 1, uint32_(levellightids.Used()), &levelshadowrendertask);
    levelshadowrendertask.SetData(&localcontext, &shadowlights, &renderedlevels, &levellightids, &lvlmeshshadowcullstrs);

    CActorShadowRenderTask actorshadowrendertask(depscheduler, dtasks, &perthreadcollectors);
    actorshadowrendertask.ScheduleTasks(&CActorShadowRenderTask::Run, "Shadow Actor Render", 1, numactorshadowlights, &actorshadowrendertask);
    actorshadowrendertask.SetData(&localcontext, &actorshadowlights, &visibleactors, &culledactors, &visibleactorbounds, &dynamicmeshes);

    CMainActorRenderTask mainactorrendertask(depscheduler, dtasks, &perthreadcollectors);
    mainactorrendertask.ScheduleTasks(&CMainActorRenderTask::Run, "Main Actor Render", 25, numvisibleactors, &mainactorrendertask);
    mainactorrendertask.SetData(&localcontext, &visibleactors);

    const CGGPUPSystemRenderer *gpupsysrenderer = CGlobal<CGGPUPSystemRenderer>::ConstInstance();

    CMeshParticleShadowRenderTask meshpsysshadowtask(depscheduler, dtasks, &perthreadcollectors);
    meshpsysshadowtask.ScheduleTasks(&CMeshParticleShadowRenderTask::Run, "Shadow Mesh Particle Render", 1, numactorshadowlights, &meshpsysshadowtask);
    meshpsysshadowtask.SetData(&localcontext, &actorshadowlights, gpupsysrenderer);

    CMainParticleMeshRenderTask mainpsysmeshrendertask(depscheduler, dtasks, &perthreadcollectors);
    mainpsysmeshrendertask.ScheduleTasks(&CMainParticleMeshRenderTask::Run, "Main Particle Mesh Render", 1, 1, &mainpsysmeshrendertask);
    mainpsysmeshrendertask.SetData(&localcontext, gpupsysrenderer);

    CRenderMeshParticleCascadeTask rendermeshpsyscascadetask(depscheduler, dtasks, &perthreadcollectors);
    if (rendercascades)
    {
        rendermeshpsyscascadetask.ScheduleTasks(&CRenderMeshParticleCascadeTask::Run, "Cascade Shadow Mesh Particle Render", 1, 1, &rendermeshpsyscascadetask);
        rendermeshpsyscascadetask.SetData(&localcontext, gpupsysrenderer);
    }

    CDynInstanceShadowRenderTask dyninstshadowtask(depscheduler, dtasks, &perthreadcollectors);
    dyninstshadowtask.ScheduleTasks(&CDynInstanceShadowRenderTask::Run, "Shadow Dynamic Instance Render", 1, numactorshadowlights, &dyninstshadowtask);
    dyninstshadowtask.SetData(&localcontext, &actorshadowlights, dyninstmgr);

    CMainDynInstanceRenderTask maindyninstancerendertask(depscheduler, dtasks, &perthreadcollectors);
    maindyninstancerendertask.ScheduleTasks(&CMainDynInstanceRenderTask::Run, "Main Dynamic Instance Render", 1, 1, &maindyninstancerendertask);
    maindyninstancerendertask.SetData(&localcontext, dyninstmgr);

    CRenderDynInstanceCascadeTask renderdyninstcascadetask(depscheduler, dtasks, &perthreadcollectors);
    if (rendercascades)
    {
        renderdyninstcascadetask.ScheduleTasks(&CRenderDynInstanceCascadeTask::Run, "Cascade Shadow Dynamic Instance Render", 1, 1, &renderdyninstcascadetask);
        renderdyninstcascadetask.SetData(&localcontext, dyninstmgr);
    }

    depscheduler.RunTasks(1);

    SetUsedShadowLights(levellightids, lightshadowmasks, shadowlights);
    FreeShadowTasksData(actorshadowlights, culledactors, levellightids, lightshadowmasks, lvlmeshshadowcullstrs, salloc);
    aovolumetasks.Shutdown();

    localcontext.collector = perthreadcollectors[0];

    if (rendercascades)
    {
        if (numvisibleactors)
        {
            CompactBoxArray(actorcascadeboxes, visibleactorcascadeindices);
            for (unsigned __int64 b = 0; b < actorcascadeboxes.Used(); ++b)
                renderer.AddCascadeBox(actorcascadeboxes[b]);

            CRenderActorCascadeTask rca(depscheduler, dtasks, &perthreadcollectors);
            rca.ScheduleTasks(&CRenderActorCascadeTask::Run, "Render Cascade Actors", 5, uint32_(actorcascadeboxes.Used()), &rca);
            rca.SetData(&localcontext, &visibleactors, &visibleactorcascadeindices);
            depscheduler.RunTasks(1);
            actorcascadeboxes.FreeTemp(salloc);
            visibleactorcascadeindices.FreeTemp(salloc);
        }

        RenderTable<SRenderLevelCascadesFunctor>(renderedlevels, localcontext);
        RenderFromPool<CDynamicMeshNode *, SRenderDynamicMeshCascadeFunctor>(dynamicmeshes, localcontext);
    }

    CRenderLevels renderlevelstask(depscheduler, dtasks, &perthreadcollectors);
    renderlevelstask.ScheduleTasks(&CRenderLevels::Run, "Render Levels", 1, 1, &renderlevelstask);
    renderlevelstask.SetData(&localcontext, levels, &renderedlevels);

    CRenderGPUParticles rendergpuparticlestask(depscheduler, dtasks, &perthreadcollectors);
    rendergpuparticlestask.ScheduleTasks(&CRenderGPUParticles::Run, "Render GPU Particles", 1, 1, &rendergpuparticlestask);
    rendergpuparticlestask.SetData(&localcontext, &gpupsystems, &renderedlevels, &visibleactors);

    CRenderNonModels rendernonmodelstask(depscheduler, dtasks, &perthreadcollectors);
    rendernonmodelstask.ScheduleTasks(&CRenderNonModels::Run, "Render Non Models", 1, 1, &rendernonmodelstask);
    rendernonmodelstask.SetData(&localcontext, &visibleactors, &lights, &dynamicmeshes);

    depscheduler.RunTasks(1);

    CGlobal<CGParticleRenderer> particlerenderer(nullptr);
    particlerenderer->SyncTasks();

    collectedmodels = 0;
}
}

namespace NRadEngine {
void CUpdateLists::RemoveNode(SUpdateIdx index)
{
    const unsigned __int64 idx = index.idx;
    if (idx == 0xffffffff)
        return;
    const EUpdateType type = index.type;
    if (type == _es_EUpdateType::eNone)
        return;

    if (type == _es_EUpdateType::eAudioShape)
    {
        CSpinLocker l_(audioshapeslock, 0, 1);
        audioshapes.Free(idx);
    }
    else if (type == _es_EUpdateType::eSoundEmitter)
    {
        CSpinLocker l_(soundemitterslock, 0, 1);
        soundemitters.Free(idx);
    }
    else if (type == _es_EUpdateType::eSoundListener)
    {
        CSpinLocker l_(soundlistenerslock, 0, 1);
        soundlisteners.Free(idx);
    }
    else if (type == _es_EUpdateType::eSoundListenerLocator)
    {
        CSpinLocker l_(soundlistenerlocatorslock, 0, 1);
        soundlistenerlocators.Free(idx);
    }
    else if (type == _es_EUpdateType::eDynamicMesh)
    {
        CSpinLocker l_(dynamicmesheslock, 0, 1);
        dynamicmeshes.Free(idx);
    }
    else if (type == _es_EUpdateType::eGPUParticleSystem)
    {
        CSpinLocker l_(gpupsystemslock, 0, 1);
        gpupsystems.Free(idx);
    }
    else if (type == _es_EUpdateType::eLight)
    {
        CSpinLocker l_(lightslock, 0, 1);
        lights.Free(idx);
    }
    else if (type == _es_EUpdateType::eModel)
    {
        CSpinLocker l_(modelslock, 0, 1);
        models.Free(idx);
    }
    else if (type == _es_EUpdateType::eParticleSystem)
    {
        CSpinLocker l_(psystemslock, 0, 1);
        psystems.Free(idx);
    }
    else if (type == _es_EUpdateType::eLevel)
    {
        CSpinLocker l_(levelslock, 0, 1);
        levels.Free(idx);
    }
}
}

namespace NRadEngine {
unsigned int CUpdateLists::enablemtproc = 1;
}
