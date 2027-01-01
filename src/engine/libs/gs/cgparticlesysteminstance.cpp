#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c44matrix.h"
#include <stddef.h>
#include "essentials/cmemorycontext.h"
#include "resource/cresourceinstance.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
namespace NRadEngine { class CParticleSystem; }
namespace NRadEngine {
struct SParticleUpdateSetupTask {
public:
    ::NRadEngine::CParticleSystem * psystem;
    ::NRadEngine::C44Matrix parenttransform;
    ::NRadEngine::C44Matrix transform;
    float elapsed;
    ::NRadEngine::SPad<4> _pad;
    SParticleUpdateSetupTask();
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SParticleUpdateSetupTask) == 144, "sizeof NRadEngine::SParticleUpdateSetupTask");
static_assert(offsetof(::NRadEngine::SParticleUpdateSetupTask, psystem) == 0, "offsetof NRadEngine::SParticleUpdateSetupTask::psystem");
static_assert(offsetof(::NRadEngine::SParticleUpdateSetupTask, parenttransform) == 8, "offsetof NRadEngine::SParticleUpdateSetupTask::parenttransform");
static_assert(offsetof(::NRadEngine::SParticleUpdateSetupTask, transform) == 72, "offsetof NRadEngine::SParticleUpdateSetupTask::transform");
static_assert(offsetof(::NRadEngine::SParticleUpdateSetupTask, elapsed) == 136, "offsetof NRadEngine::SParticleUpdateSetupTask::elapsed");
static_assert(offsetof(::NRadEngine::SParticleUpdateSetupTask, _pad) == 140, "offsetof NRadEngine::SParticleUpdateSetupTask::_pad");
#include "engine/libs/essentials/cdeleter.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include "engine/libs/simulation/particles/cparticlesystemresource.h"
#include "gs/cgparticlesysteminstance.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgparticlerenderer.h"
#include "engine/libs/gs/cgreflectionprobes.h"
#include "engine/libs/gs/cglevelcache.h"
#include "engine/libs/gs/cgdrawdataset.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/threading/cthreaddata.h"
#include <float.h>

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
const char *const NRadEngine::CGParticleSystemUpdate::taskname = "CGParticleSystemUpdate::Main";

namespace NRadEngine {
int CGParticleSystemInstance::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    RAD_RETURN_ON_ERROR(LoadResource<CParticleSystemResource>(assetid, 0));
    if (recursiveload) {
        CParticleSystemResource *psresource = static_cast<CParticleSystemResource *>(resource);
        RAD_RETURN_ON_ERROR(material.Load(psresource->Data().Material(), 1));
        CFlagsT<unsigned int, 1> flags;
        flags.Set_(6);
        flags.Set_(2);
        flags.Set_(3);
        int err = CGMaterial::CheckMaterialType(material, flags);
        if (err != 0) {
            RAD_RETURN_ON_ERROR(material.Unload(1));
            return err;
        } else {
            do { do { if (err != 0) ProxyHandleError(err); } while (0); } while (0);
        }
        RAD_RETURN_ON_ERROR(shaderset.Load(psresource->Data().ShaderSet(), 1));
        quantizers.Init(16, 0, CMemoryContext::CurrentPtr());
        for (unsigned __int64 i = 0; i < 16; ++i) {
            const CParticleSystemData &data = Data();
            const CSymbol64 &quantizer = data.Quantizer(i);
            if (quantizer == kEmptySymbol)
                break;
            CQuantizerResource *res = 0;
            RAD_RETURN_ON_ERROR(CGlobal<CResourceLoader>::Instance()->Load(res, quantizer, (CPresenceInit *)0));
            CDeleter<CQuantizerResource *, CDeleterPolicyDelete> delres_(res, CMemoryContext::Current());
            if (!res)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgparticlesysteminstance.cpp", 0x4b, RAD_SYM("RAD:CODE ERROR"), "Failed to load quantizer '%s'", quantizer.String());
            delres_.Disable();
            quantizers.Grow(res);
        }
    }
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CGParticleSystemInstance::Unload(unsigned int recursiveunload)
{
    psystem.Reset();
    if (recursiveunload) {
        RAD_RETURN_ON_ERROR(material.Unload(recursiveunload));
        RAD_RETURN_ON_ERROR(shaderset.Unload(recursiveunload));
        for (unsigned __int64 i = 0; i < quantizers.Used(); ++i)
            RAD_RETURN_ON_ERROR(CGlobal<CResourceLoader>::Instance()->Unload(*quantizers[i]));
        quantizers.Reset(0);
    }
    return CResourceInstance::Unload(recursiveunload);
}
}

namespace NRadEngine {
int CGParticleSystemInstance::Initialize()
{
    psystem.SetResource(this);
    RAD_RETURN_ON_ERROR(material.Initialize());
    RAD_RETURN_ON_ERROR(shaderset.Initialize());
    psystem.StartCycle(1, 1);
    const CGRenderPool::ERenderPool renderpool = material.MaterialType() == CGMaterial::eMTLowResTransparent ? CGRenderPool::eLowResParticles : CGRenderPool::eParticles;
    SGDrawDataInit init;
    init.material = &material;
    init.permutation = 8;
    init.shaderset = &shaderset;
    init.applyblendstate = 1;
    init.renderstate = CGRenderer::RenderPoolState(renderpool);
    if (CGRenderConfig::VREnabled())
        init.stereoinstancing = 1;
    CGlobal<CGParticleRenderer> renderer(nullptr);
    init.vb.SetFormat(renderer->VertexFormat());
    RAD_RETURN_ON_ERROR(drawdata.Initialize(init));
    const CFlagsT<unsigned int, 1> matflags = material.Flags();
    usevertexlighting = (unsigned short)matflags.True(0x20);
    useambientspecular = (unsigned short)matflags.True(0x10);
    unsigned __int64 probeidx = 0;
    const SGProbeResources *probemaps = CGReflectionProbes::GetDefaultProbeBinding(probeidx);
    if (useambientspecular) {
        const CSymbol64 cubemapname = CGReflectionProbes::kReflectionProbeCubemapName;
        probeoverrideslot = drawdata.FindOverrideSlot(cubemapname, ePixelShader);
        probeboxoverrideslot = drawdata.NumGlobalConstantBuffers();
        drawdata.AddGlobalConstantBuffer(probemaps->boundingboxes, 0x10);
        if (probeoverrideslot == (unsigned __int64)-1 || probeboxoverrideslot == (unsigned __int64)-1) {
            useambientspecular = 0;
            probeoverrideslot = (unsigned __int64)-1;
            probeboxoverrideslot = (unsigned __int64)-1;
        }
    }
    drawdata.AddConstantBuffer<SGTransfUniforms>(CMemoryContext::Gpu(), 1, 0, 1);
    if (useambientspecular)
        reflectionubidx = drawdata.AddConstantBuffer<SGReflectionProbeUniforms>(CMemoryContext::Gpu(), 1, 0, 0x10);
    vertsperedge = 4;
    return CResourceInstance::Initialize();
}
}

namespace NRadEngine {
int CGParticleSystemInstance::Shutdown()
{
    if (int erval = material.Shutdown())
        return erval;
    if (int erval = drawdata.Shutdown(CMemoryContext::Gpu()))
        return erval;
    if (int erval = shaderset.Shutdown())
        return erval;
    return CResourceInstance::Shutdown();
}
}

namespace NRadEngine {
void CGParticleSystemInstance::Render(CGRenderCollector &rendercollector, const C44Matrix &scenetransf, unsigned __int64 viewportidx, const CGReflectionProbes *reflectionprobes)
{
    psystem.SetCameraPos(CGlobal<CGRenderer>::Instance()->GetViewInv(viewportidx, eRenderViewMono).Row3AsVec3());
    const C44Matrix worldtransf = transform * scenetransf;
    C44Matrix rendertransf;
    if (psystem.Data().UseSceneCoordinates())
        rendertransf = scenetransf;
    else
        rendertransf = worldtransf;
    if (useambientspecular) {
        const SGProbeResources *probemaps = 0;
        unsigned __int64 probeidx = (unsigned __int64)-1;
        const CSphere sphere(worldtransf.Row3AsVec3(), 1.0f);
        float dist = FLT_MAX;
        if (reflectionprobes)
            probemaps = reflectionprobes->GetReflectionProbe(sphere, 0, probeidx, dist);
        else if (CGlobal<CGLevelCache>::Instance())
            probemaps = CGlobal<CGLevelCache>::Instance()->GetReflectionProbe(sphere, 0, probeidx, (unsigned int)-1);
        if (!probemaps)
            probemaps = CGReflectionProbes::GetDefaultProbeBinding(probeidx);
        drawdata.OverrideTexture(&probemaps->cubemaps, probeoverrideslot, ePixelShader);
        drawdata.OverrideGlobalConstantBuffer((unsigned int)probeboxoverrideslot, probemaps->boundingboxes);
        SGReflectionProbeUniforms rpub;
        rpub.k_probe_index = (unsigned int)probeidx;
        rpub.k_light_mask = 1;
        rpub.k_lightmap_index = 0;
        drawdata.SetConstants(rpub, reflectionubidx);
    }
    CGlobal<CGParticleRenderer>::Instance()->Render(rendercollector, *this, rendertransf, worldtransf.Row3AsVec3(), viewportidx);
}
}

namespace NRadEngine {
void CGParticleSystemInstance::Update(float elapsed, const C44Matrix &parenttransform)
{
    CGlobal<CGParticleSystemUpdate>::Instance()->Update(psystem, elapsed, transform, parenttransform);
}
}
inline NRadEngine::SParticleUpdateSetupTask::SParticleUpdateSetupTask() : psystem(0) {}

namespace NRadEngine {
void SParticleUpdateSetupTask::Main()
{
    RAD_ASSERT(psystem);
    psystem->ToScene().From(transform * parenttransform);
    psystem->OnSimulation(elapsed);
    psystem->OnProcess();
}
}

namespace NRadEngine {
void CGParticleSystemUpdate::Initialize() {
    Shutdown();
    syncgroup = 0;
    if (CGlobal<CTaskScheduler>::Valid()) syncgroup = CGlobal<CTaskScheduler>::Instance()->AddGroup();
    initialized = 1;
}
}

namespace NRadEngine {
void CGParticleSystemUpdate::Shutdown()
{
    if (CGlobal<CTaskScheduler>::Instance())
        CGlobal<CTaskScheduler>::Instance()->RemoveGroup(syncgroup);
    initialized = 0;
}
}

namespace NRadEngine {
void CGParticleSystemUpdate::Update(CParticleSystem &psystem, float elapsed, const C44Matrix &transform, const C44Matrix &parenttransform)
{
    SParticleUpdateSetupTask task;
    task.psystem = &psystem;
    task.elapsed = elapsed;
    task.parenttransform = parenttransform;
    task.transform = transform;
    if (CThreadData<CTaskKernel, 0>::SlotValid() && syncgroup) {
        CThreadData<CTaskKernel, 0> kernel;
        while (kernel && !kernel->WriteTask(task, syncgroup, 0, 0xffffffff, 0xffffffff, eTaskPriorityNormal, taskname, 0x800000ff).Valid())
            kernel->ExecuteTask(0);
    } else {
        task.Main();
    }
}
}

namespace NRadEngine {
void CGParticleSystemUpdate::SyncTasks() {
    if (CThreadData<CTaskKernel, 0>::SlotValid() && syncgroup) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(syncgroup, eTaskGroupSyncGroupOnly, "<sync>");
    }
}
}

namespace NRadEngine {
const char *const CGParticleSystemUpdate::syncname = "CGParticleSystemUpdate::Sync";
}
