#include "nodes/cgpuparticlesystemnode.h"
#include "essentials/cglobal.h"
#include "gs/cggpuparticleeffectinstance.h"
#include "numerics/c34matrix.h"
#include "numerics/cmath.h"
#include "numerics/ctransf.h"
#include "simulation/cclock.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/scene/c3dscenegraph.h"
#include "engine/libs/scene/cupdatelists.h"

namespace NRadEngine {
void CGPUParticleSystemNode::AddRef(CParticleEffectNodeHandle *handle)
{
    handle->next = headref;
    handle->node = this;
    headref = handle;
}
}

namespace NRadEngine {
void CGPUParticleSystemNode::RemoveRef(CParticleEffectNodeHandle *handle)
{
    if (handle == headref) {
        headref = headref->next;
    } else {
        CParticleEffectNodeHandle *prev = 0;
        for (CParticleEffectNodeHandle *cur = headref; cur && cur != handle; cur = cur->next)
            prev = cur;
        prev->next = handle->next;
    }
    handle->next = 0;
    handle->node = 0;
}
}

namespace NRadEngine {
inline void CGPUParticleSystemNode::ClearRefs() {
    while (headref) {
        CParticleEffectNodeHandle *ref = headref;
        headref = ref->next;
        ref->next = 0;
        ref->node = 0;
    }
}
}

namespace NRadEngine {
SUpdateIdx CGPUParticleSystemNode::AddToUpdateList() { return UpdateLists().AddNode(this); }
}

namespace NRadEngine {
void CGPUParticleSystemNode::OnSimulationAfter(float elapsed)
{
    if (RealTimeSim())
        particleeffect.SetSpeed(1.0f / CGlobal<CClock>::Instance()->CurTimeScale());

    CTransfQS trans(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    if (ignoreparentrot) {
        C34Matrix world = FlattenedWorldTransform();
        trans.SetT(world.Row3());
        trans.SetR(ToLocal().R());
        trans.SetS(C3Vector(CMath::Sqrt(CMath::Max(CMath::Max(world.Row0().SquaredMag(), world.Row1().SquaredMag()), world.Row2().SquaredMag()))));
    } else {
        trans.From(FlattenedWorldTransform());
    }
    particleeffect.Update(elapsed, trans);
}
}

namespace NRadEngine {
void CGPUParticleSystemNode::Render(const SRenderContext &ctxt)
{
    particleeffect.Render();
}
}

namespace NRadEngine {
int CGPUParticleSystemNode::Load(CSymbol64 assetid)
{
    return particleeffect.Load(assetid, 1);
}
}

namespace NRadEngine {
int CGPUParticleSystemNode::Initialize(const CTransfQS &transform)
{
    if (int erval = particleeffect.Initialize())
        return erval;
    particleeffect.TeleportTo(transform);
    return 0;
}
}

namespace NRadEngine {
int CGPUParticleSystemNode::Shutdown() {
    ClearRefs();
    return particleeffect.Shutdown();
}
}

namespace NRadEngine {
int CGPUParticleSystemNode::Unload() { return particleeffect.Unload(1); }
}

namespace NRadEngine {
int CGPUParticleSystemNode::LoadAndInit(CSymbol64 assetid, const CTransfQ &transform)
{
    if (int erval = Load(assetid))
        return erval;
    return Initialize(CTransfQS(transform));
}
}

namespace NRadEngine {
int CGPUParticleSystemNode::UnloadAndShutdown() {
    RAD_CHECK_RETURN(Shutdown());
    RAD_CHECK_RETURN(Unload());
    return 0;
}
}
